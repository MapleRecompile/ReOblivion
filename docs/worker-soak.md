# 室外逐帧 Worker CPU 时间

[验收命令](../tools/perf/worker_soak.py)复用原版 Continue、出口、自动档重启、WebGPU 画面和音频检查。在重启后的 60 秒室外转镜中，每个 30 秒窗口仅对第 10–25 秒的 Present 做标记。所有脚本替换均在临时服务的内存路由里。需要原有本地镜像、私有闸门检查点、兼容构建和未被占用的输出路径。

```sh
.venv/bin/python -m unittest tests.test_worker_soak tests.test_slow_cpu tests.test_long_frames tests.test_worker_time
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
.venv/bin/python -m tools.perf.worker_soak --from-wasm "$key" \
  --build build/fps-stack-single/candidate --resolution 1920x1080 \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --output build/worker-soak.json
```

## 记录与校验

[匿名管道启动器](../tools/perf/worker_soak.mjs)仅用于第二次启动，要求无头浏览器、独立配置、临时回环地址。仅开启 `blink.user_timing` 类别，保留本轮随机前缀的标记。收到验收器的终止信号后，先结束跟踪并等待完整事件，再关闭浏览器。临时记录只包含帧号、线程和进程标识、墙钟与线程时间戳，随临时目录一起清理。只在所有验收通过后新增最终报告。

每个窗口以首次到达 10 秒的 Present 为基线，首个达到 25 秒的 Present 为终点，包含两者之间的全部间隔。标记在游戏 Worker 内、原有 Present 时间戳之后发出，带绝对帧号。重排跟踪结果后必须唯一、完整、属于同一进程和线程，时间戳单调。每帧的跟踪墙钟与原有计时差不能超过 1 ms，CPU 时间增量也不能比墙钟多出 1 ms 以上。再与 `--frame-io` 的逐帧到达量和等待时间交叉检查。使用前可单独运行[线程时间戳负对照](worker-time.md)。

## 读报告

`windows[].rows` 各列对应顶层 `fields`。时间单位为微秒。

| 字段 | 含义 |
|---|---|
| frame | 间隔终点的绝对帧号 |
| elapsed | 原验收的 Present 墙钟间隔 |
| trace | 两个相邻标记的 `ts` 差 |
| cpu | 同一 Worker 两个相邻标记的 `tts` 差 |
| wait、park | 显式等待、主动让出 |
| draws、pages | 可编程绘制次数、到达资源字节数 |

`all`、`slow`、`matchedSlow` 与 `control` 给出各组的总数，除以各自 `frames` 得到每帧值。按 `elapsed - wait - park > 50000` 选择慢帧。沿用[相邻对照规则](slow-cpu.md)，为连续慢段匹配同窗口紧邻、同样长度、绘制总量相差不超过 5% 的普通段。每个短帧只使用一次。`pairs` 记录慢段起始帧、普通段起始帧和长度，`unmatched` 记录未配对的慢帧数。

先比较配对双方每帧的 `trace` 和 `cpu` 增量，再查看显式等待、主动让出、绘制与资源到达。若慢段多出的 CPU 时间很少，应进一步区分阻塞、调度和等待。若 CPU 时间同步增加，需用另一次采样定位执行热点。本工具不读取 V8 栈样本，无法将以前运行的 43 ms 空档直接对应到本次帧号，也不能把 `trace - cpu` 全归为某一种等待。

单测使用两段合成时间线及模拟管道子进程，覆盖窗口连续性、丢标记、线程切换、时钟倒退、同 CPU 不同墙钟、信号结束跟踪与非本次标记过滤。单测不启动 Chrome。

## 60 FPS 的线程预算

将上面生成的文件传给[预算分析工具](../tools/perf/worker_budget.py)。

```sh
.venv/bin/python -m tools.perf.worker_budget build/worker-soak.json
```

先核对帧号、计时单位、每窗汇总和配对，再汇总两窗。CPU 的 P95 按升序最近秩计算。按微秒精度比较 `cpu × 60 > 1,000,000` 得到超过单帧预算的间隔数。平均超额为每帧平均线程 CPU 时间减去 1000/60 ms，最低为零。它表示假定其他耗时都能完全重叠时，串行 Worker 仍需减少的平均工作量。实际逐帧达标还要处理长尾和并行任务同步。

`gapMs` 为逐帧跟踪墙钟减去同一线程 CPU 后取平均。`waitAndParkMs` 单列显式等待和主动让出，可能与上述差额重叠。两者不可相加，也不能从线程 CPU 再扣除等待。
