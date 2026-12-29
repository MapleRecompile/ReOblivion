# 只优化查找命中后的线程缓存清零

## 区内路径

[上层查找记录](lookup-parents.md)在两次尖峰帧中发现约 6.6 万至 7 万次目标加锁。此前[链表快照](lock-sites.md)里，约 5.7 万次查询同时满足对象已变化和节点命中两个条件。该路径需要清空 93 个指针。普通帧目标加锁中位数仅 99 次，优化目标是减小低频尖峰。

[试验构建器](../tools/perf/lookup_clear.py)从冷入口引擎出发，核实当前 9,042 块构建中 `0x41cda2 → 0x41cdaa → 0x41cdbf` 已直接连接。只在该区把 `0x41cdb7` 的 REP STOSD 特化为固定写零 372 B。与[通用清零](zero-stos.md)分开测试。

- 沿用原来的比较、跳转、预算消耗、方向标志和异或指令的标志更新。只有正向写、观察器关闭、无待处理故障、基址及全段范围通过检查时才使用批量清零。未满足时回到原 REP 实现，保留部分写入和陷阱行为。
- 清空结束后仍按原顺序写入对象并重新读取节点。节点、栈和目标区可能别名。未合并不同的查询，也没有缓存跨调用结果。
- 原始 Wasm 为 128,351,063 B，精简版为 119,390,981 B，后者比原冷入口精简版多 45 B。生成和清理均针对本地临时构建。试玩默认配置保持原样。

## 执行差分和局部耗时

[原始检查](../reports/tes4-1.0.228-cb6aa2fb/lookup-clear-checks-local.json)核对仅驱动对象发生变化。相对延后链接扫描版，100,360 个热区样例和 18,681 个跨区及冷热交界样例一致。排除了 49 个无界重复入口。另外覆盖 559 个新增入口、182 个原有入口、214 条区内边和 128 项冷入口陷阱检查。针对冷入口版的[清零测试](../tools/perf/zero_stos.mjs)每次 312 个样例、497 项检查，含 34 个相同陷阱，其中 28 个为写监视。

三个独立 Node 进程各预热 6 轮，计时 12 轮，每轮 32,768 次。表中先取每进程的线程 CPU 时间中位数，再跨进程取中位数。每次含 JS 复位 EIP 和进入 Wasm 的开销。

| 起点与预算 | 原版 ns | 试验 ns | 逐对节省 ns |
| --- | ---: | ---: | ---: |
| 对齐，1 块 | 131.64 | 21.06 | 109.89 |
| 错位 1 字节，1 块 | 131.96 | 21.23 | 110.75 |
| 对齐，2 块 | 131.90 | 23.06 | 108.86 |

如果此前的 57,260 次候选都走该路径，按两块测试差值折算约 6.23 ms。实际路径、调用次数、运行环境、浏览器优化与 Node 均有差异。下表单独列出实测。

## 室外实测

[对照记录](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)和[试验记录](../reports/tes4-1.0.228-cb6aa2fb/lookup-clear-distance-120s-1920x1080-98a1e12114fd-local.json)采用同一室外存档、Chrome 159、1080p 短视距、相同步行节奏及原调度。两边均关闭队列和上层调用探针，五个检查点朝向一致，最大水平偏差 1.843。两次独立启动间还合入了串行取页等待期间保留并发完成页的改动。两轮游戏工作量与机器负载可能不同。

| 120 秒转镜 | 原冷入口精简版 | 固定清零精简版 |
| --- | ---: | ---: |
| 平均 FPS | 53.74 | 48.83 |
| 最低连续 10 秒 FPS | 51.8 | 43.8 |
| P99 帧耗 ms | 27.20 | 36.10 |
| 最慢 1% FPS | 24.57 | 18.21 |
| 最长帧 ms | 239.60 | 273.00 |
| 超过 50 ms | 12 | 22 |
| 音乐欠载 | 0 | 0 |

试验版第 4,969 帧在约 102.11 秒结束，耗时 273 ms，绘制 375 次，等待 0 ms，主动让出 2.2 ms，收到一页 64 KiB 音乐数据。该帧没有记录到前台等待，不能从异步页面到达推断停顿原因。四个窗口依次为 46.97、48.61、50.74、49.04 FPS。音乐最低提前量 2,699 ms，未试听。两次运行无法隔离单项开销，尚无整帧收益证据。**保留原试玩版**。后续应先查明为何在同一帧从 `0x4ae414` 集中触发数万次查询。

## 本地复测

按[冷入口版](cold-spike.md)准备本地输入与室外存档。报告和构建需要新路径。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.lookup_clear --output build/fps-lookup-clear/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-lookup-clear/candidate --output build/fps-lookup-lean/candidate
node tools/perf/zero_stos.mjs build/fps-cold-spike/candidate build/fps-lookup-clear/candidate
set -o pipefail
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs build/fps-refscan-late/candidate build/fps-lookup-clear/candidate && node tools/perf/optimized_entries.mjs build/fps-refscan-late/candidate build/fps-lookup-clear/candidate
.venv/bin/python -B -m tools.perf.spike_entries reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --scan --minimum 8 --two | node tools/perf/spike_entries.mjs build/fps-refscan-late/candidate build/fps-lookup-clear/candidate --branches
node tools/perf/cold_traps.mjs build/fps-refscan-late/candidate build/fps-lookup-clear/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-lookup-lean/candidate --output build/lookup-clear-distance.json --sha256 98a1e12114fd7583e611e80c7ca99a537fa6f724db9940be41dabf613dcf54a4 --seconds 120 --preset distance
.venv/bin/python -B -m tools.perf.camera_match reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json build/lookup-clear-distance.json
.venv/bin/python -B -m tools.perf.stability build/lookup-clear-distance.json
.venv/bin/python -B -m unittest tests.test_lookup_clear tests.test_lookup_clear_records tests.test_lean_engine
```
