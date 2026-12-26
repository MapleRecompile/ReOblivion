# 只读资源覆盖与插件预检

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
- 这次证明了原版可以发现并读取合成 ESP 和有序列表。尚未验证多个 ESP 的实际应用顺序、游戏内记录覆盖、存档一致性、资源冲突或原生插件。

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

该检查只覆盖锁定主文件中的首个未压缩 GLOB 组。仍需用带实际记录的 ESP 单独验证覆盖优先级。

## 主文件深入加载诊断

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img \
  node tools/trace.mjs build/post generated/post/initializers/initializers.json --trace-forms
```

该模式在本地镜像上挂载同一份 Check.esp，启用 BC、D9WG 着色器翻译、模拟显示和片头不可用诊断。上限为 45,000 个执行片段，每次调用最多 65,536 个基本块，在第 180 次 Present 请求时停止。运行时也可能更早遇到未映射入口或尚未支持的宿主调用。模拟呈现次数不能用作帧率或菜单可见性证据。

- `readStats["Data/Oblivion.esm"]` 统计镜像源实际返回的数据，含预检和重读。`bytes` 是累计字节，`end` 是到达过的最大文件偏移加一。超过 65,535 的整数在跟踪 JSON 中以十六进制表示。
- `pages64KiB` 是全部读区间触及的不同逻辑页数。跳跃读取会使 `end` 远大于累计字节。该统计不含包压缩、HTTP 头或缓存淘汰后的重复传输。实际分块流量仍需用 [Chrome 打包验收](browser-assets.md)测量。
- 记录加载阶段已识别 TESRegionData 的 Weather、Map、Landscape、Grass、Sound 五个派生类。按 MSVC RTTI、类型号 3 至 7 和共享头部读取方法验证 43 个不同方法入口。该阶段不测试声音播放。

[本地镜像跟踪结果](../reports/tes4-1.0.228-cb6aa2fb/forms-local-trace.json)对应 333,501 个基本块的构建。8 次模拟 Present 后，执行到尚未映射的 0050F5DA。主文件返回 2,827 次读取，共 28,701,293 B，单次最大 59,904 B。最远读至第 247,386,351 字节，即文件末尾。访问了 722 个不同页，按每页 64 KiB 估算，若每页只取一次，未压缩覆盖量上限为 45.125 MiB。该上限只计算主文件，不含其他资源、Wasm 或索引。抵达文件末尾不能证明所有记录都已解析，也不能证明插件覆盖已经生效。
