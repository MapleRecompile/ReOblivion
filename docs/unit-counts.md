# 冷分派在常规帧和锁峰帧里的实际调用

[前一次栈顶采样](outdoor-spike.md)发现锁峰帧中约四分之一的样本位于冷单元选择函数。栈顶样本无法直接给出调用次数，且先前的直方图不保留先后顺序。

## 采集范围和限制

- [计数构建](../tools/perf/unit_counts.py)核对七项带符号版摘要、函数名、类型和调用目标。在 381 个单元和外层 dispatch 的局部变量声明后各加一个 32 位计数器。以外层调用次序记录最近 4,194,304 个 PC。新增独立的固定内存，257 个 Wasm 页，原有游戏内存及客体地址不变。Wasm 增大 6,504 B，只在本机诊断时生成。
- [对照检查](../tools/perf/unit_counts_check.mjs)覆盖 14 组输入，实际进入分派 9 次。检查四个独立单元、空洞、映像范围外、热入口、零预算、计数和记录回绕，核对寄存器、停止状态与最终 1 GiB 客体内存。
- [采样器](../tools/perf/unit_soak.py)沿用三页读取、短视距、降低光照、后台寻路、合并绘制、锁缓存、异步音乐和定时提升，完成四段各约 30 秒的转镜。每帧记录外层计数增量，每段分别保存所有单元的总增量。按无符号差值计算，拒绝逐帧合计和分单元合计不符的报告。
- 每段预先选定第 256 帧，保留 0x65eded 和 0x66000a 两个单元的有序调用。每段最多保留 32,768 个地址，常规回放要求未截断。另取全程锁次数最多的第一帧，保存所有单元的计数、最高频的 128 个 PC 和 0x630000 单元最多 65,536 个有序调用。收集排序在转镜结束后执行。探针会影响运行时间，不能将这轮数据用于帧率验收。
- [局部表](../tools/perf/unit_window.py)沿用[旧直方图](cold-map.md)训练侧选出的两个高频范围。进入单元后先对偏移做一次小型 `br_table`，已知入口直接调用，范围内空洞返回失败，超出窗口执行原函数体。与[整单元分支表](outdoor-spike.md#单元内部的分派微测)分开计时。

## 复现

在仓库根目录准备[室外存档和对象缓存](combined.md)，选择尚未使用的输出目录。

```sh
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/units-probe/base
.venv/bin/python -B -m tools.perf.unit_counts --base build/units-probe/base --output build/units-probe/counts
node tools/perf/unit_counts_check.mjs build/units-probe/base build/units-probe/counts
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.unit_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/units-probe/counts --output build/units-probe/turn.json
.venv/bin/python -B -m tools.perf.unit_replay --build build/units-probe/base --report build/units-probe/turn.json --output build/units-probe/bench.json
.venv/bin/python -B -m unittest tests.test_unit_counts tests.test_unit_window tests.test_unit_probe
```

## 计数结果

[本机 1080p 回放](../reports/tes4-1.0.228-cb6aa2fb/unit-counts-io3-120s-1920x1080-bb40c83f8016-local.json)的 7,161 帧一共进入冷分派 235,197,319 次。每段剔除第一个间隔、显式等待和超过 50 ms 的间隔后，余下 7,031 帧平均 32,346 次。这里没有按收页与否进一步筛选。音乐最低缓冲 2,704 ms，调度欠载为零。

| 段 | 帧数 | 冷分派次数 | 段内第 256 帧的分派次数 | 两个候选单元在该帧的调用次数 |
|---|---:|---:|---:|---:|
| 1 | 1,564 | 50,211,065 | 33,623 | 283 |
| 2 | 1,830 | 59,127,921 | 30,529 | 283 |
| 3 | 1,920 | 62,331,743 | 30,222 | 278 |
| 4 | 1,847 | 63,526,590 | 30,100 | 275 |

四段排名前三的冷单元相同。0x720008 合计 14,049,303 次，0x780260 合计 9,572,209 次，0x88001a 合计 8,031,368 次。下一次常规帧选址应先检查这些单元，不应再用较早的留出直方图推断当前构建会频繁访问哪些地址。

第 6,108 帧发生 95,461 次锁操作，耗时 127.801 ms，无显式等待，主动让出 0.2 ms。该帧共 1,753,422 次冷分派，为常规帧均值的 54.2 倍。最频繁的单元依次是 0x4dad3e、0x55c75b、0x465fdf 和 0x630000，分别为 219,042、152,774、152,059 和 123,854 次。峰值帧的前两个 PC 为 0x467c50 与 0x467c54，各 71,666 次。它们属于同一链表的比较和前进逻辑，仅有直方图还无法证明每次都连续执行。

## 真实顺序下的选择器计时

[Node 25.6.0 结果](../reports/tes4-1.0.228-cb6aa2fb/unit-replay-f4c42011dcec-local.json)由[回放工具](../tools/perf/unit_replay.py)生成。保留单元内的调用顺序与重复地址，拼接四个固定帧。另将锁峰帧的 0x630000 单元前 65,536 次调用独立回放。每轮重复整数遍直至至少 24 万次调用，8 轮预热、20 轮交替计时、6 个独立进程。使用与前次[单元微测](outdoor-spike.md#单元内部的分派微测)相同的记录函数，逐地址验证调用目标、上下文参数、返回值和空洞。

- 0x65ffc0–0x65fffe 和 0x66000a–0x6601ff 在 107 和 1,012 次实际单元调用中分别命中 **零次**。所测微小差值仅包含回退路径和代码布局变化。后一个单元在四帧中反复出现的是 0x663082 等更靠后的地址。
- 0x630000 整表直接分支每次节省中位数 0.049 ns，120 轮中 67 轮更快。局部间接表反而多耗 0.494 ns，仅 4 轮更快。前缀有截断，不能代表整帧。保留原分派，先检查可跨多次循环减少分派的实际分支。

## 精简版常规帧的完整顺序

[独立诊断](../reports/tes4-1.0.228-cb6aa2fb/unit-ordered-list-io3-120s-1920x1080-23d68dc6a27d-local.json)在链表精简版上采集，使用相同版本的完整 Wasm 定位函数索引。两个输入和计数成品都锁定摘要。与未计数的精简版比较，新增 6,504 B。14 组定向测试通过，末态 1 GiB 客体内存一致。沿用散页三路、定时提升的测量路线，未使用新音乐消息试验。

用[旧 CPU 报告](outdoor-cpu.md)和[调用者分析](../tools/perf/cold_callers.py)按前两段的样本选出五个冷单元，后两段占 570 / 26,128 个非空闲样本。为避免只看单元命中数，本次每段保存第 256 帧全部冷分派地址，超过 40,000 条就拒绝分析。对照 381 个单元逐项核实数量。地址序列不含热区、宿主调用或任务边界，不能仅凭相邻位置证明实际直接跳转。

| 固定帧 | 帧间隔 ms | 显式等待 ms | 冷分派 | 相邻地址符合静态直接后继 |
| ---: | ---: | ---: | ---: | ---: |
| 256 | 17.101 | 0 | 29,572 | 13,416 |
| 1,886 | 16.000 | 0 | 30,426 | 14,036 |
| 3,541 | 17.000 | 0 | 28,858 | 13,549 |
| 5,149 | 18.101 | 0 | 28,384 | 13,350 |

[顺序分析](../tools/perf/unit_order.py)用前两帧选择静态直接后继对，直接 CALL 只考虑目标，不把返回地址当直接后继。排名前 20 对在后两帧出现 2,088 次，占 57,242 次冷分派的 3.65%。各帧从 0x787652 到 0x78766c 的相邻对均有 105 次。0x7df360 到自己的相邻对各有 102 次，最长连续仅四次。应先看完整调用上下文，再决定是否跨块合并。

## 用新采样选择局部跳转表

每个单元在前两帧至少进入 300 次，且最密集的连续 512 字节窗口至少覆盖其中一半，才加入试验。平局选起点较小者。若窗口超过单元最后一个有效入口，跳转表就在该入口结束。10 个单元入选。后两帧在这 10 个单元中调用 8,304 次，6,114 次落入窗口。其中 0x66000a 单元改用 0x66306e 起始窗口，命中 388 / 514 次。

[六进程 Node 微测](../reports/tes4-1.0.228-cb6aa2fb/unit-ordered-replay-23d68dc6a27d-local.json)从带符号版提取原有选择器，替换目标为可核对上下文的记录函数。按单元保留后两帧内部顺序，各进程覆盖 488,486 个新旧选择器调用校验。每轮至少 24 万次调用，8 轮预热和 20 轮交替对照。按各进程配对节省中位数再取中位数，乘以各单元在后两帧的实际调用数，总和除以二，每帧约省 727 ns。10 个窗口的函数体共增加 9,821 B，未计压缩。保留原选择器。该数值只估算独立分派成本，不能推断游戏帧率。

四窗共计 209,625,370 次冷分派，音乐欠载 0 次。第 5,562 帧出现 94,926 次锁命中，1,592,235 次冷分派，无显式等待，耗时 141.901 ms。诊断构建不参加性能验收。

```sh
.venv/bin/python -B -m tools.perf.list_miss --output build/units-probe/inlined && .venv/bin/python -B -m tools.perf.store_release --list-miss --build build/units-probe/inlined --output build/units-probe/inlined-lean
.venv/bin/python -B -m tools.perf.unit_counts --base build/units-probe/inlined-lean --named-list build/units-probe/inlined --output build/units-probe/ordered
node tools/perf/unit_counts_check.mjs build/units-probe/inlined-lean build/units-probe/ordered
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.unit_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --ordered-list --build build/units-probe/ordered --output build/units-probe/ordered.json
.venv/bin/python -B -m tools.perf.unit_order build/units-probe/ordered.json
.venv/bin/python -B -m tools.perf.unit_replay --ordered-list --build build/units-probe/inlined --report build/units-probe/ordered.json --output build/units-probe/ordered-bench.json
.venv/bin/python -B -m unittest tests.test_unit_order tests.test_unit_counts tests.test_unit_window tests.test_cold_callers
```
