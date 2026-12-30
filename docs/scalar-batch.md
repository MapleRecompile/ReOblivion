# JS 端连续处理同步标量导入

[运行时](../web/host/runtime.mjs)提供有界的 pollBatch。它只在已验证的固定标量导入成功后继续运行。单次调用以剩余量子和外层轮询次数为限，单线程最多 32 次。每个客体入口仍独立调用一次 w.run，沿用原块预算、栈帧检查、标量提供者和计数器。普通导入在同一批内最多执行一次，随即将结果交回外层。旧驱动没有实时停止地址、可变拦截及非连续桩走原处理。默认试玩在[开场牢房](prison-draws.md)自动开启批处理，其他场景仍用逐次 poll。

- 逐次记账版复用原来的 handle 和 completed，只给快速标量入口一个专用成功标记。每次提交正常更新线程状态。
- 合并记账版从原函数提取地址检查、栈读取、操作和寄存器提交。用 finally 在批末、异常和转回普通路径前发布实际完成的次数、末次调用点、EIP 和 ESP。它假设批内没有读取调度器快照的观察者，不能替代逐次跟踪。

[差分测试](../tests/perf/scalar_batch.mjs)在同一份 Wasm 的不同实例中比较同等次数的原始 poll。核对完整 CPU 区、停止状态、调用计数、线程与部分栈及数据。覆盖 32/4/1 次按量子分段、未映射入口、块预算、非对齐客体栈、操作数与调用栈重叠、错误返回地址和非法地址、未就绪 I/O 和临界区争用重试。单次 step 和 poll 保留原路径。

## 复现

从仓库根目录运行。需要既有的初始化布局、与其配套的 Wasm 和室外计数报告。脚本复制 JS 到临时目录，退出时清理。用 --pairs 0 仅运行差分。

```sh
python3 -B -m tools.perf.scalar_batch build/fps-stack-single/candidate --pairs 3
python3 -B -m tools.perf.scalar_batch build/fps-stack-single/candidate --charge --pairs 3
```

[夹具](../tools/perf/scalar_batch.mjs)在 0x401027 处执行真实 RET，到达下一条预先写入的导入桩。另有一条挂起线程。用[稳态 43 个间隔](../reports/tes4-1.0.228-cb6aa2fb/walk-import-runs.json)的八类调用占比，按每 480 次分作 140 对加减、62 对临界区进出、8 组 TLS 三连和 52 次线程号查询，固定种子打乱各组。混合组按批长直方图各桶数量除以 42 后取整，在各段间插入 InterlockedExchange 近似不支持的调用，末段补足到完整序列。实际顺序、跨线程等待、调用地址和导入之间的游戏计算均未复现。

基线逐次调用 poll，候选使用可重用的计数对象。每个外层窗口第一次最多执行一步，以后不跨过每 2,048 步的检查位置。每次返回检查完成状态，每轮校验栈顶、EIP、各符号完成次数、引用计数、锁、LastError 和线程切换数。未执行真实 Present、音乐服务或事件循环让出。

## 低命中时回到普通 poll

--adaptive 只改变计时夹具的外层控制。每个 2,048 步窗口如果需要超过 1,024 次 pollBatch，后续七个窗口用原来的 poll，再试一个窗口。窗口长度与 7 次冷却都是实验参数。对照也按窗口分组，但始终逐次执行。代码见 [windows](../tools/perf/scalar_batch.mjs)，它是纯同步计时夹具，遇到等待会报错，不能直接用作试玩循环。

```sh
python3 -B -m tools.perf.scalar_batch build/fps-stack-single/candidate --charge --adaptive --pairs 3
```

## 结果

基线 46eac54，栈合并 Wasm d8300c31d256，Node v25.6.0。每种条件六个进程，正反载入各三次。每个进程交错预热八轮、计时十一轮，每轮基线与候选各一次。每个进程对两侧耗时和同轮耗时比分别取中位数，再跨进程各取中位数。CPU 使用 process.threadCpuUsage 计时。混合组为 62,444 次调用，其余两组各 48,000 次。

| 记账 | 输入 | 逐次 poll CPU ms | 批量 CPU ms | 配对 CPU 变化 | 配对墙钟变化 | CPU 更快进程 |
|---|---|---:|---:|---:|---:|---:|
| 逐次 | 混合 | 2.650 | 2.673 | +0.28% | +0.01% | 2/6 |
| 逐次 | 全标量 | 1.826 | 1.592 | −13.02% | −12.93% | 6/6 |
| 逐次 | 全未命中 | 2.953 | 3.273 | +9.97% | +9.86% | 0/6 |
| 合并 | 混合 | 2.823 | 2.622 | −5.55% | −6.25% | 6/6 |
| 合并 | 全标量 | 1.900 | 1.412 | −25.32% | −25.22% | 6/6 |
| 合并 | 全未命中 | 3.063 | 3.629 | +18.11% | +17.98% | 0/6 |
| 合并与冷却 | 混合 | 3.063 | 2.766 | −9.71% | −12.30% | 6/6 |
| 合并与冷却 | 全标量 | 1.946 | 1.448 | −25.39% | −24.26% | 6/6 |
| 合并与冷却 | 全未命中 | 3.062 | 3.334 | +4.25% | +7.38% | 0/6 |

合并记账在混合回放中稳定降低 CPU 时间。冷却后的未命中回退较小，但仍有 6/6 个进程变慢。两种外层循环各有自己的基线，不能将 −9.71% 与 −5.55% 的差额解释为冷却策略的收益。混合组两项差值约为每 6.2 万次调用 0.20 和 0.30 ms。这里只测了真实导入桩和合成调用方，不能据此推算整帧收益。

差分还覆盖了第二次进入驱动抛出异常，确认批首已提交的调用不会重放，32 次量子的剩余次数为 31。

## 1080p 室外同场实测

[验收脚本](../tools/perf/scalar_soak.py)使用栈合并版 `d8300c31d256`，两个路径共享同一个 Wasm 实例、游戏状态及调度器。A 为逐次轮询，B 为合并记账和低命中冷却。每轮在出门、自动存档、重启继续与步行后转镜 60 秒。每个 30 秒窗口舍弃前 32 个间隔和不满八帧的尾组，比较组内 A 与 B 各四帧的均值。此处差值为 A−B，正数表示 B 快。时间单位 ms。

| 次序 | B 较快 / 总组数 | 前 / 后窗组差中位 | 总组差中位 | 扣等待和让出后 | A / B 均值 | P95 A / B | P99 A / B |
|---|---:|---:|---:|---:|---:|---:|---:|
| [ABBABAAB](../reports/tes4-1.0.228-cb6aa2fb/scalar-soak-1920x1080-d8300c31d256-local.json) | 162 / 191 | 1.500 / 1.475 | 1.475 | 1.450 | 38.127 / 36.891 | 40.9 / 40.6 | 49.9 / 50.0 |
| [BAABABBA](../reports/tes4-1.0.228-cb6aa2fb/scalar-soak-reverse-1920x1080-d8300c31d256-local.json) | 165 / 187 | 1.813 / 1.650 | 1.700 | 1.675 | 39.585 / 37.148 | 46.3 / 43.0 | 77.0 / 54.0 |

正序入组绘制次数 A 637,014，B 637,062，反序 A 622,309，B 622,349。把启动和不完整组也算入，B 的全部驱动入口分别为 53,942,051 和 52,380,889 次。按批内轮询步数减去批次数，外层少执行约 52.96% 和 53.46% 的迭代。每一步仍进入 Wasm 并执行原来的检查。

完整正序 1,599 个间隔、26.62 FPS、最长 95.3 ms，反序 1,563 个间隔、26.03 FPS、最长 187.8 ms。两轮均包含 A 和 B 的帧，全部超过 16.67 ms。两轮共四次启动静音音乐没有欠载。载入时有其他测试，采样时已结束。

实测使用 `8acadc3` 的临时宿主方案。后续将相同批量语义整理到公共运行时，复用标量调用帧校验与返回提交，增加强制让出检查。下列命令现使用公共实现，同一份报告文件需指定尚未占用的路径。上表数据只代表整理前的对照。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.scalar_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output build/scalar-first.json
.venv/bin/python -m tools.perf.scalar_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output build/scalar-reverse.json --reverse-pair
```

## 试玩开关和重启验证

在仓库根目录运行 `REOBLIVION_PLAY_BATCH=1 node tools/play.mjs`。省略环境变量后重启本地服务即可恢复原逐次轮询。开关只改变[试玩 Worker](../web/play-worker.mjs)的执行方式，兼容现有画质、音乐、资源和 Mod 档位，不改变存档名称空间。低命中策略在[独立模块](../web/play-poll.mjs)中实现。每次限制到下一个 2,048 步边界，计数不超过窗口的一半才在下一窗口继续批处理。遇到等待、Present 或其他普通调用即交还外层。需要观察每个入口时继续使用 step 或带观察器的 run。

[试玩页 Chrome 验收](../reports/tes4-1.0.228-cb6aa2fb/play-settings-batch-restart-local.json)使用整理后的公共实现、独立临时配置、640×480 和 `build/post` 的 `58b43e8112c0`。首次启动在 181 个菜单帧内打开字幕，保存版本 2。重启后读回版本 2，在 196 帧内关闭字幕并保存版本 3。两轮各有 6 次带可播放 PCM 的声音事件。启用批量路径时分别用 2,024,434 和 2,047,935 次外层调用处理 56,669,825 和 56,714,606 次轮询。没有对听感或持续室外帧率作此推论。

```sh
REOBLIVION_SCALAR_BUILD=build/fps-stack-single/candidate node --test tests/perf/scalar_batch.mjs tests/perf/play_poll.test.mjs
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_play_settings --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --batch --report
```

## 公共实现复测

基于 `23b857a` 的公共运行时复测，使用相同栈合并 Wasm、Chrome 159、1920×1080 原画质和两次独立重启读档。A 为逐次 poll，B 为批处理。每窗 32 个预热间隔和尾部不完整组仍只计入全程数据。表中时间单位 ms，差值为 A−B。

| 次序 | B 较快 / 总组数 | 前 / 后窗组差中位 | 总组差中位 | 扣等待和让出后 | A / B 均值 | P95 A / B | P99 A / B |
|---|---:|---:|---:|---:|---:|---:|---:|
| [ABBABAAB](../reports/tes4-1.0.228-cb6aa2fb/scalar-soak-public-1920x1080-d8300c31d256-local.json) | 154 / 189 | 1.313 / 1.725 | 1.475 | 1.550 | 38.755 / 37.263 | 46.4 / 45.2 | 58.8 / 60.5 |
| [BAABABBA](../reports/tes4-1.0.228-cb6aa2fb/scalar-soak-public-reverse-1920x1080-d8300c31d256-local.json) | 170 / 190 | 2.150 / 1.800 | 1.875 | 1.825 | 38.646 / 36.591 | 45.2 / 41.1 | 63.5 / 49.2 |

完整正序共 1,579 个间隔，26.29 FPS，39 帧超过 50 ms，最长 116.3 ms。反序共 1,593 个间隔，26.53 FPS，31 帧超过 50 ms，最长 98.4 ms。两轮均无 16.67 ms 以内的间隔，四次启动静音音乐均无缓冲欠载。加载阶段有编译和微测，采样前结束。外层迭代数在 B 帧分别少 53.28% 和 53.05%，入组可编程绘制次数分别多 4 和 23 次。普通帧的改善可重复，P99 在正序略长。两轮均为交替帧，不能当作单独使用 B 时的 FPS。保留逐次轮询作为默认值。复测不包含下节的绑定表优化。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.scalar_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output build/public-first.json
.venv/bin/python -m tools.perf.scalar_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output build/public-reverse.json --reverse-pair
```

## 提前筛选允许批处理的绑定

[宿主入口](../web/host/startup.mjs)在加载时另建批处理表，只收录签名匹配、固定、不需要立即让出的标量绑定。批处理遇到不支持、未对齐或不连续的地址不提交，继续交还普通入口。标量退役统一写入寄存器并计数，只有普通路径立即通知调度器。等待返回不提交。新增[回归测试](../tests/host/import_frames.test.mjs)检查强制让出、未命中与重复提交。

以 `23b857a` 的运行时为对照，使用栈合并 Wasm 和上面的合成序列。两侧均使用相同外层策略，每个进程预热 10 次，测量 15 次，按配对耗时比中位数统计，独立进程交替载入次序。单位为线程 CPU 时间的相对变化。

| 模式 | 进程数 | 混合 | 纯标量 | 全未命中 |
|---|---:|---:|---:|---:|
| 批处理与冷却 | 20 | −1.89% | −4.44% | +0.24% |
| 普通 poll | 12 | −0.73% | −1.57% | +0.90% |

混合批处理在 20 个进程中都更快，每 62,444 次约减少 0.05 ms。全未命中有回退，保留普通入口。这里没有单独测量此项对整帧的净收益。
