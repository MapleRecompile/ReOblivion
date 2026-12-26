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
