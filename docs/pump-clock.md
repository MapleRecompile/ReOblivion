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
