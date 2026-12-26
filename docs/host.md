# H0 · 第一段宿主调用

`node tests/host/entry.mjs build/web` 对全量候选执行到第三个调用前。脚本显式指定测试配置 XP SP3，5.1.2600，平台 2。这里的版本资料用来测试可控的 CRT 启动分支，未采集 Windows 原版对照。

| 导入 | 支持范围 | 返回与验证 |
|---|---|---|
| kernel32.dll!GetVersionExA | 一个指向 148 字节结构的指针，必须提供测试版本 | 逐字段写入，EAX 为 1，ESP 增加 8，续点 009641E2 |
| kernel32.dll!GetModuleHandleA | 唯一参数为 NULL | 从模块表取得 00400000，ESP 增加 8，续点 00964231 |
| kernel32.dll!HeapCreate | 此项测试在入口暂停，观察到 0、4096、0 三个实参 | 尚未消费栈帧，续点为 00967412 |

两个已实现入口都按 A1 锁定的 stdcall 一字签名检查。宿主只在返回码 2 时接管，用已校验的 `X86.r` 起点取得寄存器，偏移 32 字节为 EIP，必须等于导出的 PC。跨界或重叠的输出缓冲会报错，未支持的符号、非空模块名、其他结构版本会保持现场并返回待处理原因。后续检查点逐项启用线程错误状态与命名模块。动态引用计数与多线程调度仍待接入。

## 首个进程堆

`guestHeaps` 由宿主创建一次，使用布局里的 [0x09000000,0x20000000) 区间。句柄与分配块使用不重叠的 16 字节对齐地址，统一计量已用量及峰值。首次 HeapCreate(0,4096,0) 返回 09000000，ESP 弹出 16 字节。接下来主程序在 00970020 请求命名模块 kernel32.dll，保留现场。

`node --test tests/host/heap.test.mjs` 覆盖分配、零填充、释放、重分配、查询、堆销毁、跨堆错误、空间不足和空闲区合并。HeapCreate、HeapAlloc、HeapFree、HeapSize、HeapReAlloc、HeapDestroy 分别消费 3、3、3、3、4、1 个栈字。先支持最大长度为零的可增长堆，初始大小用于容量检查。物理内存由固定的 Wasm arena 提供。尚不模拟操作系统页面提交、堆异常模式或并发锁语义。没有证据的参数会触发诊断。

## 已绑定模块与符号

开启 `boundModules` 后只解析已有 14 个 DLL 的精确名字和已核对的导入。模块名忽略 ASCII 大小写，符号名保持大小写，序号与文本分开。模块标识占用导入区末尾 64 KiB，和初始桩分开。GetModuleHandleA 不增加引用计数。GetProcAddress 消费两个栈字，复用静态绑定地址。尚不支持读取模拟系统 DLL 的 PE 资源或动态加载新库。

实测主程序取得 kernel32.dll 句柄，随后查询 InitializeCriticalSectionAndSpinCount。返回 00C00570，与静态槽一致。程序把地址写入 00B5482C 后间接调用。测试保留了参数为 00B544E8、4000 的现场。未知符号继续停机。

## 临界区

启用 `criticalSections` 后，CRT 通过已解析的函数地址初始化 14 个临界区。第一项地址为 00B544E8，初始自旋计数 4000。脚本检查释放、递归计数、其他线程的非阻塞尝试和等待重试。发生争用时保留客体调用现场，返回拥有者线程号，尚未接入完整的唤醒调度器。真实启动随后从 00968220 调用 GetProcAddress 查询 FlsAlloc，当前测试在符号未绑定时暂停。

## 动态 TLS 与 XP 兼容分支

启用线程状态后按 32 位 XP 配置处理四个明确的 FLS 查询，返回零和 ERROR_PROC_NOT_FOUND。其他未知符号继续暂停。微软的 [FlsAlloc 支持范围](https://learn.microsoft.com/en-us/windows/win32/api/fibersapi/nf-fibersapi-flsalloc)列出的客户端起点是 Vista。真实 CRT 在 00968255 走入 TLS 分支，将三个槽指向 TlsGetValue、TlsSetValue、TlsFree，分配槽指向内部适配器 00968012。

动态索引由进程分配，按线程 TEB 存值，槽收回再分配时清零。静态 TLS 向量单独保留。[TlsGetValue](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-tlsgetvalue) 成功时清除 LastError。原子更新当前依赖同一 Worker 串行执行。双线程的值隔离由合成测试覆盖。

## 可恢复运行与现场检查

按 [补译步骤](bulk.md) 构建后运行 `node tests/host/runtime.mjs` 和 `node tools/trace.mjs`。两者默认读取 `build/refined`，也可传入另一个构建目录。前者在 GetStartupInfoA 入口主动拦截，验证 CRT 已实际创建 TLS 索引并把当前线程号写入堆中的线程数据。后者接入全部现有服务，输出最后 128 次事件、栈顶、各符号调用次数与内存统计。日志仅供本地定位，不保存进仓库。

`createRuntime` 每次接收全新的 Wasm 实例。单步限制执行的基本块数，单轮另限制宿主调用次数。耗尽任一预算均可恢复。未实现调用或等待保留栈与返回地址，服务可在就绪后重试。所有运行状态属于实例。当前仅把主线程接入此循环，尚无跨线程调度。

## 进程与环境

当前固定英文 GUI 测试配置使用 `C:\Games\Oblivion\Oblivion.exe`，没有控制台、继承流或附加参数。每次 [GetEnvironmentStringsW](https://learn.microsoft.com/en-us/windows/win32/api/processenv/nf-processenv-getenvironmentstringsw) 返回可配对释放的独立客体副本。不会透传本机环境。命令行保留至进程结束。按 [XP 的文件名截断规则](https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-getmodulefilenamea) 处理主模块，其他模块路径待接入。未连接真实 VFS 句柄，GetFileType 仅处理空或非法句柄。SetHandleCount 仅回送 CRT 的旧式请求值。

集成测试第二个检查点为 0096FD27 发起的 GetStringTypeW。此处已经检查三次标准流查询、两次宽字符转换、环境副本释放和仅余一页命令行分配。文件、目录与运行时变量修改尚待验证。

## 英文字符表

当前启动观察到 CT_CTYPE1 和 LCMapStringW 的单字符大小写路径。按 [GetStringTypeW 标志](https://learn.microsoft.com/en-us/windows/win32/api/stringapiset/nf-stringapiset-getstringtypew) 生成英文测试表，超出范围的字符或排序模式保留现场。这个实现使用宿主 Unicode 属性，未对照 XP 全表。CRT 会对 256 个字节整表转换，按 [CP1252 映射](https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/WindowsBestFit/bestfit1252.txt) 补充了 U+0191 到 83h 的近似映射和 U+039C 的缺省字符路径。未经确认的其他近似映射仍暂停。

## 动态系统导出

候选驱动单独预留 `00CE0000..00CEFFFF`，每个动态导出占一个 16 字节对齐的入口。下一段 64 KiB 仍为模块令牌。显式注册签名并按模块与精确名称查找，不改 PE 的 227 项静态绑定。未分配的动态入口暂停。解析省略后缀的 KERNEL32 时按 [GetModuleHandleA](https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-getmodulehandlea) 补全扩展名。

浮点初始化路径动态调用 [IsProcessorFeaturePresent](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-isprocessorfeaturepresent)，只确认特征 0，模型不模拟早期 Pentium 除法精度缺陷。第三个检查点验证该调用、初始化指针与回到 C 初始化表的续点 009603D7。

## 时间

`processClock` 可注入单调毫秒时钟和独立 UTC 毫秒时钟，默认分别使用 performance.now 与 Date.now。计数器频率固定为 1 MHz。GetTickCount 使用同一时间轴的毫秒低 32 位，起点为宿主性能时间原点。日期换算为 [FILETIME](https://learn.microsoft.com/en-us/windows/win32/api/minwinbase/ns-minwinbase-filetime) 的 100 ns 单位，用 BigInt 避免精度损失。测试覆盖跨日历回拨、计数器回退保护和毫秒环绕。尚未实现时区规则。

## CPU 查询

补译器把原先 68 个 RDTSC 和 2 个 CPUID 的后继指令切为独立入口。每次恢复由 Wasm 校验原 PC 和停止原因。未知 CPUID 叶仍暂停。测试 CPU 的标识为 ReOblivion86，叶 1 声明 FPU、TSC、CMOV、MMX、FXSR、SSE 与 SSE2，这是可重复的功能配置，尚未验证这些指令集的每条指令。CRT 已连续执行两个 CPU 查询并实际通过 MOVAPD 探测。

`node tests/host/cpu.mjs` 在独立实例中执行翻译后的 0074B960，检查错误恢复请求被拒、EDX:EAX 高低位正确、前置写入不重复、后续消费正确。TSC 使用与 QPC 一致的单调时钟并按名义 1 GHz 换算，精度取决于浏览器时间源。该测试使用受控对象和栈，启动流程尚未自然到达此 RDTSC。

## 异常过滤器

按 [SetUnhandledExceptionFilter](https://learn.microsoft.com/en-us/windows/win32/api/errhandlingapi/nf-errhandlingapi-setunhandledexceptionfilter) 保存进程级指针，替换时返回上一个指针。启动观察值为 0096B798。仅完成注册和恢复默认值，异常派发与实际调用仍待实现。

补译器在固定映像中核对 00960948 和 0096098C 的指令后，直接在客体内存维护 FS:[0]，不跨分派轮次持有宿主栈帧。`node tests/host/frames.mjs` 使用已有异常链和无待执行清理项的受控帧验证压栈、链头恢复及寄存器。该路径不覆盖实际抛出异常、查找处理器或非局部跳转。

## 游戏内存管理器

候选驱动的第一个 C++ 内存管理器对象位于 00AAE940。观察到 009983E0 读取常量 256 并左移 20 位，虚表槽 1 转到 004012E0，最终调用 VirtualAlloc(NULL, 256 MiB, MEM_COMMIT, PAGE_READWRITE)。旧的 64 MiB 区无法满足这个请求。当前启动在建立分配者前，将配置中宿主管理的 368 MiB 拆成低 112 MiB 进程堆与高 256 MiB 连续虚拟区。原有 64 MiB 虚拟区继续用于小块。所有分区取自同一份布局，堆起点、线程栈与 512 MiB arena 上限均不变。测试检查两区分别查询、空洞、重叠拒绝及真实返回指针 10000000。

[GlobalMemoryStatus](https://learn.microsoft.com/en-us/windows/win32/api/winbase/ns-winbase-memorystatus) 使用无交换区的客体模型，按堆占用及虚拟页的预留与提交分别计算。此分配量不代表浏览器实际常驻集。首次大块提交显式清零，仍需测量启动耗时及后续峰值。尚未采集完整路线上的内存需求，不能据此确定最终容量。

## 固定地址预留试验

查询本进程的虚拟桌面和账号后，WinMain 在 0040E061 至 0040E272 初始化 24 个池。每个池从 01000000 起每次增加 16 MiB 试探，包含一个长 32 MiB 的区域。512 MiB 版本通过窗口查询后只成功预留前三个，后续在 HeapSize 遇到无效指针 CDCDCDCD，诊断器会以非零状态退出，未关闭检查。测试大布局沿用 09000000 的进程堆起点和 10000000 的大块起点，在高地址增加虚拟空间。此测试未改动指令和原始 C++ 分片，所有对象按新头文件重新构建。

```sh
.venv/bin/python -m tools.export.arena --output generated/arena1024 --mib 1024
JOBS=4 ./build.sh wasm --source generated/arena1024 --output build/arena1024
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img node tools/trace.mjs \
  build/arena1024 generated/arena1024/initializers/initializers.json
```

1 GiB 试验在首次验证中预留了全部 24 个池。880 次不成功的指定地址试探会由程序自行重试。最后一个池起于 35000000，长度 8 MiB。合计预留 410 MiB 加 4 KiB，提交 256 MiB 加 4 KiB。这里计量 VirtualAlloc 区间，与宿主 RSS、GPU、文件缓存和下载字节分开。更大版本仅作诊断，尚未确定最终设备预算。初次运行到 0073202B 的尾调用，静态对象槽指向 007B4ED0。

## 首次配置与窗口检查点

`node tests/host/image.mjs` 使用环境变量 `REOBLIVION_IMAGE` 选择本地只读镜像。宿主按 [GetPrivateProfileIntA](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-getprivateprofileinta) 区分安装目录的配置开关与默认模板。镜像只有模板，开关缺失时返回客体参数 1。访问 [SHGetFolderPathA](https://learn.microsoft.com/en-us/windows/win32/api/shlobj_core/nf-shlobj_core-shgetfolderpatha) 后，在虚拟的玩家文档目录生成个人配置。模板由只读挂载打开，按锁定长度和 SHA-256 校验，取回前保留客体出参、栈和续点。复制按原始字节进行，不改注释与行尾。目录及六个诊断日志位置均限制在当前实例。没有调用本机文件删除、写入或窗口搜索。

检查点在 FindWindowA 之前，检查 CRT 返回地址、主模块、显示参数、六次诊断日志清理、两个目录查询及单次模板复制。独立诊断命令 `node tools/trace.mjs` 使用同一环境变量。不设镜像时等待模板挂载。挂载后使用[窗口查询](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-findwindowa)和[账号查询](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-getusernamea)的隔离测试实现，可继续执行内存池初始化。当前虚拟桌面初始为空，玩家名为 Player。

信号量支持未命名创建、计数释放、前值写回、立即等待、超时、关闭和保留调用现场的重试。单线程串行主循环尚不能自行运行负责释放信号量的另一个线程。

对 1 GiB 试验使用独立证据文件 `post-window.json`。核对取指针函数、静态对象、虚表、尾跳转和槽 0 的实际目标后，再沿直接边补译。首次增加 4 个入口，只有一个分片需要重写。命令如下。

```sh
.venv/bin/python -m tools.export.refine --post-window --source generated/arena1024 --output generated/post
JOBS=4 ./build.sh wasm --source generated/post --output build/post --cache build/obj-cache
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img node tools/trace.mjs \
  build/post generated/post/initializers/initializers.json
```

## 读取第一个真实归档

最初到达本节检查点的 `post` 在 1 GiB 试验布局上补译 739 个入口，共 278,364 个。该布局使用固定的 Wasm 线性内存，下载量和常驻物理内存需分别测量。512 MiB 候选仍用于复测首次窗口查询。补译工具变更后已重新导出三个派生快照，并逐项比对生成文件。清单中的生成器及父清单摘要会更新，较早的独立编译报告保留当时的清单摘要。

完成上面的构建后，在仓库根目录运行以下回归。前两条均从真实入口进入。最后一条用于定位检查点以后的首个缺口。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node tests/host/post.mjs --vanilla
node tests/host/post.mjs
node tools/trace.mjs build/post generated/post/initializers/initializers.json --master
```

1. 在 00402323 记录 24 个池成功预留。记录到 305 次整数配置查询和 277 次字符串配置查询。安装注册表键在本实例中打开和关闭一次。未找到 ArchiveInvalidation.txt。
2. 原版试验保留缺失的 Plugins.txt。第二种试验将[经过预检的主文件列表](mod-preview.md)提供给客体，游戏通过 ReadFile 实际读到 14 字节。两种配置均先在游戏根目录查找归档，再访问 Data 下的 Oblivion - Meshes.bsa。
3. 在 0042D1A9 经成员指针调用 0042EB50，逻辑读取 36 字节。CRT 在 0096F542 读入 256 KiB。宿主按序取两段 128 KiB，在同一线程按原参数重试后才提交客体缓冲、读取长度和文件游标。模拟第二段短读，验证失败后可从原位置重试。仅覆盖当前同步只读打开模式，待提交的数据共用 16 MiB 暂存预算，超限会保留现场。
4. 游戏检查 BSA 签名和版本，按 524 条目录记录申请空间。回归在 0042D211 检查 EBX 和分配结果。Node 启用主文件列表连续三次通过，Chrome Worker 使用同一个验证函数。[网络实测](browser-assets.md)单列压缩页与索引。
5. 现已核对 0042D211 和 0042D3A6 传入的构造函数 0042A4E0，以及 004010A2 的间接调用。测试覆盖 0、1、2、524 和 4096 个元素，检查哈希字段、数组两端、保存的寄存器和返回栈。

本地 Node 诊断按镜像锁定的文件名、长度、FAT 时间及挂载时文件身份解析区间。INI 另核对 SHA-256。独立的 Node 区间诊断未重算整个 ESM 和 BSA 的摘要。浏览器验收在打包时对选中文件核对完整摘要，读取时再核对索引与页摘要。

## H1 首次设备调用

H1 报告所用的 `post` 在 1 GiB 布局上增加 808 个入口，合计 278,433 个入口、211 个 C++ 分片。沿用上文的导出和构建命令。如果保留了早期快照，先将旧的 `generated/post` 与 `build/post` 归档到不同位置，避免覆盖。

在仓库根目录运行以下命令。浏览器使用[分块启动验证](browser-assets.md)的依赖。独立运行 Node 时可以省略 `--browser-report`。验证本地新版本时，先重新生成同一 Wasm 的浏览器报告。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node tests/host/archive_array.mjs
node tests/host/window_class.mjs
node tests/host/callbacks.mjs
node tests/host/load_icon.mjs --window
.venv/bin/python -m tools.accept_winmain --packed --window --report \
  --image "$REOBLIVION_IMAGE" --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
.venv/bin/python -m tools.accept_startup --image "$REOBLIVION_IMAGE" \
  --browser-report reports/tes4-1.0.228-cb6aa2fb/window-streamed.json
```

[独立进程结果](../reports/tes4-1.0.228-cb6aa2fb/first-device.json)记录三次带主文件列表的冷启动。每次都从新进程编译和实例化 Wasm。另一次不提供 Plugins.txt，核对相同设备调用和线程现场。脚本检查浏览器报告与 Node 使用同一份 Wasm，对比检查点、I/O 等待、回调次数和窗口尺寸。两端共用的验证器还检查入口参数和返回栈。未做同版 Windows 原机对照。

| 阶段 | 已核对的行为 |
|---|---|
| 归档 | 六个 BSA 的版本、目录数和条目数匹配 S1。游戏依次要求连续的目录前缀，共 6,316,032 字节。模板和归档共挂起 19 次。每次恢复前核对 PC、ESP 和参数。 |
| 元数据 | 六次 FindFirstFileA 与 FindClose 配对。目录视图与读句柄使用同一个挂载。FAT 修改时间按 UTC 解释，插件预览可覆盖虚拟修改时间。尚未实现完整的 DOS 通配符、短文件名和系统时区规则。 |
| 类注册 | 从已映射的 PE 资源表解析组 101 和对应的 32×32 图标。在 0040E34F 写入窗口过程 00405B00，经 RegisterClassA 注册。使用 96 dpi 测试边框参数，326×264 外框对应 320×240 客户区。 |
| 窗口消息 | CreateWindowExA 发起七次同步回调，依次为 WM_GETMINMAXINFO、WM_NCCREATE、WM_NCCALCSIZE、WM_CREATE、WM_SHOWWINDOW、WM_SIZE、WM_MOVE。每次执行原版窗口过程和导入的 DefWindowProcA。只实现启动所需消息和虚拟桌面状态。 |
| 线程 | 观察到 DuplicateHandle 传入空的源进程句柄，按失败处理。仅消费格式匹配的 MSVC 调试器线程命名通知，记录线程名 Main。其他异常保留现场。 |
| 设备 | 最初未实现的入口是 dinput8.dll 的 DirectInput8Create，来源块 006A1E30，返回地址 00403D2C，ESP 为 051FF6B4，版本 0x0800，接口为 IDirectInput8A。窗口对象仍在构造中，核对从实例字段读取的 HWND。 |

同步回调把挂起的导入帧和完整 CPU 状态保存在宿主，实参和临时结构放在客体栈上。普通执行循环处理回调内的导入和预算让出。返回时检查非易失寄存器、调用栈、方向标志和 SEH 链，再恢复调用者。嵌套测试还注入一次原调用帧损坏，确认无法继续提交。

`tools/trace.mjs` 不设置设备检查点，报告首个实际停点、构建及 ABI 摘要、初始化时间、最近 128 个宿主与执行事件、线程、栈窗口与读取量。这个事件历史不包含每条纯客体基本块。跟踪信息留在本机。后续的 [COM、键鼠、音频和显卡初始化](devices.md)有单独的可复现检查点。

接口参考包括 [Win32 文件查询结构](https://learn.microsoft.com/en-us/windows/win32/api/minwinbase/ns-minwinbase-win32_find_dataa)、[窗口创建](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-createwindowexa)、[句柄复制](https://learn.microsoft.com/en-us/windows/win32/api/handleapi/nf-handleapi-duplicatehandle)和 [MSVC 线程命名约定](https://learn.microsoft.com/en-us/visualstudio/debugger/how-to-set-a-thread-name-in-native-code?view=vs-2022)。

## D3D9 图形数据与 1 GiB 地址空间

在 1 GiB 构建中，普通堆从 0x09000000 到 0x10000000（右端不含），容量为 112 MiB。此前纹理和缓冲区的 CPU 后备存储都走普通堆。[失败跟踪](../reports/tes4-1.0.228-cb6aa2fb/texture-pressure-local-trace.json)保留了最后 32 条失败或读回事件。前 31 条创建失败，最后一次失败的是 32×32、6 层的 BGRA 受管纹理，返回 0x8876017C。目标 DXT5 系统内存纹理创建成功，但 NiDX9SourceTextureData 的 0069D5C0 读取偏移 0x50 时源指针为零。

现在 1 GiB 及更大的构建将至少 64 KiB 的 D3D9 锁定存储优先放在大块虚拟内存区，从高地址向下查找，按 64 KiB 对齐，按 4 KiB 页面计费。较小的分配和高地址没有足够连续空间时仍使用普通堆。VirtualAlloc 从低地址查找，共用同一张所有权表。VirtualQuery 可以看到这些页，客体不能用 VirtualFree、VirtualProtect 或重复提交改变其所有权。宿主释放时比对原预留标识，防止过期句柄释放复用后的地址。没有扩大 Wasm 内存或预载游戏资源。

同一 Wasm 的[第一次运行](../reports/tes4-1.0.228-cb6aa2fb/texture-reserve-local-trace.json)和[第二次运行](../reports/tes4-1.0.228-cb6aa2fb/texture-repeat-local-trace.json)均记录 3 次复制和零次纹理创建错误。到达碰撞接触对象释放处时，纹理 CPU 存储为 164,380,980 B，普通堆峰值均低于 6 MiB。这些计数不代表浏览器总内存。大块图形预留与游戏共用有限空间，长时间运行时仍可能耗尽或碎片化。[Chrome WebGPU](../reports/tes4-1.0.228-cb6aa2fb/texture-reserve-streamed.json)验证了新游戏前 16 次加载呈现，尚未覆盖模拟加载的全部路径。
