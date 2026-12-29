# 室外转镜的 Worker 线程与音乐补页

[引用扫描](reference-scan.md)全程开启，Chrome 159、原版 1.0.228、1920×1080，同一门外专用存档。游戏 Worker 的 **CPU 时间**仍是主要限制。第一轮 1,018 个采样间隔平均 CPU 29.20 ms，距 60 Hz 预算还差 12.54 ms，平均墙钟仅比线程 CPU 多 0.29 ms。两轮所有入选间隔的线程 CPU 都超过 16.67 ms。音乐回调偶有长时间让出，但消除该项也无法使常态达到目标。

## 两个独立进程

每轮全窗持续 60 秒。第 10–25 秒和 40–55 秒给每个 Present 及调度端点加标记。平均时间、P99 和最大值均指这两个子窗口，单位 ms。帧率与超过 50 ms 的帧数按全窗计算，含加载后第一次转向和中间检查点。两次启动均有跟踪开销，系统负载、文件读取量和调度顺序不同。禁止将两次 FPS 差解读为功能的净收益。

| 策略 | 全窗 FPS | >50 ms | 子窗帧数 | 墙钟均值 | CPU 均值 / P95 | GC 均值 / P99 / 最大 | 音乐欠载 |
|---|---:|---:|---:|---:|---:|---:|---:|
| [原后台任务](../reports/tes4-1.0.228-cb6aa2fb/refscan-worker-1920x1080-ec00c32b8cf3-local.json) | 33.86 | 12 | 1,018 | 29.49 | 29.20 / 32.80 | 0.143 / 0.588 / 11.458 | 0 |
| [补页后恢复普通优先级](../reports/tes4-1.0.228-cb6aa2fb/refscan-resume-1920x1080-ec00c32b8cf3-local.json) | 32.46 | 11 | 980 | 30.63 | 30.36 / 32.49 | 0.123 / 0.590 / 11.830 | 0 |

[采集器](../tools/perf/worker_soak.mjs)只在室外第一个检查点启动跟踪，避开加载期的大量编译事件。通过私有管道接收 Chrome 事件，仅保留有标记的同一线程。临时文件夹退出后删除。报告不含事件参数、PID、TID、绝对时间或存档。每行沿用[让出明细](worker-yield.md)，追加 gc、wasm、jit、engineUnion 四列微秒。先按相邻 Present 切分，再将各类事件分别取并集，最后整体取并集。只计算识别到的同步区间。eventCounts 统计跟踪期的原始事件，可含嵌套事件和子窗以外的事件。

两轮子窗内分别有 315 / 235 帧与 GC 事件重合，仅 1 / 2 帧超过 1 ms。均未匹配到同线程 Wasm 编译区间，其他已识别编译和优化事件每帧最多 0.033 ms。这些区间是墙钟量，可能与调度让出、等待或 CPU 时间重叠。未在游戏线程上观测到的后台编译及 GPU 工作无法据此排除。

[前几轮的十秒间隔](reference-tail.md)仍待定位。原策略第 667、1,516、1,699 帧没有页面到达，墙钟减 CPU 分别约 10.17、24.44、14.60 ms，对应 GC 为 0.515、0、0 ms。第 1,516 帧即使去掉未运行的时间，仍有 44.52 ms CPU 时间。另一个进程每 10 ms 请求一次唤醒，114 秒消耗约 0.14 秒 CPU。受系统合并定时器影响且没有与浏览器同步的时钟锚点，无法将某一帧归因于系统抢占。

## 补页到恢复的间隔

[分析器](../tools/perf/worker_budget.py)将每次 background 从发起到恢复分成三段。第一段到音乐读取完成回调开始，第二段到第一包发送返回，末段到继续游戏。报告的 music.rows 以微秒记录这三项及总时长。一个任务中多个包只以第一个为界。没有包的任务单列为 empty。

- 原策略第 586 帧长 89.20 ms，线程 CPU 86.38 ms。一次后台让出长 57.579 ms，分成 8.009、0.096 和 49.474 ms。整帧与 GC 重合 11.458 ms，无法单独解释这次延迟。另 9 次发送后只需 0.034–0.107 ms。第 1,512 帧让出 18.308 ms，发送后只有 0.053 ms。
- [试验](../tools/perf/music_resume.mjs)保留一个后台任务，当前曲目的读取结束后用 TaskController 将尚未运行的同一个任务恢复为 user-visible。原任务仍需执行完才能继续。没有 TaskController 时沿用原策略。没有新增页、定时器或并发读取。仅改临时转镜脚本，读档与试玩保持原策略。
- 试验中 10 次补页后恢复合计 0.470 ms，最大 0.060 ms，最低提前量 2,668 ms。第 399、402、1,452 帧仍分别有 25.1、33.3、28.5 ms 文件等待。两轮各只有 10 次补页，原策略中仅一次异常，证据不足以切换默认路径。音乐欠载计数不代表听感验收。

## 复测

按[引用扫描的复测步骤](reference-scan.md#复测步骤)构建延后链接版并准备专用存档。两条 Chrome 命令顺序执行，计时期间避免其他编译和浏览器负载。使用新的输出文件名。

```sh
node --test tests/perf/{scan_worker,music_resume}.test.mjs
.venv/bin/python -B -m unittest tests.test_scan_worker tests.test_worker_budget tests.test_worker_soak
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.scan_worker --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/worker.json
.venv/bin/python -m tools.perf.scan_worker --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/resume.json --music-resume
.venv/bin/python -B -m tools.perf.worker_budget build/worker.json
.venv/bin/python -B -m tools.perf.worker_budget build/resume.json
```
