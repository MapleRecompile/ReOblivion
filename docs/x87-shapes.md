# 室外热区的 x87 临时值

[静态筛选结果](../reports/tes4-1.0.228-cb6aa2fb/walk-x87-shapes.json)
来自 `be6dc3f5` 对应的 723 区源码及 [1439 区选址](../reports/tes4-1.0.228-cb6aa2fb/walk-visits.json)。
只读取原区定义和按源码映射定位的新增译块，对照摘要检查所读文件。
[Chrome 样本](walk-cpu.md#chrome-室外分派复核)来自较早的 723 区构建。
按 PC 匹配只用于安排验证顺序，不能当作扩区之后的时间分布。

| 静态范围 | 入口 | 含 push/set/drop 的块 | 平衡片段所在块 | 片段 | 标签写入点 | 片段内写入点 | 可合并上限 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 原有 | 5052 | 545 | 160 | 195 | 2458 | 627 | 386 |
| 新增 | 3990 | 527 | 130 | 204 | 2644 | 715 | 481 |
| 合计 | 9042 | 1072 | 290 | 399 | 5102 | 1342 | 867 |

筛选器只认生成器的部分固定语句。每段从一次浮点压栈开始，读写的 ST 索引均须
落在本段已压入的范围内，最大深度为 8，第一次回到原深度即结束。未知调用、
分支和未识别的语句截断扫描。按 `fpush`、`fset`、`fdrop` 每处各写一次标签计数，
减去最大深度所对应的最终物理槽数得到合并上限。这里统计源码位置，未计编译器
消除的写入或路径热度。筛选结果不能直接授权改写。

## 下一轮候选

1. **先做三项点积。** 共有 8 段符合三个成对浮点读、乘法、两次 ST1 相加并弹栈、
   写回单精度并弹栈的固定次序。其中 7 段在 `0x716f30`，另 1 段在 `0x749d40`。
   前者在四次旧 Chrome 独立冷块函数采样中均居首位。每段 11 次标签更新
   可尝试只保留两个最终空槽。深一槽保留第三项乘积，浅一槽保留最终和。
   保留两次部分和的逐次舍入。每段单独提交结果，禁止提前读取下一段的输入。
2. **随后看单次二元操作加写回。** 有 100 段严格匹配。新增的 `0x6c6580`、
   `0x87194d` 各 7 段。一次压栈、结果写入、弹栈可只保留一个空槽及未缩窄的
   结果。三处重点函数（含 `0x716f30`）合计占四组旧 Chrome 游戏 Wasm 样本的
   1.77% 至 2.07%，其中还包含其他操作。预计只优化这些函数不足以显著改变帧率。
3. **独立处理比较。** 140 段符合读、比较、弹栈。复用 `fcom` 或 `fucom`，
   保留 C0/C2/C3、无效操作位以及两种比较对 NaN 的区别，尤其注意后继 FNSTSW。

四组 Chrome 的前六热区中，只有 `0x717000` 含上述标签写入。
[已有矩阵实验](walk-cpu.md#矩阵与向量的-x87-临时值)已覆盖其中两个入口。

## 实施边界

* 有 143 段使用了处理 NaN 载荷的辅助函数。保留原载荷和符号处理，
  或在执行任何副作用前对非有限输入回退。算术仍逐次调用 `fx87`，
  按原指令使用 `fto_float` 或 `reob_x87_store`。禁用重排和乘加融合。
* 26 段夹有整数寄存器加载，6 段在片段内先写后读。两类可能重合。
  首轮均排除。其余段也须核对地址范围、动态别名与顺序。保留监视和脏区路径，
  不在未验证的读写或可能陷阱的位置跨越状态更新。
* 原地保留块入口、预算和出口。任何回退必须在片段首个状态改变前选择。
  对所有 TOP 和精度、舍入组合做差分，包括弹出的物理值、整数位缓存、
  精确标记、空标签、状态字、写入顺序和故障时可见的 CPU。

```sh
.venv/bin/python -m unittest tests.test_x87_shapes
.venv/bin/python -m tools.perf.x87_shapes build/fps-wide/source reports/tes4-1.0.228-cb6aa2fb
```

## 三项点积配对原型

[差分和短测数据](../reports/tes4-1.0.228-cb6aa2fb/walk-zone-dot.json)
对应从 723 区 `be6dc3f5` 扩展得到的 1439 区单入口基准 `ad8d5668`。配对版 `0089467e` 在 `run` 上执行原始 1439 区逻辑，
`run_prefix` 仅切换 `0x716e00` 和 `0x749c00` 两个区。相对扩区构建，
385 个对象中只有 driver.cpp 改变，另增 prefix.cpp。常规验证仍检查
原始 regions.cpp 和分派器。未切换试玩构建。

[生成步骤](../tools/perf/zone_dot.py)只识别完整的三项点积语句，
遇到其他操作即断开。第一处七段连续，第二处一段。每组在执行前按寄存器
最大偏移检查完整地址范围，遇到低地址、越界、写监视、帧监视或脏区均执行
保留的原译文。每一段严格按原顺序取六个浮点数并写一次结果。
输入与栈输出可以重叠，下一段可能读取上段刚写的值。
直接复用原乘法的 NaN 处理及 `fx87` 的中间舍入，把乘法左值从已压栈的 ST0
改为同一个已读取的单精度值。连段结束时最后两个弹出槽分别保留末段最终和、
第三项乘积，清除整数缓存与精确标记，恢复空标签。其他槽位不变。
没有跳过后继控制流，未改变预算扣减或宿主停点。

[配对差分](../tools/perf/zone_dot.mjs)验证 20013 例，比较每次停止时的
完整 CPU、最后 PC、停因及来宾局部内存。覆盖 8 个 TOP 与 16 种舍入和
精度组合、非有限值与次正规数、随机位模式、非对齐别名、反向复制、
地址回绕、越界、预算拆分和动态宿主停点。另有 16 组监视和脏区对照，
仅在已核实字段地址的该摘要上写入控制数据。

| 入口 | 原版 ms | 点积 ms | 每次节约 ns |
|---|---:|---:|---:|
| 0x716f30 | 8.788 | 6.238 | 38.92 |
| 0x749d40 | 3.149 | 2.760 | 5.93 |

5 个独立 Node 进程，每侧交错预热 6 批后各计时 21 批，每批 65536 次
单块入口，取各进程中位数的中位数。两条路径均在五次测试中改善。
短测包含 JS 设置参数与进入 Wasm 的开销。实际帧率需另行用同实例
浏览器实绘验证，不能由表中百分比推算。

```sh
work=$(mktemp -d build/dot.XXXXXX)
.venv/bin/python -c 'from pathlib import Path; import sys; from tools.perf.play_dispatch import prepare; prepare(Path("generated/post"), Path(sys.argv[1]), "visits")' "$work/source"
.venv/bin/python -m tools.perf.zone_index "$work/source" "$work/pair" --cache build/obj-cache --dot
.venv/bin/python -m unittest tests.test_zone_dot tests.test_x87_shapes tests.test_zone_index
node tools/perf/zone_dot.mjs "$work/pair"
```

## Chrome 实绘配对

[正序记录](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-90-0089467e7a85-paired-poll-local.json)及[反序记录](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-90-0089467e7a85-reverse-paired-poll-local.json)均使用本机 1.0.228 和配对模块 `0089467e7a85`，无网络限速。Chrome 自动存档并重启，从 Continue 步行进入室外转镜。A 固定为点积候选 `run_prefix`，B 固定为原 1,439 区 `run`。同一模块共享内存，每帧只选择一次入口。每 30 秒重置顺序并去掉开头 32 帧和不足八帧的尾组。表中组差为每组 A 平均耗时减 B 平均耗时，再取中位数，负数表示候选更快。整段 FPS 包含全部间隔，不能代表独立构建的速度。

| 顺序 | 时段 | 组数 | B 更快组数 | A 均值 ms | B 均值 ms | 组差 ms |
|---|---|---:|---:|---:|---:|---:|
| ABBABAAB | 0–30 秒 | 101 | 27 | 35.043 | 36.064 | −0.600 |
| ABBABAAB | 30–60 秒 | 105 | 31 | 33.984 | 34.374 | −0.475 |
| ABBABAAB | 60–90 秒 | 103 | 25 | 34.496 | 34.988 | −0.625 |
| ABBABAAB | 合计 | 309 | 83 | 34.500 | 35.131 | −0.600 |
| BAABABBA | 0–30 秒 | 101 | 26 | 35.304 | 36.047 | −0.725 |
| BAABABBA | 30–60 秒 | 102 | 22 | 34.913 | 35.609 | −0.750 |
| BAABABBA | 60–90 秒 | 102 | 26 | 34.888 | 35.706 | −0.563 |
| BAABABBA | 合计 | 305 | 74 | 35.034 | 35.787 | −0.725 |

正序 2,583 个间隔、28.68 FPS，最长 100.8 ms。反序 2,540 个间隔、28.21 FPS，最长 74.9 ms。两次所有间隔均超过 25 ms。完整组内候选均值分别减少 0.631 和 0.752 ms。扣除显式等待和主动让出后，每帧差距约 0.643 和 0.603 ms。每轮同组 A/B 绘制次数差距低于 0.05%。不同帧的游戏状态并不相同，且模块内编译、代码布局和调度也会影响结果。

正序之前有两次无效尝试，一次未通过移动校验，一次在第 1,698 帧触发 [D3D9 绘制停点](gpu-hot-path.md#多顶点流与室外停点)。带诊断的正序运行未复现，反序运行已包含多流支持。各轮只在内部比较同一套宿主上的两个入口。未出现静音音乐欠载。请用上文生成的 `$work/pair` 复测。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --paired-soak --soak-seconds 90 --dispatch "$work/pair" --report
# 将 --paired-soak 换成 --reverse-pair 复测反序
```

## 独立构建

以 `generated/post` 为源，按原 1,439 区配置重建临时源，替换两区在驱动中的调用，保持 `run` 和 `run_watched` 导出。以下命令要求输出目录尚不存在，已有的 1,439 区版本只读用于核对全部对象。省略 `--visits build/fps-visits/candidate` 可以只对照 `build/post`。

```sh
.venv/bin/python -m tools.perf.zone_dot_single --output build/fps-dot-single/candidate --visits build/fps-visits/candidate
node tools/perf/zone_dot.mjs build/fps-visits/candidate build/fps-dot-single/candidate
```

本机生成 `0f8d6e443928`，128,045,318 字节，比 `ad8d5668558d` 多 8,691 字节。384 个对象中仅驱动不同。双目录检查分别初始化独立的 Wasm 和内存，按相同种子校验 20,013 组寄存器、浮点状态、PC、停点与数据。原配对模块复建摘要也一致，复测 20,013 组和 16 组监视及脏区对照均通过。监视控制字段的直接写入只用于已核对地址的配对模块。

### 独立运行实测

[Chrome 原始报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-90-0f8d6e443928-pages-poll-local.json)使用本机 1.0.228、640×480、原始 Wasm、无模拟网络限速，重启后转镜阶段无并行构建或其他游戏回放。复测命令如下。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --poll-soak --frame-io --soak-seconds 90 --dispatch build/fps-dot-single/candidate --report
```

| 时间 | FPS | 段内最差 10 秒 FPS | P95 ms | 最长 ms | 异步等待 ms |
|---|---:|---:|---:|---:|---:|
| 0–30 秒 | 28.12 | 27.8 | 38.2 | 76.4 | 128.2 |
| 30–60 秒 | 27.98 | 27.5 | 37.8 | 81.1 | 29.9 |
| 60–90 秒 | 26.60 | 23.9 | 38.7 | 629.5 | 1,080.9 |

前后两次出门步行分别为 23.94 和 25.36 FPS，静音音乐调度均无欠载。90.076 秒转镜共 2,483 个间隔，均值 36.28 ms，27.57 FPS。13 个间隔超过 50 ms，2 个超过 100 ms。第 1,726、1,727 帧分别用时 629.5、504.3 ms，其中等待 `stop.ready` 用时 584.0、454.4 ms，两帧收到的资源页均为零。此统计也包含非文件类的异步操作，具体原因尚未确定。即使扣去 1,239.0 ms 异步等待及 554.1 ms 主动让出，平均仍约 35.56 ms。所有间隔均超过 25 ms。

基于两次交替对照、独立差分和实绘通过，已将完整摘要加入本机试玩优先列表。性能差异以同轮配对为准。此前的 26.57 FPS 启用持久缓存与平衡限速，不能直接相减归因给点积。可用 `REOBLIVION_PLAY_DISPATCH=build/fps-visits/candidate node tools/play.mjs` 显式切回原 1,439 区版。基础构建、导出和线上环境均未改变。
