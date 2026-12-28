# 室外查找函数的位图和链表

从[一次 306.3 ms 的长帧](x87-pair-store.md#独立版室外复测)回溯到 `0x41cd10`。测试只用本机原版 1.0.228，保留同步、线程本地缓存和链表写入。配对产物 `7fe43a23f6b1` 的 B 为现有点积与成对存储组合版，A 为加上[查找优化](../tools/perf/zone_bitmap.inc)的版本。两边共用一份游戏状态。构建器核对原来的 384 个对象，只有驱动摘要变化，另有一个仅供配对的对象。

## 等价条件

- `0x41cd10` 已消耗一块预算。还剩至少三块、堆栈和对象范围有效、关闭监视与脏区跟踪、键值小于 96 时，合并三块位图检查。先写入两个栈字再读位图，保留别名效果。AF 沿用索引与 12 的比较结果。缺位时把返回块也算入预算，置位时按原入口执行线程缓存查询。
- `0x41cd95` 只合并完整的三块未命中循环。每次先验证节点范围和剩余预算，空尾、匹配、无效地址和最后一轮交回原译文。保留最后一次比较的 AF 和 AL，下一条 TEST 重建其余标志。循环链表也受预算约束。
- 原始译文及其哈希、路由形态均由[生成器](../tools/perf/zone_bitmap.py)检查。未改写导入函数，也未假设临界区总能立即取得。

## 复现与差分

在已有[组合构建](x87-pair-store.md#单入口构建与独立差分)时使用新的输出目录。

```sh
.venv/bin/python -m tools.perf.zone_bitmap --paired --output build/fps-bitmap-pair/candidate
node tools/perf/zone_bitmap.mjs build/fps-bitmap-pair/candidate
.venv/bin/python -m unittest tests.test_zone_bitmap tests.test_zone_pair_store_single tests.test_zone_pair_store
```

[差分脚本](../tools/perf/zone_bitmap.mjs)核对了 7,824 组完整 CPU、测试内存、停点和预算拆分，包括全部 256 种键、不同位图、未对齐栈、栈与位图重叠、循环链表、动态导入和无效返回地址。另对该配对摘要用 llvm-objdump 确认监视与脏区描述符位置，12 组对照通过。命中位图后第四块还会压入 EBP 和 ESI，脏区下界为初始栈顶减 16 字节，缺位时减 8 字节。

同一 Node 进程两入口交替，预热 8 轮、取 21 轮中位数，每轮 65,536 次，单位为毫秒。链表项只测节点扫描，未包含加锁和解锁。表内数据取增加监视测试后的复测。

| 路径 | B 原版 | A 试验 |
|---|---:|---:|
| 位图缺位 | 1.462 | 1.174 |
| 位图置位 | 1.656 | 1.454 |
| 8 节点未命中 | 5.924 | 1.930 |
| 32 节点未命中 | 20.930 | 4.725 |

这些短测不能直接换算成整帧收益，实际链长和各分支频率会因游戏状态而变化。

## 正序室外转镜

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --poll-soak --frame-io --paired-soak --soak-seconds 120 --dispatch build/fps-bitmap-pair/candidate --report
```

[原始报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-7fe43a23f6b1-wakes-pages-paired-poll-local.json)使用 Chrome 159 WebGPU、640×480、原始 Wasm 和本地分页，不模拟远端限速。出门后重启、继续自动存档并完成移动检查。持续转镜 120.06 秒，3,409 个间隔，整体 28.39 FPS，最差 10 秒窗口在分段内为 26.7 FPS。27 帧超过 50 ms，其中一帧超过 100 ms。两次启动音乐缓冲欠载均为零，静音未试听。

四段各 30 秒，每段略过最初 32 个间隔，按 ABBABAAB 顺序仅保留完整八帧组。A 和 B 各 1,632 帧。408 组中 B 更快 116 组，组内平均帧耗时之差 A−B 的中位数为 −0.500 ms。分段中位数为 −0.525、−0.375、−0.500、−0.600 ms。

| 版本 | 均值 ms | P95 ms | P99 ms | 1% low FPS | 最长 ms |
|---|---:|---:|---:|---:|---:|
| A 查找优化 | 34.836 | 38.8 | 48.1 | 18.11 | 74.0 |
| B 原入口 | 35.499 | 38.7 | 47.0 | 13.40 | 357.4 |

第 2,938 帧落在 B 侧，进入驱动 330,837 次，773 次绘制，调度器异步等待为零。不能从该轮的 1% low 差距认定 A 修复了长帧，A 的 P99 还高出 1.1 ms。

## 单入口独立差分

```sh
.venv/bin/python -m tools.perf.zone_bitmap --output build/fps-bitmap-single/candidate
node tools/perf/zone_bitmap.mjs build/fps-pair-store-single/candidate build/fps-bitmap-single/candidate
node tools/perf/zone_pair_store.mjs build/fps-dot-single/candidate build/fps-bitmap-single/candidate
node tools/perf/zone_dot.mjs build/fps-visits/candidate build/fps-bitmap-single/candidate
```

独立构建 `b61fdf336653` 为 128,067,610 字节，较原组合版增加 707 字节。构建期间按摘要确认 384 个对象中只有驱动变化。独立实例比较分别通过 7,824 组查找检查、13,602 组写回检查和 20,013 组点积检查。独立实例未写入配对版的私有监视字段。

## 反序复测与决定

[反序报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-7fe43a23f6b1-wakes-pages-reverse-paired-poll-local.json)把正序命令的 `--paired-soak` 改为 `--reverse-pair`。本轮重启后的两侧均使用[新的临界区记录缓存](critical-lookup.md)，因此只比较同一轮内的两个入口。120.05 秒共 3,487 个间隔，整体 29.05 FPS，16 帧超过 50 ms。BAABABBA 顺序保留 418 个完整组，其中 214 组 B 更快。A−B 的中位数为 +0.050 ms，四段依次为 −0.100、−0.150、+0.075、+0.225 ms。

| 版本 | 均值 ms | P95 ms | P99 ms | 1% low FPS | 最长 ms |
|---|---:|---:|---:|---:|---:|
| A 查找优化 | 34.509 | 37.4 | 44.4 | 14.55 | 321.8 |
| B 原入口 | 34.331 | 37.5 | 44.5 | 20.00 | 74.3 |

第 3,007 帧在 A 侧，进入驱动 275,894 次、696 次绘制、零调度等待、7.4 ms 主动让出。新的入口仍会出现超过 300 ms 的长帧。两轮的整帧收益方向不一致，保留实验源码、差分与报告，清理试验构建，试玩默认入口维持原组合版。
