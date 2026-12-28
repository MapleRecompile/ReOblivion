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

示例中的 original 可以是 openAssets 返回的资源读取器。verifiedMod 代表已检查的独立只读来源，必须有 files 清单和异步 readAt(path,offset,length)。相对路径以 Data 开头。按从低到高的优先级挂载，stat、list、open 共用同一份最终视图。新配置创建新代次，已打开的句柄继续使用旧提供者。复制句柄共享读游标，readAt 不改变游标。只读层不负责下载或解包压缩档，不能直接挂载未经检查的用户文件。尚未实现 Win32 的盘符、当前目录、共享写入、存档服务或 BSA 内部路径覆盖。

插件预检要求显式启用基础主文件。对最终可见的插件检查标记、长度、主文件标志、HEDR 与成对的 MAST/DATA。保留原始 MAST 顺序，依赖优先，其次按主文件分组和用户顺序生成稳定预览。遇到扩展名冲突、未知版本、超长记录、压缩头或依赖缺口即停止。每项附虚拟时间，未改动原文件、FormID 或存档。当前按 Windows-1252 解码，HEDR 暂接受 0.8 和 1.0，版本兼容性与真实时间戳加载规则仍待原版对照。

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

已验证单个只读 ESP 新增和覆盖 GLOB。多插件同一记录冲突、加载次序切换、真实第三方插件、松散资源替换、存档迁移和 OBSE 仍需单独验证。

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
