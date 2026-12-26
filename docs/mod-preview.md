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

插件预检要求显式启用基础主文件。对最终可见的插件检查标记、长度、主文件标志、HEDR 与成对的 MAST/DATA。保留原始 MAST 顺序，依赖优先，其次按主文件分组和用户顺序生成稳定预览。遇到扩展名冲突、未知版本、超长记录、压缩头或依赖缺口即停止。每项附虚拟时间，未改动原文件、FormID 或存档。当前按 Windows-1252 解码，HEDR 暂接受 0.8 和 1.0，版本兼容性与真实时间戳加载规则仍待原版对照。未写 Plugins.txt，尚不能用这份预览证明普通 ESP、OBSE 或原生 DLL 在游戏中可用。
