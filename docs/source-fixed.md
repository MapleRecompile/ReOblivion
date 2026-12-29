# 在间接转移出口直接调用固定入口

[独立生成器](../tools/perf/source_fixed.py)从延后链接的引用扫描版出发。在旧动态样本的 [64 个固定入口](entry-hash.md)中，为每个间接 CALL、间接 JMP 和 RET 来源保留至多两个目标。每条边要求前窗至少 128 个样本，同频时地址小者优先。排除本区、既有虚调用来源和配对的返回边，以及跳表和曾出现陷阱差异的区。筛选时不使用后窗次数。

本版有 62 个来源区、82 个来源块、87 条候选边、64 个目标。后窗匹配 61,278 条动态样本，其中间接 CALL 为 12,837，间接 JMP 为 3,215，RET 为 45,226。这是旧栈合并版的抽样。当前引擎会在区内继续运行，或者在到达这些出口之前用完预算。样本数不能代替实际命中数或帧耗。

## 运行路径

- 默认关闭。用导出函数 `route_select(1)` 开启，`route_select(0)` 关闭。`route_count()` 返回开启期间进入 run 的累计次数，按无符号 32 位计数。开关和计数使用 Wasm 全局变量。每次 run 读取一次开关，若已开启观察或脏区记录，则仍走原版。
- 只在路由选到来源区时按此次 run 的选择进入相应副本。保留原始热块、区内跳转和静态出口。动态出口在确认还有预算且没有故障时比较完整目标 VA。失配时回原 run，继续处理宿主、哨兵、非法地址和普通分派。
- 成功时扣除目标入口一块预算，用 volatile 写入上一入口地址，随后调用固定目标。目标副本来自注入前的活动区函数，保留原区内跳转，不能再次触发新的固定调用。原版与候选共用一个 Wasm 实例，路由分支、计数和代码布局对两者均有影响。

## 验证

前两条命令运行合成单测并核对样本选择。最后一条仅供单独构建私有配对版本，需要原始 generated/post、栈合并版和 emsdk。

```sh
.venv/bin/python -B -m unittest tests.test_source_fixed
.venv/bin/python -B -m tools.perf.source_fixed
.venv/bin/python -B -m tools.perf.source_fixed --output build/fps-source-fixed/candidate
```

[合成 Wasm 测试](../tests/test_source_fixed.py)检查开关、路由进入次数、预算 0、1、2 与 1,000,001、三种观察状态、无效目标、哨兵、源块故障和目标块陷阱时的 previous。真实生成的 driver.cpp 通过清单与 em++ 语法检查，摘要为 `c055b689a5cdf81dc198a94c3aff7c4bb97adbb6eeec6a5848653652c38cd16f`。这些检查未覆盖完整游戏中的寄存器陷阱现场和时序。

## 完整模块与定向验证

[结果](../reports/tes4-1.0.228-cb6aa2fb/source-fixed-wasm-1c13e280d513-local.json)使用延后链接的扫描版和可切换的候选版。仅 driver.cpp 的编译对象改变，模块增加 450,017 字节。88 次路由边界与 100,360 次通用执行对照均一致，覆盖 1、2、4、8 块预算。普通多块筛选要求在最后一步之前路径有界，未覆盖本次新增的间接边内部转移。

[定向测试](../tools/perf/source_edges.py)从译块提取 RET 前的栈变化及虚调用槽位，另有一个跳表。只使用写入摘要清单的两个 Wasm 和 87 行固定输入。三个含 REP 的目标和另外两个含 REP 的来源各自设置固定次数。通用筛选保持原样。

- 在[独立客体实例](../tools/perf/source_edges.mjs)准备 48 个栈上返回地址、38 个虚调用或间接跳转目标及一个跳表项。每条边分别在开关两种状态下用四个数据偏移、命中与失配目标、单块与双块预算执行。首块后实际停在预期地址，再用双块预算从同一起点验证后继。全程不在两块间覆写下一条指令。
- 另为两个 RET 来源加入 EDI 越界输入。两个来源均保留 EDI，下一块的首条指令才访问它。4 次预期陷阱的上一入口地址、寄存器与停机状态均相同。
- 各模式 1,400 组，共 2,800 组。700 次执行到预测后继，700 次正确回退至非法地址处理，余下 1,400 次在第一块后耗尽预算。每次核对 CPU、暂存区、状态及 PC，并在整轮结束时核对全部 1 GiB 客体内存。这些定向输入不能证明任意游戏状态等价。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --late --output build/fps-source/ref
.venv/bin/python -B -m tools.perf.source_fixed --output build/fps-source/trial
.venv/bin/python -B -m tools.perf.source_edges --reference build/fps-source/ref --trial build/fps-source/trial --output build/source-checks.json
.venv/bin/python -B -m unittest tests.test_source_edges tests.test_source_fixed
```

## 同一实例的逐帧 CPU 对照

[短视距配对记录](../reports/tes4-1.0.228-cb6aa2fb/source-fixed-distance-pair-1920x1080-1c13e280d513-local.json)使用原版 1.0.228、1080p、异步音乐、锁缓存和外部标量模块。[计时工具](../tools/perf/paired_clock.py)在同一 Chrome 实例交替开启和关闭新路由。第一个 30 秒窗口采用 ABBABAAB，第二个窗口采用 BAABABBA。去掉每窗开头 32 帧和末尾不足 8 帧的部分，在每组内分别计算四个 A 帧和四个 B 帧的均值，两者相减取中位数。正数表示开启时更快。CPU 测量采用[同一游戏线程](pump-clock.md)的时间戳，每帧对齐 Present，墙钟最大偏差 180 µs。

| 顺序 | 完整组 | 开启时 CPU 较少 | CPU 配对差 ms | 显示间隔配对差 ms | 平均 CPU 关闭 / 开启 ms |
|---|---:|---:|---:|---:|---:|
| ABBABAAB | 124 | 55 | −0.177 | −0.550 | 24.621 / 24.966 |
| BAABABBA | 111 | 52 | −0.079 | −0.300 | 25.924 / 26.137 |

两窗 A/B 绘制次数分别为 176,623 / 176,634 和 159,472 / 159,469。完整组里的 1,880 帧均仅线程 CPU 就超过 60 Hz 预算。开关计数核对了开启时进入 run 的次数，不能据此推断真正命中次数。两种顺序均无净收益，停止推广该分派改动。

全程混合运行 32.48 FPS，音乐最低余量 2,704 ms，欠载 0，未试听。这是带时钟记录的引用扫描版，采用短视距配对脚本，没有应用三页限速冷入口长测的全部配置。不可跨配置比较 FPS。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.paired_clock --chrome "$CHROME" --from-wasm "$SEED_SHA" --build build/fps-source/trial --output build/source-pair.json
.venv/bin/python -B -m unittest tests.test_locked_pair tests.test_pump_clock tests.test_paired_clock
```
