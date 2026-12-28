# 连续 x87 二元运算与单精度写回

[静态筛选](x87-shapes.md)找到 100 个由两个单精度读、一次乘法或加法和一次
单精度写回组成的片段。此次只合并连续出现、可一次检查地址范围且无中间控制转移
的片段，保留既有点积热区。`0x6c6580` 和 `0x87194d` 在旧 Chrome 四组
CPU 样本中均进入独立冷块函数前十，扩区后已在热区中。

## 构建与语义

[私有生成器](../tools/perf/zone_pair_store.py)以 1439 区单入口点积版
`0f8d6e44` 为基础。配对版 `740fac6b` 在同一 Wasm 实例中比较两个入口。
**B 为原点积版 `run`，A 为新试验 `run_prefix`。** 385 个对象中，只有
driver.cpp 改变，另增 prefix.cpp。两个入口都保留 `0x716f30` 和
`0x749d40` 的点积处理。单入口基准的摘要不等于包含两个入口的配对模块摘要。

共覆盖 10 个译块的 43 次写回。只接受至少两个连续且完整匹配的片段。
地址限于寄存器或寄存器加非负常量，检查每个基址和组内最大访问范围，
只在完整地址范围有效、未开启监视和脏区跟踪时走新路径。其余情况进入
保留的整段原译文。不同结果之间保持原读写顺序，允许较早的写入覆盖
后续输入。没有把输入提前全部读入，也未跨越寄存器赋值、调用或分支。

每次运算使用原 NaN 处理与 `fx87` 舍入，按原指令选择 `reob_x87_store`
或 `fto_float`。各片段都只使用同一个临时物理槽，并在存储后弹栈。
因此在上述无中断条件下，仅在组尾写回该槽最后一次缩窄前的双精度值，
清零整数位缓存与精确标记，标为空槽。区入口、块预算、故障及出口检查不变。

## 验证和短测

[原始数据](../reports/tes4-1.0.228-cb6aa2fb/walk-zone-pair-store.json)和
[差分程序](../tools/perf/zone_pair_store.mjs)比较 13602 组 CPU 和内存结果。
十个入口均覆盖 8 个 TOP 和 16 种精度与舍入组合。另对下表三个入口加入
非有限数、次正规数、非对齐和别名用例，在可控返回路径检查越界、地址回绕、
预算拆分、未映射地址与动态导入停点。针对该摘要核对控制字段位置后，
又执行 12 组写监视和脏区比较。浮点存储保留脏区写入，`0x717040` 末尾
整数 REP MOVSD 命中监视时，两侧在相同位置陷阱停机。

| 入口 | B 原点积版 ms | A 试验 ms | 单次差值 ns |
|---|---:|---:|---:|
| 0x6c6580 | 4.199 | 3.324 | 13.35 |
| 0x717040 | 4.206 | 3.310 | 13.68 |
| 0x87194d | 3.502 | 2.557 | 14.42 |

每批由 JS 重置必要寄存器并调用 65536 次单块入口。五个独立 Node 进程，
每侧交错预热 6 批后各计时 21 批，取各进程中位数的中位数。
三条路径在五次测试中均缩短。整帧收益取决于实际访问次数及其他区域代价，
无法由短测百分比推算。

## 复现

使用本地 `generated/post` 对应的已验证源快照，输出到新的独立目录。
生成器仅用一个编译任务，临时源码随构建结束删除。

```sh
.venv/bin/python -m unittest tests.test_zone_pair_store tests.test_zone_dot tests.test_x87_shapes
.venv/bin/python -m tools.perf.zone_pair_store --output build/pair-store-trial
node tools/perf/zone_pair_store.mjs build/pair-store-trial
```

## 室外配对实测

[正序报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-740fac6b6dfc-wakes-pages-paired-poll-local.json)使用 1.0.228、Chrome 159、640×480、WebGPU、原始 Wasm 和本机未限速分页。自动存档、重启并继续游戏，完成 24 次移动轮询后开始计时。每个 30 秒窗口跳过前 32 帧，去掉末尾未满八帧的小组，A 与 B 以 ABBABAAB 顺序执行，共 412 组。两边都使用 `bf53c8cd` 的 WebGPU 模块。此处的测量独立于上述 Node 短测。

| 时段 | A 平均 ms | B 平均 ms | 组内 A−B 中位 ms | B 更快组数 |
|---|---:|---:|---:|---:|
| 0–30 秒 | 34.510 | 34.957 | −0.575 | 24/104 |
| 30–60 秒 | 35.193 | 35.737 | −0.575 | 34/101 |
| 60–90 秒 | 34.786 | 34.962 | −0.325 | 35/103 |
| 90–120 秒 | 34.707 | 34.493 | −0.450 | 32/104 |
| 合计 | 34.796 | 35.032 | −0.500 | 125/412 |

整段 3,434 个间隔平均 28.60 FPS，全部超过 25 ms。完整组每侧 1,648 帧，A 与 B 的 P95 分别为 38.1 与 38.2 ms。按总等待与主动让出的记录扣除，平均分别为 34.442 和 34.748 ms。两次静音音乐调度均无欠载。

第 2,952 帧结束于第 103.612 秒，耗时 328.4 ms，落在 A 侧。它与前后各两帧均有 677 次可编程绘制，但该帧进入 Wasm 驱动 332,431 次，邻近四帧为 58,100 至 59,512 次。没有异步等待或资源页到达。它仍计入均值和长帧统计。另一次[未配对的原点积版](audio-window.md#120-秒无模拟限速复测)也有相近时段的长帧，此前没有逐帧驱动调用计数，无法确认是同一原因。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --paired-soak --frame-io --soak-seconds 120 --dispatch build/pair-store-trial --report
```

## 反序与调用高峰

[反序报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-740fac6b6dfc-wakes-pages-spikes-reverse-paired-poll-local.json)将 `--paired-soak` 改为 `--reverse-pair --import-spikes`。对每 30 秒内已完成 stdcall 次数最多的一帧，记录调用地址与符号前 20 名。仅在临时验收路由注入，最多 524,288 次调用，溢出则拒绝报告。配对运行另核对该帧的时长、绘制数和驱动进入次数。此探针增加了调用记录开销，跨轮绝对耗时不可直接对比。

BAABABBA 顺序 404 组，每侧保留 1,616 个间隔，A 均值 35.384 ms，B 均值 35.749 ms。组差中位数 −0.375 ms，B 更快 134 组。四段组差中位数分别为 −0.325、−0.375、−0.488、−0.275 ms。最后一段 A 的均值仍较长，35.373 对 35.206 ms。整段 28.08 FPS，未达到 60 FPS。

| 30 秒段 | 峰值帧 | 帧耗时 ms | 已完成调用 | 可编程绘制 |
|---|---:|---:|---:|---:|
| 1 | 305 | 38.7 | 68,034 | 769 |
| 2 | 1,067 | 67.8 | 66,451 | 770 |
| 3 | 1,994 | 38.1 | 68,223 | 775 |
| 4 | 2,902 | 296.6 | 255,920 | 689 |

第 2,902 帧的 `0x401010` 进入临界区和 `0x401020` 离开临界区各 90,695 次，另有 `0x4529a0` 查询线程号 10,644 次。两处临界区地址都是共用包装函数。计数表明游戏当帧执行大量同步工作，不足以证明发生了锁争用。该帧没有调度器异步等待。

## 单入口构建与独立差分

```sh
.venv/bin/python -m tools.perf.zone_pair_store_single --output build/fps-pair-store-single/candidate
node tools/perf/zone_pair_store.mjs build/fps-dot-single/candidate build/fps-pair-store-single/candidate
node tools/perf/zone_dot.mjs build/fps-visits/candidate build/fps-pair-store-single/candidate
```

第一条命令需要原点积版及未创建的目标目录。该独立版本 `d9d2d7b2943e` 为 128,066,903 字节，比原点积版多 21,585 字节。构建器核对 384 个对象，只有驱动摘要不同。未新增导出或额外翻译单元。临时源码和链接文件仅在构建时存在。

第二条命令在两个独立实例中逐项比对 13,602 组 CPU、访存与停点结果。第三条另用原 1,439 区版核对组合构建的点积入口 20,013 组。两项均通过。独立版不写实验模块私有的监视控制地址。另用原配对产物复测 13,602 组和 12 组监视与脏区对照，均通过。

## 独立版室外复测

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --poll-soak --frame-io --import-spikes --soak-seconds 120 --dispatch build/fps-pair-store-single/candidate --report
```

[本机报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d9d2d7b2943e-wakes-pages-spikes-poll-local.json)使用 1.0.228、Chrome 159 WebGPU、640 × 480、本地按页读取和静音浏览器。读回自动存档后测量 120.05 秒，3,588 个帧间隔平均 33.46 ms，合 29.89 FPS。四段 p95 依次为 36.9、36.5、35.9、35.8 ms。13 帧超过 50 ms，其中一帧超过 100 ms。两次启动音乐缓冲欠载计数均为零，未验证听感。此轮带探针且没有远端限速，不能从跨轮 FPS 差值推断优化收益。

`--import-spikes` 额外按 `0x401010` 的返回地址分组。该包装直接跳转到导入，返回地址仍指向游戏调用者。每段保留调用最多一帧的前 20 个返回地址。第 3,102 帧用时 306.3 ms，693 次绘制，完成 295,751 次导入调用，进入和离开临界区各 111,254 次，调度器异步等待为零。

其中 65,929 次进入临界区后返回 `0x41cd8e`，占 59.3%，前三段的峰值帧分别只有 101、101、102 次。对应 `0x41cd10` 的查找函数，位图检查通过且线程本地缓存没有给出非空结果时，`0x41cd89` 对 `0xad5b00` 进入临界区，再遍历链表，命中后可更新缓存。下一步应分开计量缓存切换、遍历次数和跨 Wasm 导入成本。调用次数不能代表耗时占比，仍应保留同步语义。
