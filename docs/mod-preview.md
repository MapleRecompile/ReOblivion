# 只读资源覆盖与插件预检

## 试玩时选择本地 Mod

启动本机试玩服务后，通过「Mod 管理」打开 `/?mods=1`。原来的普通试玩入口及其诊断存档保持独立。管理页不预先加载 Wasm，启动游戏前需完成以下步骤。

1. 每次用「添加目录」选择一个已解压的包。展开文件清单检查内容。目录默认停用，遇到未知或危险文件时会显示阻止启用的原因。若直接选择原版模式，跳过导入。
2. 勾选要使用的包。左栏越靠下，资源优先级越高。右栏对可见 ESP、ESM 默认选中，可另行取消或排序。基础主文件固定。同名插件只显示当前胜出的那份。两组箭头互不影响。
3. 使用默认的 `lab` 存档配置或填写另一个简短的英文标识。没有启用的包时使用独立的 `vanilla`。点击「预检配置」，检查依赖顺序、冲突提供者和存档空间。预检失败后可改动选择并重试。
4. 点击「启动游戏」。Worker 重新检查文件、相对路径、插件头和配置指纹，匹配后才使用该配置的存档。资料只在本机浏览器中传递。为避免文件替换带来的错误，预检与 Worker 启动各读一次启用包的内容，两次均按 64 KiB 分块。配置页再次预检会复用同一选择的已校验层。
5. 切换时重新打开管理页并选择目录。重新加载页面需再选择本地文件。再次使用同一存档须保持包名称、文件内容和时间、两种顺序以及配置名一致。界面显示存档指纹的前 12 位，数据库使用完整摘要。更换配置不会删除之前的存档。清空选择仅清除当前页面的待启动列表。

前端入口见 [manager.mjs](../web/mods/manager.mjs)，Worker 交接见 [launch.mjs](../web/mods/launch.mjs)。浏览器复制 File 时可能丢弃相对路径，因此交接数据额外携带原路径并核对文件名。选择项只在同一会话内校验，包内容不写入 IndexedDB。

## 导出配置和恢复原存档

1. 预检通过后点「导出配置」，在本机保留下载的 JSON 和对应版本的解压目录。可以分别保存多个版本。未启用的包和插件、游戏文件、存档内容、目录授权和绝对路径都不会写入 JSON。目录名和启用的插件名是明文。页面不会自动上传配置或保留历史。
2. 下次打开管理页点「导入配置」。有效配置会替换当前选择，请先导出想保留的版本。读取或校验失败将保留当前选择。导入原版配置可以直接预检。
3. 每个包都有独立的「选择目录」按钮。按包 ID 和目录名逐项选择，即使多个目录都叫 Data，也可按任意顺序选择。缺少目录或有被阻止的包时无法预检。全部选齐后恢复包优先级和已启用插件的请求顺序。新增的插件默认关闭。要调整恢复后的配置，可以直接编辑。开始编辑后如需重新匹配原目录，请重新导入 JSON。
4. 再次预检。完整指纹相同时可进入原存档空间。如果目录名、文件内容、时间或启用顺序变化，按提示检查包差异及停用的插件。依赖不满足时必须先解决依赖问题。若决定保留新配置，勾选「我已核对变化，同意使用独立存档」后再启动。可导出新的 JSON 备查。要回退时重新导入旧 JSON，选择对应的旧文件。浏览器存档需要在原来的浏览器配置和同一站点下仍然存在。

[本地配置格式](../web/mods/config.mjs) 为 `reoblivion-mod-selection-v1`，上限 1 MiB、1,024 个包、含基础主文件在内的 255 个启用插件。记录游戏版本、配置名、按优先级排列的包 ID、目录名及包摘要、原版清单摘要、插件请求顺序和预检指纹。导入只恢复选择意图，所有指纹均由本机重新计算并在 Worker 内复核。导入值不能指定存档数据库、原生插件、外部地址或任意文件读取路径。JSON 不含完整的运行锁或包备份，无法还原已丢失的旧文件。

## 用外部存档核对插件

在 `/?mods=1` 点击「检查存档依赖」，选择本地经典版 `.ess` 或 `.bak`。可先选存档，再按提示添加或启用资源包。页面列出存档中的插件顺序，区分缺少目录、资源包未启用和插件已停用，并指出额外插件及共有插件的顺序变化。只增删文件不会被误报为顺序反转。

1. 依赖插件都已在启用包中可见时，可点击「按存档勾选并排序」。此操作启用存档列出的插件、停用其余插件，保留原资源包顺序和配置名。停用插件不会停用同包的松散资源。若想保留当前配置，请先预检并导出。
2. 重新点击「预检配置」。对照结果从勾选顺序切换为考虑主文件和依赖之后的生效顺序。若仍有差异，请检查插件版本和包优先级。插件同名同序也无法确认内容、脚本和资源兼容。需要恢复原存档空间时，仍需原配置的完整指纹。
3. 「清除对照」只移除存档插件列表，不撤销已应用的手动调整。「清空选择」同时清除配置与对照。外部文件不会导入、上传、写入浏览器存档、传给游戏 Worker 或改写 FormID，检查失败不影响原有选择。启动按钮只启动当前隔离配置，不会载入外部文件。

[读取器](../web/mods/save.mjs)仅支持已核对的 TES4SAVEGAME 0.125 格式、ASCII 插件文件名及排在首位的 Oblivion.esm。读取最多 592 字节的头部，根据角色和地点长度校验截图边界，再跳至插件计数和最长 65,280 字节的名称窗口。仅读取有界片段，不校验整份存档。用本机 `01c96ad2` 路线的 8 个检查点只读检查当前与上一代记录共 32 条，均识别出 `Oblivion.esm → Check.esp`。Node 模拟界面用一条真实记录验证了添加目录、按存档关闭额外插件、重新预检。实际读入外部存档不在此检查范围内。

```sh
node --test tests/vfs/mod_save.mjs tests/vfs/mod_launch.mjs
```

[Chrome 159 验收记录](../reports/tes4-1.0.228-cb6aa2fb/mod-manager-balanced-recovery-io3-local.json)使用合成存档头和三个自制 ESP。先检查缺少插件、相对顺序不同、额外启用和插件停用四种提示，应用后确认旧指纹清空、启动和导出暂时禁用。重新预检后按 `Oblivion.esm → Second.esp → Sample.esp` 生效。随后导出配置，验证包时间变化会阻止直接启动，恢复原目录后指纹不变。隔离的游戏 Worker 核对插件顺序、存档空间并提交首帧，同时显示平衡档空闲加速和三页读取窗口。本项未检验角色进度或插件在场景内的效果。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img \
  .venv/bin/python -m tools.accept_mod_play \
    --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
    --pace balanced-recovery --io-window --report
```

## 只读挂载和插件预检

在仓库根目录运行 `REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img node --test tests/vfs/*.mjs tests/r2/assets.mjs`。实测仅需原版主文件的 764 字节 TES4 头即可读取 master 标志、HEDR 0.8 和空 MAST 列表。远程包按 64 KiB 页取数。枚举外层资源目录只需加载目录索引。

```js
import { mountReadOnly } from './web/vfs/readonly.mjs';
import { previewPlugins } from './web/vfs/plugins.mjs';

const view = mountReadOnly([
  { id: 'base', source: original },
  { id: 'textures', source: verifiedMod }
], 1);
const conflicts = view.list('Data/Textures', '*.dds').filter(f => f.providers.length > 1);
const preview = await previewPlugins(view, ['Oblivion.esm', 'Example.esp']);
```

示例中的 original 可以是 openAssets 返回的资源读取器。verifiedMod 代表已检查的独立只读来源，必须有 files 清单和异步 readAt(path,offset,length)。相对路径以 Data 开头。按从低到高的优先级挂载，stat、list、open 共用同一份最终视图。新配置创建新代次，已打开的句柄继续使用旧提供者。复制句柄共享读游标，readAt 不改变游标。只读层不负责下载或解包压缩档，不能直接挂载未经检查的用户文件。盘符和当前目录解析、共享写入、独立存档服务及 BSA 内部路径覆盖均不由这个只读层提供。

插件预检要求显式启用基础主文件。对最终可见的插件检查标记、长度、主文件标志、HEDR 与成对的 MAST/DATA。保留原始 MAST 顺序，依赖优先，其次按主文件分组和用户顺序生成稳定预览。遇到扩展名冲突、未知版本、超长记录、压缩头或依赖缺口即停止。每项附虚拟时间，未改动原文件、FormID 或存档。当前按 Windows-1252 解码，HEDR 暂接受 0.8 和 1.0，版本兼容性与真实时间戳加载规则仍待原版对照。

## 导入和导出 Plugins.txt

在 `/?mods=1` 先添加已解压的资源包，明确勾选要使用的包，再点击「导入 Plugins.txt」。可以使用其他文件名的纯文本清单。每行只写一个插件名，按希望载入的次序排列。例如

```text
# 本机测试
Oblivion.esm
Second.esp
Sample.esp
```

1. 「待应用」预览显示清单顺序以及将启用、停用的可见插件。清单重名时列出行号，缺失的文件和仅存在于停用包中的插件分开显示。先处理问题，再应用完整清单。多个启用包有同名插件时先核对包顺序及生效版本，确认后才能应用。选择「取消导入」会放弃文本，不改变现有选择。
2. 「应用清单」只调整可见的插件，未列出的插件会停用。资源包优先级、松散资源和配置名保持原样。请重新预检。若主文件分组或依赖关系改变顺序，核对请求顺序和实际生效顺序后才可启动。已恢复 JSON 配置且指纹变化时，还要另行确认使用隔离存档。
3. 预检成功后「导出生效清单」下载包含基础主文件的 ASCII 文件，以 CRLF 结行，内容与宿主提供给游戏的虚拟列表一致。它不包含资源包顺序、内容摘要、存档或停用项。希望回到原存档时，请同时保留原 JSON 和对应的包。即使两份清单的生效顺序相同，请求顺序不同也可能得到不同指纹。

[清单解析](../web/mods/plugin_list.mjs)接受不超过 128 KiB 的 UTF-8 文本，可带 BOM，支持 LF、CRLF、空行及以 `#` 或 `;` 开头的整行注释。插件名须为可见 ASCII 字符，保留中间空格，忽略大小写。省略原版主文件时会在预览顶部补入，若显式列出则必须排在首位。含基础主文件最多 255 项。空清单、重复名称、路径、星号、前后空白、其他插件格式和无效编码均不能应用。仅希望启用原版主文件时可写单行 `Oblivion.esm`。文件只在页面本地读取，不会覆盖已有文件。

上方的 [Chrome 验收](../reports/tes4-1.0.228-cb6aa2fb/mod-manager-balanced-recovery-io3-local.json)还使用本机合成文本检查不完整清单无法部分应用、取消导入保留预检结果、移除 Second.esp 时需要确认独立存档。再次导入带 BOM、包含注释、文件名大小写不同且省略基础主文件的列表后，重新预检恢复原指纹。逐字节校验下载的三行文件及结尾 CRLF，再启动真实 Worker 至游戏首帧。验收在本地拦截下载内容，没有覆盖磁盘文件。

## 在宿主中提供 Plugins.txt

把 `{mount:view, pluginPlan:preview}` 作为 `createRuntime` 的 profile。文件服务在虚拟 Local Settings 下提供只读列表，使用 ASCII 文件名和 CRLF 行尾。未传预览时保留文件缺失语义。列表在启动时固定，核对代次、提供层、主文件、重复项和依赖顺序。不会写入本机目录。含空格前缀、注释前缀和非 ASCII 的名字暂不进入列表。

## 原版插件扫描

[Chrome Worker 验收记录](../reports/tes4-1.0.228-cb6aa2fb/plugin-streamed.json)使用 1.0.228 和 332,669 个基本块的构建。它经过[物理世界初始化](renderer.md#物理世界与网格)，在原版第二次打开插件列表并读到文件尾时停止。没有写入本机游戏目录。

```sh
node tests/host/input.mjs --plugin --bc
node tests/host/input.mjs --plugin
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --plugin
```

- `imageProfile` 与 `streamedClient` 现在都接受可选的 `layers` 数组。基础层始终排在首位，后续层复用相同的挂载约束。更换配置时创建新挂载并重新预检。
- [测试插件](../tests/host/test_plugin.mjs)为 71 B 的 Check.esp，只有 TES4 文件头和 HEDR、MAST、DATA 子记录。它声明依赖 Oblivion.esm。预检故意先传入插件再传入主文件，生成的列表应为主文件在前。
- 游戏先查找 `Data\*.esm`，从 Oblivion.esm 读 8,192 + 4,096 B 并核对摘要。再查找 `Data\*.esp`，用同一只读文件服务两次读到完整的 Check.esp。随后按原版带 `.\` 的路径重新打开 Plugins.txt，读取 25 B，逐字节核对两行文件名及 CRLF 后确认 EOF。
- 这次证明了原版可以发现并读取合成 ESP 和有序列表。后续[记录覆盖检查](#esp-记录覆盖)使用带记录的独立测试版本。

## 主文件全局变量

[Chrome Worker 实测](../reports/tes4-1.0.228-cb6aa2fb/forms-streamed.json)基于 333,501 个基本块的构建。`--forms` 包含 `--motion`、原版插件扫描和本地只读 Check.esp，继续运行到第一条 CLAS 记录的分派入口 00448D0A。

```sh
node tests/host/input.mjs --forms --bc
node tests/host/input.mjs --forms --graphics
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --forms
```

1. 原版用裸文件名查询依赖。工作目录根下没有 Oblivion.esm 时，FindFirstFileA 返回文件不存在。随后由游戏拼接 Data 路径。宿主不会把裸文件名重定向到 Data。原版也会对自身的路径缓冲区调用 lstrcpyA，宿主确认终止符后返回原指针，部分重叠仍会停止。
2. 预检和插件扫描已覆盖主文件前 12,288 B。原版记录加载器从偏移 10,240 开始连续执行三次 10,240 B 的读取。检查器只采集异步操作完成后交付给游戏的字节，核对整段摘要。累计读取 43,008 B，扣除 2,048 B 重叠后覆盖前 40,960 B，仍在同一张 64 KiB 缓存页内。
3. [独立解码器](../tests/host/form_records.mjs)从捕获结果中取主文件区间 [28,041, 31,954)，核对 GRUP 边界和 GLOB 子记录。以 FormID 为键逐条对照游戏数据管理器 +0x74 的链表，检查 EDID、FNAM 和 FLTV 的原始位模式，拒绝重复、遗漏或循环。
4. 66 条记录全部匹配。其中 60 条经过 00448DED 新增路径，名单中还有 GameYear、GameMonth、GameDay、GameHour、GameDaysPassed 和 TimeScale 六个时间变量。首条 CLAS 的 FormID 为 0xCF06。

该检查只覆盖锁定主文件中的首个未压缩 GLOB 组。对照结果用于下方的 ESP 验收。

## 主文件深入加载诊断

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img \
  node tools/trace.mjs build/post generated/post/initializers/initializers.json --trace-forms
```

该模式在本地镜像上挂载同一份 Check.esp，启用 BC、D9WG 着色器翻译、模拟显示和片头不可用诊断。上限为 45,000 个执行片段，每次调用最多 65,536 个基本块，在第 180 次 Present 请求时停止。运行时也可能更早遇到未映射入口或尚未支持的宿主调用。模拟呈现次数不能用作帧率或菜单可见性证据。

- `readStats["Data/Oblivion.esm"]` 统计镜像源实际返回的数据，含预检和重读。`bytes` 是累计字节，`end` 是到达过的最大文件偏移加一。超过 65,535 的整数在跟踪 JSON 中以十六进制表示。
- `pages64KiB` 是全部读区间触及的不同逻辑页数。跳跃读取会使 `end` 远大于累计字节。该统计不含包压缩、HTTP 头或缓存淘汰后的重复传输。实际分块流量仍需用 [Chrome 打包验收](browser-assets.md)测量。
- 记录加载阶段已识别 TESRegionData 的 Weather、Map、Landscape、Grass、Sound 五个派生类。按 MSVC RTTI、类型号 3 至 7 和共享头部读取方法验证 43 个不同方法入口。该阶段不测试声音播放。

[本地镜像跟踪结果](../reports/tes4-1.0.228-cb6aa2fb/forms-local-trace.json)对应 344,238 个基本块的构建。本次记录到 101 次模拟 Present，停止后核对到 [HUD 的 13 个控件](renderer.md#hud-控件绑定)。原版在 00692FED 请求创建 DirectShow FilterGraph，跟踪停在 `ole32.dll!CoCreateInstance`。模拟呈现次数受加载耗时影响。主文件返回 2,827 次读取，共 28,701,293 B，单次最大 59,904 B。最远读至第 247,386,351 字节，即文件末尾。访问了 722 个不同页，按每页 64 KiB 估算，若每页只取一次，未压缩覆盖量上限为 45.125 MiB。该上限只计算主文件，不含其他资源、Wasm 或索引。抵达文件末尾不能证明所有记录都已解析，也不能证明插件覆盖已经生效。

### 主菜单对象检查

在上述命令末尾追加 `--unregistered-graph` 可复现[主菜单跟踪](../reports/tes4-1.0.228-cb6aa2fb/menu-local-trace.json)。只有这条诊断路径会对已核对的 FilterGraph 类和 IGraphBuilder 接口返回 `REGDB_E_CLASSNOTREG` 并清空输出指针。其他 COM 激活仍保留诊断。原版走自身失败分支，随后查询模块版本和隔离用户目录下的 `Saves\*.ess`。该目录为空，尚未接入存档持久化。

这次运行使用 351,379 个基本块的构建。停止后识别到一个 MainMenu（1044），七个不同控件的编号为 2 至 8。它们沿父链回到同一个 TileMenu，根节点反向引用该菜单。HUDMainMenu（1004）的 13 个控件仍在。模拟显示累计收到 141 次 Present、4,151 次索引绘制，其中 96 次启用裁剪。计数覆盖整个启动过程。`frames.menu` 记录首次请求 FilterGraph 后最多 12 次呈现，每行依次为累计呈现次数、本帧索引绘制数和累计颜色清除次数。第 102 次呈现只有清屏，随后记录的 11 帧各含 19 次绘制。

上述历史构建已编译菜单更新入口 005996F0，在 0070F73C 读取 39 个类型的 NiStream 时停在 bhkConvexVerticesShape 工厂 007998F0。后续已恢复该工厂及 bhkSimpleShapePhantom、bhkSPCollisionObject、NiPSysCylinderEmitter，并补齐后续动画流的路径插值、粒子控制器绑定及布尔混合分派。

在同一命令追加 `--unregistered-graph --menu-run` 可复现[连续菜单跟踪](../reports/tes4-1.0.228-cb6aa2fb/menu-run-local.json)。本次 351,792 个基本块的构建在第 103 至 222 次模拟呈现累计完成 2,280 次绘制，停在第 120 个菜单帧的 Present。此路径仍使用仅有文件头的测试 ESP。带实体记录的 ESP 和画面检查见 [Chrome 连续 120 帧](renderer.md#连续-120-帧)。

## ESP 记录覆盖

[Chrome 打包结果](../reports/tes4-1.0.228-cb6aa2fb/override-streamed.json)使用与首次 FilterGraph 请求跟踪相同的 344,238 个基本块构建，验收在 ESP 覆盖成功时结束，未继续到 HUD 阶段。该测试沿用 `--forms` 的主文件检查并继续执行。启用 `--override` 时，[测试插件](../tests/host/test_plugin.mjs)生成 202 B 的内存文件。没有修改磁盘上的游戏、插件列表或存档。

```sh
node tests/host/input.mjs --override --bc
node tests/host/input.mjs --override --graphics
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" --chrome "$chrome" --packed --override
```

| FormID | EDID | 主文件状态 | 应用 Check.esp 后 |
|---|---|---|---|
| 0x00014D24 | HasGrace | 0 | 7 |
| 0x01000800 | ReOblivionProbe | 不存在 | 123 |

测试先逐项检查主文件产生的 66 个全局变量。接着让原版加载器处理 ESP，在链表头变化后，分别解码两个来源并按 FormID 合并预期值，遍历核对游戏内全部 67 个对象。校验涵盖未改动的 65 条记录。检查器没有写入运行时变量或伪造回调返回值。带实体记录的 ESP 在读取 Plugins.txt 到末尾前完整读取一次，只有文件头的版本在对应阶段读取两次。

本地源和 Chrome 都核对[主文件页集合](../profiles/tes4-1.0.228-cb6aa2fb/override-pages.json)。数组中的每一对数字表示从起始页到结束页之前的连续区间。页大小为 65,536 B。这个列表只参与验收，运行时依然由游戏读取驱动，浏览器逐段核对压缩包索引与请求偏移。

该 Chrome 测试仅验证单个只读 ESP 新增和覆盖 GLOB。松散资源替换和两个 ESP 的冲突见下文 M1、M2 的本机运行时测试。真实第三方插件、存档迁移和 OBSE 仍需单独验证。

## M0 已解压的本地 Mod 目录

[目录扫描模块](../web/vfs/mod_directory.mjs)接收浏览器 `<input type="file" webkitdirectory multiple>` 的一次选择。可以选择包含 `Data/` 的包目录、直接以 `Textures/`、`Meshes/` 等为首层的包目录，或 `Data` 目录本身。按包分次选择，保留同一 JS 环境中的扫描结果。扫描只看元数据，完整报告中的 `issues` 列出阻止启用的项目，`ignored` 列出忽略的顶层说明文件。报告没有 File 内容，序列化后无法用作启用凭据。

```js
import {scanModDirectory, verifyModDirectory} from './web/vfs/mod_directory.mjs';

const report = scanModDirectory('red-sign', input.files);
if (!report.ready) throw Error(JSON.stringify(report.issues));
const red = await verifyModDirectory(report, {createHash, signal});
```

`createHash` 与 [R2 引擎加载器](../web/r2/engine.mjs)使用相同的增量 SHA-256 接口，返回有 `update(bytes)` 和 `digest('hex')` 的对象。浏览器适配示例见 [packed-worker](../tests/host/packed-worker.mjs)，Node 可用 `() => createHash('sha256')` 包装 `node:crypto`。用户确认启用时再逐文件按 64 KiB 分块读取选中的本地 Mod 并计算摘要，支持 AbortSignal。内容保持在浏览器 File 快照中，不会复制到服务器。运行期只读请求允许单次最多 1 MiB，兼容插件头上限，内部每次 File.slice 至多 64 KiB。原始最后修改时间写入清单，向 XP 枚举文件时提供两秒精度的 FAT 时间。

第一版只允许清单内的 ESP、ESM、BSA、DDS、NIF、KF、KFM、EGM、TRI、菜单 XML、字体和声音类型及路径。默认上限为 65,536 个条目、8 GiB 总大小，单文件不超过 4 GiB 减 1 字节。路径按现有 XP 适配器的可枚举 ASCII 范围检查。重复路径、文件与目录同名、OBSE、安装器、本机代码、未知文件、存档或基础主文件和基础 BSA 替换都会阻止整包启用。浏览器 FileList 无法证明磁盘上没有符号链接，模块仅消费用户已选的文件快照，不遍历磁盘或跟随链接。扫描结果不能证明普通脚本和归档内部内容兼容。BSA 仅作为只读文件提供，不强制注册或解包。暂不含 ZIP 导入及包的跨会话持久化。

## M0 包顺序、插件顺序和存档隔离

[配置解析器](../web/vfs/mod_profile.mjs)接受已校验的基础资源源 `base` 和上一步生成的只读层。基础源需提供带文件 SHA-256 的安装清单和 `readAt`，可以传入试玩的 `assets(files)` 或 R2 的 `openAssets` 返回值。不会为生成锁而重新读取原版 BSA。

```js
import {previewModLayers, resolveModProfile} from './web/vfs/mod_profile.mjs';
import {openSaveStore} from './web/vfs/save_store.mjs';

const installed = [red, blue];
const profile = {
  id: 'lab',
  packagesLowToHigh: ['red-sign', 'blue-sign'],
  pluginsEarlyToLate: ['BlueName.esp', 'RedName.esp', 'Oblivion.esm']
};
const generation = 2;
const preview = previewModLayers({
  base, installed, generation, packagesLowToHigh: profile.packagesLowToHigh
});
const resolved = await resolveModProfile({base, installed, profile, generation});
const {mount, pluginPlan, lock, saveKey, saveContext} = resolved;
const db = await openSaveStore(saveKey, saveContext);
```

预览的 `conflicts` 逐路径列出从低到高的候选提供者和最终赢家。即使插件依赖有缺口，仍可从 `preview.plugins` 找到未启用或被同名文件遮蔽的候选。选择插件时必须显式包含 Oblivion.esm。激活阶段会对可见插件做头部和依赖检查。用 `lock.ordered` 查看实际预览顺序、用户请求下标、来源、文件摘要、依赖和虚拟时间。它不证明游戏已载入对应记录或在 BSA 查找时采用了松散文件。原版模板 `id: 'vanilla'` 只接受空包和唯一的基础主文件。暂只支持 1.0.228、`archivePolicy: 'unmodified'` 和禁用原生插件。

每次调用新建挂载，代次由调用方递增。包内容清单按小写路径排序，每 128 个条目计算一组 SHA-256，再对有序的组摘要计算包摘要。锁指纹由固定顺序的配置字段、有序包名与摘要、解析后的插件记录生成，包含文件原名、大小、修改时间和内容校验信息。挂载代次不影响指纹。相同输入即使枚举顺序不同也能返回同一存档上下文。内容、优先级、插件请求顺序或配置标识改变时另开存档空间。旧锁和文件仍在时可重新解析旧配置打开原存档。运行时传入 `{mount, pluginPlan, saves: db.saves}`，关闭会话时调用 `db.close()`。未实现旧存档迁移及原子持久化包历史。

`REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img node --test tests/vfs/mod_*.mjs` 覆盖同名冲突、两类顺序独立变更、回退、缺依赖、循环、损坏插件、同大小内容替换、旧档隔离和原版主文件预检。真实镜像用例仅从主文件读取 20 + 744 字节。

## M1 松散文件与 BSA 冲突

### 本地验证范围

本节只验证 1.0.228 英文版、原版归档策略和下列路径。1.2.0416 尚待复核。试玩挂载只读目录后，包顺序决定 VFS 中可见的松散文件。即使只有一个松散文件，游戏仍会在它和 BSA 之间自行选择。

[诊断器](../web/vfs/mod_resources.mjs)只扫描显式传入的 BSA 103。使用已解析配置的挂载，在创建运行时前执行以下调用。将 `audit.mount` 和原来的 `pluginPlan` 一起传给运行时。在观察阶段结束后调用 `audit.snapshot()`。

```js
import {auditModResources} from './web/vfs/mod_resources.mjs';
const audit = await auditModResources(resolved.mount, {
  paths: ['Data/Menus/Options/Main_Menu.xml', 'Data/Music/Special/tes4title.mp3'],
  archives: ['Data/Oblivion - Misc.bsa'],
  signal
});
```

- `indexes` 给出每个档案的提供者、FAT 时间、索引字节数和记录数。只读取命名目录和文件表，每次最多 64 KiB，扫描后仅保留所选项。传入的档案次序仅用于报告，不注册归档或调整游戏搜索优先级。空档案列表不会扫描。取消在读取之间检查，失败时关闭档案句柄。
- `resources[].loose` 显示可见松散文件和各层提供者，`members` 列出同路径归档成员及存储区间。每次可选 1 至 2,048 个路径，最多 32 个档案，总索引上限 16 MiB。每个档案最多 65,536 个目录和 131,072 个记录。只解析可打印 ASCII 名称，拒绝异常目录偏移、越界成员和目标路径重名。不会解压、校验内容或推断游戏能否注册档案。
- `checks` 是运行时精确的 has/stat 查询次数，`listings` 是返回列表中包含该项的次数，`opens` 是成功打开的次数。一次客体请求可能引起多次检查。仅统计运行时使用的 `readAt` 成功返回的数据，不统计扫描和顺序 `read`。成员和松散文件分别记录区间相交次数 `reads`、恰好读取完整区间的次数 `exact`、未去重的相交字节数 `overlapBytes`。大块读取可能碰到相邻成员。判断最终来源还需核对游戏输出。
- 镜像用例按需取六个归档的 5,725,780 B 索引，共 117,651 条记录。读取均未越过索引末尾。分块存储的底层页仍可能附带额外数据。试玩默认不开启诊断，常规启动不会为此拉取所有索引。

### 主菜单与标题音乐

[本地探针](../tools/mod_menu_probe.mjs)使用现有构建、原版镜像、已校验包、真实 Win32 适配器和模拟显示。需要可运行 `tools.profile_source` 的项目 Python 环境、`generated/post`、`build/post` 和 [display_fixture](../tools/display_fixture.mjs) 指定的相邻 v86 转译器。运行结果见 [mod-rules.json](../reports/tes4-1.0.228-cb6aa2fb/mod-rules.json)。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node --test tests/vfs/mod_resources.mjs tests/vfs/read_files.mjs
node tools/mod_menu_probe.mjs
# 也可以只选对照组
node tools/mod_menu_probe.mjs old equal new
```

每组使用独立 Wasm 实例和挂载，启用 `Oblivion.esm`。只在内存中准备文件。没有改写 BSA、客体内存或存档。检查主菜单 1044 控件 2 至 8，采集音乐开始后第一个有主菜单绘制的 Present 上两次 512×128 纹理四边形的 `world[12]`。原始 XML 位于 Misc.bsa 的 6,425,136 偏移，长 6,554 B，未压缩。将图样宽度从 748 改为 548 或 648，XML 字节数保持不变。比较时间取自归档 FAT 值 877163208，对应诊断环境 UTC 2006-02-08 14:22:16。

| 组别 | XML 包从低到高 | 时间相对 Misc.bsa | XML 内容实际读取 | 两次绘制的 X |
|---|---|---|---|---|
| base | 无 | — | BSA | −371、−376 |
| music | 无 | — | BSA | −371、−376 |
| old | 548 | −2 秒 | BSA | −371、−376 |
| equal | 548 | 同时 | BSA | −371、−376 |
| new | 548 | +2 秒 | 松散 548 | −271、−276 |
| forward | 548、648 | 均 +2 秒 | 松散 648 | −321、−326 |
| reverse | 648、548 | 均 +2 秒 | 松散 548 | −271、−276 |

旧文件和同时间文件都在 VFS 枚举中出现，游戏未打开它们，BSA 两次读取的重叠量合计 6,554 B。较新文件被一次完整读取，原 BSA 项没有读取。修改前会在 0x00972137 的 `CreateFileA` 遇到未挂载文件。现在仅允许已挂载的 `Data/Menus/**/*.xml` 以现有文件只读模式打开，拒绝路径穿越、非 ASCII、创建、截断和写入。绘制矩阵随宽度及包顺序变化，证明此例中的游戏采用了替换。未验证最终浏览器像素。

`music` 使用内存中的静音测试帧替换原本松散的标题音乐。媒体接口打开的文件大小从 2,662,609 B 变为 188,100 B，第一次都按需读 65,536 B。发往解码器的首包大小从 65,202 B 变为 65,208 B，后者摘要与自制测试帧一致。此次未解码或播放声音，无法据此判断试听质量。时间比较结论仅适用于所测菜单 XML。未启用 ArchiveInvalidation.txt、BSA 重定向或全局松散优先策略。

### DDS 纹理路径与实际绘制

```sh
node tools/mod_menu_probe.mjs --textures
# 也可只比较两个候选路径
node tools/mod_menu_probe.mjs dds-full dds-new
```

[纹理探针](../tools/mod_texture_probe.mjs)在内存中生成 64×16 黑黄棋盘，单层 BGRA8 DDS 合计 4,224 B。只读文件适配器允许打开挂载的 `Data/Textures/**/*.dds`，沿用菜单 XML 的路径与访问限制。诊断同时核对两份 BSA 索引和三个纹理候选名，并拦截模拟显示设备的上传调用。只有尺寸、格式、首级数据摘要都与棋盘一致时才跟踪该设备资源。绘制时再检查同一对象是否被绑定，避免把上传未使用的纹理误记为替换。首级内容被重写后需重新验证。

[七组结果](../reports/tes4-1.0.228-cb6aa2fb/mod-textures.json)对应 640×480、BC 可用的诊断显示，主菜单 1044 的七个控件都成功绑定。比较时间为纹理 BSA 的 FAT 值 876510229。原版菜单 XML 引用 `Menus/Loading/tes_oblivion_logo_final.dds`，但此分辨率实际读取 `Data/Textures/Menus50/Loading` 下同名的归档成员。它在纹理 BSA 中占 32,778 B，起始位置 760,947,876。普通 `Menus` 下同名成员占 107,178 B，全部组别均未读取该成员。

| 组别 | 松散文件 | Menus50 成员相交字节 | 读完整棋盘 | 棋盘上传及绘制 X |
|---|---|---:|---|---|
| dds-base | 无 | 32,778 | 否 | 无 |
| dds-full | Menus 同名，+2 秒 | 32,778 | 否 | 无 |
| dds-old | Menus50 同名，−2 秒 | 32,778 | 否 | 无 |
| dds-equal | Menus50 同名，同时 | 32,778 | 否 | 无 |
| dds-new | Menus50 同名，+2 秒 | 0 | 是 | 一次，−371 |
| dds-path | 新 XML 引用 Menus 下的新名称，+2 秒 | 0 | 是 | 一次，−371 |
| dds-pair | 同上，另有 Menus 下原名称的旧文件 | 0 | 是 | 一次，−371 |

旧时间或同时间的 Menus50 文件曾出现在枚举结果里，但游戏仍读取归档成员。棋盘替换成功时，原来的两个 512×128 四边形中只有 X 为 −376 的另一个保留，棋盘对象在 −371 被绘制。新名称例子还需要一个晚于 Misc.bsa 两秒的菜单 XML，只在内存中替换引用的文件名。不能由此推断其他分辨率、其他类型的归档或所有 DDS 都有相同的搜索规则。尚未做浏览器像素比较。

## M2 两个 ESP 的真实加载顺序和回退

[独立加载探针](../tools/mod_plugin_probe.mjs)复用 M1 的本地环境和只读目录校验，采用同一个 1.0.228 英文版，使用模拟显示。各组有独立的运行时和挂载。命令依赖已设置的 `REOBLIVION_IMAGE`，不写入镜像和存档。

```sh
node tools/mod_plugin_probe.mjs --locate
node tools/mod_plugin_probe.mjs
# 只比较两种启用顺序
node tools/mod_plugin_probe.mjs forward reverse
node --test tests/vfs/mod_plugin_probe.mjs
```

[自制输入](../tools/mod_plugin_fixture.mjs)沿用之前的 Check.esp 结构。Alpha.esp 与 Bravo.esp 各 202 B，都只依赖 Oblivion.esm。它们覆盖主文件的 `HasGrace`（0x00014D24），并分别加入 `ReOblivionAlpha` 和 `ReOblivionBravo`。两条新记录在各自文件中使用相同的 0x01000800。探针没有改写这些编号。成功加载后，客体负责将本地编号映射到各自的运行时槽位。

`--locate` 对原版和反序两组在载入 GLOB 后按基本块跟踪到第一个 CLAS 分派 0x00448D0A，核对当前记录 0xCF06 及 EDI 与地址 0x00AD76B4 所存的指针一致。该对象偏移 +0x74 是全局变量链表头。常规六组从原版主文件实际读取区间中截取 [28041, 31954)，用[独立解码器](../tests/host/form_records.mjs)核对 66 个对象。主菜单 1044 的 2 至 8 号控件绑定后再核对链表。检查覆盖所有 FormID、类型、名称长度、字节、结尾零和浮点位值，并要求无缺项、无重复。报告只保留相关记录和计数。

[六组加载报告](../reports/tes4-1.0.228-cb6aa2fb/mod-plugins.json)中，除原版外每组都将 alpha 和 bravo 按固定顺序挂载，文件修改时间也相同。只改变插件启用列表和相应虚拟时间。下表中 A、B 表示两个自制插件。所有组别均启用主文件。

| 模式 | 启用顺序 | HasGrace | 0x01000800 | 0x02000800 | GLOB 总数 |
|---|---|---:|---|---|---:|
| base | 原版，无额外包 | 0 | — | — | 66 |
| single | A | 7 | Alpha 123 | — | 67 |
| forward | A、B | 13 | Alpha 123 | Bravo 456 | 68 |
| reverse | B、A | 7 | Bravo 456 | Alpha 123 | 68 |
| rollback | A | 7 | Alpha 123 | — | 67 |
| disabled | 两包保留，两插件停用 | 0 | — | — | 66 |

停用时游戏仍读入两个 ESP 小文件以识别插件，未在全局变量链表中应用它们的记录。双插件反序后，共享记录由后载入者覆盖，两条新增记录的高字节互换。恢复单插件配置后，记录及指纹都与最初单插件组相同。全停用和原版组的记录相同，但挂载包不同，存档指纹仍不同。当前测试同步改变 Plugins.txt 和虚拟文件时间，不能单独归因于其中一种排序机制。未验证载入原存档后的持久化变化。

### M2 加载开销

相同 Wasm 构建下，原版进入主菜单用 6,363,951 次 `rt.poll(65536)` 和 935,629 次 `TlsGetValue`。两个插件都停用时，后者为 935,929 次。启用单个或两个插件时，轮询总数升至 5,509 万到 5,700 万次，`TlsGetValue` 均超过 1,742 万次。各组模拟 Present 计数为 102 或 103。轮询次数受调度影响，不能视作帧率或墙钟时间。

单独采样正序组，在第 1,000 万到 4,000 万次轮询间，文件累计读取量保持在 43,230,913 B。`GetLastError`、`TlsGetValue`、`SetLastError` 各增加 1,000 万次。采样命中 0x00523FF6 起的链表相邻比较和交换循环，0x00524025 调用 0x00961AAD，经过 0x00960E7F、0x00968038 访问线程本地数据。评估此处性能改动时应保持插件内容、主菜单控件和完整 GLOB 校验一致，再比较同一场景的调用次数和耗时。

### M2 教学关实物名称、瞄准与拾取

[物品探针](../tools/mod_cup_probe.mjs)沿用[准星瞄准与拾取路线](renderer.md#准星瞄准与拾取)，每组从 New Game 开始，经过创建角色、介绍提示、步行、瞄准、空格拾取，再用 Tab 和 F2 打开物品栏。各组单独启动，不继承运行状态。临时自动存档仅存在内存中。不会修改用户的镜像、配置或存档。探针通过按键和鼠标交互，未向客体注入物品或改写菜单数据。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node --test tests/vfs/mod_cup_probe.mjs
node tools/mod_cup_probe.mjs
# 缩小对照范围时可单独指定顺序
node tools/mod_cup_probe.mjs forward reverse
```

[夹具](../tools/mod_cup_fixture.mjs)只从本机英文主文件偏移 5,986,957 读取 208 B 的 MISC 记录，核对摘要、记录类型、FormID 及原名称。依赖为 Oblivion.esm。两个自制 ESP 分别将 FULL 改为 Copper Cup 和 Lapis Cup，同时修正长度字段，其余子记录保持不变。文件仅在内存中构造。两包按 Copper、Lapis 的固定优先级挂载，原始时间相同。调整插件列表和对应的虚拟时间时不改变包优先级。

[五组记录](../reports/tes4-1.0.228-cb6aa2fb/mod-cup.json)分别由独立的 Node 进程生成，因此挂载代次均为 1。每组核对三处字符串，还在同一帧记录两处文字绘制的四边形数量。

| 模式 | 主文件之后的启用顺序 | 准星提示 | 物品栏 | 两处各自字形数 |
|---|---|---|---|---:|
| base | 无额外包 | Tan Cup | Tan Cup | 7 |
| single | Copper | Copper Cup | Copper Cup | 10 |
| forward | Copper、Lapis | Lapis Cup | Lapis Cup | 9 |
| reverse | Lapis、Copper | Copper Cup | Copper Cup | 10 |
| disabled | 两包保留，两个 ESP 均停用 | Tan Cup | Tan Cup | 7 |

1. 客体在 ImperialDungeon01 的引用 0x0001FC19 处选中基础 MISC 0x0001F1DC。相对帧 106 核对 HUDInfoMenu（1005）编号 1 的可见控件，读取 string 属性 0xFDE。此时按下空格，DirectInput 在第 106、107 帧报告按键按下。第 136 帧地面模型不再存在，玩家持有的对应物品从零变成一个。
2. 第 140、160 帧分别按下 Tab 和 F2，各在两帧后松开。第 179 帧确认 InventoryMenu（1002）处于活动状态。在列表 10 的可见物品行（本组为 1006）核对 user0（0xFAF），再核对该行文字子控件的 string。遍历时检查菜单和根节点双向引用、子节点所有者及重复节点。
3. 在本次 640×480、原版菜单布局下，准星名称批次和物品栏名称批次的世界矩阵平移分量 `[12], [14]` 分别为 `[600, -371]`、`[-493, -159.5]`。统计对应带色顶点的索引绘制，每两个三角形对应一个字形四边形。两处数量均与测试名称字符数吻合。模拟显示核对的是客体可见文字属性和绘制指令，未做 GPU 像素比较、OCR 或音频试听。自动存档缩略图使用模拟读回，未验证物品名称跨存档保留。

### M2 本机试玩主文件依赖示例

[生成工具](../tools/mod_master_demo.mjs)以自己持有的 1.0.228 英文版镜像为输入，生成可供「Mod 管理」选择的本地目录。需要现有项目的 Python 环境与 Node，测试使用 Node 25.6.0。生成过程不需要构建 Wasm。下例在仓库根目录运行，假定已有 build 目录。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node tools/mod_master_demo.mjs
node tools/mod_master_demo.mjs --output build/Vessel
```

第一条 Node 命令只预检和显示文件名、大小、摘要及解析顺序。第二条才创建新目录，拒绝覆盖任何已有目录。只生成 `Data/Copper.esm`、`Data/Lapis.esm` 和 `Data/Vessel.esp`，合计 986 B。文件内有本机主文件记录，供本地验证，不应放入公开仓库或资源桶。此仓库不附带生成好的游戏数据。

1. 通过 `/?mods=1` 打开本地 Mod 管理器，添加生成的 Vessel 目录，勾选该包。单独使用此测试包，避免其他插件改变同一对象或菜单。
2. 选择独立配置，例如 `vessel`。三个插件都启用时，原版之后按 Copper.esm、Lapis.esm、Vessel.esp 加载。也可以用上移按钮将 Vessel.esp 放在最前，预检仍会将它排在依赖之后。
3. 点击「预检配置」，核对生效顺序与存档指纹，再启动游戏。从 New Game 建立角色，在初始牢房中瞄准目标杯子时应见 `Lapis Cup`。用空格拾取，按 Tab、F2 查看物品栏。
4. 停用 Vessel.esp 后重新启动新游戏，杯子恢复原名。若继续启用 Vessel.esp 却停用 Lapis.esm，预检会标出缺失依赖。单独停用 Copper.esm 不影响该引用。更改启用顺序或包内容后，原配置的存档仍位于自己的命名空间。

[夹具](../tools/mod_master_fixture.mjs)读取本机主文件三段记录，依次核对 MISC、CELL 和 REFR 的固定摘要。用于生成包的原始记录共 390 B，不含启动时镜像索引预检和插件头校验。两个自制 ESM 都依赖 Oblivion.esm，用相同本地编号 0x01000800 定义各自的新杯子。Vessel.esp 按 Oblivion.esm、Lapis.esm 的顺序声明 MAST。它在原版 CELL 分组的临时引用记录 0x0001FC19 中只改 NAME 指向，保留位置和旋转。原版 MISC 记录 0x0001F1DC 不被覆盖。

### M2 跨主文件引用与运行时编号

```sh
node tools/mod_cup_probe.mjs --masters
node --test tests/vfs/mod_master_probe.mjs
```

[三个实测场景](../reports/tes4-1.0.228-cb6aa2fb/mod-masters.json)都经管理器的 File 目录扫描、配置预检和启动复核后进入新的独立游戏。Node 环境直接调用相同的配置模块，不经过 Chrome 页面。表中省略固定首位的 Oblivion.esm。

| 场景 | 实际启用顺序 | 引用所指物品的运行时 FormID | 准星与物品栏 |
|---|---|---|---|
| linked | Lapis.esm、Vessel.esp | 0x01000800 | Lapis Cup |
| shifted | Copper.esm、Lapis.esm、Vessel.esp | 0x02000800 | Lapis Cup |
| detached | Copper.esm、Lapis.esm | 0x0001F1DC | Tan Cup |

第二组将 Vessel.esp 放到请求列表的第一个可调位置。预检按依赖关系重排。两组加载同一份 Vessel.esp，文件哈希未变，NAME 中的局部引用始终为 0x01000800。插入另一个主文件后，原始局部标识高字节不再等于运行时槽位。探针在发送空格前通过牢房引用直接读取基础对象并核对实际编号。若引用仍指向前一个槽位的 Copper Cup，验证会在拾取前失败。三组均成功拾取指定引用，背包数从 0 增至 1。准星和物品栏的实际名称以及相应的文字绘制数量均通过上一节相同的检查。第三组保留两个自制主文件，只关闭引用补丁，游戏恢复使用原物品。

第四组仅测预检。停用 Lapis.esm 却启用 Vessel.esp 时，预检拒绝了 `vessel.esp → lapis.esm`，没有启动游戏。所有文件均由测试进程在本机内存中生成。目录导出另用隔离的临时目录验证，确认已有目录不被覆盖，测试结束后删除。未验证跨配置复用存档或第三方大型插件。

### M2 后续验证顺序

在专用隔离存档中增加只用原版脚本命令的一次性触发。记录触发前后值，存档、退出、在同一锁下重载，验证触发不会重复。另用副本测试缺主文件、重排和停用提示，保留原档及原锁。本次测试未覆盖脚本、存档迁移或 OBSE。
