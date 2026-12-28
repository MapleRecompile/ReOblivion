# 在 x87 热块入口验证 TOP 和控制字

[小型生成器](../tools/perf/fpu_constant.py)按完整译文摘要固定四个 1.0.228 入口，包含读取、运算、写回、标志和跳转。原版与候选函数在同一临时模块内编译。候选在入口写入已验证相等的 TOP 和控制字常量，让编译器推导物理槽位与精度分支。保留逐次 x87 运算、标签、整数缓存和 NaN 处理。此前[矩阵实验](walk-cpu.md#矩阵与向量的-x87-临时值)手写了一套运算，遇非有限输入时提前回退。这里保留原译文顺序，允许输出覆盖输入、栈参数或返回地址。

进入候选前检查 TOP、完整控制字、客体基址、三个监视开关和每个输入输出的有效范围。先证明参数栈范围再读取栈参数。未通过时直接执行完整原块。上轮比较弹栈实验中，改变回退内部结构曾改变陷阱时可见的 CPU 状态。

```sh
.venv/bin/python -m unittest tests.test_fpu_constant
.venv/bin/python -m tools.perf.fpu_constant --top 0 --cw 0x37f
# 使用 fpu_entries 的报告时
.venv/bin/python -m tools.perf.fpu_constant --profile reports/tes4-1.0.228-cb6aa2fb/fpu-entries-1920x1080-d8300c31d256-local.json
```

按[入口报告](fpu-entries.md)训练窗排名前 32 的 PC 各自取最常见组合。其余 PC 使用训练窗全局组合，不推定这些 PC 的实际命中率。[差分](../tools/perf/fpu_constant.mjs)比较完整 CPU、4 KiB 测试区、脏区结构及陷阱消息，覆盖不同 TOP、控制字、非有限数、错位访问、部分重叠、监视和越界。计时每批 50,000 次，恢复入口 ESP 和 TOP。分别测量状态匹配及故意错开 TOP 一位的负对照。每组按 ABBA 和 BAAB 交替，两侧各取两批均值。跳过六组后保留十三组，报告每组耗时比的中位数。固定输入、单块重复执行和命中计数都会影响结果。该测试不执行外部分派或调度，不验证多块预算，也不测量实际帧率。

## 1080p 采样选出的状态

四处均取 TOP 0、控制字 0x23f。下表是一次 Node 小模块测试，时间为每块纳秒。命中时间比先在组内计算再取中位数。故意错开 TOP 时的时间比在 0.999–1.007 之间。

| PC | 留出状态匹配 / 样本 | 原版 | 候选 | 命中时间比 | 更快组数 |
|---|---:|---:|---:|---:|---:|
| 4763a0 | 未单列 | 17.70 | 14.15 | 0.737 | 12/13 |
| 708901 | 1932 / 1932 | 16.23 | 12.12 | 0.742 | 13/13 |
| 7170c0 | 1629 / 1629 | 37.45 | 29.38 | 0.790 | 13/13 |
| 717120 | 1193 / 1193 | 37.00 | 29.42 | 0.795 | 13/13 |

每块 1,568 组输入共 6,272 组差分一致，含 600 次相同越界陷阱。状态匹配不能说明所有地址范围和观察条件也通过。测试只涉及四块，不能将时间比外推到全部 x87 指令。

## 配对模块

[配对生成器](../tools/perf/fpu_pair.py)从栈合并版 d8300c31 的活动区里提取这四个原块，核对摘要后写入私有 prefix.cpp。B 使用 run，A 使用 run_prefix。对已开启观察的调用，A 直接走 B。仅在外层分派恰好交给这四个 PC 时检查专用入口，普通区内部的直接跳转仍执行原实现。候选块之后按原条件检查故障、预算和实际 EIP，匹配区内目标时扣减一块并转交原区。调用期间不递归进入新入口。

```sh
set -o pipefail
.venv/bin/python -m unittest tests.test_fpu_constant tests.test_fpu_pair
.venv/bin/python -m tools.perf.fpu_pair --output build/fps-fpu-constant/pair
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-fpu-constant/pair
node tools/perf/fpu_pair.mjs build/fps-stack-single/candidate build/fps-fpu-constant/pair
```

配对版 739b67c41f44 的 8,993 个有界热入口各 8 组输入，71,646 次预算用尽、270 次相同陷阱、28 次其他相同停点。排除 49 个不定长 REP 入口。另用 llvm-objdump 核对两构建 recomp_store_hooks 中的观察区基址字段 1080994624 和首个脏区 1080994640。[定向差分](../tools/perf/fpu_pair.mjs)对独立原版和配对两个入口核对完整 CPU、4 KiB 测试区、脏区上下界、PC、最后执行块、停点与异常。3,736 组通过，含 624 次相同陷阱、208 次记录脏区、156 次分割预算与连续执行对照。分割预算只覆盖两个矩阵入口返回到动态导入以及 708901 的两个分支目标 708935、70895d。未逐字节核对其余客体内存。

## 首轮浏览器对照

使用[室外存档快测](quick-soak.md)的 1080p、`--batch --paired-soak --soak 30`，不切换当前玩家版本。[首轮报告](../reports/tes4-1.0.228-cb6aa2fb/quick-fpu-constant-30-1920x1080-739b67c41f44-batch-local.json) 转镜前耗时 122.25 秒，整段混合帧率 27.75 FPS。834 个帧间隔均超过 16.67 ms，音乐欠载 0。首窗去掉 32 帧预热后，保留 100 组 ABBABAAB。A、B 各 400 帧，帧间隔中位数分别为 35.1、35.6 ms，P95 分别为 39.3、40.1 ms。逐组平均耗时之差 A−B 的中位数为 −0.375 ms。单次、单一顺序和共享实例均限制结论，尤其是 B 有一次 95.4 ms 长帧，不能把本轮的均值差直接归因于四个浮点块。

### 反序复测

[反序 30 秒报告](../reports/tes4-1.0.228-cb6aa2fb/quick-fpu-constant-30-1920x1080-739b67c41f44-reverse-batch-local.json) 使用另一份隔离浏览器配置和同一测试存档，追加 `--reverse-pair`。834 个混合间隔，平均 27.74 FPS，音乐欠载 0，全部间隔超过 16.67 ms。预热后 A、B 各 400 帧，100 个完整 BAABABBA 组。A−B 组差中位数 −0.538 ms，扣除等待与让出后 −0.375 ms。P50 为 35.0 / 35.6 ms，P95 为 40.4 / 39.4 ms，P99 为 46.9 / 49.9 ms。两个顺序都改善了中位数，但 P95 方向不一致。扩大到更多热块之前，需要用独立单入口版区分真实计算收益和编译布局效应。
