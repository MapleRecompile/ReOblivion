# 室外长帧的游戏 Worker 样本

[实测记录](../reports/tes4-1.0.228-cb6aa2fb/spike-cpu-d9d2d7b2943e-100.json)来自原版 1.0.228、`d9d2d7b2943e`、Chrome 159、640×480 WebGPU、本机分页和静音输出。重启后继续自动存档并通过室外步行检查。约第 104 秒结束的第 3,097 帧用了 380.3 ms，完成 706 次可编程绘制和 362,145 次导入调用，未丢失调用记录。调度器等待为零，主动让出 0.3 ms，没有资源页到达。音乐欠载为零。采样和调用计数有开销，这一轮不用于测正式 FPS。

[采样器](../tools/perf/spike_cpu.py)在本机隔离 Chrome 的游戏 Worker 里按 100 µs 请求 V8 栈顶采样。只在转镜第 91 到 117 秒开启，两个约 10 ms 的 JS 标记分别位于开启后和结束前。通过标记开始和结束时刻及其内部样本估算两个时钟的偏移，交集为 91,028.58 到 91,030.71 ms。再从双方时钟都归属该帧的区间头尾各扣 1 ms。对照取前后两段各 900 ms，与长帧两侧各隔约 100 ms。原始栈、时间序列、临时浏览器数据会在退出时清理。

| 独占栈顶 | 前段 5,653 样本 | 长帧 2,410 样本 | 后段 5,710 样本 |
|---|---:|---:|---:|
| 热区 zone | 44.44% | 26.56% | 44.38% |
| 低频块 fn 和单元入口 unit | 10.58% | 33.40% | 9.95% |
| run 和 dispatch 分派 | 12.52% | 29.92% | 12.15% |
| JS | 24.32% | 8.63% | 24.90% |
| 全部游戏 Wasm，含前三行及其他 Wasm 辅助函数 | 67.84% | 89.92% | 66.83% |

长帧中 `run` 有 434 个样本，`dispatch` 有 287 个，`zone_0041cc00` 有 172 个，`zone_00968200` 有 114 个。两个较热的低频单元 `unit_00665072` 和 `unit_0066a6df` 分别有 75 和 61 个样本。每个单元包含多个块，这个结果尚不能指定应提升的块。

进入和离开临界区各 143,330 次，其中 80,220 次进入后返回到 `0x41cd8e`。但 `critical.mjs` 只占 22 个独占样本。这个占比不包括调用链上其他开销。结合[查找函数的反序对照](bitmap-lookup.md#反序复测与决定)，下一步优先找出该帧中大量执行、但日常步行采样遗漏的块。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.spike_cpu --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --interval 100 --build build/fps-pair-store-single/candidate --output build/spike-cpu.json
```

前两次尝试中，一次场景状态检查失败，原错误没有细分原因。另一次只使用 console 调用时刻，无法约束采样时钟偏移。两次均未用于表中统计。现已细分场景检查并增加时间标记。采样标记会影响所在帧，不能将其计入普通帧性能推断。

## 高负载帧的译块采样

[另一次独立回放](../reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json)在第 2,850 帧记录 306,501 次驱动进入和 681 次绘制，耗时 408.7 ms。第 104.28 秒结束，零调度等待，0.9 ms 主动让出，没有资源传输。此回放用于取得地址分布，期间另一次验收开始加载，不能将其时长当成单独跑分。

[采样驱动](../tools/perf/spike_blocks.mjs)只在第 91 到 117 秒观察。单帧前 80,000 次进入驱动不采集。超出后按平均 128 个已执行块的几何间隔取样。拆开的预算在同一执行入口内消费，不强迫调度器换线程。只保留进入次数最多一帧的 PC 直方图。145,143 个样本中有 50,686 个来自现有 9,042 个热块之外，占 34.92%，共 2,728 个不同的冷块。

前五个冷块 `0x66abbd`、`0x66abaf`、`0x66aba8`、`0x66abe0`、`0x66abed` 属于同一个循环，合计 8,352 个样本，占冷块样本 16.48%。该循环沿 EDI 指向的链表移动，逐项检查索引范围并做浮点比较。这些 PC 属于上次 CPU 采样靠前的 `unit_0066a6df`。执行次数和独占耗时是两个指标。

按交替样本分组。只用第一组中至少出现八次的冷块构建候选。保留点积、成对写回和已有循环特化区。训练组命中 22,144 次，另一组的 25,354 个冷样本覆盖了 21,938 个，占 86.53%。同帧交替样本共享游戏状态，仍需独立回放验证。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.spike_blocks --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-pair-store-single/candidate --output build/spike-blocks.json
.venv/bin/python -m tools.perf.zone_spike reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --minimum 8 --output build/fps-spike/pair
set -o pipefail;.venv/bin/python -m tools.perf.spike_entries reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --minimum 8 | node tools/perf/spike_entries.mjs build/fps-pair-store-single/candidate build/fps-spike/pair
```

[扩区工具](../tools/perf/zone_spike.py)新增 559 块，建 47 个新区、扩展 30 个现有区。配对产物 `6a742ea8b2d5` 中 B 保留原入口，A 将这些译块纳入热区。独立实例逐项比较 559 个新入口和 181 个受影响的旧入口，每个八组输入，5,920 组均完成单块执行且 CPU、停点和 12 KiB 测试区一致。旧入口 `0x72f872` 包含可变次数串操作，未纳入该项合成输入检查。

## 在同一帧内比较新增译块

[实际回放](../reports/tes4-1.0.228-cb6aa2fb/spike-trial-6a742ea8b2d5-8.json)使用相同游戏版本、本机分页、Chrome 159、640×480 WebGPU。试验中使用新 COM 地址索引，B 为原组合版 `run`，A 为加入 559 个热块的 `run_prefix`。未叠加栈合并。两端共享游戏状态与预算，未跳过游戏逻辑。第 3,036 帧用了 293.2 ms，执行器进入 267,778 次，688 次绘制，异步等待为零，主动让出 0.1 ms。整段 120.048 秒共 3,521 个帧间隔，合计 29.33 FPS，13 帧超过 50 ms，一帧超过 100 ms，音乐欠载为零。

[测试驱动](../tools/perf/spike_trial.mjs)先按每帧 ABBABAAB 顺序选入口。单帧超过 80,000 次进入后，改成每 512 次进入为一批，按 ABBABAAB 交替。保留原调度器决策，仅在驱动调用间切换。批次耗时包括期间的 JS 和主动让出等，未测量纯 Wasm CPU 时间。

- 后半段共 45 个完整八批组，A 和 B 各 180 批。平均每批 A 为 0.461 ms，B 为 0.531 ms。A−B 组内平均差的中位数为 −0.075 ms，A 更快 31 组，B 更快 11 组。按均值计算，该段下降 13.18%。
- 普通帧排除各段前 32 帧、末端不完整组和包含混合帧的整个八帧组。421 组中 A 更快 308 组，B 更快 109 组，两侧各 1,684 帧。平均耗时 A 为 33.737 ms，B 为 34.242 ms。组差中位数 −0.450 ms。
- 一次进入执行器的工作量会随场景变化，批次数也不等于退休块数。单次独立回放不能证明所有长帧都有相同收益，293.2 ms 是混合执行结果。暂不调整试玩的热区清单。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.spike_trial --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-spike/pair --output build/spike-trial.json
```

## 交换顺序复测

[反序报告](../reports/tes4-1.0.228-cb6aa2fb/spike-trial-6a742ea8b2d5-8-reverse.json)使用同一命令加 `--reverse`，顺序为 BAABABBA。120.054 秒共 3,460 个间隔，合计 28.82 FPS，18 帧超过 50 ms，一帧超过 100 ms，音乐欠载为零。第 2,988 帧用时 280.1 ms，316,882 次驱动进入、697 次绘制、零调度器等待和 0.5 ms 主动让出。

- 长帧超过 80,000 次进入后，保留 57 个完整组，每个入口各 228 批。每批 512 次进入，平均耗时 A 为 0.333 ms，B 为 0.489 ms，按未舍入均值计算减少 31.87%。A−B 组内平均差的中位数为 −0.100 ms，A 更快 47 组，B 更快 6 组。
- 普通帧保留 414 组，A 更快 342 组，B 更快 69 组。平均耗时 A 为 34.128 ms，B 为 35.028 ms，组差中位数为 −0.813 ms。
- 两次回放的局部收益方向一致，均基于 `d9d2d7b2943e`，尚未与栈合并版叠加。不能将两项节省相加，也不能将单批节省直接外推至整个长帧。后续组合需要对相交的 30 个扩展区保持原有栈处理，重复 CPU、异常、地址覆盖和独立浏览器验收。
