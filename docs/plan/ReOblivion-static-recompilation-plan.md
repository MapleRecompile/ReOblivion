# ReOblivion 静态重编译计划

2026-12-26 · v0.2 · 经典版 TES IV: Oblivion（Windows x86）→ C++20 → wasm32 + WebGPU

**第一项正式交付是能从干净源码目录执行 `./build.sh wasm`、链接并实例化 `oblivion.wasm`。** 之后沿同一套源码补齐浏览器运行时，依次验收主菜单、新游戏、存读档、走出下水道和安装 Mod。第一项交付不等到游戏可玩才验收。

**最终在线目标是桌面浏览器全程尽量稳定在 60 FPS，Wasm 与游戏资源由 Cloudflare R2 提供。** 从第一轮就记录帧时间和实际取数。点击开始才加载引擎，游戏只请求当前需要的资源范围，重复访问优先命中本地缓存。凡是为减少卡顿而增加的预取，必须同时给出节省的等待时间和额外流量。

**第一次开工先看第 3 节的依赖表和第 12 节的五个任务。** 当前最值得先验证的是没有重定位表时能找回多少间接入口。Mod 的第一步则是把文件读取统一到虚拟文件系统（VFS），从第一天就保留文件来源与修改时间。这样日后切换材质或 ESP 只需重建挂载配置。

**当前进度**　1.0.228 已可用私有构建执行浏览器读档、室外步行及转镜测试。当前优先处理 [1080p 帧率和资源分块](#当前实测与依赖顺序)，参见[本机试玩参数](../list-miss.md#本机试玩)。尚未通过稳定 60 FPS 的完整验收，也未部署至 R2 或网站 VPS。

**立项基线**　这份计划以本机 `retro-gaming-site/game/oblivion.img` 为第一组输入。立项时做过只读清点、入口首个基本块试编译、RecompCore 合成样例、着色器离线验证和资源分块测量。没有执行游戏、生成整套游戏源码或确认原版能启动。文中的 ReOblivion 脚本、目录、接口和验收数字是实施约定。标为“实测”的数字才是本次结果。

**阅读顺序**　[交付边界](#delivery) · [本机实测](#baseline) · [1.2.0416 补丁核对](#patch) · [步骤依赖](#dag) · [复用清单](#reuse) · [工程起点](#foundation) · [静态翻译与构建](#build) · [运行时与资源](#host) · [图形、输入和声音](#devices) · [单人验收](#play) · [Mod 实现](#mods) · [60 FPS 预算](#fps) · [R2 分块与部署](#r2) · [带宽平滑](#pacing) · [联合验收](#combined) · [回归与发布](#release) · [开工清单](#start)

<a id="delivery"></a>
## 1. 交付边界

### 1.1 “从反编译出的 C++ 直接构建”具体指什么

采用 ReBF2 已落地的静态翻译路线。离线识别 x86 指令、基本块和进入点，将行为写成有明确源地址的 C++ 函数，显式维护寄存器、EFLAGS、浮点栈、客体内存和下一条指令地址。运行时通过静态分发表调用已编译函数。这里的“客体”指游戏看到的 32 位 Windows 进程，“宿主”指 Wasm、浏览器和本地资源服务。

首版允许出现 `fn_009641bc(X86*)` 这样的低层函数。可读性通过地址索引、人工命名表、结构注释和经差分验证的 C++ 替换逐步改善。恢复 Bethesda 原工程的类、变量名、项目文件或逐行高级源码不作为前置任务。Ghidra 用于复核边界、结构和调用关系。它的伪代码不直接进入构建。

| 交付 | 通过条件 | 仍未证明的事 |
|---|---|---|
| A · 独立构建，截止 A5 | 两次干净导出的源码一致。断开原镜像、EXE、DLL、Core、kit、其他项目及旧对象后，仍能从 C/C++、初始化表和构建文件产出完整可实例化模块，运行指定探针 | Windows 服务完备、游戏能玩、所有间接路径都已发现 |
| B · 原版单人，截止 B4 | 桌面 Chrome 冷启动，经原菜单新建角色，在牢房操作、存盘、退出重进、推进任务到室外，再跨区域返回。画面、声音和输入有验收证据 | 全剧情通关、所有硬件、DLC 和全部 Mod 兼容 |
| M · 基础 Mod，截止 M3 | 无需重新翻译或编译，切换松散资源、原生 ESM/ESP、已验证的 BSA 与原版脚本。读档前能报告依赖和顺序变化，可退回干净配置 | OBSE/xOBSE、原生 DLL、图形注入、任意现代 Mod |
| P · 60 FPS 验收，截止 P2 | 从菜单到室外连续采样。分场景展示达标率、低帧、长帧、加载时长与真实传输字节，记录未达到目标的场景 | 所有电脑、网络和 Mod 都能稳定 60 FPS |
| N · R2 在线版，截止 N4 | 无需 Node、安装目录或完整镜像即可从 HTTPS 入口运行，内容分块校验、缓存复用、失败恢复和版本回滚通过 | 未经验证的网络与 CDN 缓存行为 |
| Q · 可重复交付，截止 Q1 | 可复测、可回退，干净与带 Mod 的目录都有冷暖启动证据，能区分代码包和用户数据 | 对外分发权限。公开范围另行核对 |

### 1.2 翻译、编译、打包与运行相互独立

| 使用者 | 可以读取 | 产物与明确隔离的输入 |
|---|---|---|
| 维护者重新翻译 | 本地锁定的 PE、配置、RecompCore、recomp-kit、分析工具。需要实测的步骤另接 Windows 参照环境 | `generated/client-next/src/`、映射、报告。原始暂存和轨迹仅留本机 |
| 开发者日常编译 | 已导出的 `generated/client/src/`、`runtime/`、本项目构建工具、Python、emsdk | `build/web/oblivion.wasm`。无 PE 解析、无重新反汇编、无网络下载、无旧对象、无游戏资源依赖 |
| 在线打包 | 已编译的客户端与 Web 宿主，以及单独提供的可部署资源清单。资源打包和代码打包可独立重跑 | 内容摘要命名的客户端、索引、分包与发布清单。仅改 C++ 不重传资源，仅改资源不重编主程序 |
| 在线运行 | HTTPS 入口、R2 上的版本清单、Wasm 与资源页，本地浏览器存储 | 不依赖 Node 或整盘镜像。冷启动、缓存复用、离线错误、个人 Mod 和存档导出单独验收 |
| 本地运行 | Wasm、Web 宿主、用户自己的 `Data/` 和 `Oblivion_default.ini`、启用的 Mod、专属可写目录 | 只写 INI、存档、日志与可丢弃的缓存。验收时从剥离 EXE/DLL 的数据目录启动一次，证明运行独立 |

先在本地以英文、键鼠、Chrome + WebGPU 和 Node 回环服务验证单人行为。同时开发独立浏览器入口，镜像、目录和 HTTPS Range 三个后端共享文件接口。在线玩家从 R2 读取客户端和只读数据，存档、设置与个人 Mod 留在浏览器本地。v86/XP 仅可用于对照采集，最终包没有 Windows 虚拟机、动态 x86 解释执行、在线反编译或运行时加载任意 Windows DLL 的步骤。

### 1.3 用一次读文件串起整个方案

假设一个已翻译的游戏函数要读取 `Data\Oblivion.esm`。维护阶段已把调用点变成 C++，记录了调用前压入的返回地址，并把导入表中的 `ReadFile` 对应到一个固定客体地址。运行时按以下方式工作。

1. 编译好的 Wasm 函数把客体的下一 PC 指向这个导入地址。分派器识别为宿主调用，从客体栈取出句柄、缓冲地址、长度和出参。
2. 文件层查句柄所绑定的提供者。在镜像模式把逻辑范围映射到 FAT 簇，在目录模式直接读文件，在线模式通过页索引定位 R2 对象和字节范围。遇到未命中页，挂起这条客体线程，保存返回续点。
3. 读完后把字节写入客体提供的缓冲区，写回实际长度、返回值与错误状态，按调用约定恢复 ESP 和 PC。下一段已编译代码接着解析记录。
4. 若游戏打开的是 Mod 提供的 `.esp`，只改变文件来源和游戏实际加载的数据。若插件要调用原版没有的扩展命令，文件层无从提供指令语义，这才需要 X2 的兼容实现。

由此可分清三类故障。查不到目标 PC 就查翻译和分派，读错字节就查 VFS 和文件 ABI，读对数据仍没有预期效果就查引擎加载顺序、脚本和资源选择。

<a id="baseline"></a>
## 2. 本机实测与首版选择

### 2.1 固定输入

只读解析 MBR → FAT32 BPB → 目录及长文件名 → FAT 簇链。镜像根目录就是安装目录。未挂载写卷、未运行 Launcher。下面是复验基准，正式 S1 还要逐文件生成清单。

| 对象 | 字节数 | SHA-256 |
|---|---:|---|
| `oblivion.img` | 5,767,168,000 | `738fcdcde7454f33609741988ef668e15ea878bd09ba349b70506cc7cf5bd15b` |
| `Oblivion.exe` | 7,158,784 | `cb6aa2fba15f51e35836d4c31dc77661c85e118d05c7cfa58a62947e6bb11a16` |
| `Data/Oblivion.esm` | 247,386,351 | `c85fad852fe77b42a8443094c703b349058322564cdc9982e15062b8db597b99` |
| `Oblivion_default.ini` | 12,766 | `1111363369502f4d3546435878b61b7744512b5e817c120796d4c8c8fd4a5f1a` |
| `BINKW32.DLL` | 338,944 | `c6c06e2d21f2179f0b7fbe829a4b17a7b371440d2c679253ec86b64d421185bd` |
| `ATIMGPUD.DLL` | 40,960 | `312fe5b419fb3b714cb69bfac4098b790db186be4815a15ee3fd0b6b87942259` |
| `OblivionLauncher.exe` | 1,662,976 | `5dbbcdbd88a6cb19f8b2cadada7ad877d71e6eb77df27ebf73aba40ada79c2ae` |

- 首分区类型 `0x0B`，LBA 63，分区起点 32,256 字节，512 字节/扇区，8 扇区/簇，根簇 2。首数据簇在镜像偏移 11,275,776。正式实现从 BPB 计算，测试把这些数字作为断言。
- 主程序版本资源的 FileVersion、ProductVersion 字符串均为 `1.0.228`，固定数值字段 FileVersion 为 `0.1.0.228`。两者分别记录。用哈希选择配置 `tes4-1.0.228-cb6aa2fb`，不据文件名、日期或显示版本推定发行渠道、原版完整性或补丁状态。
- `Data/` 下 64 个文件共 4,657,103,153 字节。除 ESM 和 6 个 BSA，还有 19 个 SDP、9 个 BIK、28 个 MP3、1 个 Credits.txt。未见第二个 ESM、ESP、OBSE 或额外 DLC 数据。默认 INI 的 `iLanguage=0`。基线先只启用 `Oblivion.esm`。
- `.Trashes`、`._*`、`System Volume Information` 等不参与模块发现。镜像中存在系统还原内容，递归寻找所有 EXE 会污染基线。整盘哈希用于追溯，匹配版本以允许清单中的文件为准。
- 当前以此版本打通链路。若近期取得同一来源、相互匹配的 `1.2.0.416` EXE、主文件及资源，在批量翻译前评估另建配置的成本。旧版永远可复测。两个版本的函数地址、存档测试、热度数据和兼容性结论分别保存。扩展策略见 [X1–X2](#extensions)。

<a id="patch"></a>
#### 新增输入核对 · 1.2.0416 更新器

首次只读检查时，`~/Downloads/shiveringisles_v120416english.exe` 共 1,135,827 字节，SHA-256 为 `f2d4c2cb312cf4c3e64c6d2395d7689f50df8ea581849cf8f6effba8ccce44a9`。只读检查显示 PE 版本资源为 Pocket Soft 的 `RTPatch Executable` 9.02，附加数据起点为文件偏移 257,536，包含 Shivering Isles 1.2.0416 更新提示与目标名 `Oblivion.exe`。这是更新程序。**不能把它送入静态翻译器，也不能据此认定已取得更新后的游戏主程序。** 该摘要只标识本地文件，本次未执行更新器。交付复查时原下载路径已无该文件，保留此记录供区分版本。

[Bethesda 的补丁列表](https://help.bethesda.net/app/answers/detail/a_id/53228/~/game-patches---fallout-3%2C-the-elder-scrolls-iv%3A-oblivion%2C-the-elder-scrolls)区分资料片更新、北美英文版本体 `Oblivion_v1.2.0416English.exe` 和英欧澳英文版本体 `Oblivion_v1.2.0416UK.exe`。当前 IMG 未见 Shivering Isles 的配套数据。`Bethesda.TXT` 有英欧支持信息，默认语言为英语，这些只能作为线索。先核对实际发行渠道和地区，不从默认语言推断补丁适配性。

**已下载的本体补丁候选。** 从上述列表的[官方 UK 英文补丁链接](https://cdn.bethsoft.com/elderscrolls/oblivion/patches/1.2/Oblivion_v1.2.0416UK.exe)取得 `~/Downloads/Oblivion_v1.2.0416UK.exe`，5,006,588 字节，SHA-256 为 `2110f5d22bcb4d519350e70afea5f5bd5419225dd0c4345284b6e0bb6063ab3f`。核对了保存副本与下载内容逐字节一致。只读检查显示为 RTPatch 9.02，提示文本指向 Oblivion UK。附加数据中对应文件名附近有与本机 EXE、Launcher、ESM 及纹理 BSA 相同的四个长度值。结合英欧支持信息，先选它核验。长度相同不能证明文件内容适配。尚未安装，当前实测仍属于 1.0.228。

**S1 建档时核对版本，A4 批量导出前再复核一次。**

1. 将两类更新程序分类为 `referenceOnly/updateInstaller`，不写入资源包。保留当前 `1.0.228` 作为可复现输入。没有匹配升级材料时继续现有流程。
2. 若取得同地区的适用版本，先在独立安装副本验证正常更新结果，或直接使用已更新的完整安装。记录输出的真正 `Oblivion.exe`、ESM、BSA、INI、插件、语言及更新前后差异。保留更新器与目标程序两组独立哈希。不能混用另一个发行版本的 EXE 和未经核对的资源。
3. 配套输入已通过时，优先把 `1.2.0416` 作为面向 Mod 的发布候选，单独重跑 S1、A1–A3 后再导出。否则保留旧版计划，后续经 X1 增加版本。已有地址、入口、资源大小、着色器统计与帧时间结论全部绑定原哈希。
4. R2 的版本清单分开。重算新程序和受影响文件的索引，未变的数据页按原始摘要跨版本复用。旧标签页持有旧清单，存档与 Mod 配置默认分开。

### 2.2 主程序对翻译器的约束

| 观测 | 工程决定 |
|---|---|
| x86 PE32，Machine `0x014C`，首选基址 `0x00400000`，SizeOfImage `0x00759000` | 固定映射 `[0x00400000, 0x00B59000)`。磁盘文件偏移、RVA、Guest VA、Wasm 线性内存偏移分四个字段 |
| 入口 RVA `0x005641BC`，VA `0x009641BC`，无导出，无基址重定位目录，HIGHLOW 槽 0 | 主 EXE 拒绝异址装载。ReBF2 依靠重定位指针发现入口的路径在这里没有种子 |
| `.text` RVA `0x1000`，VirtualSize `0x5E9142`，RawSize `0x5E9200` | 候选逻辑范围 `[0x00401000, 0x009EA142)`。末尾原始对齐字节单独审计，节内常量与跳转表要保留 |
| `.rdata`、`.data`、`.tls`、`.rsrc` 起始 RVA 分别为 `0x5EB000`、`0x6A2000`、`0x756000`、`0x757000` | `.data` 的 VirtualSize `0xB3D28` 大于 RawSize `0x32800`。独立验证零填充、常量、资源、导入和线程数据 |
| TLS 模板 VA `[0x00B56000, 0x00B561B8)`，索引 VA `0x00B54440`，回调数组 VA `0x00AAE8F8` 首项为 0 | 静态 TLS 必须初始化。当前回调列表为空。新线程复制自己的模板，动态 `TlsAlloc` 另测 |
| PE 栈保留 `0x100000`、初始提交 `0x1000`，有 load config、调试目录 | 区分客体线程栈与 Wasm 宿主栈。检查异常处理、编译器安全检查和初始化表，逐项验证实际用途 |

对 `.rdata`、`.data` 的原始节数据按 4 字节对齐粗扫，分别有 **46,319 / 14,621** 个值落入上述 `.text` 逻辑范围，各自去重为 **21,433 / 13,863**。两组会交叠，也可能是常量或函数内部地址。这些只构成待复核列表。用这些数字估算已发现函数数会严重误导进度。

### 2.3 静态导入和接口缺口

实测 14 个普通导入描述符、227 个 IAT 项。按 `(DLL 小写, 原始符号或 #序号)` 与本机 Core 的 `registry.py` 精确匹配，`startup_contracts()` 命中 100 项，`bf_contracts()` 命中 129 项，后者还差 98 项。两组不能相加。匹配表示有签名候选，仍须核对实现、返回、阻塞与线程语义。COM 虚方法及动态解析另计。

| DLL | 项数 | 首批核对 |
|---|---:|---|
| KERNEL32 | 125 | 线程、同步、堆、VirtualAlloc、文件、时间、INI、代码页、RaiseException/RtlUnwind |
| USER32 | 25 | 窗口类、WndProc、消息泵、焦点、光标、错误对话框 |
| d3dx9_27 | 25 | 矩阵、纹理、着色器及常量表。镜像根目录未见此 DLL |
| WSOCK32 | 17 | 记录实际调用，离线策略与错误码。原版单人不开放外网 |
| binkw32 | 9 | 片头、菜单循环、暂停和矩形拷贝。核对 `_BinkCopyToBufferRect@44` |
| WINMM | 7 | 七个 `mmio*` 文件与音频块操作 |
| ADVAPI32 | 6 | 注册表、用户名、键值长度和默认值 |
| COMCTL32、ole32、VERSION | 各 3 | 公共控件、COM 初始化与类创建、版本资源 |
| DINPUT8、DSOUND、GDI32、SHELL32 | 各 1 | DirectInput8Create、序号 11、GetStockObject、SHGetFolderPathA |

特别注意三个容易漏掉的入口。

1. kit 的 `Image.iat_names` 在此只含 226 条。`DSOUND.dll!#11` 没有名字，须从 PE 完整导入表保留序号。[Wine 的 DirectSound 实现](https://github.com/wine-mirror/wine/blob/master/dlls/dsound/dsound.c)把该序号对应到 `DirectSoundCreate8`。用目标 Windows 导出及实调再次核对，补声明和栈测试。
2. 静态表没有 `D3D9.dll`，文件中存在 `D3D9.DLL`、`Direct3DCreate9`、`LoadLibraryA` 和 `GetProcAddress`。按动态加载候选追踪。`ATIMGPUD.dll`、`NVCPL.dll` 同样先观察，不能据字符串推定必需。
3. ReBF2 处理的 D3DX 是 24/25，不能把其地址、导出序号、二进制或效果缓存当作 27 使用。单独实现 `d3dx9_27` 的已用语义，见 G1。

### 2.4 资源和离线试验

6 个 BSA 均为版本 103，目录表起点 36。合计 4,039,458,580 字节、117,651 个条目。逐项检查文件记录的数据范围并按小写目录和文件名拼接，得到 117,651 条不同路径。这里未逐个解压或验证内容。

| `Data/Oblivion - … .bsa` | 字节数 | 条目 | 首批实际样本 |
|---|---:|---:|---|
| Meshes | 691,562,829 | 20,182 | 8,032 NIF、1,843 KF、9,889 LOD |
| Misc | 7,229,551 | 115 | 89 XML、5 FNT、5 TEX，适合先测菜单 |
| Sounds | 330,432,865 | 1,533 | 1,533 WAV |
| Textures - Compressed | 1,217,852,280 | 18,041 | 17,973 DDS |
| Voices1 | 787,373,673 | 33,198 | 16,603 MP3、16,595 LIP |
| Voices2 | 1,005,007,382 | 44,582 | 22,295 MP3、22,287 LIP |

- `Oblivion.esm` 首记录为 `TES4`，20 字节记录头后为 `HEDR`，版本浮点约 0.8。沿顶层 GRUP 的长度跳转共 56 组，恰到 EOF。`WRLD` 和 `CELL` 分别占 209,727,046 和 20,464,157 字节。测试必须包含从室内到室外触发的读取突增。
- **真实入口试编译已过。** 用 `checked_kit()`、`load_image`、Capstone 和 `translate_block` 处理入口到首条 CALL（含）的 3 条指令共 12 字节。C++20 经 `em++ -O0/-O2 -c` 均成功。只证明该片段能生成对象，未运行这些游戏指令。
- **合成链路已过。** 临时输出目录运行 Core 的 `templates/minimal/build.py`，在 Node 实例化 Wasm，`evaluate(35) = 42`。此项验证本地工具链。
- **着色器离线结果。** 19 个包共 10,942 条，按字节码 SHA-256 去重为 970 条。ReBF2 `rebf2-d9wg-wgsl-2` 的 `compileShader` 生成 970 份非空 WGSL，Naga 30.0.0 默认验证全部通过。没有验证 Chrome 的 shader module、VS/PS 组合、常量绑定、资源格式或像素。优先排查真实设备和资源绑定，保留这组回归。

### 2.5 为在线版做的分块实测

**试验一，按 ReBF2 的压缩策略估算总载荷。** 只读处理 `Data/` 下的 64 个文件和 `Oblivion_default.ini`。从每个文件开头按 256 KiB 切页，尾页不补齐。对原始页做全局 SHA-256 去重，用 Zstd 1.5.7、等级 9 逐页试压，压后小于原始大小的 99% 才采用，并解压核对。未写出资源包。这里测的是所有资源的编码字节之和，不含 Wasm、索引、协议开销，也不代表一次启动的流量。

| 文件组 | 输入字节 | 去重并压缩后的字节 | 节省 |
|---|---:|---:|---:|
| Textures - Compressed.bsa | 1,217,852,280 | 1,214,411,592 | 0.28% |
| Meshes.bsa | 691,562,829 | 688,245,428 | 0.48% |
| Voices1 + Voices2 | 1,792,381,055 | 1,674,829,757 | 6.56% |
| Sounds.bsa | 330,432,865 | 275,522,621 | 16.62% |
| Oblivion.esm | 247,386,351 | 189,814,064 | 23.27% |
| 19 个 SDP | 15,405,124 | 938,260 | 93.91% |
| 9 个 BIK | 269,571,852 | 267,348,704 | 0.82% |
| 28 个 MP3 | 85,270,584 | 84,953,232 | 0.37% |
| 其余文件（Misc.bsa、TXT、INI） | 7,252,979 | 667,557 | 约 90.8% |
| **合计** | **4,657,115,919** | **4,396,731,215** | **5.59%** |

17,793 个逻辑页去重后剩 17,775 个。这个输入的主要节流机会是只取本次需要的内容、复用已下载页和减少多读。以每秒 2 MiB 匀速传完整载荷仍要约 35 分钟，因此菜单绝不能以整包下载完成为条件。

**试验二，随机读取的页放大。** 6 个 BSA 的目录及文件名表前缀合计 5,725,780 字节。按文件内物理偏移，对 117,647 个非空记录分别模拟一次缓存为空的完整条目读取，每次将首尾向外对齐到页边界，并在文件尾截断。用所有模拟读取的页字节之和除以记录实际存储长度之和。未计外层压缩、重复命中和 HTTP 开销。该模型刻意放大小条目的代价，只用于筛选页大小。

| 页大小 | 65 个文件总页数 | 读齐六包目录的页字节数 | 单条目独立冷读放大 |
|---|---:|---:|---:|
| 16 KiB | 284,278 | 5,783,552 | 1.48 倍 |
| 32 KiB | 142,152 | 5,832,704 | 1.96 倍 |
| 64 KiB | 71,091 | 5,963,776 | 2.91 倍 |
| 128 KiB | 35,564 | 6,160,384 | 4.82 倍 |
| 256 KiB | 17,793 | 6,553,600 | 8.64 倍 |

**首轮选择**　随机访问的语音、模型、材质先试 32 KiB，BSA 目录可独立成段，顺序流再合并连续页。ESM 先对照 64/128 KiB，媒体长流允许较大连续范围。页越小索引越大，必须分层按需加载。按 N3 的实际轨迹权衡净传输、请求数、CPU 和卡顿，不能直接把冷读放大倍数当线上节省率。

<a id="dag"></a>
## 3. 依赖关系与执行顺序

表内前置全部通过才签收该行。可提前用合成样例开发接口。R0 是对照证据，缺失时可以推进实现，Q1 的原版一致性结论必须保持待验。X1/X2 属于后续独立项目，任何基础交付均不依赖它们。

| ID | 硬前置 | 完成时可以交给下一步的东西 |
|---|---|---|
| S0 | — | 工具链、版本锁、合成 PE → Wasm 测试 |
| S1 | — | 镜像只读清单、版本配置、可复核的输入目录 |
| R0 | S1 | 同版原生执行的事件时间线、设备与资源证据、存档和 Mod 对照 |
| A1 | S0, S1 | PE 模型、地址布局、静态 TLS、导入与模块策略 |
| A2 | A1 | 入口证据、控制流图、间接边与歧义队列 |
| P0 | S0 | 16.67 ms 帧预算、统一的帧号与 I/O 追踪、性能测试环境 |
| A3 | A2, P0 | 真实小批量翻译、差分报告、可靠分派契约 |
| A4 | A3 | 全量已发现集合的 C++、初始数据、分发表和双导出报告 |
| A5 | A4 | **交付 A**。纯源码全链接、实例化、独立启动探针 |
| H0 | A1 | 可独立测试的 Win32、客体线程、ABI、堆与诊断 |
| F0 | S1 | 镜像与目录 VFS、异步按范围读取、可写层及归档索引 |
| N0 | S1, P0 | 资源页测量、可复现分包、分层索引和还原测试 |
| N1 | N0, F0 | 浏览器 I/O Worker、Range 校验、OPFS、优先级与故障测试 |
| G0 | S0, S1 | SDP 回归集、设备能力候选、WebGPU 独立测试 |
| I0 | H0, F0 | 消息、键鼠、计时与配置 |
| V0 | H0, F0 | Bink、DirectSound、MMIO 的基础接口和状态机测试 |
| G1 | G0, H0, F0 | D3D9 COM、D3DX27、真实资源回放测试 |
| H1 | A5, H0, F0 | 从 EXE 入口运行到可复现的设备或首个媒体调用 |
| B1 | H1, G1, I0, V0 | 原版主菜单可见、可交互，可进入新游戏流程 |
| N2 | N1, B1 | 同一 Wasm 通过静态 HTTPS 测试站冷启到菜单，脱离 Node 游戏接口 |
| B2 | B1 | 新建角色，牢房移动、取物、对话、任务和碰撞 |
| B3 | B2 | 独立进程存读档、故障恢复、切换角色 |
| V1 | V0, B1 | 实际过场、菜单、音乐、对白、音效与暂停恢复 |
| B4 | B3, V1 | **交付 B**。连续推进到室外并往返，复载无泄漏迹象 |
| M0 | F0 | Mod 包检查、配置、依赖图、顺序与虚拟时间戳 |
| M1 | M0, B1 | 松散文件冲突、替换与恢复在游戏中可见 |
| M2 | M0, B3 | ESM/ESP 覆盖、原版脚本、存档依赖和卸载保护 |
| M3 | M1, M2, B4, R0 | **交付 M**。BSA、脚本、资源及室外场景的组合验证 |
| P1 | P0, B4 | 本地 60 FPS 全路线基线、逐项优化、回退开关 |
| N3 | N2, B4, M3 | 基于真实 cell 和 Mod 轨迹选页、预取与全程弱网测试 |
| P2 | P1, N3 | 本地与模拟线上对照，联合判定帧时间、带宽和加载停顿 |
| Q1 | A5, R0, M3, P2 | **交付 Q**。构建、兼容矩阵、打包自检和回滚演练 |
| N4 | Q1 | R2 候选部署、真实 CDN 验证、生产切换与回滚演练 |
| X1 | S0, S1, M2 | 追加第二个发行版本的完整兼容测试。首发选版在 S1 解决，不等待 X1 |
| X2 | X1, M3 | 按具体 Mod 需求验证扩展脚本命令与单独移植的插件 |

```mermaid
flowchart TB
  S0 --> A1
  S1 --> A1
  A1 --> A2 --> A3 --> A4 --> A5
  S0 --> P0
  P0 --> A3
  A1 --> H0
  S1 --> F0
  S1 --> N0
  P0 --> N0
  N0 --> N1
  F0 --> N1
  N1 --> N2
  B1 --> N2
  S0 --> G0
  S1 --> G0
  S1 --> R0
  A5 --> H1
  H0 --> H1
  F0 --> H1
  H0 --> I0
  F0 --> I0
  H0 --> V0
  F0 --> V0
  H0 --> G1
  F0 --> G1
  G0 --> G1
  H1 --> B1
  I0 --> B1
  V0 --> B1
  G1 --> B1
  B1 --> B2 --> B3 --> B4
  V0 --> V1
  B1 --> V1 --> B4
  F0 --> M0
  M0 --> M1
  B1 --> M1
  M0 --> M2
  B3 --> M2
  M1 --> M3
  M2 --> M3
  B4 --> M3
  R0 --> M3
  P0 --> P1
  B4 --> P1
  N2 --> N3
  B4 --> N3
  M3 --> N3
  N3 --> P2
  P1 --> P2
  A5 --> Q1
  R0 --> Q1
  M3 --> Q1
  P2 --> Q1
  Q1 --> N4
  S0 -.-> X1
  S1 -.-> X1
  M2 -.-> X1
  X1 -.-> X2
  M3 -.-> X2
```

**单人开发建议顺序**

1. S0、S1 → A1 → A2，同步在 S0 后完成 P0，再做 A3。先拿到无重定位的跳转表、TLS 和真实片段证据。S1 后尽早采 R0，避免最后才发现原版自身就有差异。
2. A4 → A5。先把“只靠源码可 build”的承诺做实。若全量编译耗时长，等待期间做 F0 的目录和范围读取测试，随即写 M0 的冲突样例。S1 与 P0 完成后即可并行 N0，F0 后接 N1，无需等游戏出画面。
3. H0 + F0 → H1。H1 停在首个设备调用即可。G0 可以从 S1 的包独立开展，G1、I0、V0 不相互等待。围绕 H1 到 B1 的第一处真实差异排优先级。
4. B1 后用 N2 测第一轮静态站冷启动和菜单流量，同时用 M1 的菜单资源验证覆盖层，再走 B2 → B3。V1 的完整对白与 B2/B3 共用相同测试路线。M2 在存档能跨进程复现后签收。
5. B4 后同时具备压力场景和组合 Mod 验收条件。M3、P1 可交错进行，性能对照必须使用相同 Mod 配置。每次优化后重跑对应场景，N3 用相同路线校准在线取页，P2 共同衡量帧时间与流量，Q1 核对可部署包。最后才进入 N4，真实 R2 结果与本地模拟分别报告。

发现新入口时存在一条**修复循环**，不改变表内首次交付依赖。任何运行步骤报缺失 PC → A2 核验证据 → A3 最小回归 → A4 重导受影响分片和表 → A5 复核 → 重跑触发场景及之前已过的场景。运行时不得偷偷切换解释器或跳过未知调用。

<a id="reuse"></a>
## 4. ReBF2 和 RecompCore 怎么用

本机 ReBF2 目录是 `Battlefield2_Recompile/`。以下相对链接按三个仓库同级摆放。先看 [ReBF2 最终构建说明](../../../Battlefield2_Recompile/README.md)、[开发记录](../../../Battlefield2_Recompile/docs/development.md)、[最初的分阶段计划](../../../Battlefield2_Recompile/docs/plan/Battlefield-2-1.50-static-recompilation-plan.md)和 [Core 接入说明](../../../RecompCore/docs/development.md)。早期计划用于理解顺序，实际产物以当前代码及测试为准。

| 固定项 | 本机核对值与用途 |
|---|---|
| ReBF2 | `c00dd25df0955285c4772e9b58c1e07126cf389c`，实现参考 |
| ReBF2 的 `tools/recompcore.rev` | `3c7801b672fe4d44ce8d2f7bff23366bcb387872`，复测 BF 时保留 |
| RecompCore | `3e9778af2dedff8793eeec0fbb4e8ae0216374a4`，拟作为 ReOblivion 首个锁定版本。与 BF 的锁分开 |
| recomp-kit | `4a7da07447e59f02491484c17e4b35543f50f3dd`。由 `checked_kit()` 检查提交和干净状态 |
| 工具 | 本机 Python 3.14.0、pefile 2024.8.26、Capstone 5.0.9、emsdk 7.0.5、Node 25.6.0、Naga 30.0.0。按 Core 要求维护端 Python 3.11+，浏览器工具 Node 22+。Unicorn、Ghidra、JDK 和浏览器实用版本在 S0 单独锁定 |

| 子任务 | 直接查阅或复用 | ReOblivion 自己负责 |
|---|---|---|
| 接入与导出 | Core [install.py](../../../RecompCore/tools/install.py)、[consumer.py](../../../RecompCore/tools/consumer.py)、[sync_web.py](../../../RecompCore/tools/sync_web.py)，BF [check_core.py](../../../Battlefield2_Recompile/tools/check_core.py) | 固定版本、消费端路径、独立 JS、来源和校验。只在维护模式强制装 Core |
| PE 和翻译 | Core [pe.py](../../../RecompCore/recompcore/pe.py)、[translate.py](../../../RecompCore/recompcore/translate.py)、[minimal](../../../RecompCore/templates/minimal/build.py)，BF [s1.py](../../../Battlefield2_Recompile/tools/s1.py)、[lift.py](../../../Battlefield2_Recompile/tools/lift.py) | 目标选择、TLS、无 HIGHLOW 的表范围、异常与不返回函数。BF 的 `s1.py` 遇到 TLS 会明确要求人工复核 |
| 入口维护 | Core [sections.py](../../../RecompCore/recompcore/sections.py)、[entries.py](../../../RecompCore/recompcore/entries.py)、[diagnostics.py](../../../RecompCore/recompcore/diagnostics.py) | 给边界验证器提供图、分片归属、实测来源、增量写入与最终链接。Core 不能代替游戏分析器 |
| 源码快照 | BF [export_client.py](../../../Battlefield2_Recompile/tools/export_client.py)、[initializers.py](../../../Battlefield2_Recompile/tools/initializers.py)、[build_client.py](../../../Battlefield2_Recompile/tools/build_client.py)、[初始内存测试](../../../Battlefield2_Recompile/tests/initializers.mjs) | 自己的模块表、数据范围、C++ 分片、源码清单与链接参数。删除 BF 的绝对地址、地图和效果分组假设 |
| CPU 与宿主 | Core [runtime.py](../../../RecompCore/recompcore/runtime.py)、[registry.py](../../../RecompCore/recompcore/registry.py)、[wasm_abi.py](../../../RecompCore/recompcore/wasm_abi.py)，BF [driver.cpp](../../../Battlefield2_Recompile/runtime/driver.cpp)、[threads.mjs](../../../Battlefield2_Recompile/web/threads.mjs) | 静态执行循环、布局、Win32 语义、COM vtable、等待和回调。按语义选用 Core `runtime/` 与 `web/` 的部件 |
| 资源 | Core [win32.mjs](../../../RecompCore/web/win32.mjs)、[chunks.mjs](../../../RecompCore/web/chunks.mjs)，BF [archive_pages.mjs](../../../Battlefield2_Recompile/web/archive_pages.mjs)、[files.mjs](../../../Battlefield2_Recompile/web/files.mjs) | FAT32 范围映射、BSA 与 ESM 诊断、可写层、INI 与 Mod 规则。BF 的 ZIP 目录和挂载策略不能套用 |
| 图形 | BF [d3d9.mjs](../../../Battlefield2_Recompile/web/d3d9.mjs)、[D9WG 着色器翻译器](../../../Battlefield2_Recompile/web/gpu/d3d9_shader_pipeline.js)、[render_queue.mjs](../../../Battlefield2_Recompile/web/render_queue.mjs)，Core [uploads.mjs](../../../RecompCore/web/uploads.mjs) | `d3dx9_27`、设备能力、SDP、Gamebryo 实际调用。确认 [v86 来源](../../../Battlefield2_Recompile/licenses/v86-source.txt)后选定可追溯版本 |
| 在线资源 | BF [打包](../../../Battlefield2_Recompile/tools/r2/pack.mjs)、[索引](../../../Battlefield2_Recompile/tools/r2/index.mjs)、[I/O](../../../Battlefield2_Recompile/tools/r2/io.mjs)、[调度](../../../Battlefield2_Recompile/tools/r2/scheduler.mjs)、[缓存](../../../Battlefield2_Recompile/tools/r2/page_cache.mjs) | 用 BSA 文件区间、ESM 热区和 cell 轨迹替换按地图分组。小页、分层索引、客体线程让出需单独实现 |
| 静态部署 | BF [导出](../../../Battlefield2_Recompile/tools/r2/export.mjs)、[流式编译](../../../Battlefield2_Recompile/tools/r2/packed.mjs)、[发行探针](../../../Battlefield2_Recompile/tools/r2/release.mjs)、[范围测试](../../../Battlefield2_Recompile/tests/r2/range.mjs) | 自己的 R2 前缀、域名、版本指针、CORS 与恢复。沿用机制，不继承 BF 的桶、地址及写入权限 |
| 诊断与优化 | BF [probe.mjs](../../../Battlefield2_Recompile/tools/probe.mjs)、[browser.mjs](../../../Battlefield2_Recompile/tools/browser.mjs)，Core [optimize.py](../../../RecompCore/recompcore/optimize.py)、[compare_runs.py](../../../RecompCore/tools/compare_runs.py) | Oblivion 路线、截图与事件判据、性能采样、专属热点表和回退策略 |

通用缺口先在 ReOblivion 用合成测试复现。证明跨项目适用后再独立向 Core 提交通用实现、验证已有消费者、更新版本锁。游戏专有地址、特例、存档及资源证据留在这里。禁止用开发环境的 `RECOMP_CORE_ROOT` 掩盖正式构建依赖。

<a id="foundation"></a>
## 5. 工程起点

### S0 · 建立可复现工具环境

建议目录如下。`build/`、`analysis/`、`local/`、`third_party/RecompCore/`、临时导出和原版数据默认忽略。先在本地保管生成源码快照，按 Q1 决定可交付范围。

```text
ReOblivion/
  build.sh                        # 日常纯源码构建
  play.sh  play.bat               # 启动本地服务与浏览器
  profiles/tes4-1.0.228-cb6aa2fb/
    inputs.lock.json  layout.json  modules.json  imports.json
    entries.json  exceptions.json  scenarios.json  mod-rules.json
  tools/
    recompcore.rev  core_loader.py  check_core.py  doctor.py
    image/  analyze/  export_client.py  build_client.py  verify_source.py
    probe.mjs  browser.mjs  serve.mjs  mods/
    perf/  r2/                      # 帧与请求追踪、资源打包、发行清单与验证
  analysis/<profile>/             # 可再生 CFG、表、交叉引用和人工复核队列
  generated/client/src/
    main/include/  main/units/  main/dispatch.cpp
    initializers/  manifest.json  source-map.json  provenance.json
  runtime/                        # C++ driver、ABI、初始化入口、可选原生替换
  web/                            # 主线程、游戏 Worker、VFS、Win32、GPU、音频
  tests/fixtures/  tests/scenarios/  tests/r2/  tests/perf/
  reports/<profile>/              # 仅小型汇总和基线摘要
  local/                          # 用户资源目录映射、Mod 包、配置、存档
  build/                          # 私有输入、临时对象、浏览器包、原始跟踪
  docs/plan/  licenses/
```

1. 先复测现有合成例子。以下命令使用本机已有依赖，在 **Core** 目录运行，不需要游戏文件。模板正常执行时写 `RecompCore/build/minimal/`。

   ```sh
   cd "$HOME/Desktop/Code/RecompCore"
   source ../emsdk/emsdk_env.sh
   source build/venv/bin/activate
   git rev-parse HEAD
   git -C vendor/recomp-kit rev-parse HEAD
   python3 templates/minimal/build.py
   node -e 'WebAssembly.instantiate(require("node:fs").readFileSync("build/minimal/sample.wasm")).then(({instance:i})=>{i.exports._initialize?.(); const n=i.exports.evaluate(35); console.log(n); if(n!==42)process.exitCode=1})'
   ```
2. 回到 `~/Desktop/Code/ReOblivion` 创建消费端自己的 Python 环境、`tools/recompcore.rev` 和 `tools/core_loader.py`。按上表写完整 40 位 Core 提交，执行 `python3 ../RecompCore/tools/install.py .`。安装器只安装 Core。维护命令另设 `RECOMP_KIT_ROOT="$(cd ../RecompCore/vendor/recomp-kit && pwd)"` 并导出，避免误以为忽略的 vendor 会被 clone。
3. `doctor.py` 区分 `maintainer`、`build`、`play`。检查所需二进制、实际解析路径和锁文件，记录 emsdk、LLVM、Python 包、磁盘可用量与工作树状态。构建端检查 `em++`、`emcc`、`wasm-ld`，浏览器端检查 Node、适配器和 WebGPU。
4. 复制或生成固定版本的 JS 模块。若用 `sync_web.py`，只同步有标记的块，CI 默认运行检查模式。`--write` 仅在升级时使用，审查导入顺序和源码差异。Core 缺失时源码快照能独立构建，指定了错误版本时明确失败。

**通过条件**　合成程序从空输出目录构建，在 Node 和浏览器均得 42。错误版本、被改动的 CPU 头和损坏的清单均有失败测试。写入 `reports/<profile>/toolchain.json`。

### S1 · 只读提取和版本锁

1. 写 `tools/image/inventory.py`，允许 `--image` 与 `--game-dir` 二选一。只读打开镜像，检查分区边界、BPB、FAT 表、根目录、簇号、坏簇、环路、截断和长短文件名校验。生成逻辑文件到连续物理区间的映射。禁止通过双击或执行镜像里的安装程序取得清单。
2. 只选根目录明确列出的模块和配置与 `Data/`。为每个文件记录原始路径、规范路径、字节数、原始 FAT 时间、SHA-256、用途、可选分块摘要。系统目录不得进入玩家资源清单。原始宿主绝对路径只存在本地配置。
3. 分开 `translationInputs`、`playerAssets`、`referenceOnly`。首轮翻译只选 EXE。Bink 放参照集合，若 V0 决定翻译它则更改输入锁并重过 A1。Launcher 用于观察默认配置，替代入口是本地启动器。
4. 逐文件复核 `Data/` 总数及 BSA 目录范围，给 ESM 做顶层分组检查，给 SDP 做完整长度遍历。建立一份仅供测试的纯数据目录或只读视图。对镜像与目录后端用随机固定种子比较文件头、尾、跨簇和跨 4 GiB 物理位置的读取。
5. 把版本摘要写入 `inputs.lock.json`，原始内容进入 `build/input/<profile>/`。输入不匹配时只给差异，禁止自动重锁、拼接不同版本的节或覆盖上一次通过的配置。

**通过条件**　两次独立扫描的规范化清单一致，主程序、ESM 和 INI 的哈希与第 2.1 节一致。数据源切换后文件字节一致。人为损坏的合成 FAT 链、大小写冲突和越界读能定位到具体文件和区间。

### R0 · 原版对照分三批采集

| 批次 | 采集方式 | 后续使用 |
|---|---|---|
| R0a 启动 | 在可运行该版本的 Windows 环境用副本启动。区分 Launcher 和主程序，记录命令行、模块版本、注册表、INI 生成位置、线程、设备枚举、BSA、SDP 与视频打开顺序 | H0、H1、G1、B1 的疑点定位 |
| R0b 单人 | 固定语言、分辨率、画质、操作和存档。采主菜单、创建角色、牢房、第一次交谈、加载门、下水道出口和室外视角。每处记截图、文件事件、时间、线程与音频事件 | B2–B4、V1、P1 的行为与性能解释 |
| R0c Mod | 同版副本运行自制的两个冲突插件和两套同名资源，单变量改变启用列表、时间戳、失效配置、BSA 名称。保存实际加载顺序和游戏中结果 | M0–M3 的版本规则 |

优先用实机或有真实 D3D9 的 Windows 环境。已有 v86/XP 和 [D3D9 探针](../../../v86/tests/glbridge/d3d9_shader_binding_xp.mjs)可提供辅助证据，磁盘写入使用临时副本或写时复制层。共享同一 D9WG 代码的代理回放不能独立证明像素正确。若原版失败，先记录缺失运行库、设备能力、配置或输入版本问题。留存第一个失败事件，允许 A 继续。不得用另一版运行记录替代。


<a id="build"></a>
## 6. A1–A5 · 从 PE 到可独立构建的 Wasm

### A1 · 先确定地址、模块和装载顺序

**输入**　S0 工具锁和 S1 的 EXE。**产物**　`modules.json`、`layout.json`、`imports.json`、`sections.json`、`tls.json` 和映像检查报告。

1. 用 pefile 独立读取 DOS/PE 头、节、入口、导入、延迟导入、导出、重定位、TLS、资源、加载配置与堆栈信息。用 Core `load_image` 得第二份映射结果。检查所有区间的加法溢出、重叠、原始长度及 RVA 转 VA 往返。
2. 布局文件统一写十六进制 RVA。每模块带 `name + sha256 + preferredBase + mappedBase + size`。运行时用 `VA = mappedBase + RVA`，JS 访问 Wasm 内存时再加 `guest()`，不得把 Wasm 偏移写进游戏指针。原始文件偏移只允许由已映射且有 raw 数据的节反查。
3. `SectionIndex` 记录每段的唯一归属与权限。静态 EXE、导入桩、COM 回调桩、TEB/TLS、虚拟分配、各线程栈、客体堆、宿主控制区分开。保留空指针页和栈保护区。用区间相交测试拒绝错误配置。
4. 模块表保留 `iatRva / dll / name-or-ordinal / callingConvention / stackWords / strategy`。动态符号也生成有稳定身份的客体地址。每次 `LoadLibrary/GetProcAddress/FreeLibrary` 记录用例、返回值和引用计数。读版本、资源和模块句柄时返回一致视图。
5. TLS 先验证模板和终止项，再分配模块索引、填线程 TLS 指针数组和 TEB，最后执行实际存在的回调。对本版专门断言首项为空。对非空回调另做合成 PE，以免未来静默忽略。
6. 对外部模块指定一种明确策略。`Oblivion.exe` 静态翻译，系统 DLL 用 ABI 适配，`d3dx9_27` 先适配，Bink 走 V0/V1，厂商探测库按证据模拟可用或缺失，Launcher 不进入游戏进程。若改用静态翻译某 DLL，重新验证基址、重定位、导出、TLS、DllMain、附加导入及快照大小。

**布局特别检查**　kit `x86.h` 的默认客体空间是 256 MiB，`GUEST_HEAP_BASE` 默认 `0x01000000`。当前 Core `web/kernel.mjs` 的 `guestHeap` 又从 `0x09000000` 起步。不能同时启用两个独立分配者。若映射 Bink，其首选基址 `0x18000000` 已超出默认空间。由一份布局生成 C++ 常量与 JS 边界。先测 512/768/1024 MiB 三档固定 arena，按真实峰值、碎片与设备限制选择。Wasm 总内存还要另外容纳静态常量、宿主栈及缓冲。新布局须重编所有受影响单元。

**通过条件**　原版地址与第 2 节一致。模拟同地址模块冲突、未重定位的基址变更、截断 TLS、序号导入丢失和堆栈重叠均失败。格式错误发生在翻译前。

### A2 · 无重定位表时如何找函数和基本块

目标是找齐每个可达控制转移需要的**进入点**。函数、基本块与可被分发表直接调用的入口分别计数。以下各轮保留候选来源和拒绝理由，便于复查。

| 轮次 | 实现步骤 | 防止误判 |
|---|---|---|
| 1. 可靠种子 | 从主入口、已核实的初始化器、已确认的回调及其他已选模块导出开始。建立已占用字节图，递归跟进 CALL、JMP、条件分支、落空路径和 CALL 后续点 | 不线性反汇编全部 `.text`。遇到 RET、无条件跳转、已证实不返回的调用终止当前路径 |
| 2. 代码引用 | 从已解码指令提取作为参数、全局赋值、对象 vptr 或回调使用的地址。跟踪 `CreateThread`、`RegisterClassA`、枚举回调、异常处理、静态构造/析构注册 | 立即数属于可执行区只产生候选。结合调用位置、写入字段、后续使用与有效指令边界 |
| 3. 数据表 | 扫描 `.rdata/.data` 对齐指针簇。识别构造函数写入的虚表、可验证的 MSVC RTTI、初始化器首尾、回调表及异常处理表 | 验证表头、引用方、连续槽、空槽、析构入口、this 调整跳板。禁止整段数据一律当函数 |
| 4. 跳转表 | 从索引间接 JMP 反向追踪比较、默认分支、偏移及 byte-index → DWORD 二级表。跨基本块检查支配关系，记录表区间和所有分支目标 | 无 HIGHLOW 可兜底。上界不明时单列。不能沿连续“像地址”的数一直读。表项指向函数内部时拆入口 |
| 5. 异常和返回 | 复核 FS 访问、SEH 安装/恢复、C++ 清理分支、间接尾调用、回调返回、编译器辅助函数和不返回路径 | `RaiseException` 等按调用点查证。错误截断会丢代码，错误落空会把表当指令 |
| 6. 独立校验 | Ghidra 与 Capstone 在同一哈希和基址上比较。优先所有冲突点、表边界、异常入口及随机分层样本。H1 后加入轨迹证据 | 不盲信任何单一工具。观测到的新 PC 仍需验证所属映像、指令起点和入边 |

分支目标击中既有块内部的合法指令起点时，拆分原块，更新所有入边、出边和分片归属。击中操作数中部、已识别数据或重叠解码时，冻结该候选，保留两个来源供复核。INT3 按陷阱记录，不能作为普通空操作吞掉。BF `lift.py` 对部分推断表以 HIGHLOW 槽截断，照搬到本版容易得到空表。

建议每个候选保留如下字段。示例只使用已核实的主入口。

```json
{
  "profile": "tes4-1.0.228-cb6aa2fb",
  "module": "Oblivion.exe",
  "sha256": "cb6aa2fba15f51e35836d4c31dc77661c85e118d05c7cfa58a62947e6bb11a16",
  "rva": "0x005641BC",
  "kind": "pe-entry",
  "source": "OptionalHeader.AddressOfEntryPoint",
  "section": ".text",
  "boundary": "verified",
  "status": "accepted"
}
```

`cfg.json` 存指令 `[rva,length]`、块边界、直接边、间接站点、表与返回点。`coverage.json` 列已发现字节、块、入口、未归类区域、已解析直接边与未解析站点，分开 IAT、虚表、switch、返回和回调。保存 `rejected.jsonl`、`decode-gaps.json`、`unresolved.jsonl`。每次快照比较增减和原因。

**通过条件**　种子遍历到固定点，同一输入重跑集合一致。已接纳块不重叠，直接目标都落在合法入口、明确宿主调用或显式阻塞项。A3 可先取闭合子集。A4 前所有进入快照的直接边必须闭合，未证实区域继续列出。

### A3 · 先让小批真实代码对得上

1. 依照 Core minimal 建一个无图形测试驱动。调用 `translate.configure_intrinsics({})`，初版启用清晰可比的标志与浮点路径，`translate_block` 接收连续的 `(rva,size)`。把翻译失败、未建模指令和生成陷阱作为结构化结果返回，严禁默认跳过。
2. 样本按“可控制输入、可确定结束点、能观测写回”筛选。先合成，再在当前 EXE 找对应短片段。保存精确 RVA、片段哈希、输入寄存器、允许读写区、初始栈和预期出口。外部调用只在可核对的边界停下，或使用有明确定义的测试替身。
3. 用独立 x86 执行器（例如本地 Unicorn）对照 `em++ -O0`、`-O2` 两版 Wasm。浮点或异常争议再回 Windows 原生验证。锁定随机种子，至少三组固定边界值和一批随机值。未定义标志按指令掩码排除，记录舍入、NaN、负零、无穷大和 x87 扩展精度差异。
4. 先编译小、中、大三档，例如 100、1,000、10,000 个已闭合块。统计每千块源码大小、编译时间、峰值内存、Wasm 函数数量、浏览器验证时间，反推 A4 分片与并发上限。

| 必测类 | 观察量 |
|---|---|
| 整数、位移、符号扩展、非对齐访问、REP 字符串 | GPR、定义的 EFLAGS、写入集合与未触碰的保护字节 |
| x87、SSE、矩阵/向量短例程 | 栈顶、控制字、结果位或有理由的 ULP 界限。不得全局放宽容差 |
| cdecl、stdcall、thiscall、fastcall、尾跳、回调、递归 | ECX/EDX、返回 PC、ESP、保存寄存器、浮点返回与栈金丝雀 |
| switch、虚表、IAT、内部入口 | 目标 PC、默认分支、跳板、返回续点、未知 PC 停止原因 |
| FS/TLS、SEH、两线程轮转、原子操作 | 线程切换后状态、LastError、处理器链、回调重入及写入顺序 |

**通过条件**　每类至少有合成用例，实际 EXE 里观察到的高风险形态另有真实样本或明确阻塞。所有选定样本两档优化都通过，首个差异能用单个命令重放。只通过对象编译的首块不能代替差分。

### A4 · 批量导出自包含 C++ 快照

1. **切块并生成。** 以模块和稳定 RVA 区间分组。先用 2,000–4,000 基本块/分片试测，同时设源码字节上限。巨型函数单独处理。固定排序和路径格式，不写绝对路径、时间或随机 ID。每个合法入口恰有一个外部定义，内部共享体使用包装入口，区分函数入口、返回续点和异常入口。
2. **生成静态分派。** 模块 → 地址页 → 分片内查找，输出 `lookup(guestVA)`。区分已编译目标、宿主桩、合法返回哨兵、未知 PC 和非法内存。保留翻译器“真实 CALL 已压入返回地址”的语义，防止 CALL 后合成跳转覆盖待调目标。对照 BF driver 先写慢速实现。
3. **生成初始数据。** 从已核对映射生成 `initializers/modules.inc`、`sections.inc` 和每模块的 C++ 常量写入。保存节内联表、RTTI、资源和实际要读的头字段，处理零填充。初版可按 BF 保留完整必要节，包括 `.text` 中供数据读取的内容。只从静态翻译函数执行。不得在运行时解包 PE 再翻译或读取旁路 `.bin` 快照。
4. **分层校验。** 用独立映射器算装载前摘要。另从生成的常量写入重建零填充映像，再与 Wasm 初始化后的各段比较。初始化、IAT 绑定、TLS 写入分三次取样，区分运行时必然变化。对保留的原始节内容注明用途、来源和可分发范围。
5. **导出源码依赖。** 锁定 `x86.h`、`intrinsics.h`、使用到的辅助头与实现、依赖许可。先用 `recompcore.runtime.x86_header` 检查原始头，再记录可重现的宏与专门化。初始数据和代码分别做 SHA-256 清单，顶层清单绑定两者、布局、工具链与生成器版本。
6. **可维护性。** `source-map.json` 至少支持 `module:RVA → unit.cpp:line → guestVA → dispatch entry`，并提供反查。手工改动放 `runtime/overrides/` 与经审查的规则文件中。源码快照按只读生成物处理，重导后不能丢失修复。
7. **重复生成。** 两个空目录分别跑 S1、A1–A4，比较规范化路径、每文件摘要、入口列表及初始化摘要。用 `llvm-nm` 对比对象定义与分发表，检查重复、遗漏及未解析外部符号。最终链接与引擎验证留到 A5。

**通过条件**　导出清单中引用的文件全部存在且无多余替换、路径逃逸或符号链接。已接纳集合无未处理翻译失败、无未说明的陷阱、无丢失的直接目标。两次导出一致。旧快照留存，`client-next` 通过 A5 后再提升为 `client`。

### A5 · 真正的纯源码构建门槛

日常命令只做校验、编译和链接。以下是 **ReOblivion 实施后的目标接口**。

```sh
cd "$HOME/Desktop/Code/ReOblivion"
source ../emsdk/emsdk_env.sh
JOBS=2 ./build.sh wasm
node tests/initializers.mjs build/web
node tests/source_boot.mjs build/web
```

- `build.sh` 检查 PATH、清单与工具版本。`tools/build_client.py` 仅用 Python 标准库做普通构建。可选 Core 检查须有独立快照校验的等价路径。按清单列出的 `.cpp/.c` 编译，初始数据、driver 与翻译单元分开建对象。默认临时空对象目录，失败保留错误摘要，成功再原子替换目标文件。
- 建议以 `em++ -std=c++20 -O2 -c` 和 `wasm-ld --no-entry --export-memory` 起步，内存大小来自 A1 和链接图。数学、编译器运行库及宿主服务逐项绑定。若使用 `--import-undefined`，链接后必须检查**每个导入及类型**，额外符号立即失败。保留诊断符号的构建另放目录。
- 目标只强制 `oblivion.wasm`。如确需独立编解码器或 SIMD 辅助模块，也必须由快照内源码构建，明确可选与必需项。无需机械生成 BF 的三种 Wasm。
- 首版建议导出 `guest`、`capacity`、`cpu_bytes`、`regs`、`module_count`、`module_table`、`initialize_sections`、`enter`、`run`、`last` 及停机原因。明确每个函数参数、指针相对基址、所有权和返回单位。用 Core `wasm_abi.interface` 导出签名清单，另用实际引擎 `WebAssembly.validate/instantiate` 验证。
- `source_boot` 从零内存初始化，执行 A3 中进入正式分发表的真实片段，再从主入口运行到第一个可证实的边界。允许以 `needs-host` 精确停在已登记导入。禁止把宿主缺失记录成成功启动。
- **隔离测试**只复制白名单源码、项目运行时、必要构建工具、许可和合成测试到新目录。隔离网络及同级项目，去掉开发覆盖变量、游戏盘、缓存和已有对象。使用已备齐所需 sysroot 的固定 emsdk 连建两次。核对源码、对象、Wasm、导入导出、初始化和探针。若工具路径引入差异，定位到具体段后消除，不能仅比文件大小。
- **反向测试**分别修改一个分片、少一个初始化表、加入未知导入、删一个入口，校验相应步骤失败。另做一次手写 C++ 测试钩子改动，确认确实重新编译且探针行为随之变化，排除复制预制 Wasm。

**签收 A**　附完整的 `source-acceptance.md`、`objects.json`、`wasm-abi.json`、`initializers.json`、`differential.json`、干净构建日志及剩余间接站点清单。明确写“能独立编译并实例化”与“已验证到的第一个游戏事件”。之后每次修复静态入口都复测此门槛。


<a id="host"></a>
## 7. H0、F0、H1 · 从 Wasm 探针到真实启动

### H0 · 执行、内存、系统调用

建议先用一个游戏 Worker 协作调度客体线程。网页主线程只处理页面、输入、用户手势和浏览器事件。文件服务异步响应，渲染先在同一游戏 Worker 或可控的独立回放器里跑通。需要拆分 GPU Worker 时再引入命令队列。

```text
页面主线程 ── 输入、焦点、音频解锁 ──▶ 游戏 Worker
                                      ├─ Wasm 静态代码 + 客体 CPU/内存
                                      ├─ Win32、COM、虚拟线程、异常
                                      ├─ VFS ──▶ I/O Worker ──▶ 本地源或 R2 Range + OPFS
                                      │           └─ 本地 Mod、存档和配置单独读写
                                      ├─ D3D9 ──▶ D9WG ──▶ WebGPU
                                      └─ PCM 队列 ──▶ Web Audio
```

#### H0.1 分派与线程

1. `run(budget)` 在预算内循环执行基本块，返回 `yield / import / wait / callback / present / exited / fault` 等有类型的结果。保留下一 PC、待调目标、剩余预算和异常原因。CALL/RET 只维护客体栈，避免沿游戏调用深度递归宿主栈。
2. 每线程拥有整数寄存器、EFLAGS、x87、XMM、FS 基址、TEB、TLS、LastError、SEH 链、栈及等待状态。进程共享映像、句柄、文件视图和堆。主线程和工作线程用同一初始化过程。`CreateThread` 的入口必须存在于静态表，处理挂起创建、恢复、退出、引用与句柄的不同寿命。
3. 对照 Core `web/wait.mjs` 和 `web/win32.mjs` 实现临界区递归、TryEnter、信号量、等待、超时、Sleep、原子操作及线程退出唤醒。等待只暂停当前客体线程。时钟统一单调，系统日期单独提供。模拟“线程 A 等 B，B 等文件回调”的场景，验证不会阻塞整个 Worker。
4. 预算耗尽与同步 API 等待都要让出事件循环。记录持续无进展时所有线程的等待对象、所有者、最后 PC、调用栈和时间。只有证据表明协作调度不能满足行为，才单独评估共享内存、多 Worker、原子语义和部署隔离要求。

#### H0.2 Win32 和 COM 实现账本

每行记录 `dll!symbol` 或 `interface#slot`、签名来源、调用约定、栈参数字数、返回位置、出参、LastError/HRESULT、能否等待、线程、触发场景、实现文件和测试。状态采用 `未分类 → 已知 ABI → 已实现 → 合成验证 → 轨迹验证`。未调用项和确认可缺失项分开。导入表绑定率与真实调用通过率分别统计。

| 优先组 | 一次只解决的行为 | 典型测试 |
|---|---|---|
| 进程、堆与虚拟内存 | GetModuleHandle、命令行、环境、Heap、VirtualAlloc/Free/Protect/Query、全局内存状态 | 零填充、预留与提交、失败不改旧分配、释放后访问、地址回绕 |
| 本地设置 | 注册表、SHGetFolderPathA、版本资源、代码页、INI、时间 | 空配置首启、键缺失、缓冲区过小、用户修改后重启 |
| 文件和目录 | CreateFile、读取、共享、指针、枚举、属性、写入、移动、刷新、关闭 | EOF、零长度、共享冲突、大小写、同路径不同来源、虚拟修改时间 |
| 窗口与回调 | RegisterClassA、消息派发、WndProc、DirectInput、COM 初始化 | 回调再次进入导入，返回后 PC/ESP、线程和寄存器恢复 |
| 异常 | RaiseException、RtlUnwind、过滤器、静态与动态析构 | 正常处理、嵌套清理、未处理异常明确停止。拒绝以宿主 catch 后继续代替客体展开 |
| 可选服务 | 厂商库、WSOCK32 和未使用控件 | 缺失返回与错误码可观察，不能一律返回成功 |

- `stdcall` 一般检查 `ESP_after = ESP_before + 4 + 4 × stackWords`，`cdecl` 在被调方返回处只弹返回地址。thiscall/fastcall 的寄存器实参不计入栈槽。COM 按真实签名核对显式 this 指针、结构体和宽参数。每个 shim 的内存范围先校验后写入。
- 相同客体对象指针维持稳定身份和 vtable。用 Core `web/com.mjs` 的引用管理作起点，逐接口实现 QueryInterface、AddRef、Release、别名共享、销毁顺序和释放重入。记录未知 IID 与 slot，不能默认返回空成功。
- A5 绑定过的所有导入均有确定分派。未实现项允许诊断构建在调用点停止，已验收路线零未知调用、零伪成功。遇到写入代码区先区分导入绑定、数据表更新和确需可变代码的行为。若执行依赖被改写的指令，记录阻塞并设计等价的静态实现及差分用例。

### F0 · 文件与数据源，Mod 从这里开始

#### F0.1 后端与文件语义

定义 `list(dir,pattern)`、`stat(path)`、`open(path,mode,share)`、`readAt(id,offset,length)`、`writeAt`、`flush`、`rename`、`remove`、`close`。VFS 在打开时固定提供者、长度、时间与内容代次。文件句柄独立维护游标，复制句柄按 Windows 语义共享文件对象。一次运行锁定一份挂载表，切换配置须重启。

| 客体视图 | 映射 | 规则 |
|---|---|---|
| 游戏根目录 | 只读的默认 INI 和经确认需要的辅助文件 | EXE 版本和模块信息由 A4 静态表提供，先追踪是否还有对自身文件的直接读取 |
| `Data\` | 干净数据目录或 FAT 文件视图，加 M0 选定的 Mod 层 | 覆盖后目录枚举、属性和打开结果一致。原版目录永不写入 |
| `My Games\Oblivion\` | `local/profiles/<id>/documents/` | `Oblivion.ini` 和默认 `Saves\`。遵循 `SLocalSavePath`，禁止路径逃逸 |
| 应用本地数据目录或游戏根目录的 `Plugins.txt` | 由配置生成，具体位置以 R0 与 `bUseMyGamesDirectory` 为准 | 不向两个候选位置同时写，以免掩盖路径错误 |
| 注册表、临时文件、缓存 | 每个配置分开保存 | 注册表仅暴露所需键。持久配置与可丢弃缓存分目录 |

Win32 层先按当前目录、盘符、点段、反斜杠和代码页解析，再生成大小写不敏感的键。保留显示拼写。拒绝逃出允许根目录、设备路径、符号链接跳转或不可辨别的大小写冲突。INI 首次从默认模板生成，后续只改配置拥有的键，保留未知项、编码和注释。记录实际读取 `Software\Bethesda Softworks\Oblivion` 的键名及返回类型。

#### F0.2 大文件与同步调用

- `Data/` 总量超过 4 GiB，镜像物理偏移也会超过 32 位。Node 用安全整数或 BigInt 计算文件范围。JS 中禁止用 `offset | 0`、`>>> 0` 或位移截断物理位置。客体地址、DWORD 和高低位文件指针在 ABI 边界显式转换。
- 镜像直读先把簇链压成连续区间，二分定位逻辑起点，按需读跨簇块。目录后端用实际文件范围读取。回环服务只接收清单文件 ID 和已验证的区间。请求不携带任意主机路径。仅监听回环，限制会话、来源、单次长度和写入范围。
- 首轮对照按文件 256 KiB 固定页与 N0 的混合页。64 MiB 只读内存缓存按字节淘汰。元数据映射键含配置、提供者、文件摘要或代次和页号，已验证原始内容另按哈希复用。只给证实连续的流做有界预取。禁止整盘或所有 BSA 一次复制进 Wasm。
- `ReadFile` 未命中时记录请求、线程、缓冲区、游标、字节数指针、返回续点及句柄代次。挂起该线程，允许其他线程运行。响应回来复核对象仍有效，再一次性复制、写回长度、提交游标、弹栈及恢复。迟到、取消、短读和失败不能重复执行。
- `WriteFile/FlushFileBuffers/CloseHandle/MoveFile` 的成功时点与持久化一致。存档事务另见 B3。在线版用浏览器本地可写层，必须重跑相同中断和配额测试。

#### F0.3 保留游戏内部格式处理

首版将完整 BSA、ESM、ESP 当作游戏可寻址的普通文件，优先让已翻译的原版引擎处理归档查找、解压、记录覆盖、FormID 和脚本。宿主只解析建立索引、诊断和配置检查所需的元数据。不要在 JS 中提前合并全部 ESM，也不要解包所有 BSA 后声称遵循原版加载顺序。

BSA 索引检查魔数、103 版本、目录表、各目录文件数、字符串表、压缩默认位与逐条反转位、长度和偏移。抽取两类压缩状态、空文件、跨页和文件尾部样例，独立解压对比。将 `Misc` 的菜单 XML、对应字体、DDS、NIF、WAV 和 MP3/LIP 配对列入测试。ESM 初期只遍历 TES4/GRUP，热区由实际读取决定。预取顺序先用录制轨迹，再做盲测。

**通过条件**　F0 的两个本地后端先验收，N1 加入在线后端重跑。各后端对同一读取脚本产生相同字节、时间、EOF 和错误码。覆盖跨 4 GiB 物理位置、跨簇、并行读取、挂起后关闭、损坏归档、重启后配置与存档。原镜像和目录摘要不变。

### H1 · 首次冷启动和补入口循环

1. 依次记录 `wasm.instantiate → zero → initialize_sections → bind_imports → setup_process → init_tls → attach → exe_entry`。模块附加只对实际选入的模块执行。每步带映像、布局和 ABI 摘要，禁止复用另一构建的内存。
2. Node 探针不要求真实 GPU，允许停在首个已识别的设备或媒体调用，保留真实参数。Chrome 再接入设备实现。以首次未解析调用或首次状态偏差为修复目标，避免一次引入大量假实现。
3. 故障报告包括 build/profile、模块摘要、VA/RVA、来源块和分支类型、线程、寄存器、栈窗口、最近 128 次分派、最近文件、导入和等待事件、当前堆余量。原始内存只留私有调试目录。
4. 对 `missing-pc`，先区分错误返回地址、错误调用约定、错误 vtable、已释放对象和真实漏编。只有最后一种才交给 Core `repair_plan`。验证哈希、可执行区、非数据范围、独立边界和静态引用。按 owner 定位分片，沿直接后继补齐闭包，重建分发表，`verify_table` 比较预期与已链接集合。
5. 补编结果先在候选目录跑原故障、所有已过场景和全量重导差异。重复同一修复应无新增变更。未验证的 PC 绝不能直接成为永久名单。

**通过条件**　从空进程连续 3 次到达相同真实设备/媒体边界，路径无未知 PC、栈漂移和无界等待。存有第一个尚未实现接口的证据。若顺序不同，记录可解释的线程或系统差异。


<a id="devices"></a>
## 8. G0、G1、I0、V0、V1 · 图形、输入与音视频

### G0 · 先把镜像中的着色器变成回归集

1. 写 `tools/analyze/sdp.py` 复现本次实测。此批文件前三个小端 DWORD 依次为 100、条目数和载荷长度。由偏移 12 开始，按 256 字节名称、4 字节字节码长度、对应长度字节码推进。核对每段 4 字节对齐、区间、总数和最终 EOF。遇到另一结构版本单列，禁止继续套用。
2. 输出 `包号 → 条目序号 → 名称 → 版本 token → SHA-256`。全局去重后按原始首 DWORD 的基线如下。不同包可能包含相同代码，运行时还要记具体引用。

   | 首 DWORD | `FFFE0101` | `FFFE0200` | `FFFE0300` | `FFFF0103` | `FFFF0201` | `FFFF0300` |
   |---|---:|---:|---:|---:|---:|---:|
   | 唯一字节码数 | 118 | 229 | 47 | 27 | 443 | 106 |
3. 在 Node 把每条原始 token 流传给 `D3D9ShaderPipeline.compileShader(new Uint32Array(...))`，记录 `ok`、`notes`、反射和 WGSL 是否非空。对成功结果用 `naga --stdin-file-path test.wgsl` 逐条验证。独立记录翻译器和 Naga 版本。原字节码和输出 WGSL 都留本机。
4. 下一层在目标 Chrome 用 `createShaderModule`、`getCompilationInfo` 和错误作用域逐条校验。再按实际捕获的 VS、PS、顶点布局、渲染目标和采样组合创建管线。统计单体生成、浏览器编译、组合成功、实际绘制四个分母。
5. 独立绘制纯色、纹理、字体透明边缘、深度交叠、压缩纹理和渲染到纹理。保存读回证据。先关闭机制不完整的特效，通过真实能力报告引导游戏选择已支持的路径，记录它最终选择的 `shaderpackage%03i.sdp`。

**通过条件**　19 个包无长度缺口，970 份离线结果无回退。浏览器失败能追溯到包、名称和哈希。独立测试可读回预期颜色和深度效果。未实际使用的管线组合仍标未验。

### G1 · D3D9 和 D3DX9_27

先固定一条低复杂度画质路径，例如窗口 800×600、无 MSAA、先关闭 HDR。以游戏配置和真实能力协商实现，不硬改游戏分支。每一步都要能记录对应的 HRESULT、引用计数及资源描述。**进入 B1 前只要求 G1.1–G1.4 的菜单所需子集和独立测试。** G1.5 随 B2、B4 的实际调用补齐，避免图形层与场景验收互相等待。

| 次序 | 实现 | 签收证据 |
|---|---|---|
| G1.1 | 动态 `Direct3DCreate9`、适配器、模式、caps、CheckDeviceFormat、深度匹配、CreateDevice、交换链、Reset 与 Present | 原版读取能力后能创建并实际使用设备。颜色、深度尺寸及格式一致，错误返回不污染出参 |
| G1.2 | COM vtable、managed/default/system-memory 资源、VB/IB、Lock/Unlock、脏区、行距、纹理和表面别名 | 上传后立即覆盖源内存，GPU 仍读取正确快照。测试丢失/重建、引用释放及回收 |
| G1.3 | 顶点声明/FVF、索引、常量、状态块、裁剪、混合、深度模板、雾、采样与绘制顺序 | 菜单矩形与字体、半透明、3D 网格分别能回放。检查半像素、BGRA、sRGB、行距和矩阵转置 |
| G1.4 | DDS、mipmap、压缩块、立方体和体纹理，资源池、RT 切换、拷贝和读回 | 真实 DDS 逐层对照。缺少目标压缩格式时测试受控 CPU 解码，记录耗时与内存 |
| G1.5 | 蒙皮与多通道、室内光照、天空、地形、LOD、草木、水面、后处理，按 B2/B4 的首个错误 draw 扩展 | 单独回放输入得到一致结果。记录点亮的功能和暂缓画质项，禁止以跳过关键绘制掩盖错误 |

**这版 D3DX 的 25 个静态入口可拆成四组。** 将每行展开为 API 合约、正常用例、坏输入用例和 Windows 对照。G1 签收要求启动所需实现及独立测试，完整游戏场景随 B2/B4 验证。

| 组 | 数量 | 处理方法 |
|---|---:|---|
| 数学 | 10 | Vec4Transform、Vec3Normalize、Vec3TransformCoord、Vec3TransformNormal、MatrixTranspose、MatrixMultiply、MatrixInverse、MatrixRotationYawPitchRoll、PlaneTransform、PlaneNormalize。优先 C++，测别名、零长与奇异矩阵 |
| 图像和资源 | 8 | GetImageInfoFromFileInMemory、CreateTextureFromFileInMemory、CreateCubeTextureFromFileInMemory、CreateVolumeTextureFromFileInMemory、CreateTexture、LoadSurfaceFromSurface、SaveTextureToFileA、CreateTextureFromFileA。走同一 VFS 和设备对象 |
| 查询和反射 | 3 | GetPixelShaderProfile、GetVertexShaderProfile、GetShaderConstantTable。按真实能力和字节码常量表返回，测句柄、寄存器、默认值与释放 |
| 编译和汇编 | 4 | CompileShader、CompileShaderFromFileA、AssembleShader、AssembleShaderFromFileA。预编译 SDP 与运行时源码编译分开统计。记录宏、include、profile、flags、诊断和输出对象 |

如果执行路径依赖真实 HLSL 编译/汇编且无法等价实现，优先评估用户环境中**匹配的** 27 版组件能否作为单独静态翻译模块，或采用经对照的兼容实现。新模块走 S1、A1–A5 的独立锁与测试，普通构建仍只读源码。缺少可验证实现时将受影响场景列为阻塞。不能把未知源码映射成一段固定着色器。

**黑屏排查次序**　应用是否进入 Present → 是否创建正确 RT/深度和视口 → 是否有非零 draw → 顶点与索引是否有效 → 纹理、mip 与常量 → WGSL 编译及语义链接 → 混合、深度和采样 → 最终交换链。保留首个异常调用前后的状态，优先用单帧重放复现。

### I0 · 窗口、输入与时间

1. 网页端记录真实按键扫描码、按下释放、鼠标绝对位置、相对移动、滚轮、焦点和事件顺序。窗口消息与 DirectInput8 从同一事件队列生成，避免一次操作被游戏消费两次。
2. 实现实际使用的 CreateDevice、SetDataFormat、Acquire/Unacquire、GetDeviceState/GetDeviceData、缓冲与丢焦处理。菜单显示系统鼠标，进入第一人称后经用户手势请求指针锁定。失焦清空粘键，恢复时重新取得设备。
3. 将 QueryPerformanceCounter、GetTickCount、Sleep 和音视频时钟关联到同一单调时间轴。限制后台标签恢复造成的超长时间步。分别录制 30/60 帧节奏下同一段移动、等待、菜单暂停和物理碰撞。
4. 验证键位修改与灵敏度能保存，控制台、名字输入和菜单按键区分文本与扫描码。首版验证默认英文代码页，汉化另测字体、路径、INI、字节长度和文本输入。

### V0 → V1 · 先验证接口，再验证实际媒体

ReBF2 的 [Bink 分派](../../../Battlefield2_Recompile/web/boot.mjs)走不可用路径，音频主要按 OpenAL 管理。Core [pcm.mjs](../../../RecompCore/web/pcm.mjs)可供 PCM 转换和地址检查使用。这里需补 DirectSound8、WinMM、多媒体 COM 和 Bink。原版嵌入的音视频仅由玩家自己的文件提供。

1. **V0 基础。** 记录 `DSOUND!#11` 等实际接口。实现次缓冲的格式、Lock/Unlock、环形游标、播放、循环、停止、位置、音量和频率。按轨迹补 3D 声源。对七个 MMIO 入口测 RIFF 块边界、seek、短读和关闭。记录 CoCreateInstance 的 CLSID/IID，按实际 MP3 路径决定是否需要额外媒体接口。
2. **Bink 决策提前做。** 九个入口覆盖声音系统、Open、Wait、DoFrame、NextFrame、CopyToBufferRect、Pause、Close 等。`@44` 表示 44 字节栈实参，不能使用 BF 的 `@28`。查明客体是否直接读句柄内的宽高、帧号、帧率和总帧数字段。先用自有测试帧验证目标行距、像素格式、目标矩形和音画时钟。
3. **实现选择。** 优先评估可随源码构建的兼容解码器，输出客体期望的帧与音频。若选择静态翻译本地 BINKW32，必须枚举所有可执行节，文件有多个 `BINK*` 节和重复节名，用节序号与 RVA 标识。额外 119 个静态导入单独记账，先评估线程、指令与空间成本。两条路线均不能要求玩家加载原 DLL。
4. **诊断模式。** 只有实测游戏能处理媒体不可用或设置允许跳过时，才用该路径查后续阻塞。明确记录跳过的媒体。B1 若依赖菜单循环视频则优先实现它。V1 签收不能以静音、空帧或跳片代替。
5. **V1 实际验证。** 片头、`Map loop.bik`、新游戏视频与退出切换检查首帧、末帧、暂停、跳过和句柄关闭。主菜单音乐、脚步、战斗、对白、嘴型/字幕与位置声检查有无卡住、重播或漂移。主线程用户手势解锁音频后再验输出，静音测试另记。提前用可复现媒体样例验证，B2/B4 再复测实际对话与场景。

<a id="play"></a>
## 9. B1–B4 · 以可操作场景验收

每条场景都从固定的输入哈希、配置摘要、分辨率、浏览器版本、GPU、语言和缓存状态开始。保存输入事件和状态断言。用“看到某一界面/事件后再输入”代替固定睡眠。超时要保留最后状态。截图、存档、语音和内存留本机，报告只收结果与摘要。

### B1 · 第一个可操作菜单

- 冷启空配置，经过默认 INI、设备创建、SDP、BSA、主文件和 UI 初始化。记录真实顺序，不硬编码先读哪个文件。出现主菜单后连续展示 120 帧，检测文字、光标、非黑画面与可用点击区。
- 进入 Options，更改设置，再返回。点击 New Game 并取消一次，再确认。日志证明操作到达游戏原有处理函数，不能用宿主 HTML 复刻主菜单来通过。
- 重开浏览器验证设置持久化、窗口焦点、丢焦返回、用户手势及退出。若失败，按菜单 XML → 字体/纹理 → UI draw → 输入命中 → 回调栈分层排查。

### B2 · 创建角色与牢房

- 完整走一遍新建角色、名字输入、外观变更和确认。进入牢房后能观察、转向、行走、打开物品栏、切换第一/第三人称和返回。检查动画、皮肤、骨骼、相机、深度与碰撞。
- 推进皇帝与护卫相关的初始事件，观察脚本阶段、NPC 寻路、交谈和牢门变化。沿教学路径取得物品、装备、触发一次战斗和开门载入。记录物品、任务阶段、碰撞及 AI 状态。
- 物理、动画、AI 和原生脚本继续走已翻译代码。发生门打不开、角色穿地、脚本不前进时，先查等待线程、时间步、浮点差异、资源遗漏和回调入口。禁止用强改任务阶段作为正式验收。

### B3 · 存档和退出后的恢复

1. 用原版游戏保存逻辑写 `.ess`。观察手动、快速、自动存盘的临时文件、备份、改名和关闭顺序。宿主提供真实文件语义，保留原有二进制格式。Wasm 内存快照只能加速诊断。
2. 同卷临时文件写入、刷盘、替换和上一个有效版本的保留要可恢复。按实际写入协议识别一次存档的完成点。另写带存档哈希的侧车元数据。中断重启按代次和校验恢复，未完成副本不覆盖已知好档。锁定同一配置的并发写入。
3. 存盘后完全退出，清理进程内状态并重启。检查角色名、地图区域、位置容差、物品数量、装备、任务阶段和游戏内时间。读回后继续触发脚本，再次保存并读取。另测参考 Windows 存档导入和副本导回，未完成双向测试就只标本项目内可往返。
4. 注入磁盘满、权限失败、短写、替换前中断、刷新、截断、缺失插件和状态文件不匹配。原档必须保留，显示恢复方式，不得自动覆盖。清空缓存后所有存档仍可枚举。

### B4 · 连续走出下水道

从 B2 的新游戏连续推进教学关，完成对话和角色选择，经过加载门到下水道出口。存一份出口前的私有测试档。出门观察室外地形、天空、水、城墙、草木、远景和 NPC，移动跨越多个 cell，回到室内再出来。分别测试连续路线和从出口档冷读两条路径，防止快照掩盖初始化问题。

**建议的首版验收**　3 次独立冷启动、3 次暖启动、10 次室内外往返，再连续运行 30 分钟。记录每次加载耗时、资源对象和句柄存量、堆、浏览器进程树 RSS、GPU 资源估计、音频中断和线程等待。要求无未知入口、无未实现调用、无验证错误、无存档损坏。若缓存预热后占用持续增长，给出对象归属和回收证据后才签收。该路线通过只表示这段单人体验通过。


<a id="mods"></a>
## 10. M0–M3 · 不重编 Wasm 也能打 Mod

### 10.1 先分清四种改动

**建议先做一个能在启动前选择配置的轻量管理器。** 它处理文件、插件依赖、启动配置与存档隔离。游戏内部继续执行原来的 TES 数据加载和脚本逻辑。只修改数据时 `oblivion.wasm` 的 SHA-256 应保持不变。

| Mod 内容 | 怎么接入 | 首个可验收阶段 |
|---|---|---|
| 新纹理、模型、菜单 XML、字体、声音等松散文件 | 在虚拟 `Data\` 选择同路径提供者。若替换 BSA 内资源，另验证失效机制 | M1 |
| `.esm/.esp`，含原版 Construction Set 编译的普通脚本 | 读取 TES4 头和 masters，生成启用清单与虚拟时间戳，交回游戏加载 | M2 |
| `.bsa` 及配套插件 | 保留整包，按当前版本验证自动关联、INI 注册和资源冲突 | M3 |
| 依赖 OBSE 命令、`Data\OBSE\Plugins\*.dll`、根目录 DLL 或补丁器 | 检测并标记原因。扩展命令可逐个设计兼容实现，原生代码需单独移植和审核 | X1/X2，不承诺通用兼容 |

**三个容易混淆的顺序**

1. 包的安装优先级决定同一个虚拟路径由哪个包提供。比如两个包都有 `Textures\Example\Sign.dds`，查找文件时只有一个赢。
2. 插件加载顺序决定游戏如何处理记录覆盖及索引。例如两个不同的 ESP 都改了同一个物品的名字，验证的是游戏最终解析到的值。两个包若带有同名 ESP，先在文件层解决到底加载哪一份，不能假装加载了两份。
3. 游戏内部选择松散文件或 BSA 条目还有独立的查找、时间及失效规则。VFS 选中了 DDS 不代表游戏必定请求那份 DDS。必须能同时显示“文件候选赢家”和“实际读取来源”。

### M0 · 配置、依赖解析与加载顺序

#### 玩家操作目标

1. 第一次指定原版目录或 IMG，校验后创建只读的 `vanilla` 模板。配置页能复制为 `lab`，复制时默认新建空存档目录。原版文件没有被解包覆盖。
2. 首版允许选择已解压的目录，识别 `Data/` 或内容直接位于包根的形式。下一步支持 ZIP 导入。先列出将提供的文件、插件、masters、潜在冲突、可疑代码及要求的版本，再启用。多选安装器和 OMOD/FOMOD 脚本留待后续，不能自动执行。
3. 启用包后分两栏调整“资源优先级”和“插件顺序”。展示依赖、最终加载序号、同名路径、失效规则及对应存档。变更先预览，再生成新的不可变运行配置。运行中的游戏提示重启后生效。
4. 出问题时选择上一份锁定配置或 `vanilla`，不必手工移除覆盖文件。导入、禁用、排序、升级和回滚均不调用 `build.sh`。

建议文件布局及两包测试配置如下。包 ID、插件名、资源路径均为示例，真正的覆盖对象从 R0 选择一个同版可观察样本。

```text
local/
  mods/<package-id>/<content-hash>/Data/...
  profiles/vanilla/profile.json
  profiles/lab/
    profile.json                  # 用户选择
    resolved.lock.json            # 已解析的提供者、版本、时间戳、摘要
    documents/Oblivion.ini
    documents/Saves/              # .ess 与独立侧车索引
    appdata/Plugins.txt           # 路径由版本规则决定
    cache/
    history/<generation>/         # 旧配置、锁、INI 和关联元数据
```

```json
{
  "schema": 1,
  "id": "lab",
  "gameProfile": "tes4-1.0.228-cb6aa2fb",
  "packagesLowToHigh": ["red-sign", "blue-sign"],
  "pluginsEarlyToLate": ["Oblivion.esm", "BlueName.esp", "RedName.esp"],
  "archivePolicy": "vanilla-tested",
  "saveNamespace": "lab",
  "allowNativePlugins": false
}
```

实际 `resolved.lock.json` 每个包还要锁定内容摘要、原始名称、归一化路径、大小、原修改时间、虚拟修改时间、胜负原因、资源提供者、插件哈希、master 列表、排序结果、INI 差异和失效策略版本。配置摘要按固定字段排序计算，数组保持含义顺序。修改包内容后生成新代次，禁止悄悄覆盖旧锁对应的文件。

#### 实现步骤

1. **安全导入。** 只接受允许的相对路径，检查解压总量、条目数、压缩比、链接、重复规范路径、盘符和 `..`。发现 `.exe/.dll/.asi`、脚本安装器或根目录代理时，隔离并报告。如果包声明必须依赖这些组件，整包保持不可启用，不能删掉一部分后宣称兼容。允许清单内的原生游戏数据脚本仍由原版脚本 VM 处理。
2. **叠加目录。** 以原版为最低层，按 `packagesLowToHigh` 写入 `path → providers[]`。打开、属性和枚举共用最终视图，保留原路径用于显示。包禁用时从干净视图重新计算。阻止包替换核心 EXE、基础 `Oblivion.esm`、基础 BSA 本体和用户存档。基础游戏升级走新 S1。
3. **读取插件头。** 对最终可见且选中的文件检查 TES4 标记、记录长度、flags、HEDR、MAST/DATA 对及未知子块范围。保留 MAST **声明顺序**，记录文件名和主文件属性，不能只用扩展名推断。遇到未支持的格式版本、压缩/超长标记和矛盾信息时给出确切原因。当前 ESM 的 HEDR 约为 0.8，不能把别的版本常数用作唯一门槛。
4. **构造依赖图。** 每条 `master → dependent` 都要存在且启用。缺失时列出依赖链和可选的已安装候选，拒绝启动有缺口的配置。加入由版本证实的主文件组约束，基础主文件优先。用稳定拓扑排序，以用户顺序作为就绪节点的优先级。循环要报告成环路径，无法满足的用户顺序显示原因和调整预览。禁止改写插件内部 MAST 顺序或 FormID。
5. **物化激活清单。** 经典版按时间戳的加载方式建模，`Plugins.txt` 用来表达启用集合。依据 R0 选择应用本地目录或游戏目录，验证 `bUseMyGamesDirectory`、编码、行尾、注释、是否需要列基础主文件。不能照搬重制版或 Skyrim 的文本排序及星号规则。参见 libloadorder 的[游戏设置](https://github.com/Ortham/libloadorder/blob/master/src/game_settings.rs)和[时间戳排序](https://github.com/Ortham/libloadorder/blob/master/src/load_order/timestamp_based.rs)。
6. **物化虚拟时间戳。** 给解析后的插件序列设置稳定递增的虚拟最后写入时间，例如固定 UTC 起点加 `120 秒 × 序号`。保留原文件时间不动。`FindFirstFileA/FindNextFileA`、`GetFileAttributesExA`、按句柄查时间及 FILETIME 转换都要一致。避免 FAT 两秒精度、跨时区、排序相同时间或升级后原始文件时间变化带来的歧义。此规则只作用于插件，不能顺手改所有 BSA 和松散文件时间。
7. **开机后核对。** 跟踪文件枚举、时间比较、打开、TES4 记录装载和最终主文件序列。仅凭文件打开次序无法证明记录覆盖次序，结合游戏内结果和保存后的 master 列表确认。预期与实际有差异时停止为该配置签发兼容结果。
8. **原子切换。** 对预览结果生成 `generation`，写新锁和关联配置后一次切换活动代次。同步更新目录缓存、BSA 索引、预取和相关派生缓存。已打开旧句柄不能突然读到新包。若启动失败可选上一代，无需重新下载。

基础算法可用以下伪代码拆分单元测试。

```text
resolve(profile, base, installed):
    verifyBase(profile.gameProfile, base)
    view = overlay(base, verifiedPackages(profile, installed))
    headers = readSelectedHeaders(view, profile.pluginsEarlyToLate)
    edges = dependencyEdges(headers) + verifiedGameConstraints(headers)
    rejectMissingMastersAndCycles(edges, headers)
    order = stableTopologicalSort(headers, edges, profile.pluginsEarlyToLate)
    times = uniqueVirtualFileTimes(order)
    activation = encodeForThisVersion(order, profile.ini)
    archivePlan = resolveArchives(view, order, profile.archivePolicy)
    return freeze(view, order, times, activation, archivePlan, profile.saveNamespace)
```

**通过条件**　无需 Wasm 就能测试同名冲突、禁用恢复、依赖缺失、循环、用户逆序、重复大小写、时间碰撞、空配置和损坏插件。相同输入两次生成相同锁。关联说明参见 [TES Files](https://cs.uesp.net/wiki/TES_Files) 和 [Wrye Bash 的安装与插件管理](https://wrye-bash.github.io/docs/Wrye%20Bash%20General%20Readme.html)。

### M1 · 松散资源与 Archive Invalidation

1. 第一个例子选择能在主菜单直接看见的元素，使用自制高对比图样或受控 XML 改动。先测试一个原本就会从松散目录打开的文件，再测试 BSA 中已有的同名项。分开记录 VFS 选择、游戏是否请求、实际渲染或声音结果。
2. 当前 `Oblivion_default.ini` 的 `[Archive]` 含六项 `SMaster...ArchiveFileName...`、`SInvalidationFile=ArchiveInvalidation.txt`、`bUseArchives=1`。可执行文件中也找到 `sArchiveList:Archive` 字符串。不要据此推断此版本读取顺序、自动关联或所有纹理都会被覆盖。
3. 建立四组对照。只加松散文件，固定时间 → 只改变松散文件新旧 → 增加配置专属 `ArchiveInvalidation.txt` → 另测当前版本确认可用的 BSA 重定向。每次只改一个条件，另测新路径、同目录旧文件和两个包冲突。查明失效文件实际位置、编码和路径形式。
4. 游戏内部若直接读取 BSA 偏移，宿主只能看到整包。把偏移对回记录表，必要时在已验证的客体资源查找函数加只读诊断，记录请求名、候选包、命中记录和最终来源。VFS 返回正确路径却没显示替换时先检查此处。
5. 默认采用 R0c 证实的原版行为。若现代 Mod 要求不同规则，未来可设计显式的“松散文件优先”可选模式，在已定位的资源选择边界处理并单独标记兼容性。不要修改原始 BSA 索引、回填假数据或把整个 BSA 换成松散树。

参照 [Construction Set Wiki 的 Mod FAQ](https://cs.uesp.net/wiki/Oblivion_Mods_FAQ) 和 [SkyBSA 对经典版归档查找的分析](https://github.com/DavidJCobb/oblivion-SkyBSA/blob/master/README.md)设计实验。社区记录用于提出测试假设，实际 1.0.228 结果写入 `mod-rules.json`。

### M2 · 普通插件、脚本和存档依赖

- 先自制一个只有名称改动的 ESP，依赖当前 `Oblivion.esm`。选在牢房或教学关必定能看到的对象。比较无插件、单插件、两个插件冲突、反转顺序、禁用恢复五组。再用自建主文件和依赖插件测跨文件新增对象与引用。
- 让游戏自身处理记录覆盖、局部 master 索引到运行时索引的映射、引用修正及脚本执行。诊断对象尽量用“来源插件 + 局部标识”追踪，同时记录当次运行 FormID。禁止把完整运行时 FormID 当作不同加载顺序间的持久主键。
- 使用只含原版脚本命令的任务或触发器作为测试件。首次触发改变可观察状态，存盘退出后再读档，状态应保留且不会重复发奖励。出现未知扩展命令时尽可能在启用前提示。仅凭文件名和 TES4 头无法证明无 OBSE 依赖，结合作者声明、可识别的脚本与运行时日志分级。
- B3 的存档侧车记录 `saveSha256`、游戏配置、Wasm 构建摘要、实际有序插件列表及哈希、包版本、INI 差异和配置代次。原有外部存档没有侧车时，优先只读解析其 master 信息并标记无法确认的字段。严禁直接改写存档内部的 FormID。
- 读档前比较差异。精确匹配直接载入。只有资源变化时给出提示。插件内容、顺序、master 或版本变化时优先恢复原配置，无法恢复则保留原档，在复制的测试配置单独评估。缺 master 默认阻止该档正常载入。禁用 Mod 不代表该档中的脚本或持久对象已经删除。
- 存档按配置和角色区分。升级包留旧内容摘要与旧代次，用户可以回到旧配置读取对应存档。切换包后使旧启动快照失效，避免同地址不同含义。

### M3 · 用组合实验判定兼容

先做 R0c 参照。测试 `Example.esp` 搭配同名 BSA、带后缀 BSA、无插件 BSA、INI 显式注册和禁用插件后的变化。记录谁触发加载、实际先后和同名资源赢家。仅启用通过对照的规则，不扫描后强行挂载所有 BSA。额外主文件和插件在本版的上限、文件句柄压力及内存占用需要单独压测。

| 用例 | 更改 | 预期或判定办法 |
|---|---|---|
| MOD-00 | `vanilla` | 与 B1–B4 对照一致，原目录字节无变化 |
| MOD-01 | `red-sign` 低，`blue-sign` 高。插件先 BlueName 后 RedName | 松散文件候选为蓝，已验证可替换时显示蓝。被两插件普通覆盖的名称为红 |
| MOD-02 | 仅反转包优先级 | 图样变红，名称仍红。若名称也变，检查是否意外替换了同名插件 |
| MOD-03 | 恢复原包顺序，仅反转两个 ESP | 图样仍蓝，名称变蓝。用实际加载序列验证 |
| MOD-04 | 移除测试 master、引入循环或错误版本 | 启动前给出准确依赖链，保留旧配置及旧档 |
| MOD-05 | BSA 内同名项、松散覆盖、撤回失效文件 | 与 R0c 的赢家一致。禁用后无旧页缓存残留 |
| MOD-06 | 新物品、普通任务脚本、存盘、完全重开 | 物品、阶段与引用一致。失配档隔离，恢复原配置后可读 |
| MOD-07 | DLL 依赖、未知脚本命令、恶意路径或坏归档 | 报告不支持的具体项或拒绝导入，无原生执行及越界写入 |
| MOD-08 | 重复启停包与室内外切换 | Wasm 摘要不变，文件、句柄与 GPU 资源不持续累积 |

**签收 M**　每个兼容声明绑定“游戏哈希、包版本、配置锁、覆盖路线、实际结果”。能解释哪一层赢、如何恢复原版。未测的大型整合包、汉化、DLC 和扩展脚本保持未验证。

<a id="extensions"></a>
### X1–X2 · 后续如何支持依赖 OBSE 的 Mod

[OBSE 的支持版本说明](https://obse.silverlock.org/)将后期版本指向 `1.2.0.416`。[xOBSE README](https://github.com/llde/xOBSE/blob/master/README.md)也说明可执行版本和安装方式的差异。本机 `1.0.228` 不适合作为这些扩展的直接兼容基准。即便换成新 EXE，也不能让浏览器原生加载 Windows 插件。

1. **X1 新配置。** 若首发已用 1.2.0416，沿用其通过的证据，X2 无需为此另做旧版移植。否则取得对应的成套本地输入后，单独锁 EXE、ESM、BSA、INI 和语言。复用工具、合成样例和原版对照流程，重新发现地址及 ABI，禁止整表套固定偏移。先过原版与普通 Mod 回归。DLC 依赖用户具备相应文件，逐包验收。
2. **先收集需求。** 挑 3–5 个明确想玩的 Mod，按版本、masters、扩展操作码、事件、数组/字符串、序列化、原生 DLL 和渲染依赖列矩阵。先选只有少量命令且无 DLL 的样本。若常用 Mod 完全靠普通记录即可工作，优先完善 M 系列。
3. **X2 兼容层。** 在经验证的脚本命令注册与分派边界按明确的命令编号、参数类型、调用上下文、返回类型和失败语义实现小子集。不要虚报完整 OBSE 版本。事件注册与注销随新游戏、换档和卸载复位，额外状态单独版本化，与 ESS 同代提交并校验。
4. **原生插件另计。** 有可用源码和许可时，将具体功能移植为本项目可审核的 C++ 或受限 Wasm 接口，按事件、资源、存档等最小能力暴露 API。需要 DLL 注入、代码改写、ENB/ReShade 或系统钩子的内容默认不加载。不提供“放进 DLL 即可运行”的承诺。
5. **通过条件。** 每个已支持命令有错误参数、返回值、重复注册、旧档升级和原版扩展对照测试。只为实际通过的 Mod/版本列兼容。移植新功能可能需要新的 Wasm 构建，普通数据包继续独立切换。


<a id="quality"></a>
## 11. 60 FPS、平滑带宽、R2 在线运行与发布

<a id="fps"></a>
### 11.1 P0 · 从第一批代码开始守住 16.67 ms

目标是从主菜单、角色创建、牢房、战斗直至室外探索和返回室内，**每个可交互场景都尽量稳定在 60 FPS**。先以本机桌面 Chrome、WebGPU、60 Hz、1920×1080 中画质作为待实测目标。记录真实 CPU、GPU、浏览器版本、供电模式、设备像素比和实际渲染尺寸。800×600 只用来排错。另测 720p 和 1080p 高画质，单列结果，不临时降低配置替代原档验收。

#### 帧预算与采样

| 关键工作 | 建议起始预算 | 超支先查 |
|---|---:|---|
| 客体 CPU，包括物理、AI、动画、脚本和静态分派 | 8.0 ms | 每帧块数、间接分派、x87、函数热点与忙等 |
| Win32、输入、音频控制、跨 Wasm/JS 边界 | 1.0 ms | 细碎导入、回调重入、字符串复制和临时分配 |
| D3D9 状态收集、命令编码与提交 | 2.5 ms | 重复状态、资源查表、常量上传、逐 draw 分配 |
| 就绪资源提交、解码结果消费与上传准备 | 1.0 ms | 解压是否占用游戏线程、大纹理集中上传、消息风暴 |
| 调度、浏览器波动与剩余余量 | 4.17 ms | GC、切线程、队列积压、同步回读 |
| GPU 渲染，独立并行预算 | 目标 ≤12 ms，P99 ≤15 ms | 过度绘制、阴影、草木、水反射、透明和后处理 |

前五行是 CPU 串行预算，合计约 16.67 ms。GPU 能与下一帧 CPU 重叠时单独计量。必须等待 GPU 的读回、锁定和同步点按实际依赖算入关键路径。所有分项按同一帧号关联，禁止把嵌套计时重复相加。每帧不主动等待网络、持久缓存刷盘、整批管线编译或设备队列清空。

1. **S0/P0** 定义 `frameId / scene / cell / build / profile / inputTime / guestBegin / submit / present / visibleFrame / ioWait / uploadBytes / queueDepth` 等字段。用固定长度环形缓冲批量汇总。低开销版本与完整追踪分开，比较打开计数器前后的扰动。
2. **A3/A5** 对同一批真实基本块测每百万次分派耗时、调用密度、模块大小、编译与实例化。分别保留通用实现与优化版本。记录主 Wasm 的原始和线上编码大小，每次快照升级都比较差额。
3. **H1/G1/B1** 给每个等待、文件请求、资源上传和着色器创建关联帧号。若设备支持 GPU 时间戳，用延迟多帧的结果队列测 GPU，缺失标为未知。用提交与浏览器呈现轨迹核验独立新帧。重复显示旧画面、空 Present、页面动画和插值帧不能计作游戏新帧。
4. **B2 至 B4** 在对话、战斗、密集 NPC、转向新视野、进入相邻 cell、首次出现材质、保存和读档起落点捕获前后各 5 秒。除了训练路线，再选城镇或森林等不同负载的保留路线测试。场景未打通则标明覆盖范围。
5. **帧调度** 对齐显示刷新，120 Hz 屏按 60 FPS 目标节拍调度。限制无界排队，优先测试最多提前 1 帧。保持游戏物理、脚本和音频原有计时语义，验证高低负载下相同路线与等待时长。掉帧时单独记录积压和恢复，不跳过逻辑、碰撞或任务来换帧。
6. **动态调整** 先测固定画质。GPU 受限时可另设自适应档，连续超预算才分级调整内部渲染分辨率、阴影和远景，回升设滞后。UI 维持输出分辨率。CPU 受限优先优化翻译热点与分派。自适应档报告实际画质和最低分辨率。

#### 当前实测与依赖顺序

以本地 1.0.228、栈合并版 `d8300c31d256`、Chrome 159 和 1920×1080 默认画质为起点。[室外线程计时](../worker-soak.md)两窗共 762 个间隔，游戏 Worker 的 CPU 均值为 38.03 ms，最低为 32.87 ms。要达到平均 16.67 ms，当前串行工作量至少还需减少约 56%。此结果包含 Wasm 和宿主，无法用来单独判定 GPU 耗时或其他场景的帧率。P2 仍未通过。

| 可并行的工作 | 已有依据 | 再合入前的检查 |
|---|---|---|
| A3/A5 跨区调用 | [70 处配对](../zone-calls.md)两序均改善中位数。[内联两区与批处理组合](../worker-yield.md)室外独立实测 27.84 FPS，最长 95.0 ms，旧版缓存升级量 1.20 MB | 保持相同宿主，复测独立原分派与内联两区版本，按下文时长和次数做对照，另测分块冷启动 |
| A3/A5 间接调用 | [实测目标和 59 处保护性调用](../dynamic-edges.md)在两个顺序下的组差中位数分别节省 1.15 和 1.20 ms。叠加 70 处直接调用后均为 1.00 ms，P99 变差 | 单独测长帧和独立版本。单入口合并版使用 `--anchor-indices`，本地分块升级 14.91 → 1.21 MB，另验真实冷启动 |
| A3 整段循环 | [整段查表](../lookup-batch.md)在虚调用和标量辅助模块上再节省 0.425 / 0.650 ms（组差中位数）。两条循环在 856 个入选候选帧全部命中 | 首窗 P95 和次窗 P99 有回退。独立版 `--lookup --sidecar` 实测 26.93 FPS，扣除等待和让出仍超预算 20.00 ms。需验证低命中场景、换区及长帧 |
| A3/A5 热区合并 | [89 组跨区直连](../trace-groups.md)两个顺序分别慢 0.20 和 0.475 ms。已排除陷阱状态不一致的区域 | 保留原分派。先计数实际避开的路由、比较次数和连续跳数，再决定是否试更小分组 |
| G1 绘制准备 | [四项同实例对照](../gpu-hot-path.md#独立运行与四项联合对照)两种顺序分别省 0.138 / 0.088 ms，首窗 P99 变差。新版独立运行 25.78 / 29.84 FPS，旧版同期 30.96 FPS | 保留寄存器视图复用等改动。换路线复核长帧和音乐欠载，独立运行与同实例差值分开报告 |
| A3 次级分派 | [合并页查询](../ordinary-tier.md#复用原有页查询)覆盖 2,556 个入口，42,012 组差分通过。两窗典型帧慢 0.063 / 0.125 ms | 保留为实验。三种路径均未稳定加速，优先合并主热区内的重复工作 |
| A3/H1 成对引用计数 | [可选 `--scan`](../reference-scan.md)每帧约 6,386 对，双序节省 0.350 / 0.325 ms。独立 32.66 FPS，按默认栈合并边界升级 1.37 MB | 两窗 P99 均回退。[跨版本慢帧](../reference-tail.md)中出现约 10 秒的重复尖峰。复测其他路线、释放路径及 Mod，保留显式开关 |
| A3/G1 跨频率采样 | [查表与数学版的四个窗口](../zone-ceiling.md#连续常量与数学批处理的跨频率复验)中，固定前 100 个热区覆盖 29.03%–29.77%，分派 9.87%–10.23%，JS 20.03%–21.66% | 先核对 0x933a00 调用链和可编程绘制中的状态字段。采样会减速，实际收益用关闭采样的连续转镜复测 |
| A3 浮点与生成器 | [紧凑版 CPU 采样](../zone-ceiling.md)首窗前 100 个区占后窗非空闲样本的 31.42% | [逐 PC 预测](../fpu-entries.md)留出窗命中 99.54%。[四个入口](../fpu-constant.md)已测，扩大范围前须覆盖观察、异常、别名和预算切分 |
| H1 高频同步调用 | [公共批处理复测](../scalar-batch.md)正反序组差中位分别节省 1.475 和 1.875 ms，微测全未命中仍有开销 | 补不同场景和低命中对照，按 P1 口径复测。单命令试玩可选启用 |
| H1 宿主调用下沉 | [标量辅助模块](../scalar-sidecar.md)在栈合并版的两序对照中分别节省 0.51 和 0.78 ms | 紧凑版实测见下。先补低命中与换区压力测试，再考虑默认启用。当前显式使用 `--sidecar` |
| H1 批处理冷却 | [连续批处理](../scalar-sidecar.md#连续批处理与七窗口冷却)每帧减少约 1.1 万次外层轮询，组差中位节省 0.788 / 0.975 ms。独立 1080p 60 秒为 30.37 FPS，平均仍需减少 16.27 ms | 保留为可选项。先补低命中、换区和音频压力测试。保留量子上限、等待和主动让出点 |
| H1 常量与数学 | [同实例双序](../batch-coverage.md)中，VS/PS 浮点写入的组差中位数节省 0.750 / 0.875 ms，叠加八种 D3DX 调用再节省 0.500 / 0.475 ms。独立 `--lookup --math` 为 31.75 FPS | 保持显式开关。首窗数学模式 P99 仍有回退。补不同路线、低命中、组合 Mod 和冷加载复测 |
| H1/G1 设备状态 | [五项同步调用](../state-batch.md)在数学和扫描保持开启时，双序组差中位数节省 0.15 / 0.20 ms。独立 `--states` 室外 33.24 FPS，7 个间隔超过 50 ms。主 Wasm 与扫描版相同 | 扣除显式暂停后，两窗 P99 分别改善 1.9 ms 和持平。继续验证低命中、换区与组合 Mod。平均仍需削减约 13.12 ms 的剩余时间，优先缩短每帧约 6.7 万个逻辑步的执行路径 |
| H1/G1 数学调用 | [Wasm 内六种矩阵和向量运算](../inline-math.md)在 `--states` 上继续节省 0.825 / 0.750 ms，独立运行 97.93% 的批内数学提交不再回调 JS，32.96 FPS | 反序 P99 退步，独立运行有 32 帧超过 50 ms。保持 `--inline-math` 可选。区分连续慢帧、内核 CPU 和系统调度。优先降低重复进入主引擎及同步宿主调用的成本 |
| H1 锁与线程号 | [合并线程号查询](../thread-pairs.md)每帧命中 5,613 / 5,632 次，双序组差中位数为 −0.188 / +0.050 ms。按原锚点分块升级 632,613 B | 均值和最慢 1% 两窗均退步。仅保留实验。后续跨模块调用需测量保护检查和往返成本 |
| A3 写入检查 | [合并 136 个整数块的检查](../store-guard.md)，100,360 项执行差分和 2,848 项专项均一致，复用 116 / 126 个引擎分块 | 双序组差 −0.113 / −0.125 ms，P99 退步，仅保留实验。继续检查进入主引擎的频率 |
| A3 热区编译 | [仅调整 driver.cpp](../driver-trial.md)，O3 和 Os 各通过 100,360 项执行差分。O3 独立 26.60 FPS，O2 同档复测 31.72 FPS。沿用缓存升级分别需 1.05 MB 和 14.92 MB（O3 / Os） | 保持 O2。单独检查连续慢帧，区分线程 CPU、GC、调度和音效缺页。[先查热区](../route-first.md)通过边界与执行差分，两种顺序中位仅省 0.038–0.050 ms，平均帧耗未降 |
| A3 连续虚调用 | [两段循环](../setter-loops.md)配对节省 0.338 / 0.238 ms，最慢 1% 均回退。修复异常时 ESP 提前写入后，独立 `--setters --math` 为 31.52 FPS | 在同一数学模块上复测两引擎，检查第 1,532 帧附近无显式等待的长间隔。保持默认配置 |
| H1 锁与 TLS | [专用回调](../scalar-callbacks.md)在栈合并版加辅助模块上又节省 0.31 / 0.38 ms | 虚调用版双序组差中位数节省 0.400 / 0.113 ms，但反序均值及最慢 1% 回退。分开复测读取等待与回调本身，保留为试验 |
| A3/G1 相邻常量调用 | [合并返回后的判断](../constant-chain.md)命中约 4,460 次/帧，双序节省 0.038 / 0.050 ms，两窗 P99 回退 | 不改变试玩器。强制内联并移除计数器，升级仅需 829,364 B |
| H1 加锁后线程查询 | [辅助模块内联](../thread-pairs.md#四槽锁缓存内联线程号查询)每帧约 5,635 次配对，双序组差中位数为 +0.075 / −0.050 ms。主引擎不变，辅助模块增加 431 B | 两窗 P99 均回退，仅保留实验。继续分开分析游戏线程计算和资源读取等待 |
| H1 补页后恢复执行 | [恢复普通优先级](../scan-worker.md#音乐补页后恢复优先级)每轮 9 次送出到恢复共耗时 70.562 / 0.338 ms，音乐欠载均为 0。带探针 35.56 / 35.09 FPS | 保留可选 `--music-resume`。两轮超过 50 ms 的帧数均为 9。还需测冷缓存和跨区音乐切换 |
| H1 绘制状态校验 | [临时设备缓存](../zone-priority.md#绘制状态校验缓存)命中 79.57%，1,012 帧中 B 多出一次校验尝试。双序均值和 P95 均变慢 | 默认不加入查表开销。继续独立核对尝试次数与实际提交数 |
| H1 链表查找 | [每次合并 2 至 32 个节点](../list-scan.md)，实机平均每段约 6.2 个，正反序中位差 +0.025 / −0.125 ms | 两序最慢 1% 均回退，保留实验 |
| H1 长帧定位 | [120 秒 Worker 时钟](../lock-spikes.md)中，约 101 秒时出现 405.9 ms 长帧，其中线程 CPU 405.7 ms。锁缓存命中由前一帧 11,443 增至 266,978，同为 855 次绘制 | 这两帧均无补页或显式等待。需分别处理普通帧和突发的低频块 |
| H1 画质选项 | [1080p 室外完整 120 秒](../reduced-graphics.md)原画质 34.72 FPS，简化画质 41.67 FPS，最慢 1% 分别为 17.74 / 19.76 FPS | 默认关闭，`--reduced-graphics` 仅影响本次试玩。两轮均有一次超过 100 ms 的间隔，仍需查工作量峰值 |
| H1 已持锁的链表命中 | [合并节点搜索、清零和填槽](../lookup-match.md)，33,534 次专项检查通过。换对象首节点 156 → 32 ns，独立 120 秒 48.08 FPS，最长 286.5 ms | 仅实验。第 102 秒之外还有三帧超过 100 ms，均无资源页送达 |
| H1 单层分派的频率重排 | [前 128 区覆盖后窗 88.5% 已知动态目标](../rank-dispatch.md)，三次进程中 34/72 对更快 | 未稳定提速，保留地址顺序 |
| H1 两处类型名比较 | [原压栈后合并不等分支](../type-scan.md)，120 秒 1,449,537 次命中，尖峰单帧 302,785 次，49.48 FPS，最长 249.8 ms | 普通帧中位数仅 167–291 次。继续追踪同一帧反复触发类型检查的上层调用 |
| H1 类型检查的上层来源 | [核对 1,764 个直接调用点](../type-parents.md)，第 5,084 帧的 NPC 和阵营转换共占类型名比较次数 93.0% | 两次转换目标不同，分别验证完整的双扫描失败路径 |
| H1 合并两遍类型查找 | [无匹配时只读一次表](../type-miss.md)，最长帧减少 162,170 行重复访问，120 秒 47.92 FPS，最长 289.6 ms | 完整双扫适用面集中在尖峰，暂不启用 |
| H1 渲染状态父调用 | [合并 8 槽和 5 槽两轮及键 11 查询](../state-parent.md)，命中率 76%，每帧约 454 次，交替组差中位数 0.025 / 0.1375 ms | 第二窗平均耗时和 P99 上升，保留为实验 |
| H1 跨区动态尾调用 | [538 个区的预测实验](../dynamic-tail.md)，逐条覆盖 425 条可构造返回边。命中约 89%，两种顺序组差中位数 −0.600 / −0.775 ms | 不进入启动器。保留返回边回归测试 |
| H1 六项组合与 LOD 计算 | [组合版](../combined.md)两种顺序组差中位数 0.275 / 0.2875 ms。保留函数编号后升级 883,423 B，复用 110 / 116 块。独立转镜 50.15 FPS，最慢 231 ms，锁缓存命中 246,350 次 | 仅可选。88.04% 超时来自 ≤50 ms 帧扣除等待和让出后的部分。优先查普通帧 CPU，另查锁操作尖峰 |
| H1 辅助模块内连续常量写入 | [保留 D3D9 回调](../constant-resume.md)，每帧约减少 1,675 次主模块入口。两窗组差中位数为 0.075 / 0.025 ms | 均值和 P99 均回退，不进入试玩默认路径 |
| H1 后台寻路 | [两轮 120 秒转镜](../path-burst.md)中，主线程一帧 80 次搜索变为其他客体线程连续 79 帧各一次，最长帧 250.4 → 130.5 ms | 提供 `--background-pathing` 会话开关。继续验证角色行为、首个搜索帧锁突增和普通帧 CPU |
| H1 标志位合并 | [2,755 处逻辑和与零比较](../paired-flags.md)保持完整 CPU 可见状态，短视距 53.70 FPS，最差十秒 51.0 FPS。升级复用 110 / 115 块 | 对历史对照没有明确收益，保留试验。普通帧扣除显式等待后仍差约 1.74 ms |
| H1 后台寻路分段 | [两轮 1080p 分段实测](../path-phases.md#120-秒分段实测)首个搜索帧耗时 143.2 / 142.3 ms，搜索只占 1.1 / 1.3 ms，任务区间之间合计 100.5 / 100.1 ms | 继续定位主线程提交之间的工作。只转移已标记帧的工作无法达到 60 FPS。关闭远景地形损失画面且最慢 1% 回退，保留原设置 |
| H1 物品数据访问 | [三处加锁计数](../path-phases.md#物品数据锁集中在哪些间隔)在首个搜索帧合计 30,228 次，集中于两个共耗时 13.7 ms 的提交间隔 | 其余 164 个间隔共耗时 89.4 ms，优先找共同调用点 |
| H1/N2 音乐与分块验收 | [音乐页到达帧](../scan-worker.md#短视距下的音乐页和让出时间)中让出超过 20 ms 的帧从 6 降到 1。整轮帧率持平。[本地 HTTP 联测](../audio-window.md#试玩器压缩引擎与音效页联测)引擎加三页音效冷请求 16,436,547 B，热请求 18,458 B | 服务器和浏览器同选 balanced-audio，保留显式选项。回环验收使用内存缓存夹具，未部署 |
| H1 可选简化光照 | [1080p 短视距加三项光照设置](../reduced-graphics.md#简化光照)保留远景地形，绘制从每帧 362 降到 308 次。两轮平均 48.79 / 51.48 FPS，宿主版本不同 | `--reduced-lighting` 默认关闭。最慢十秒仍为 48.5 FPS，需继续压缩每帧 CPU 耗时 |
| H1 相邻提交的调用来源 | [主线程批处理返回点](../path-phases.md#提交间隔中的共同调用点)在 166 个间隔都命中 `0x4529b2`，经 `0x66ca59` 的加锁每段恰好一次 | 沿 `0x66ca59` 对后续调用分段计时，保留线程切换和锁语义 |
| H1 D3D9 参数传递 | [交替传参 726 组](../gpu-hot-path.md#d3d9-状态设置的参数传递)两种顺序的中位节省约 0.05 / 0 ms。混合 49.59 FPS，最长帧 160 ms | 保留实验。已单独启用 WebGPU 批次开头的空隙跳过，三种常量布局逐绘制验证 |
| H1 寻路结果读取 | [首次搜索帧 151.8 ms](../path-phases.md#取完结果到下一次提交)，其中取结果占 6.5 ms，之后到下一次提交之间占 96.7 ms | 从四处调用方追踪取结果返回后的工作，区分重复工作与少数长间隔 |
| H1 普通帧超时 | [两轮逐帧核对资源页](../reduced-graphics.md#资源页与普通帧的超时量)，没有收到新页且不超过 50 ms 的帧扣除显式暂停后仍占总超时量的 83%–85% | 优先降低普通帧重复开销，单独测量请求速率和尖峰 |
| H1 普通帧绘制与音乐恢复 | [合并材质遍历](../gpu-hot-path.md#合并材质遍历与资源跟踪)、直接缓冲槽、视口快照和音效转换后，[双选项实测](../reduced-graphics.md#简化光照与音乐恢复联测)一轮 58.02 FPS，最差十秒 54.9，最慢 1% 为 23.49 FPS | 尚未通过四项稳定性门槛。分别处理首窗普通帧、音效 ReadFile 等待和后台寻路提交 |
| H1 寻路主调用点 | [165 次提交中 164 次返回同一地址](../path-phases.md#哪些调用方在重复提交)。检查和移除仅占 2 ms，临时链表持有时间约 1.6 ms | 追查提交调用方和重复访问的对象，避免仅据代码地址复用结果 |
| H1 同帧对象顺序 | [带编号复测](../path-phases.md#同一帧内的对象是否重复)平均 56.95 FPS，最长 141.3 ms。1,277 个访问编号均不同，168 个提交编号也互不相同，取结果顺序相同 | 从 `0x634748` 检查之前追查集中遍历的触发条件，不按地址跳过任务 |
| H1 同脚本两版引擎 | [整轮对照](../combined.md#固定浏览器脚本的两次户外复测)通过相机检查，组合版 57.57 FPS，冷入口版 55.25 FPS，两次最长帧均未显式等待 | 保留默认值，补反序。两次超预算中有 72.5% 和 78.7% 来自未收页的普通帧扣除暂停后部分 |
| H1 游戏小时条件 | [时钟核对](../path-clock.md)定位到第 5,677 帧，1,310 个低等级进程刚满一游戏小时，170 个提交寻路，帧耗 203.801 ms | 保持原版时间和遍历顺序，优先定位角色处理与队列检查之间的计算，不跨锁复用查询结果 |
| H1 限速与音频等待 | [三页限速测试](../audio-window.md#1080p-三页限速与户外长帧)原调度与可选提前恢复分别为 50.54 / 52.46 FPS，单次音乐让出超过 20 ms 的次数为 13 / 4，音乐欠载均为 0 | `--music-timer` 暂不默认启用。第 500 帧六次音效读取共收到 14 页，显式等待 317.9 ms。分开测量首次游戏和已缓存重访，同时缩短普通帧约 1.74 ms |
| H1 角色访问间隔 | [1,099 段跨角色访问](../path-handoff.md)合计 43.0 ms，三个调用点共用线程查询函数。调度器另已按句柄类型分流唤醒检查 | 保持线程查询次数和调度预算，测量 `0x4529b2` 后比较与返回的组合开销 |
| N0、P1 音效独立差分 | [版本 2 资源包](../packing.md#可选的逐页音效差分)完整校验，4,967 页采用差分。相同 201 个音效页相比原压缩格式少 20.44% | 保持默认版本 1，按需测试版本 2。尚无公网部署 |
| P1 引擎和资源共同限速 | [本机 1080p 联测](../audio-window.md#音效差分和压缩引擎共用带宽)转镜请求 10,335,680 B，51.51 FPS。超 100 ms 的帧从 23 降至 11，P99 回退到 37.401 ms，音乐欠载为零 | 普通帧仍有较多计算。另测同包暖缓存重访、反序、跨区和 Mod，不改变每秒 2 MiB 请求上限 |
| H1 角色线程查询续点 | [双序诊断](../thread-tail.md)每帧命中中位数 46。两序平均耗时方向相反，三次位置超限中包括全程禁用组 | 保留原路径。拆开测量检查点等待与窗口内长帧，异常位移保留按键和接触轨迹 |
| H1/N2 音效重访 | [同版本页复用推算](../audio-exact.md#同一版本重访能复用多少音效页)可把 180 页降至 58–59 页，仍有 3 帧超过 256 KiB | 保留按需读取和 4 KiB 计费。继续用真实 OPFS 验证冷暖差异 |
| H1 信号量检查与锁内遍历 | [两次限速转镜与同实例短测](../path-lists.md)。第二轮 53.98 FPS，最差十秒 49.3 FPS。26,064 次链表合并中 26,023 次集中在同一帧 | 保留调度器改动，链表合并限实验。扣掉全部显式等待和主动让出后仍差 1.25 ms/帧 |
| N2 音效页缓存 | [跨会话测试](../../tests/r2/sound_delta.mjs)覆盖其他标签已淘汰文件、待写字节所有权和模拟重启 | 同一音效包三页和索引恢复后无需再请求对应范围。实际同源测试见下行 |
| N2 真实 Chrome 重启 | [室外两次 120 秒](../audio-window.md#同源重启并核对音频唤醒)请求 204.37 → 4.50 MB，音乐欠载均为 0。[加入目录复用后单测首帧](../play-packs.md#资源目录复用)只需 17,245 B 引擎元数据 | 继续在同等带宽下减少突发音效等待，不预取整个声音包，不据本地限速推算公网 |
| H1 普通帧与音频唤醒 | 室外同路线首次 41.22、重启 47.94 FPS。重启最长一次音乐让出 141.5 ms，提升后立即恢复，扣除全部等待与让出仍差 3.84 ms/帧 | [分支标志](../live-flags.md)提前退出有回退，[包围球](../sphere-hot.md)仅局部改善，均保留独立实验。优先量化更大范围的 CPU 路径 |
| H1 逐帧 CPU 和音乐让出 | [同线程时钟](../pump-clock.md)记录两轮 120 秒户外转镜，普通帧平均 CPU 18.821 / 18.067 ms。约 102 秒各有一次超过 150 ms 的线程 CPU 峰值，两轮均无音乐欠载 | 走位差超限，不用帧率差判断音乐优先级收益。继续分开压低常规 CPU 和偶发峰值 |
| H1 固定入口分派 | [64 入口完整模块差分](../entry-hash.md)共 100,408 次执行和 88 次边界检查，最终客体内存相同，增加 131,414 B | 全局哈希在动态子集 0/72 对更快，分区后 34/72。两版均不启用，后续从间接转移源块测量能否减少分派次数 |
| H1 间接出口到固定入口 | [87 条边](../source-fixed.md)在完整 Wasm 中通过 2,800 组定向测试，含 4 次目标陷阱。双序 CPU 配对差 −0.177 / −0.079 ms | 不启用。优先压低真实帧中重复的工作，避免继续增加分派副本 |
| H1 后台寻路锁分布 | [锁来源](../path-lock-mix.md)复测第 103.35 秒 214.1 ms，26,277 次缓存进入中仅 2,614 次查找首项匹配，21,096 次为其他锁 | 优先定位常规帧与其他锁的来源，分开记录 JS 回退。未把其他路线的链表峰值套用到本轮 |
| N0、P1 打包页解码与校验 | [复用解码输出区的回归和读取计时](../packing.md#读取器的缓冲区和索引耗时)，完整重建差分包并读回，解码输出在摘要前固定，整页内存命中 CPU 缩短约 3.3–4.1 µs | 保留按页校验和按需请求。分别衡量冷读、重访和游戏 Worker 命中 |
| H1 逐帧锁来源 | [120 秒转镜](../path-lock-sources.md#1080p-室外转镜实测)普通帧约 57% 的 JS 进入集中在 0x6f1a3f。第 102.706 秒 160.3 ms，分配和释放共 15,915 次进入，仅 170 次由 JS 完成 | 分开量化淘汰后的重入距离与分配来源。41.92 FPS，音乐欠载为零，四项帧率指标仍未通过 |
| H1 五块几何变换 | [完整 Wasm 和双序计时](../compose-transform.md#1080p-浏览器交替对照)每个开启帧约 1,071 次命中，线程 CPU 组差中位数为 0.169 / 0.361 ms | 第一窗 P99 增加 4.7 ms。保留守卫和原块回退，单测精简冷入口版再决定是否默认开启 |
| H1、N2 重用与按需音效 | [固定锁](../path-lock-sources.md#锁被淘汰后多久再次进入)96.63% 在四次淘汰内再次进入。转镜共 875 次[音效读取](../audio-window.md#同一次读取的窗口数量)，68 次异步，新旧均需 68 个窗口 | 单测固定锁专用槽。不要跨独立 ReadFile 推测预取，核对拆分前上层是否已经给出完整范围 |
| H1 精简版几何变换 | [1080p 独立运行](../compose-transform.md#固定开启的-120-秒转镜)39.81 FPS，最差十秒 34.2 FPS，音乐欠载为零。未收页且原始间隔不超过 50 ms 的帧扣去等待和让出后仍贡献约 79% 超预算时间 | 暂不默认开启。扣除显式等待和让出仍差 7.53 ms/帧。第 435 帧与第 4,041 帧分别复现音效收页和无等待长帧 |
| H1 固定锁专用槽 | [同线程 60 秒双序对照](../pinned-lock.md#同线程-cpu-计时)固定锁 JS 进入比例从约 10.4% 降至约 0.095%，CPU 组差中位数 0.038 / 0.062 ms | 开启时仍有 1,430 / 1,432 帧 CPU 超预算。第二窗 P99 增加 0.6 ms，保留实验开关 |
| H1 寻路小块分配 | [第 102 秒实测](../path-allocator.md#第-102-秒的实测)190.801 ms，9,024 次分配、6,940 次释放，其中 92.7% 为 8 至 20 字节。临时链表分配释放各 1,313 次 | 按完整 CPU 样本确认开销。10,190 次来自其他包装调用，不能把锁次数当作耗时 |
| H1、P1 七项组合 | [本地试玩开关与完整对照](../combined.md#七项组合的本地试玩)通过 65,133 次专项对照。压缩引擎和三页音频本地冷启动 16,449,747 B，暖缓存 18,307 B | 使用独立试玩参数，不更改画质默认值。将分块引擎启动与 120 秒整场测试分开统计 |
| H1 七项组合实测 | [120 秒转镜](../combined.md#七项组合-1080p-独立转镜)50.22 FPS，最差十秒 47.1，P99 为 38.3 ms。音乐欠载为零，6 次音乐让出超过 20 ms | 仍有 2.478 ms/帧的扣减后差距。分开验证普通帧与第 102.64 秒的 149.1 ms 峰值，不将单次运行差当作净收益 |
| H1 链表状态设置 | [完整 Wasm 及双序对照](../linked-setter.md#同一实例的-1080p-转镜)每帧合并约 1,813 / 1,842 个节点，CPU 组差 0.020 / 0.089 ms | 平均 CPU 方向不一致，P99 均上升，不作为试玩选项 |
| H1 并发窗口复用 | [等候慢页期间保留已完成页的引用](../audio-window.md#重叠窗口复用)，限速复现从五次请求降至四次 | 三页并发、带宽和容量上限不变。仅复用确实被请求的页，不能用小缓存场景估算整段流量 |
| H1 寻路与绘制 | [小池分配](../pool-pop.md)与[空桶遍历](../path-buckets.md)的差分通过。已移出[每次绘制的异步回调](../gpu-short-batches.md) | 两项寻路原型只在独立实验中启用。整帧收益须在相同着色、可视距离和摄像机下另测 |
| H1 音乐与普通帧 CPU | [双时钟复跑](../pump-clock.md#延续任务复跑与结论)首次普通帧让出 53.95 FPS，最差十秒 46.9，音乐无欠载，累计让出 1.73 秒。现有策略为 0.73 秒 | 暂不接入新策略。继续缩短普通帧 CPU，分开处理音效等待和寻路尖峰。[跨模块往返](../run-link.md)独立测得约 0.02 ms/帧的优化量级 |
| H1 对象虚调用与位图 | [0x4d8220 的 19–24 块对照](../object-chain.md)通过 100,360 项通用检查、88 项路由检查和 4,248 步专项差分。两段每帧平均成功 2,519 次，CPU 组差中位改善 0.123 / 0.206 ms | 第二段帧耗均值和 P99 回升，保留实验，未接入试玩。音乐欠载 0 次 |
| H1 室外音乐和慢帧复测 | [七项精简版 120 秒](../outdoor-tail.md)均速 49.83 FPS，最差十秒 44.1，P99 39.7 ms，最慢 1% 为 10.37 FPS。[音乐排队修复](../audio-starvation.md)后该轮欠载为零，转镜请求 14,734,775 B | 四项帧率门槛仍未通过。平均每帧扣除暂停后还差 2.67 ms。优先查常规帧分派，再拆第 5,182 帧角色批处理。[压缩音效页调度](../audio-siblings.md)另有模拟覆盖 |
| H1 最终冷分派按 PC 查表 | [7,026 项完整地址复核](../cold-map.md)通过 242,400 次对照。实测每帧约 2.5 万次命中，命中率 76.1–76.9%，引擎首次传输多 56,462 B | CPU 组差中位数两次均退化，分别多耗 0.103 / 0.142 ms，未接入试玩 |
| H1 热区后继复制 | [复制 973 条连接](../direct-region.md)覆盖 308 个区，实测两段 P99 从 33.6 / 28.9 ms 降到 31.7 / 26.8 ms | CPU 组差中位数分别为 −0.009 / −0.062 ms，升级时原 123 块均不可复用。暂不接入 |
| H1 角色状态查询 | [实际分支计数](../actor-lookup.md)显示第 5,293 帧直接分支 1,919 次，全命中且写回。[首节点合并原型](../actor-hit.md)通过 1,431 组差分 | 保留分配和未命中处理，先独立核对收益 |
| H1 九页音效请求 | [逐次与提前提交的模拟](../sound-deadline.md)显示每页延迟 5–40 ms 时，四次读取都受两个 100 ms 窗口限制 | 保留按需发起，避免额外字节 |
| H1 角色首节点收益 | [独立计时](../actor-hit.md)按峰值 1,919 次命中折算约省 0.074–0.076 ms CPU | 尚未测得整帧收益，回退路径可能退化，暂不接入 |
| H1 短批次资源与音效解码 | [WebGPU 短数组复用](../gpu-resource-reset.md)在模拟绘制中每间隔约省 0.009–0.016 ms。[双通道音效还原](../sound-predictors.md)九页中位耗时从 0.966 降至 0.501 ms | 两项均已接入，微测不代表整帧改善 |
| H1 七项精简版合并写监视 | [合并 12,185 处相邻检查](../store-pair.md)，两段 CPU 组差中位省 0.290 / 0.384 ms。沿用上版分块后，升级请求从 13,280,667 降至 878,275 B | 第二段 P99 上升，保留可选 `--store-pair`。需先开启七项组合与精简构建 |
| H1 合并写监视的室外复测 | [120 秒转镜](../store-pair.md#1080p-无探针室外-120-秒)均速 51.29 FPS，最差十秒 44.4，P99 35.5 ms，最慢 1% 为 11.75 FPS。音乐欠载为零 | 四项均未达标。扣除暂停平均还差 2.225 ms，首先处理常规帧，另查第 2,949 和 5,307 帧 |
| H1 顶点常量比较 | [常量 c20 提前判异](../gpu-uniform-prefix.md)只在等长且足够长的顶点常量中使用，全部相等仍须逐字确认 | 已接入。两段模拟绘制 CPU 中位数降低 4.03% / 4.58%，仅首字变化的对照慢 0.70% |
| H1 锁峰 CPU 定位 | [25 轮与本次采样](../outdoor-spike.md)表明峰值帧没有显式等待。本次 152.1 ms，冷单元入口占 168 / 669 样本，前后约占 6–7% | 先核对 0x630000 单元的 2,000 个入口和空洞，再测局部分派。保留各角色更新和顺序 |
| H1 冷单元局部分派 | [0x630000 单元微测](../outdoor-spike.md#单元内部的分派微测)全部 64,116 次验证通过。查表每次慢 2.19 ns，直接分支表省 1.08 ns | 未改默认版本。扩展前需实测每帧访问频次，评估体积和整帧收益 |
| H1 381 个冷单元的实际调用 | [120 秒分派计数和顺序回放](../unit-counts.md)中常规帧平均 32,346 次，峰值帧 1,753,422 次。旧直方图选出的两段局部表在固定帧中均未命中 | 不接入局部表。常规帧优先查 0x720008、0x780260、0x88001a。峰值帧查 0x467c50 与 0x467c54 配对循环 |
| H1 着色器整数和布尔常量 | [16 字节寄存器复制](../gpu-register-copy.md)两组模拟准备 CPU 下降 4.82% / 5.67%，折合每间隔约 0.016 ms | 已接入，保留对齐、重叠和长度保护。模拟结果无法单独预测帧率 |
| H1 合并链表未命中 | [两个连续块按预算执行](../list-miss.md)，精简和完整版本各通过 28,701 次专项对照。合成循环配对耗时节省 1.367 ms | 使用 `--list-miss` 可选开启。内联后从写监视版升级复用 112 / 115 块，下载 303,302 B |
| H1 链表内联室外复测 | [同存档 1080p 转镜 120 秒](../list-miss.md#同一存档的-1080p-室外回放)，平均 50.36 → 52.47 FPS，1% low 10.21 → 9.94 FPS。两版均未通过四项验收 | 保留可选开关。第 142 帧等待 348.6 ms，跟踪音效读取时机。第 5,370 帧无收页且有 95,599 次锁操作，单独分析 |
| H1 双块音效与逐页核对 | [压缩引擎和资源 120 秒实测](../sound-compact-turn.md)，平均 55.59 FPS，1% low 15.60 FPS，四项未过。179 页比原差分少 9.83%，音乐欠载 0 次 | 优先跟踪第 2,070 帧两段读取和第 2,029 帧音乐让出。在 96–108 秒采样[高锁命中帧](../list-lock-budget.md)及常规帧 |
| H1 音乐消息通道试验 | [两轮压缩包对照](../music-port.md)，试验平均 58.95 FPS，最差十秒 54.5，1% low 18.17。音乐让出总计仅少 5.2 ms，超过 20 ms 次数从 1 增至 3 | 沿用定时提升。优先处理[常规帧冷分派](../unit-counts.md)、[音效需求时机](../sound-burst.md)与[游戏时钟峰值](../lock-recurrence.md) |
| H1 常规帧完整冷分派 | [四帧 117,240 条调用](../unit-counts.md#精简版常规帧的完整顺序)，前两帧选择 10 个局部跳转表，后两帧命中 6,114 / 8,304 次 | 微测折算每帧仅省 727 ns，不接入。优先分析 0x7875f0 附近跨块执行路径 |
| H1 对象查询与升级带宽 | [对象查询精简版](../object-list.md)在链表版上内联两处查询。2,124 组专项与 100,360 组入口对照通过，升级复用 114 / 116 块，请求 146,386 B | 仅在链表版添加 `--object-chain` 时启用。分块修正绑定这对完整和精简摘要，下一版需重新验证 |
| H1 对象查询室外复测 | [1080p 冷启动与 120 秒转镜](../object-list.md#1080p-室外实测)平均 58.76 FPS，最差连续 10 秒 54.1，P99 为 30.2 ms，1% low 为 12.95 FPS。转镜请求 9,026,141 B，音乐欠载为零 | 未达标。18 帧超过 100 ms，其中显式等待为主 9 帧，音乐让出为主 8 帧，其余 1 帧有 115,820 次锁命中。分开检查音乐任务调度与音效同步等待 |
| H1 共享音乐页 | [相同隔离页面与脚本的 1080p 对照](../music-shared.md#两次冷启动实测)音乐让出从 984.86 降至 160.245 ms，欠载均为零。普通回执 60.93 FPS，最差十秒 54.1，共享组 54.42 FPS，最差十秒 49.9 | 共享读取保留 `--shared-music` 可选项。普通回执仍未通过 P99 和低帧验收。下一步针对超过 100 ms 的音效读取，按请求核对分页 Worker 与游戏 Worker 两端时间 |
| H1 音效页跨 Worker 计时 | [1080p 转镜](../sound-stages.md)平均 60.34 FPS，最差十秒 53.2，P99 27 ms，音乐欠载 0 次。9 个等待主导的长帧都超过单窗口 256 KiB，按整页移出至少要提前 715,766 B | 保持按需读取。三次历史共同出现的页仍漏掉 6 帧。继续查音乐让出 246.4 ms 的长帧和已确定需求的读取能否提前发起 |
| H1 无损音效包和组合验证 | [相同 181 页](../packing.md#固定音效需求的对照)少 13.18% 载荷。[两次转镜](../rice-turn.md)平均 52.02 和 46.99 FPS，镜头未匹配。组合版音乐让出共 111.56 ms，欠载 0 | 保留共享音乐选项。分离常规帧游戏线程 CPU 与图形提交。新增[压缩包 1 KiB 计费](../audio-exact.md#版本-3-压缩包的-1-kib-计费)已完成下方整机验证 |
| H1 同帧 CPU 与 GPU | [四项宿主优化和 1080p 实测](../render-clock.md)平均 46.84 FPS。常规帧游戏线程平均 19.92 ms CPU，Present 仅 0.057 ms。音乐欠载 0，6 个等待长帧的音效载荷均超过短窗 | 优先分别采样首次绘制前和绘制期间的客体计算、分派及宿主调用。调查回读槽拥堵。保留分块限速，不按历史交集整批预取 |
| H1 首次绘制前后的 CPU 采样 | [前三窗](../phase-cpu.md)共 1,776 帧。首次绘制前外层分派和冷单元选择器占非空闲样本 30.0%，绘制期间 JS 占 22.7%。合入重复绑定、默认视口、三参数 COM、裁剪和模板复用 | 第四窗时钟无效，不能归因锁峰。复测需加强锚点。下一步分开优化热区进出与绘制分派 |
| H1 两个固定位图调用点 | [缺位时合并七个块](../bitmap-wrappers.md)，每帧约 5,114 次，组差中位数 0.15 / 0.20 ms。独立转镜 50.07 FPS，第 102 秒仍有 262.2 ms 峰值 | 保留可选开关。继续分开检查常规帧共同开销与邻接扩展 |
| H1 相邻监视状态读取 | [精简构建与分块实测](../watch-pair.md)首次加载少 113,456 B，旧缓存复用 0 块，120 秒平均 51.16 FPS | 只保留实验开关，维持原始访存路径 |
| H1 普通帧冷区分派 | [短视距 CPU 和交替实测](../distance-tier.md)覆盖 5,553 个候选。每帧处理约 2.4 万块，375 组中 186 组更快，组差方向不一致 | 保持原入口，优先测两个采样窗均领先的 0x41cc00 和共用访存 |
| H1 有序候选扫描 | [上层遍历及节点快进](../frontier.md)定位到 1,565 次初始枚举和 23,069 次邻接扩展。快进仅在一帧生效，短视距 120 秒平均 52.55 FPS，最差 10 秒 50.3 FPS | 保留为可选实验。优先测普通帧重复计算，另查邻接扩展的触发条件与开销 |
| H1 第 102 秒查找峰值 | [两次上层调用定位](../lookup-parents.md)均以 0x4ae41b 为第一来源，单帧超过 2.35 万次。周期性让出缩短回调延迟，未消除集中查找 | 保留原调度，检查 0x4ae414 所处遍历的触发条件 |
| H1 定长清零 | [仅替换 93 个线程缓存指针的清空](../lookup-clear.md)，两块局部时间从约 132 ns 到 23 ns，短视距 120 秒平均 48.83 FPS，最长 273 ms | 仅供试验，尚无整帧收益证据 |
| H1 短视距复测 | [缓存与纹理去重后的 120 秒转镜](../approach.md#短视距档复测)平均 53.74 FPS，最低连续 10 秒 51.8 FPS，音乐欠载 0 | 未达到稳定 60 FPS。约 102.51 秒出现 239.6 ms 长帧，等待 0 ms，收页 0 B |
| H1 热区参数 | [活动 CPU 窗口与按值预算](../zone-context.md)覆盖 1,433 区。修复三个区的异常现场差异后，两序组差中位数分别慢 0.950 和 0.900 ms | 保留原分派，继续检查公共计算开销 |
| H1 连续返回 | [合并三个跨区返回](../return-chain.md)，正反序每帧均命中约 1,258 次，组差中位数分别慢 0.050 和 0.025 ms | 仅留测试工具。优先核对覆盖更多路径的分派开销 |
| H1 连续十秒 | [整轮滑窗](../approach.md#连续十秒与稳定性)覆盖检查点边界，原画质和短视距最低连续 10 秒速率分别为 32.5 和 51.2 FPS | 两轮四项帧率及延迟目标均未达成。单独取每窗最差值会高估最低帧率 |
| H1 步行位置控制 | [统一转镜前的步行节奏](../approach.md)，原画质和短视距五个检查点水平偏差均为 3.59。两轮平均 35.05 / 52.79 FPS，最慢 1% 为 16.04 / 22.24 FPS | 正式计时未限速。独立进程仅各一轮，继续保留 10 单位容差并测多轮。短视距下 6,320 / 6,336 个间隔超过 16.67 ms |
| H1 短视距 | [关闭远景建筑与树木的 120 秒独立运行](../reduced-graphics.md#短视距)平均 53.30 FPS，最慢 1% 为 20.68 FPS。6,398 帧中仍有 6,010 帧超过 16.67 ms | `--short-distance` 与简化画质二选一。水平偏差 30.27，须复测同位置，保留原来 10 单位的容差 |
| H1 采样器复用 | [两序按槽复用](../sampler-pair.md)均命中约 58.2%，帧耗分别增加 0.175 ms 和减少 0.075 ms | 未获一致收益，保留在测试工具。试玩渲染器沿用原查找 |
| H1 尖峰来源 | [峰值帧的 70,176 次查找](../lock-sites.md#调用来源与链表快照)中，连续同对象同键仅 53 次。平均检查 1.72 个节点，可能清空线程缓存 57,260 次 | 对三个主要返回点继续追踪上层调用，确认触发任务。避免误将频次当成耗时比例 |
| H1 清零试验 | [连续 93 项清零](../zero-stos.md)单块微测节省约 107 ns。完整 120 秒清零版 31.95 FPS，原冷入口版 35.21 FPS，位置偏差 14.99 | 不切换默认。保留 `--zero-stos` 复测。精简版升级复用 110 / 116 块，补传 880,147 B |
| H1 尖峰加锁 | [第 3,474 帧约 257.7 ms](../lock-sites.md)，70,779 次成功缓存加锁同时匹配查找返回点和锁地址，上一帧只有 99 次 | 先区分调用方、缓存未命中和链表遍历量。调用次数不能换算为独占耗时 |
| H1 低频路径 | [原索引未命中后查询 559 个入口](../cold-spike.md)，完整与精简版各 120 秒平均 35.21 / 34.72 FPS，约第 101 秒最长帧 255.3 / 239.9 ms | `--cold-spike` 可与 `--lean-engine` 同开。两版超过 50 ms 的帧数均由 15 增至 17，保持可选，待做重复对照 |
| H1 主模块精简 | [移除调试节和名称](../opt-driver.md)后，主 Wasm 冷加载从 17,606,413 降到 16,213,442 B。同一边界下从完整扫描版升级复用 115 / 116 块，需 294,749 B | 试玩加 `--lean-engine`，定位调用栈时去掉。未改变游戏资源读取策略 |
| H1 Wasm 局部优化 | [四组独立 1080p 转镜](../opt-driver.md)原扫描、重编码、控制流优化、精简分别为 34.62、34.74、31.01、33.82 FPS，音乐欠载均为 0 | 本轮原扫描版扣除等待与主动让出后每帧仍差 11.93 ms。精简版另测 120 秒为 34.40 FPS，最长 334.5 ms。按[标志覆盖](../state-access.md#条件分支上的标志覆盖)筛选普通帧热点，不切换默认构建 |
| H1 Wasm 增量升级 | [延后链接 59 个区函数](../zone-priority.md#链接顺序对升级流量的影响)同一缓存基线下，升级下载从 14,962,252 降至 1,444,381 B，复用 116 / 126 块 | 试验主模块冷启动多 17,972 B。后续新增辅助代码同时核对函数索引、共享边界、冷启动和帧耗 |
| H1 高频 PC | [区内入口优先比较](../zone-priority.md#热区内的优先入口)双序组差中位数 −0.0875 / −0.175 ms，P99 分别缩短 2.0 / 2.1 ms | 典型帧变慢，保留原路由。升级下载量见同页 |
| H1 组合版逐帧 CPU | [锁缓存组合的逐帧预算](../scan-worker.md#锁缓存组合的逐帧预算)两窗 1,071 帧 CPU 全部超标，平均 27.78 ms，P99 为 35.81 ms。后 30 秒客体切换 0 次 | 平均至少减少 11.12 ms 游戏线程计算。优先考虑跨基本块和可独立执行的整批任务。单独验收音乐补页后延迟 |
| H1 临界区缓存 | [四槽 Wasm 缓存](../lock-cache.md)每帧约 1.13 万次命中，双序节省 0.363 / 0.425 ms。与合并提交和异步音乐组合，原画质 1080p 独立 35.34 FPS，音乐欠载 0 | 反序最慢 1% 回退，保持可选。扣除显式等待和让出后平均仍差 11.38 ms。继续测游戏线程开销及过门、战斗、Mod |
| G1 跨通道提交 | [可选合并](../merge-passes.md)的每帧提交中位数 34 → 4，双序节省 1.05 / 1.00 ms，独立原画质 36.30 FPS | 首窗最慢 1% 回退，保留为可选项。另测移动、过门与战斗，逐次核对资源冲突、画面和慢帧 |
| G1 常量写入 | [直接写入暂存区](../merge-passes.md#合并提交后直接写入常量暂存区)每帧约 596 次，双序组差中位为 −0.100 / −0.025 ms | 未稳定加速。仅保留独立实验，试玩器沿用原版打包 |
| G1 图形线程 | [图形唤醒与读回](../graphics-waits.md)中，图形唤醒等待仅占约 0.020 ms/帧，尚未测得拆分渲染 Worker 能弥补帧预算缺口 | [绘制等待实测](../draw-prepare.md)的 5 次等待均为新管线，合计 25.6 ms。优先考虑提前准备真实首用管线，保留现有键与线程模型 |
| B1 音乐首包 | [可选异步启动](../audio-starvation.md#可选的异步首包)覆盖原版曲目。两次真实首包均已异步接收，未欠载，组合版 35.94 FPS | 单测覆盖慢读、取消和损坏。后续在转镜中复现同一次换曲，测试慢网与过门，不把异步读取计为持续帧率收益 |
| G1/B1 长帧 | [线程和 V8 跟踪](../scan-worker.md)中开启扫描后，1,018 帧平均 CPU 29.20 ms，GC 区间平均 0.143 ms。10 个音乐包有一次发送后 49.47 ms 才恢复 | [后台任务](../worker-yield.md)保持原策略。补页后调优先级只有 10 次样本，另需复测排队、ReadFile 与换区。继续降低同步 CPU 用时 |
| A3/G1 小范围优化 | [常量提交](../constant-direct.md)按回放估计约省 0.06 ms/帧。[可编程管线](../gpu-hot-path.md)在缓存命中时省去描述符构造，单流回放 CPU 下降 9.8% | 常量提交保留实验。管线改动按整游计时复核，禁止累加回放估计。重点验证同步导入的原地续接能否减少反复进入引擎的成本 |
| A3/G1 视锥裁剪 | [六平面整段扫描](../plane-scan.md#完整引擎验证)双序配对改善 0.025 / 0.225 ms，独立 30.59 FPS，音乐欠载 0 次。试玩器用共享分块基准升级 1.37 MB | `--planes` 保持可选。单点成本太小，下一步测量多条高频客体路径共用的计算，保留预算、异常与逐帧命中核对 |

使用[室外存档快测](../quick-soak.md)筛选，保留完整出门与重启流程做验收。各项用同一基线单独验证后再组合。组合版重新测整帧，不能直接累加不同轮次的节省时间。实绘对照独占采样时段，避免并行构建或其他浏览器压测干扰。

[紧凑版 1080p 双序报告](../../reports/tes4-1.0.228-cb6aa2fb/scalar-sidecar-compact-1920x1080-9064ff8f6455-local.json)在同一 60 秒室外转镜中比较紧凑版 JS 与 Wasm 标量批处理。两侧各 824 帧，平均间隔 35.24 → 34.51 ms。两个顺序的 P95 均改善，但反序慢端 1% 均速由 17.11 降至 15.63 FPS。全窗 1,720 个混合间隔均超 16.67 ms，音乐欠载 0。P2 未通过。

使用 `tools.perf.frame_budget` 复核全窗，平均显式等待与让出各为 0.164 和 0.202 ms。即使都消掉，仍有约 34.55 ms，距 16.67 ms 还差 17.88 ms。此差值包含线程抢占，不能视为纯计算时间。后续须把稳定段和尖峰分开采样。第 476 帧的 105.1 ms 包含 71.7 ms 让出，第 867 帧的 107.9 ms 只有 1.1 ms 显式等待与让出，先核对边界检查和引擎执行各自占比。不可将未命中帧预算直接归因于音频或网络。

#### P1 · 用实际场景决定优化次序

先从 H1 起保留轻量计数，B4 通过后再固定性能结论。至少有菜单、牢房、出口冷加载、室外固定路线、室内外往返、组合 Mod 六种场景。分别记录从启动到可交互、首次加载和读档耗时、帧间隔分布、1% low、主模块体积、验证时间、峰值内存、页缓存命中、I/O 等待、管线编译次数、每帧分派与 Wasm/JS 过界次数。

| 如果主要时间花在 | 第一项对照改动 | 必须回归 |
|---|---|---|
| 基本块查找 | 先按页查找，再试 terminal CALL、直接后继、块串联、热点分组。每项单独开关 | 返回续点、预算耗尽、异常、回调、间接跳转 |
| 数学、解压、内存拷贝 | 用原版真实调用分布挑少数纯函数写 C++ 替换，保留原实现做差分 | 参数别名、对齐、舍入、寄存器副作用、损坏输入 |
| 主线程或 JS 过界 | 批量传输绘制和音频命令，热点 Win32 适配移进 Wasm，必要时独立 GPU Worker | 同步查询、对象代次、状态顺序、源缓冲被复用、设备丢失 |
| ESM/BSA 读取 | 按实际区间合并预读，限制无关预取与峰值。冷热、镜像与目录分别测 | 模组切换、缓存失效、短读、加载门、语音中断 |
| GPU 管线或纹理 | 按已观测的真实 VS/PS 组合预热。按字节码、能力、渲染状态和翻译器版本分缓存 | 首帧与后续图像、不同配置、显存趋势、重建 |
| 构建或实例化 | 调整分片、并发和对象缓存。只有触及实际模块/引擎限制时才评估拆模块 | 独立全量构建、单一客体内存、跨模块分派、签名和静态表一致 |

按 Core `tools/compare_runs.py` 的口径，同硬件、浏览器、GPU、分辨率、路线、镜头、缓存模式、存档和 Mod 锁，每个方案至少 5 次，每次预热后有效帧时间至少 120 秒。`scenario` 和 `environment` 一致，每次提供 `frame_ms[]`、`startup_ms`、`peak_bytes`、`wasm_bytes`。用各次指标中位数，FPS 低于对照 97%、1% low 低于 95%、启动/峰值/体积高于 105% 时触发回归检查。P95/P99 和过门卡顿另报。采样分析和正式计时分开跑。

固定 60 FPS 目标，按 P0 同时测锁帧体验与不锁帧的性能余量。优化训练用一段路线，验收用另一段。热点布局文件必须绑定源码清单、CPU ABI 和版本。失配自动禁用。对象缓存键包含编译器、参数、生成源码、全部头文件、布局、运行时专门化和链接策略。保留 `--baseline`、`--no-chain`、`--no-layout` 和关闭预取的对照路径。

<a id="r2"></a>
### 11.2 N0–N4 · R2 分块、限速、缓存与在线运行

**把“不会突然拉几 GB”做成可测试的约束。** 打开游戏库时不请求游戏数据。显式启动后只有引擎、目录、正在使用的资源和一小段即将用到的数据进入队列。空闲时停止请求，不能为让曲线好看而后台下载剩余资源。目标是控制有需求时的峰值，限制无用字节，尽量让必要的数据在使用前到达。长时间探索新区域的累计传输可能很大，按会话、场景和时间窗分别可见。

#### N0 · 独立打包和按需索引

参考 ReBF2 的 [R2 部署](../../../Battlefield2_Recompile/docs/plan/Battlefield-2-1.50-r2-deployment.md) 和 [地图分包](../../../Battlefield2_Recompile/docs/plan/Battlefield-2-1.50-map-streaming.md)。本机实现 `index.mjs` 的逻辑页为 256 KiB，`pack.mjs` 默认对象 32 MiB，`scheduler.mjs` 一组最多 8 页、并发 6。Oblivion 的世界、网格、纹理和语音跨 cell 共享，不能把每个 cell 独立打成包含全部依赖的包。

```text
game/oblivion/
  index.html                       # 仅启动 UI
  current.json                     # 短小的可切换版本指针
  releases/<hash>/manifest.json    # 锁定程序、宿主、数据、ABI、编码及索引版本
  client/<hash>/...                # JS、Worker、CSS、小型解码器和许可
  engine/<hash>.pack               # 主 Wasm 的有序字节块，可分多个对象
  catalog/<hash>.bin               # 目录、段表和二级索引引用
  index/<hash>.bin                 # 文件部分区间的页描述
  assets/<group>/<hash>.pack       # 独立压缩的可寻址数据页
  hints/<hash>.bin                 # 可选、按版本和场景分开的少量预取提示
```

1. **只打包允许的输入。** 以 S1 的 `playerAssets` 为准，排除整个 IMG、空闲簇、EXE、DLL、补丁器、玩家存档、个人 Mod、日志和临时数据。目录保存路径、大小、时间、内容摘要和分区间索引引用。程序、资源和预取提示三份清单分别更新。
2. **按逻辑文件划段。** 保留 BSA、ESM、BIK 原始字节空间。目录前缀、随机访问主体和顺序流可用不同页规格。BSA 随机访问初测 16/32/64 KiB，ESM 比较 64/128 KiB，媒体初测 64 KiB 并按播放进度合并。大文件不跨文件共享尾页。可比较按 BSA 记录边界聚合小条目的策略，但必须还原所有间隙与原始偏移。
3. **逻辑页与 R2 对象分开。** 每页单独选择 raw 或 Zstd，存储 `fileId, logicalStart, rawLength, rawHash, objectId, storedOffset, storedLength, codec`。先分用途再去重，跨组共用页放 shared，按原始摘要建立映射。目录、菜单、ESM、网格、纹理、声音、对白和视频分组。按稳定区间分别成包，先测每个对象 8–32 MiB，协议测试上限 64 MiB。一次请求只取必要范围，绝不因一个缺页下载整对象。
4. **索引也分块。** 文件大小、路径、时间和可见性从小目录获得。二级索引按文件的逻辑区间惰性获取，初测每 256–512 页一片。根目录压缩后目标 ≤64 KiB，二级索引片目标 ≤32 KiB。启动不拉 14 万行 JSON 或全部 BSA 内部条目的诊断索引。只对已打开区间查询描述符，索引同样参与限速和缓存。
5. **重建验证。** 对每个文件按逻辑顺序完整还原并核对长度、逐字节与 SHA-256。跨对象、跨段、非对齐、尾页、零长度、损坏压缩块、越界和重复项都要测。两次干净打包得到相同索引和对象哈希。改动一个包不得扰动其他独立组。为 A5 单独更新程序时原版资源上传字节为零。

#### N1 · 浏览器只读、校验与持久缓存

1. 客体 `ReadFile` 先经过 Mod 覆盖层，解析出实际提供者。对 R2 文件把所需逻辑区间拆页、去重、先查内存再查 OPFS，最后只对缺页发请求。并发读取同一内容合并为一个在途任务，按需请求可提升原预取优先级。仅合并同一对象中物理上紧邻的缺失区间，不跨缓存命中段、资源类型或无用间隙。
2. 由专用 I/O Worker 负责异步 fetch、校验、解压和 OPFS。以 `[start,end)` 生成单段 `Range: bytes=start-(end-1)`。`.pack` 不使用整对象 HTTP 压缩或内容变换。检查 206、`Content-Range` 的起止和总长、实际接收长度及编码，超出预期立即取消响应体。遇到 200 整包响应、416、错误总长、截断或非预期编码绝不回退到全量 GET。小型明确允许整体读取的清单走另一条有长度上限的接口。依据 [Cloudflare Range 行为](https://developers.cloudflare.com/cache/reference/range-requests/)做冷热实测。
3. 按页限定解压输出大小并核对原始哈希。验证成功才发布给等待者，按原始子区间拼回游戏所需字节。没有直接等待关系的 OPFS 写入放在后台，不阻塞当前帧。对超时或临时错误只为仍需要的范围进行有限重试，遵守带宽预算，连续失败显示重试选项。缓存损坏只重取对应页。
4. F0 的让出与恢复机制负责同步语义。I/O Worker 返回 `sessionId / requestId / generation / result`，切档和传送时拒收过期结果。不要照搬 ReBF2 `packed.mjs` 中让整个游戏 Worker 长时间 `Atomics.wait` 的方案。UI、音频和可运行的客体线程继续推进。客体主逻辑必须依赖的缺页仍可能导致等待，要记录并针对性提前取数。
5. OPFS 用 `原始页摘要 + 原始长度` 作为已验证内容身份，不按整个发行版本清空。VFS 的文件归属、顺序、路径和权限另按会话锁定。可先按页存储，若小文件太多改为带提交标志的本地段文件和索引。内存 LRU 初值 64 MiB，按字节计费。持久缓存按可用配额动态限制，优先淘汰过期非活跃资源，保护读取中内容。
6. 在线存档、配置和用户 Mod 独立于可清理缓存，提供 ESS 导出、备份与导入。空间不足先停止预取和缓存写入，再回退内存缓存，明确显示存档是否已保存。清除站点数据也会清掉 OPFS，不能承诺本地档永久保留。参见 [MDN 的 OPFS 说明](https://developer.mozilla.org/en-US/docs/Web/API/File_System_API/Origin_private_file_system)。

<a id="pacing"></a>
#### N1.1 · 让网络流量平滑，先控请求再控预取

**所有大请求共用一个调度器。** 主 Wasm、索引、当前地图、对白、视频、推测预取和重试按实际编码字节共用上限。避免多个 Worker、多个文件或新场景各自领取一份预算。最小引导页和解码器也单独计入总流量，限制其体积。重复打开标签页时先复用缓存和在途结果，若并行会话启用则共享同源预算或明确分摊。

| 初测档位 | 总发起速率上限 C | 最大累计令牌 B | 同时在途编码字节上限 | 后台预取占比上限 |
|---|---:|---:|---:|---:|
| 省流 | 0.5 MiB/s | 64 KiB | 128 KiB | 10% |
| 平衡，默认试验 | 2 MiB/s | 256 KiB | 512 KiB | 20% |
| 高速 | 4 MiB/s | 256 KiB | 512 KiB | 20% |

这是可调的起始策略，最终按 P2 实测定档。默认值相当于约 16.8 Mbit/s 应用载荷。优先允许玩家指定上限和关闭推测预取。网络持续低于所选档位时降低有效速率，链路恢复后逐步升回，不超出用户上限。只在确有需求时估计吞吐，剔除限速器主动等待的时间。

1. **令牌桶加均匀发起。** 用单调时钟补充 `C × Δt` 字节，最多积到 B。初始只给一个小块，按编码长度扣费。发送 n 字节后，下次最早发起时间推进 `n/C`。不补发暂停期间漏掉的时间片。平衡档 64 KiB 约隔 31.25 ms，128 KiB 约隔 62.5 ms。单次初测 32–128 KiB，合并后也不能超过 B。若一页过大，拆为更小的物理 Range，全部到齐后再解压验证。
2. **限制在途。** 先测 2–4 个并发请求，预取最多占一个，并为真实需求留一个位置。所有在途体积受上表约束。按 RTT 与有效吞吐评估带宽时延积，记录高 RTT 下限额造成的空转。受限时延长必要加载时间，不通过积累令牌或放开并发追赶。
3. **按截止时间排序。** 先服务阻塞调用及即将断流的音视频，再服务确定需要的下一项，最后才是可能经过的相邻 cell。后台预取另有每秒子预算且只能消费总桶剩余额度。无需求时不发心跳数据。短暂空闲不会攒出下一波大下载。
4. **限制未来窗口。** 预测仅看未来 2–4 秒。平衡档首次试验把尚未消费的推测数据限制在 2 MiB，绝对上限 4 MiB。已加载却迟迟未用的页、排队提示和在途字节分别计数，队列满就停止。切换场景时清空过期提示，只有无人等待的请求才能中止。禁止在菜单、暂停或后台标签里慢慢把整包拉完。
5. **控制进入游戏的速度。** 记录页到达、哈希、解压、资源解析、GPU 上传和首次使用的时间。批量收包后每帧仍按 P0 分摊上传与消费，防止把网络尖峰转移成 CPU/GPU 尖峰。解码积压或连续两帧超预算先停推测性任务。恢复须等队列落回低水位。
6. **明确超载处理。** 目的地明确后估算 `剩余必要编码字节 / 有效速率 + RTT + 解码与上传余量`。若赶不上截止时间，优先丢弃猜测、提前进入原有加载流程、显示剩余必要字节与等待原因。绝不自动取消限速、丢弃强制读取或以旧帧充数。传送、异常断网和低于媒体码率的链路允许出现明确可恢复的等待。

```text
每次调度或请求完成时
  按实际经过时间补令牌，限制在 B 内
  移除过期提示，合并相同内容的等待者，先排除内存与磁盘命中
  若没有需求，停止唤醒调度器
  选择优先级最高、截止时间最早的缺失区间
  截取同对象紧邻数据，不跨洞，不突破单次、在途和预取预算
  若尚未到发起时间或令牌不足，预约最早可行时间并返回
  扣减编码字节，更新下次发起时间，发出一个 Range
  响应时记录实际收到的字节，释放在途额度，校验后通知等待者
```

**可控的是请求量与并发，浏览器收到的数据仍会受 CDN、RTT 和连接缓冲影响。** 不用下载完再延迟读取的方式伪造平滑。控制器验证任意窗口内新请求的已知载荷不超过 `C × 窗长 + B`，变速时对 C 积分。另按 P2 独立测浏览器实际到达曲线。若始终要严格限制出口瞬时带宽，单靠 R2 客户端调度没有保证，需另评估具备响应节流能力的受控分发服务。

#### N2 · 引擎与菜单分开启动，Wasm 同样受限速器管理

1. 网站入口先显示启动按钮、缓存状态和带宽档位。点击前不请求游戏 Wasm、数据页或预取清单，不在 Service Worker 安装时缓存所有文件。启动后锁定一份 release manifest。引擎、必要目录、首个确定需要的媒体或菜单页在同一预算内调度，避免全引擎与全资源并发抢带宽。
2. **平滑模式首选方案。** 将 A5 的同一份 `oblivion.wasm` 按有序原始块切分，先比较 256 KiB 和 1 MiB 独立压缩块。记录序号、逻辑偏移、编码、长度与哈希。按 N1 的较小 Range 获取编码数据，一个压缩块可以由多次请求拼成。块完整校验后依次解压，使用有背压的可读流送入 `WebAssembly.compileStreaming`，响应 MIME 为 `application/wasm`。乱序就绪区先限两块，不生成第二份完整 ArrayBuffer。小型解码器作为固定引导依赖，不能要求主 Wasm 先可用。
3. 块校验与整模块摘要一致后才实例化。编译完成前可并行准备启动目录。只从已验证的同一版本组合代码。**分块传输不会让单体 Wasm 在缺少后半段时提前运行**，首次仍需完整主模块。已验证的块可以断点续取，热启动优先从本地重建。浏览器不支持流式编译时通过相同限速队列取齐后再编译，记录额外内存。
4. **对照实验。** 参照 BF 的整模块 Brotli 预压缩与原始 HTTP Response 流式编译，核对 `Content-Type: application/wasm`、`Content-Encoding: br`、内容协商和缓存。比较总编码量、达到可交互时间、请求数、解码 CPU、代码缓存和到达峰值。普通整文件 GET 难以用客户端发包器控速，不能把它作为平滑模式的隐式回退。两种编码只下载选中的一种。参见 [MDN 的流式实例化要求](https://developer.mozilla.org/en-US/docs/WebAssembly/Reference/JavaScript_interface/instantiateStreaming_static)。
5. 如引擎本身成为启动瓶颈，先检查重复初始化常量、诊断符号、只在调试用的入口和可选媒体模块。保留调试构建和 A5 入口完整性。若另做按需子模块，必须证明静态链接关系、共享客体内存、函数表、等待与恢复正确。不能把任意一段 Wasm 字节当独立可实例化模块。
6. **静态站验收。** 不启动 Node 游戏 API，在本地静态 HTTP/HTTPS 测试站用 Range 重放 B1。区分客户端、目录、BIK、菜单和引擎主动读取量。打开菜单后静置 60 秒不得启动世界、语音和所有着色器包的后台遍历。循环视频重播命中缓存，跳过后取消其未用范围。

#### N3 · 让资源在使用前几秒到达

| 触发时机 | 允许主动取的内容 | 必须限制或取消的内容 |
|---|---|---|
| 首次启动与菜单 | 入口清单、引擎、目录、实际使用的 XML/字体、SDP、菜单纹理及当前播放流 | 不预载 19 个 SDP、两整包语音、全部 BIK 或全世界贴图 |
| 确认 New Game | 首个牢房场景依赖、角色创建、当前过场的短播放窗口 | 不因刚点开选项就下载全部地牢、室外或结局视频 |
| 加载存档 | 存档 master 校验，读出目的地后取已确认 cell 的高命中页 | 不打开全部历史档对应区域，取消被放弃的加载路线 |
| 室内接近门 | 已知目标且推进概率较高时，取门后首屏少量公共页 | 靠近后转身则停止，不能从每个门递归预取相邻房间 |
| 室外步行、骑行和快速转向 | 根据速度、方位、边界距离与最近一次视野估计时间，只取可能进入区域的关键页 | 不把地图放大成周围固定大圆环，不按世界遍历顺序扫描 WRLD |
| 对话、音乐、视频 | 按当前选择的语种、具体语句、字幕、LIP 及实际码率维持短缓冲 | 不预取整个 NPC 语音库或全首长音轨。暂停和跳过立即缩短窗口 |
| 快速旅行、死亡读档、切换 Mod | 更新 generation，重算目的地和当前赢家。旧任务若仍被共享则保留 | 取消其他排队请求。禁止退出后继续补齐当前 BSA |

**如何建立提示。** 在 F0 记录 `时间、文件、offset、长度、来源调用点、场景、cell、是否阻塞`。按文件字节范围关联 BSA 记录、ESM 分组和资源第一次使用。最初只用可直接验证的事件，例如实际文件访问和加载门。确认客体 cell 字段后再用空间预测。统计每页从触发到使用的分布和命中概率。训练、验收用不同路线。提示只存文件区间与优先级，按程序、输入与 Mod 锁校验，失配则关闭提示，真实读取始终优先。

**网络不能代替加载器优化。** 若首屏前游戏主动顺序扫描数百 MiB 的 ESM，单靠切页只会使同样的字节分多次到达。先用轨迹区分文件枚举、读头、跳过记录、真正解析和整包校验。能用目录回答的元数据请求不触碰文件体。用独立工具预建可验证的离线偏移索引，在已确认语义的读取边界测试“先头部与引用，后按需正文”。若记录初始化、全局脚本、Mod 覆盖或校验要求读取全部正文，就保留正确语义、按速率连续处理并计入加载时间，报告真实下限。禁止返回假零、伪造校验或用另一版本的缓存。

**控制预取成本。** 每个场景统计真正用到、按时用到、到得太晚、离开时仍未用的页。首轮仅当多次对照表明减少阻塞且无用预取在预算内时才上线提示。若连续两个观测窗收益低，先砍远处 cell 与低命中材质。高 RTT 时只合并已确定的连续缺页。过门前先把首屏必需数据准备好，其他允许延迟的资源按原版加载时序逐步进入。

#### N4 · 从本地候选到 R2 实际验收

此步骤属于将来发布。当前工作没有上传或改动 R2。先明确可托管内容、访问范围、桶、测试域名和生产入口。私有分发可通过有访问控制的 Worker 使用 [R2 的范围读取接口](https://developers.cloudflare.com/r2/api/workers/workers-api-reference/)。公开内容在确认可分发后，按 [Cloudflare 自定义域名说明](https://developers.cloudflare.com/r2/buckets/public-buckets/)配置正式来源与缓存。资源凭据不进入网页或客户端日志。

1. 先从验证通过的清单生成上传白名单。只上传新增摘要对象，核对对象大小和内容，再发布不可变 release manifest。测试入口先指向候选，真实网络复测 P2，最后切换 `current.json`。旧标签页保留原清单和对象，回滚只回指旧版本，不自动清空桶或删除旧对象。
2. 版本指针重新验证，摘要 URL 长期缓存。验证 `.pack` 的 Cache Rule、`Content-Length`、206、正确范围和无额外编码。测试边缘冷/热及回源读取量。浏览器收 64 KiB 不足以证明 R2 只被读取了 64 KiB。若观察到冷边缘整对象拉取，比较更小对象、适用的边缘 Range 能力或受控 Worker 区间读取，记录命中率与请求成本。
3. 若入口在 retro-gaming-site，R2 位于另一域名，按 [R2 CORS 指南](https://developers.cloudflare.com/r2/buckets/cors/)核对实际站点来源、GET/HEAD、Range、允许读取的 Content-Range/Content-Length/Content-Encoding/ETag 与可见缓存诊断头。需要资源计时时另设 Timing-Allow-Origin。Web Worker 启动脚本优先同源。使用 SharedArrayBuffer 时核实 COOP、COEP 和 `crossOriginIsolated`，并提供消息传递路径。
4. 从真实浏览器测首尾及中间范围、取消、断网恢复、错误摘要、超时、整包 200、416、缓存空间不足和版本切换。对比浏览器下载、边缘缓存、R2 请求数和回源字节。不具备某一层的观测数据应写未知，不以账单或单个响应头推算。

<a id="combined"></a>
### 11.3 P2 · 用同一条游玩路线联合验收

以下数值是首轮工程目标。已有的[本机测量记录](#当前实测与依赖顺序)只覆盖部分场景和网络条件。硬约束是无隐式全包下载、无已命中页重取、无绕过预算的预取、无静默丢读。其余指标要保留每次结果，未达标时列明场景和卡顿原因，不能用均值替代“全程”。

| 指标 | 首轮目标与计法 |
|---|---|
| 稳定 60 FPS | 在 60 Hz 目标机逐场景报告，平均新帧率 ≥59.4、最差滑动 10 秒 ≥59 FPS、P99 帧间隔 ≤18 ms、1% low ≥55 FPS。串行关键路径尽量 ≤16.67 ms。另报 >16.67/25/33.3/50/100 ms 次数、连续丢帧与最长一帧 |
| 真实连续体验 | 连续录制至少 30 分钟，保留首次转向、跨 cell、遇敌、脚本启动、自动保存、首次纹理及网络停顿。正常操作期间由流式读取造成的 ≥50 ms 停顿目标 0 次。真实加载画面、初始编译和原帧率过场单独计时，同时交付未裁剪时间线 |
| 预取是否值得 | 同一执行轨迹比较关闭预取、固定相邻页、受限预测三组。未消费预取编码字节占全部预取编码字节目标 ≤10%，若无预取则记 N/A。相对无预取基线，整条路线新增传输目标 ≤5%，并须改善等待或长帧 |
| 请求平滑度 | 每 100 ms 采样，计算滑动 1、5、30 秒编码载荷、瞬时峰值和 P95。分别测发起量、接收量和在途量。平衡档恒定 2 MiB/s 时任意 1 秒发起 ≤2.25 MiB，5 秒 ≤10.25 MiB。含重试与取消前已发出的请求 |
| 到达平滑度 | 另测浏览器分段实际到达。平衡档正常稳定网络先争取 1 秒 P95 ≤2.5 MiB、5 秒峰值 ≤11 MiB。对持续有需求的窗口与全会话分别统计，避免长时间空闲稀释尖峰。用网络追踪校准响应分块时间，禁止用解压字节代替传输量 |
| 启动与过门 | 列点击 → 首个画面 → 可交互菜单 → 牢房可控 → 出口可控各阶段的编码字节、请求数、等待和峰值。若仅必需数据已有 40 MiB，2 MiB/s 档理论上至少需 20 秒传输。按实测把总等待拆成网络、编译、客体解析和 GPU 上传 |
| 复用 | 点击前游戏数据和 Wasm 0 B。已验证页未被驱逐时，原地刷新、重进同区的相同资源页网络载荷 0 B。只改客户端不重新拉原版数据。坏一页只补这页，未启用的 Mod 不发请求 |

**复测矩阵**

- 同机本地目录、镜像、静态 Range 测试站、真实 R2 四列。P2 先跑前三列，N4 补真实 CDN。按不限速的本地对照、50 Mbit/s + 30 ms RTT、20 Mbit/s + 80 ms、5 Mbit/s + 150 ms、瞬时降速/恢复和断网分别报告。在弱网下标明有效速率及切换时点。
- 冷 HTTP + 空 OPFS、仅保留 OPFS、双热、空间不足各测试。每组在线冷启动至少 3 次，稳定性能按 P1 的 5 次口径。另做菜单静置、反复开关选项、出口前转身、原路折返、快速旅行、读旧档和禁用 Mod。
- 记录 `requestId, frameId, phase, cell, kind, deadline, tQueued, tIssued, tFirst, tLast, tReady, tFirstUse, encodedBytes, rawBytes, cache, retries, cancelReason`。同一个物理请求只计一次，合并请求按编码区间归因。区分索引、Wasm、资源、重试及浪费。若无法直接观测编码字节，用浏览器网络记录补证。
- 输出一张共用时间轴的三行曲线。上行显示实际收到的 MiB/s 与目标上限，中行显示在途、缓存命中、预取和被取消的字节，下行显示 CPU/GPU 帧时间与 16.67 ms 参考线。给最长 20 帧标注最近一次页缺失、编译、上传或等待事件，并对照关闭预取版本复现。
- **选择规则。** 两个方案都满足帧目标时选传输总量、峰值和请求数更低的一组。若不能同时满足，优先保留用户限速和游戏正确性，把无法避免的等待提前到明确的加载流程并报告。保持画质档、缓存状态与路线可复测，不得后台慢速全量预装来换热缓存分数。

<a id="release"></a>
### 11.4 Q1 · 分层测试与回滚

| 层 | 运行时机 | 必查项 |
|---|---|---|
| T0 合成 | 每次提交 | FAT 损坏、PE 映射、TLS、跳转表、ABI、文件语义、Mod 排序与坏输入。只用自制数据 |
| T1 源码 | 每次导出、核心升级、构建脚本修改 | 双目录生成、对象/入口/初始化审计、无游戏环境完整链接、实例化、故意损坏拦截 |
| T2 私有实物 | 输入、翻译器、布局、Win32 或 GPU 改动 | A3 真实样本、970 着色器、H1、B1、镜像、目录和 HTTPS 三种来源 |
| T3 游戏 | 合入候选前 | B2–B4、V1、3 冷 3 暖、进程重启、原生档副本和损坏写入 |
| T4 Mod | VFS、插件、缓存或存档变更 | MOD-00 至 MOD-08，原版与带 Mod 两份配置互不污染 |
| T5 交付 | 候选版本 | 清洁目录启动、无 EXE/DLL 的数据包、性能对照、升级失败与回退演练 |
| T6 在线模拟 | Q1 前 | 断开 Node 游戏接口，用静态站执行 N2、N3、P2，模拟 Range 错误、配额不足、冷暖缓存和旧标签页 |

每个场景报告包含 `buildId`、`profile`、输入/源码/ABI/Mod 摘要、环境、路线、冷暖、随机种子、状态检查点、首个差异和 `pass/fail/blocked/not-run`。固定输入的整数和文件内容可用精确摘要，浮点、动画、时序和截图使用明确区域和容差。记录掩掉的区域与原因，防止动画噪声遮盖整幅黑屏。缺机器、缺数据或缺参照时显示未运行或阻塞。

**候选升级**

1. 在新目录生成候选，保留上版源码、Wasm、Web 宿主、导入导出契约、Core 锁及布局。将主模块和宿主作为一个版本，启动时检查构建 ID，拒绝新旧混用。
2. 导出前保存可写目录索引和用户配置，升级测试只用副本。逐项跑 T0–T6，汇总未决项。修复一处新入口后既复测故障路径，也检查之前通过的启动、存档与 Mod。
3. 切换候选只更新活动版本指针。失败时切回上一套完整包和配置，按缓存键淘汰不兼容条目，保留新旧用户档。对旧版不能识别的存档只提示，禁止回滚时自动删除。
4. 源码包清单与玩家包清单分开。复核 [Core 许可](../../../RecompCore/LICENSE)、[第三方说明](../../../RecompCore/THIRD_PARTY_NOTICES.md)、[kit NOTICE](../../../RecompCore/vendor/recomp-kit/NOTICE)和选用图形代码的来源。区分通用代码、翻译得到的程序、包含字节的初始化表、资源与用户存档。纯源码可编译不能推导出可公开分发。对外发布前单独确认所需权利、对应源码和声明。默认不公开游戏派生快照、私有轨迹、原始资源与存档。

### 11.5 最容易导致返工的风险

| 优先级 | 信号 | 先做什么 | 退出条件 |
|---|---|---|---|
| P0 | 入口数很少或加载时频繁 missing-pc | 检查无重定位的表和回调，再查栈和调用约定 | 已过路线无缺口，修复有独立证据和重导测试 |
| P0 | 能构建但一离开工作区就失败 | 隔离目录重建，查脚本、源码头、链接和初始数据来源 | A5 白名单独立通过 |
| P0 | 保存后角色或任务错误 | 冻结原档，核对写入事务、master 顺序、脚本状态与虚拟时间 | 全新进程两次存读和回退通过 |
| P0 | 菜单或传送后瞬间占满带宽 | 检查整包 200、引擎独立下载、旧代预取、全局桶和并发额度 | 发起量满足滑动窗上限，实际到达峰值可解释，无多余下载 |
| P0 | 平均 60 FPS 但转身卡顿 | 对齐长帧、缺页、管线首次编译、解码和上传事件 | 首次跨 cell 与冷缓存路线也满足 P2，保留失败帧证据 |
| P0 | 读到大 BSA 后挂起或内存暴涨 | 查物理偏移截断、重复请求、页上限、等待图与堆布局 | 同一读脚本三种来源一致，压力运行可回收 |
| P1 | 黑屏但 WGSL 离线全过 | 检查设备能力、真实 shader 组合、顶点与纹理绑定、状态和 RT | 首个异常 draw 修复且真实场景重放一致 |
| P1 | Bink 或 D3DX 迫使新增模块 | 小样本验证 ABI、额外导入、解码/编译质量和成本，再回 A1 | 保持 A5 独立性，B1/V1 无伪实现 |
| P1 | 原版能玩，现代 Mod 全报错 | 先按 EXE/ESM 版本、依赖和扩展命令分组 | 基础 M3 与 X1/X2 兼容矩阵分开 |
| P1 | 主线程卡住、AI 不前进 | 追踪等待图、让出点、FS/TLS、时钟和 x87 | 相同路线不同运行节奏均可继续 |

<a id="start"></a>
## 12. 下一次开工

### 12.1 首轮工作单

先完成以下五个可以独立复验的改动。前三项完成后就能基于真实数据决定 A4 的工作量，暂不按 EXE 大小或着色器通过率承诺可玩日期。

- [x] **01 · S0 + S1 + P0**　建立目录、忽略规则与版本锁，落地只读镜像扫描、允许清单、哈希及合成 PE 样例。验收 42、14/227、64 个 Data 文件、6 个 BSA 和 ESM 56 组。复核补丁和实际主程序身份，记录帧号、读事件、到达速率与缓存状态。把本次测量变成可重复运行的测试。
- [x] **02 · A1 + A2 初扫**　写 PE 地址映射、静态 TLS、序号导入、主入口和无重定位表发现器。至少找出一个有独立证据的虚表调用与一个有上界的 switch，输出第一份覆盖与误判清单。
- [x] **03 · A3**　将入口首块试编译扩展为一个可返回的真实函数、小型调用图和浮点样例。完成 x86、Wasm O0/O2 三方差分，做分片规模试验。给出拒绝项、耗时和峰值。
- [ ] **04 · A4**　稳定分片、初始节、静态表、来源映射与双目录验证。先复核是否已有匹配的升级后游戏文件。并行开发 F0、M0 和 N0/N1，加入按页还原、限速、取消、冷热缓存与错误 200 测试。
- [x] **05 · A5**　空目录全量编译与链接，Node 实例化和入口探针。固定首个可恢复的源码快照。第一次正式评审只回答“是否从 C++ 独立构建、验证了哪些路径、剩下哪些入口”。

S1 一完成即可采 R0、准备 G0 的 SDP 测试。A1 完成即可在合成 Guest 上做 H0。若当前只做“像 ReBF2 一样直接构建”，以工作单 05 为首个终点。N2 在 B1 后测首启流量，B4 后进入 P1、N3 与 P2。完整单人、Mod 与线上发布按第 3 节继续。

[全量扫描范围的构建验收](../source-acceptance.md)与[带宽实测](../engine-stream.md)已记录。工作单 04 的源码导出已通过，文件服务、Mod 和持久缓存等并行任务尚未完成，保留未勾选状态。

### 12.2 将来脚本应该提供的命令

下列接口是实现清单，**本次只写计划，以下命令尚不可直接运行**。`pipeline.py` 只编排各独立步骤、检查前置摘要并复用未变输入，实际分析器和验证器须可单独运行。维护者导出与普通构建不得相互隐式调用。

```sh
cd "$HOME/Desktop/Code/ReOblivion"
source ../emsdk/emsdk_env.sh
export RECOMP_KIT_ROOT="$(cd ../RecompCore/vendor/recomp-kit && pwd)"
export OBLIVION_IMAGE="$HOME/Desktop/Code/retro-gaming-site/game/oblivion.img"
export OBLIVION_PROFILE="tes4-1.0.228-cb6aa2fb"

# 维护者首次安装与分析，预先建好版本锁和 Python 环境
python3 ../RecompCore/tools/install.py .
python3 tools/doctor.py maintainer
python3 tools/image/inventory.py --image "$OBLIVION_IMAGE" --profile "$OBLIVION_PROFILE"
python3 tools/pipeline.py --profile "$OBLIVION_PROFILE" --through A3
python3 tools/pipeline.py --profile "$OBLIVION_PROFILE" --through A4 --out generated/client-next
python3 tools/verify_source.py --snapshot generated/client-next/src --independent
python3 tools/build_client.py --src generated/client-next/src --out build/next
node tests/initializers.mjs build/next
node tests/source_boot.mjs build/next
python3 tools/verify_source.py --snapshot generated/client-next/src --isolated-build

# 通过 A5 并提升候选后，开发者日常只需激活 emsdk 再执行这一条
JOBS=2 ./build.sh wasm

# 运行与验收，资源参数仅在这一步传入
node tools/probe.mjs --profile vanilla --image "$OBLIVION_IMAGE"
node tools/browser.mjs --profile vanilla --scenario menu --image "$OBLIVION_IMAGE"
node tools/browser.mjs --profile vanilla --scenario sewer-exit --game-dir local/base
node tools/mods/resolve.mjs --profile lab --dry-run
node tools/browser.mjs --profile lab --scenario mod-roundtrip --game-dir local/base

# 在线版独立打包与本地模拟，均不上传
node tools/r2/pack.mjs --game-dir local/base --out build/r2 --verify
node tools/r2/export.mjs --client build/web --assets build/r2 --out build/site
node tests/r2/range.mjs --site build/site --faults
node tests/r2/pacing.mjs --site build/site --preset balanced --cache cold
node tools/perf/compare.mjs --scenario prison-to-outdoors --target-fps 60 --network-matrix
```

`local/base` 指用户自备的仅数据目录，`vanilla/lab` 是玩家配置，`tes4-1.0.228-cb6aa2fb` 是二进制版本配置。前两者可以多套共用一个 Wasm。后者变化必须重新验证翻译和初始数据。

### 12.3 每轮结束要留下的证据

```text
reports/<profile>/
  toolchain.json         实际提交、版本、编译/链接参数与环境
  inventory.json         输入摘要、PE、归档与资源统计
  coverage.json          进入点、直接边、间接站点、冲突与未归类区域
  differential.json      样例、种子、比较字段、优化级别和首个差异
  source-acceptance.md   双导出、隔离构建、初始化与可执行探针
  api-ledger.csv         原始符号、声明、实现、实际场景、错误语义
  shader-corpus.json     生成、Naga、浏览器、组合和实绘的分层结果
  scenes.json            冷暖启动、保存、重载、室外路线与失败位置
  mod-matrix.json        版本、配置、资源与记录冲突、存档兼容
  performance.json       环境、对照、帧预算、长帧归因和回退结论
  pack-audit.json        各文件组的页大小、压缩、去重、还原和增量更新
  bandwidth.json         100 ms 分桶、滑动峰值、缓存、未用预取和网络停顿
  frame-network.html     帧时间、实际到达量和读取事件的对齐曲线
  r2-release.json        发行清单、HTTPS 范围、实际边缘和回源验证
```

下一轮从报告中的第一个可复现差异开始。把失败用例、修复依据和通过结果一起留存，使后续更新输入、Core 或优化策略时能查出是哪一步发生变化。
