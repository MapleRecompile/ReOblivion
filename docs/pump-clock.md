# 同一游戏 Worker 上的逐帧 CPU 时间

[测量工具](../tools/perf/pump_clock.py)在本机临时 Chrome 配置中运行，复用 1.0.228 精简 cold 引擎、限速散页、三页读取、短视距、简化灯光、后台寻路、锁缓存和异步音乐。室外转镜 120 秒，分辨率 1920×1080。音乐策略只改临时路由。无头测试检查解码、非零信号和欠载，未试听。额外跟踪会影响帧耗，不能用本页结果代替试玩器的稳定性验收。

## 两套时钟

进场完成后再通过私有管道启动 Chrome 跟踪。等跟踪器确认后，在每次 Present 和音乐让出的起止点打标。帧时长和让出时长直接取相同标记的 `startTime` 差值。Chrome 跟踪中的 `ts` 给出墙钟间隔，`tts` 给出同一个线程实际占用的 CPU 时间。所有标记必须来自同一进程的同一个线程，帧号连续，音乐区间不可重叠，必须落在所属帧内。墙钟与 JS 时钟差异大于 1 ms 时拒绝整轮逐帧 CPU 分析。输出只存时长，不存原生线程号、跟踪原文或绝对系统时间。

- 普通帧剔除每个 30 秒窗口的第一帧、收到资源页的帧、显式等待和音乐让出所在帧。不设帧耗上限，仍包含普通调度让出。未收到页不代表未发出请求。
- CPU 时间可含同步游戏工作、异步回调和运行时开销。墙钟减 CPU 的差值可能包含多个原因。不能再从 CPU 中直接减去等待、让出或垃圾回收时间。
- 在同一个 Worker 上把已识别的垃圾回收、Wasm 编译和 JS 编译优化区间分别裁到每一帧及每次音乐让出。先在各类内合并重叠事件，再对全部事件取并集。统计的是墙钟覆盖，不包含其他线程的编译、解码或 GPU 执行，也无法涵盖所有浏览器内部工作。

## 首轮校准

[直排试跑](../reports/tes4-1.0.228-cb6aa2fb/pump-clock-pilot-io3-120s-1920x1080-76eefdad55d6-local.json)分别调用 `performance.mark` 和 `performance.now`，两次取样之间可能插入额外工作。6,211 帧中第 1、4,018、4,019、5,102、5,103 帧未通过对齐校验，因此不拿这轮比较逐帧 CPU 或评估直排收益。[回归测试](../tests/test_pump_clock.py)要求继续拒绝这组数据。

单独检查其中第 5,030 帧的音乐让出。前后标记间隔 203,076 µs，独立读数 203,100 µs。该区间线程 CPU 为 195,940 µs。此次普通优先级的任务无需等待定时器提升，仍然出现明显停顿，不能仅凭启动优先级或读页时长解释。此次校准没有同步记录 V8 事件，无法确认具体工作。

## 定时器回放

[有效记录](../reports/tes4-1.0.228-cb6aa2fb/pump-clock-timer-io3-120s-1920x1080-76eefdad55d6-local.json)共 5,849 帧，最大时钟差 192 µs。加载至转镜耗时 210.66 秒，转镜平均 48.73 FPS，最差连续十秒 44.6 FPS，P99 为 51.901 ms，1% low 为 9.08 FPS。音乐欠载 0 次，最低余量 2,679 ms。另有一次到达第四检查点后没有通过持久缓存校验，已排除，旧报错未保留具体计数。之后针对并发读页补充了[写入排空测试](../tests/host/play_page_cache.test.mjs)，没有证据能把该轮失败归因于该竞态。有效记录仍用改动前的固定脚本。

| 区间 | 帧数 | 平均墙钟 ms | 平均 CPU ms | CPU 中位 ms | CPU P95 ms | CPU 单独超 60 Hz 预算 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 全部 | 5,849 | 20.522 | 19.094 | 18.528 | 22.862 | 5,471 |
| 普通帧 | 5,656 | 19.758 | 18.821 | 18.485 | 22.137 | 5,278 |

普通帧 CPU 平均需缩短约 2.154 ms 才能放进 16.667 ms 内，尚未为其他等待留时间。全程 224 帧与识别到的 V8 事件重合，按全部帧平均覆盖约 0.049 ms，最大 16.221 ms。没有识别到本线程上的 Wasm 编译区间。仅减少这批事件无法填平普通帧的差额。

共 84 次音乐让出，5 次超过 20 ms。第 4,713 帧的最长一次约 76.365 ms，同一线程只使用 6.838 ms CPU。该次让出前已连续定时提升三次，不属于首次让出的对照组。没有观测到该次与 V8 事件重合。它和校准样本中 CPU 占用接近整个让出间隔的现象存在差异，不能归为同一个原因。

## 直排复测与共同峰值

[直排记录](../reports/tes4-1.0.228-cb6aa2fb/pump-clock-direct-io3-120s-1920x1080-76eefdad55d6-local.json)的 6,325 帧全部通过时钟校验，最大差 179 µs。平均 52.70 FPS，最差连续十秒 45.7 FPS，P99 为 34.2 ms，1% low 为 13.07 FPS。音乐欠载 0 次，最低缓冲余量 2,704 ms。普通帧共 6,132 帧，平均 CPU 为 18.067 ms，其中 5,197 帧的线程 CPU 单独就超过了 60 Hz 预算。修复缓存排空后的这轮写入 3,496 页，队列归零，未报告损坏或丢弃。两轮请求峰值均为 256 KiB / 100 ms 和 2 MiB / s。

两轮起步位置相同，各自转镜期间位置均不变。但进场后两轮水平距离相差 11.572，超过跨轮上限 10。相机匹配器拒绝计算配对差值。下表仅分别描述余量严格大于 5,000 ms 且连续提升计数为零的首次任务，避免毫秒取整导致阈值歧义。

| 策略 | 次数 | 中位 ms | P95 ms | 最大 ms | 超过 20 ms | 全组 CPU ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 等待定时器或读页完成 | 47 | 6.870 | 18.134 | 67.917 | 2 | 352.145 |
| 普通优先级直排 | 44 | 9.202 | 18.729 | 112.837 | 1 | 501.721 |

直排第 477 帧的音乐让出占用线程 109.768 ms，其中识别到的 V8 区间仅覆盖 1.152 ms 墙钟，全部属于垃圾回收。直排依然可能长时间不能恢复，暂不接入试玩器。

独立按每帧锁计数取峰值，定时器轮第 4,975 帧结束于 102.584 秒，95,230 次锁操作，161.094 ms 墙钟中用了 157.414 ms CPU。直排轮第 5,464 帧结束于 102.372 秒，95,616 次锁操作，151.473 ms 中用了 150.579 ms CPU。两帧显式等待均为零，V8 区间分别覆盖 0.115 和 0.101 ms。该峰值与锁操作集中出现，不能据此断定全部执行时间都在锁操作内。此前的[寻路分段](path-phases.md)和[链表实验](path-lists.md)仍需结合两个锁调用之间的客体代码定位。

## 复测

先按[精简构建步骤](thread-tail.md#限速路线复测后台采样)准备构建和同一室外存档。以下变量分别为 Chrome 路径、准备存档的 Wasm 摘要和精简 cold 构建目录。输出路径须未使用，运行前关闭其他重负载。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.pump_clock --chrome "$CHROME" --from-wasm "$SEED_SHA" \
  --build "$LEAN_BUILD" --output build/clock-timer.json
.venv/bin/python -B -m tools.perf.pump_clock --chrome "$CHROME" --from-wasm "$SEED_SHA" \
  --build "$LEAN_BUILD" --output build/clock-direct.json --direct
.venv/bin/python -B -m unittest tests.test_pump_clock tests.test_music_wake tests.perf.audio_deadline
node --test tests/perf/{scan_worker,music_resume}.test.mjs
```

两次都要求完整的图像、位置、输入、帧、传输、音频和线程时钟记录。汇总由 `tools.perf.pump_clock.evidence` 重新计算。两轮需要再用 `camera_match.compare` 核对相机，不能将不同走位、不同页面需求或系统负载下的帧率差当作音乐策略本身的收益。

## 七项组合版与一次普通帧让出

`--engine combined-transform` 指定[七项组合版](combined.md)，检查实际 Wasm 摘要，缺省仍为 `cold`。首次读页让出可在三种策略中选一种。

- 缺省按原来的后台任务和定时提升执行。
- `--direct` 在[首次读页条件](audio-deadline.md)成立时提交一次普通优先级任务。
- `--continuation` 在同样条件下等待一次普通帧使用的 `scheduler.yield()`。每条正在播放的轨道都必须有至少五秒缓冲。发起前就占用一次提升额度，读页完成才重置。这样不会连续使用有优先权的延续任务阻碍读页回调。第二次仍待读时沿用原有后台任务，余量超过门槛时最多再定时提升三次。测试要求浏览器提供该 API。试玩器策略保持不变。

两种试验在 `musicDirect` 中标记首次任务。只有延续任务在各窗口额外标记 `musicContinuation:true`。此时 `taskUs` 取自 await 恢复后，无法与 postTask 回调入口逐阶段对照。比较完整让出区间和整轮音频、帧耗及传输。按[构建说明](combined.md)准备构建，复用上面的环境变量，再运行以下两条命令。

```sh
.venv/bin/python -B -m tools.perf.pump_clock --chrome "$CHROME" --from-wasm "$SEED_SHA" \
  --engine combined-transform --build build/fps-locks/seven --output build/timer-seven.json
.venv/bin/python -B -m tools.perf.pump_clock --chrome "$CHROME" --from-wasm "$SEED_SHA" \
  --engine combined-transform --build build/fps-locks/seven --output build/yield-seven.json --continuation
```

`pump_clock.compare(timer, trial, 'combined-transform')` 再检查两份文件和跨轮相机。不同策略页面有不同脚本摘要。必须使用同一套其余宿主代码，脚本差异本身也可能影响性能。

### 收页边界校准

首轮七项组合的起始读数为 216,744,513 B，第一次检查点为 222,566,392 B，逐帧累计却有 5,887,415 B，比两点之差多 65,536 B。跟踪启动前已注册逐帧观察器，获取 `/clock-prefix` 的异步等待期间可能有页到达，首个检查点才读累计值。这轮未通过 `frame receipts disagree`，已删除失配文件。

现将注册观察器移到启动跟踪完成之后。各窗口结束时将累计计数与 `pages.take()` 同步采样，之后才异步回读图像。回读时到达的页由下一个窗口或末尾排空记录。没有修改收页相等性、预算或音频要求。[回归测试](../tests/test_outdoor_io.py)模拟了回读期间额外到达一页。

### 多次让出累计

```sh
.venv/bin/python -B -m tools.perf.music_cycles --engine combined-transform build/timer-seven.json build/yield-seven.json
.venv/bin/python -B -m unittest tests.test_music_cycles
```

[分组工具](../tools/perf/music_cycles.py)跨窗口连续累计每次音乐让出的墙钟和 CPU，遇到 `readyUs` 不为空时结束一组。时间戳可为零。只把组内第一条记录的余量严格高于五秒、连续提升数为零的组归入 `buffered`。同一帧的两次完成通知可形成两组。未观察到完成的尾段单列，每项总数必须与原始计时相等。

一组是观察到的若干让出。没有按文件或请求 ID 配对。如果读页在让出区间外完成，可能会合并多次读取。墙钟之和排除让出之间的游戏执行时间，`untilReadyUs` 从第一段开始算到通知，包含间隔中的游戏工作。两者均不能直接用作网络延迟。

旧 cold 版 timer 有 41 组符合缓冲条件，35 组让出超过一次。首次合计 426.467 ms，全组合计 629.420 ms。最长一组跨第 4,712 和 4,713 帧，共五次让出，首次 67.917 ms，五次共 218.185 ms。旧 direct 有 44 组，40 组超过一次，首次合计 526.991 ms，全组合计 639.516 ms。这两轮的相机仍未匹配。

## 七项组合的对齐基线

[定时提升对照](../reports/tes4-1.0.228-cb6aa2fb/pump-clock-combined-transform-timer-aligned-io3-120s-1920x1080-16ad377fe41f-local.json)使用 1.0.228、精简组合引擎 `16ad377fe41f`、短视距、降低光照、后台寻路和三页音频限速。本机 Headless Chrome 159、1920×1080、计时前 218.12 秒，宿主以 `78884123` 为准。跟踪本身会增加开销，不能直接与[未跟踪的转镜](combined.md#七项组合-1080p-独立转镜)相减。

- 120 秒共 5,826 帧，约 48.54 FPS，最差十秒 41.8 FPS，P99 为 43.1 ms，1% low 为 9.42 FPS。时钟最大差 190 µs。普通帧 5,630 个，平均墙钟 19.767 ms，平均 CPU 18.805 ms，CPU 中位数 18.563 ms，P95 为 21.407 ms。5,383 个普通帧仅线程 CPU 就超过 60 Hz 预算，平均还需缩短约 2.14 ms 才能容纳 CPU 工作。
- 第 3,302 帧约 183.1 ms，其中音乐让出 163.920 ms，线程 CPU 162.935 ms，可识别的 V8 事件覆盖 1.697 ms。该帧没有页到达。下一帧才收到一页音乐并触发读完通知。无法凭此定位长耗时的具体调用。41 个缓冲充足的通知组中 36 组重复让出，累计墙钟 P95 为 24.099 ms，最大 165.861 ms。
- 最长帧为第 3,422 帧，283.384 ms 中有约 259.8 ms 显式等待，线程 CPU 26.638 ms。该帧到达 11 页音效和 1 页音乐。音频调度只影响音乐让出，不能消除所有音效等待。锁最多的第 4,986 帧结束于 102.500 秒，115,892 次锁操作，显式等待为零，墙钟 169.954 ms，线程 CPU 157.670 ms。
- 转镜收到 11,141,120 B 音效和 2,882,540 B 音乐。整轮请求峰值 256 KiB / 100 ms 和 2 MiB / 秒，到达峰值 448 KiB / 100 ms 和 2.0625 MiB / 秒。音乐最低余量 2,704 ms，最长读取 350 ms，欠载 0 次。仅校验解码和信号，未试听。

### 普通帧让出的首次试跑

[首次试跑仅供校验回归](../reports/tes4-1.0.228-cb6aa2fb/pump-clock-combined-transform-yield-pilot-io3-120s-1920x1080-16ad377fe41f-local.json)中，线程 CPU 比墙钟多出 1 ms 以上的帧有 9 个，最大差值出现在第 4,986 帧，达 1,430 µs。两种时钟的差值原因未定。保留完整的失败输入和[拒绝测试](../tests/test_pump_clock.py)，不裁剪数据、调整容差或用这轮报告线程性能。`pump_clock.evidence` 和 `music_cycles.evidence` 都会拒绝这轮。现在错误信息会指出位置、数量和差值。

独立的 `pump_clock.wall_evidence` 只校验浏览器回报的画面、音频、帧、读页和任务记录，不返回线程统计。首次让出 41 次共 4.3 ms，没有一次超过 20 ms，但所有音乐让出 92 次共 1,551.3 ms。其中 12 次超过 20 ms，均发生在首次让出后。不能以首次任务耗时作为决定是否启用的唯一依据。
