# 合并整数基本块的写入检查

[试验生成器](../tools/perf/store_engine.py)以 1.0.228 的 [延后链接扫描引擎](reference-scan.md)为基线。保留主引擎对象和单个 run 导出。用[组合配置采样](lock-cache.md#组合开关下的游戏线程采样)的第一窗排序，按样本数降序、地址升序选取具有合格写入的普通区或栈优化区。包括已知监视陷阱回归区 `0x87ea00`，不替换虚调用和 x87 专用区。64 区共 136 个符合条件的基本块，包含 716 处写入。入选区在第二窗占 1,712 / 13,452 个非空闲栈顶样本。仅部分块可走优化路径，这个比例不能换算为帧耗收益。

## 执行依赖

1. 校验采样文件、生成的基本块源码和驱动摘要。只在指定扫描构建中追加代码。初始化开关关闭。每次进入 run 先检查开关、基址、写监视、脏区追踪和帧监视，未通过时保持原分派。计数器记录通过入口检查的 run 次数，包含后来没进目标区的调用。
2. 只选择可确定整段写入范围的整数块。根据原始逐指令翻译计算每次 ESP 增减、写入偏移和宽度，固定地址在生成时核验。跳过未知调用、条件写入、复杂指针、重复操作及浮点辅助函数。栈范围用原 ESP 的上下界判断，不先构造可能回绕的地址。
3. [先前的越界案例](stack-arena.md)表明，其他区执行期间可能发生 32 位地址回绕，影响后续访问的基址。因此每个入选块在第一次改动前重新检查观察器状态、基址及整段地址。任何条件失败就执行当前版本原块，包含已有栈优化和陷阱行为。通过时使用定宽 memcpy，保留未对齐写入、读写次序、CALL 返回地址和原调度预算。
4. 当前测试假设同一 Worker 内串行执行，两个宿主停点之间没有并发改动观察器。若改用共享客体内存或引入可重入调用，须重新验证这个前提。

## 差分和分块

- [执行差分](../tools/perf/driver_entries.mjs)用独立 Wasm 实例和 1、2、4、8 块预算，分别比较 71,944、24,280、3,904、232 个输入。合计 100,360 项一致，其中 622 个相同陷阱。两侧客体起点为 7,252,800，寄存器起点为 1,080,994,712。最后逐页比较整个 1 GiB 客体，差异为零。仍排除先前识别的 49 个无界重复入口。
- [监视专项](../tools/perf/store_entries.mjs)在两份构建核对内存布局，测试固定地址写入、栈边界、间接调用、开启监视时的陷阱和四个脏区槽位。2,848 项一致，含 2,568 个陷阱。五个入口中 `0x87eacd`、`0x933ac4` 和 `0x933af8` 已特化，另外两个入口保留原虚调用区，检查未改动路径。
- 主 Wasm 大小从 128,216,072 B 增至 128,608,734 B。按同一栈合并版本划分边界，本地冷加载含元数据 17,684,473 B。从完整扫描版缓存升级复用 116 / 126 块，实际补读 1,451,428 B。平衡档共 18 个请求，最大范围 131,072 B，一秒滑动请求峰值 1,219,537 B。仅测引擎，没有部署到远端。

## 同实例结果

[双序报告](../reports/tes4-1.0.228-cb6aa2fb/store-guard-pair-1920x1080-4145e32b0b1f-local.json)使用本机 Chrome、1920×1080 原画质室外转镜。两侧同时启用引用扫描、数学内联和合并提交，保持同步音乐。A 走原分派，B 允许合并写入检查。每 30 秒换序，每窗排除开头 32 帧和结尾不完整的 8 帧组。先求同组四帧均值差 A−B，再取组间中位数。正值表示节省时间。

| 顺序 | 每边帧数 | B 通过入口检查次数/帧 | B 较快组 | A−B ms | 扣等待和让出后 ms | 均值 A / B ms | P99 A / B ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 512 | 54,593 | 57 / 128 | −0.1125 | −0.100 | 28.086 / 28.400 | 38.7 / 42.2 |
| BAABABBA | 524 | 54,711 | 60 / 131 | −0.1250 | −0.050 | 27.541 / 27.577 | 37.4 / 40.3 |

两窗 B 比 A 少 15 和 6 次绘制，音乐最低提前 2,689 ms，欠载 0。两窗均值、组差和原始 P99 都退步。计数器每次进入 run 都要更新，不能单独分离计数、分派变化和检查合并的成本。该版只留作实验，不更换试玩引擎。

## 复测

先按[扫描版说明](reference-scan.md#复测步骤)准备基线和专用存档。专项脚本依赖监视变量的内存位置。若构建摘要改变，请先核对布局和 LLVM 反汇编。用新路径保存实测数据。

```sh
set -eo pipefail
.venv/bin/python -B -m unittest tests.test_store_engine tests.test_plane_soak tests.test_reference_tail
.venv/bin/python -B -m tools.perf.store_engine --output build/fps-stores-a/candidate
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs --stores build/fps-refscan-late/candidate build/fps-stores-a/candidate
node tools/perf/store_entries.mjs build/fps-refscan-late/candidate build/fps-stores-a/candidate 4145e32b0b1fd296d13a9e89413997ba9fb93e1a118352235972ad94f83b3d69
node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate build/fps-stores-a/candidate --stream --anchor build/fps-stack-single/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.plane_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stores-a/candidate --output build/store-pair.json --sha256 4145e32b0b1fd296d13a9e89413997ba9fb93e1a118352235972ad94f83b3d69 --stores
.venv/bin/python -B -m tools.perf.reference_tail build/store-pair.json
```
