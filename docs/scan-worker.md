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
- [试验](../web/host/music_resume.mjs)保留一个后台任务，当前曲目的读取结束后用 TaskController 将尚未运行的同一个任务恢复为 user-visible。原任务仍需执行完才能继续。没有 TaskController 时沿用原策略。没有新增页、定时器或并发读取。仅改临时转镜脚本，读档与试玩保持原策略。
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

## 锁缓存组合的逐帧预算

[本机采集](../reports/tes4-1.0.228-cb6aa2fb/lock-cache-clock-1920x1080-ec00c32b8cf3-local.json)使用原版 1.0.228、1920×1080 原画质、锁缓存、内联数学、合并通道及异步音乐首包，未启用线程号配对。主引擎 `ec00c32b8cf3`，辅助模块 `b052af1bc694`。进程启动到室外计时起点约 119.69 秒，含测试准备和读档。随后 60.031 秒计 2,135 个间隔，平均 35.56 FPS，全部超过 25 ms，9 帧超过 50 ms，无超过 100 ms 的帧。带探针结果只用于归因。[独立无探针实测](lock-cache.md)仍按 35.34 FPS 记录。

[预算工具](../tools/perf/worker_budget.py)对每帧分别检查实际间隔和线程 CPU 微秒数乘以 60 是否大于 1,000,000，避免提前取整。连续超预算计数遇到缺帧或换窗归零。CPU 超支取每帧超预算的正值再对所有帧平均。时间单位为毫秒。

| 帧号 | 帧数 | 平均墙钟 | 平均 CPU | CPU 中位 | CPU P95 | CPU P99 | 两项均超预算 | 平均 CPU 超支 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 348–880 | 533 | 28.154 | 27.933 | 27.476 | 30.295 | 34.991 | 533 | 11.266 |
| 1420–1957 | 538 | 27.915 | 27.634 | 27.176 | 30.492 | 36.441 | 538 | 10.967 |
| 合计 | 1,071 | 28.034 | 27.783 | 27.320 | 30.327 | 35.805 | 1,071 | 11.116 |

- 每个子窗全部帧连续超预算。平均墙钟与线程 CPU 相差 0.251 ms。仅消除这段差额，保持每帧线程工作量不变，平均仍约 36.0 FPS。达到 60 FPS 至少要消除或并行移出游戏线程约 40.0% 的平均 CPU 开销，且不能引入等量同步等待。按本轮 CPU P99 计算，需要缩短约 19.14 ms 才能使该分位达到预算。两者均未算入其他线程和 GPU 限制。
- 完整的后 30 秒含 1,075 帧，记录到 0 次客体切换。仅将已有客体线程分配给更多 Worker 无法分担这一段。下一步应考察可拆出的整批计算或改进跨基本块的执行方式。首尾采样之间的空档没有逐帧 CPU 信息。
- 两窗共 9 次后台让出期间送出音乐数据，回调本身 0.072–0.105 ms。整轮音乐欠载为零，最低提前量 2,682 ms。第 621、1500 帧各有 64 KiB 音乐页到达，分别耗时 87.200 / 66.401 ms。两次后台让出内仍消耗线程 CPU 52.077 / 33.957 ms。不能再从 CPU 中扣去整段让出。
- 两次送出到恢复为 43.651 / 26.606 ms。同帧识别到的 GC 区间总计分别为 13.498 / 10.257 ms。即使全部落在送出后，仍至少有 30.153 / 16.349 ms 未被这些 GC 事件解释。该次采集没有保留 GC 相对送出时刻的位置。另两次超过 50 ms 的帧没有页到达，实际间隔与线程 CPU 分别相差约 34.4 和 20.4 ms。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.scan_worker --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/clock-lock.json --lock-cache
.venv/bin/python -B -m tools.perf.worker_budget build/clock-lock.json
```

## 音乐补页后恢复优先级

[第二轮采集](../reports/tes4-1.0.228-cb6aa2fb/lock-cache-resume-1920x1080-ec00c32b8cf3-local.json)在相同组合下开启 `--music-resume`。测试与试玩器共用[调度代码](../web/host/music_resume.mjs)。当游戏因音乐读取而让出时，仍安排一个后台任务。当前曲目的单页读取结束后，仅把尚未执行的这个任务改成普通优先级。该任务执行后才能继续游戏。已关闭曲目的迟到回调不会触发恢复。浏览器缺少 TaskController 或 postTask 时沿用原让出逻辑。启用时才加载辅助脚本。不会额外请求游戏资源，也不改变音乐首包、页大小、音频采样率或带宽预算。

| 指标 | 原优先级 | 读取后恢复 |
| --- | ---: | ---: |
| 两个子窗内有送出的后台任务 | 9 | 9 |
| 最后一次送出至恢复合计 / 最大 ms | 70.562 / 43.651 | 0.338 / 0.047 |
| 两窗 CPU 均值 / P99 ms | 27.783 / 35.805 | 28.215 / 35.121 |
| 游戏 Worker 收到的资源字节 | 3,889,947 | 4,807,451 |
| 全程音乐欠载 / 最低提前量 ms | 0 / 2,682 | 0 / 2,700 |
| 全程超过 50 ms 的帧数 / 最长 ms | 9 / 87.2 | 9 / 92.3 |
| 全程带探针 FPS | 35.56 | 35.09 |

第二轮在每个后台任务结束时回溯最后一个完整音乐回调，按同一线程的跟踪时钟对齐。将事件裁剪到送出至恢复的区间，合并同类重叠及跨类别重叠。结果位于 `yieldDetail.afterSend`，列名见 `afterSendFields`，时间均为微秒。两轮每个含送出的任务都只有一次送出。第二轮 9 个区间均未匹配到同步 GC、Wasm 编译或其他已识别的 JIT 事件。该结果无法还原首轮事件的确切位置。第二轮最长帧 1662 无资源页到达，线程 CPU 53.03 ms，整帧 92.30 ms。

对照来自独立进程，资源需求有差异。前一组扫描版与本轮锁缓存组合均显示恢复优先级时，数据送出到继续执行的间隔较短。仍有其他慢帧，缺少稳定的整帧收益。保留手动开关，默认关闭。音乐计数未发生欠载，未做人耳听感验收。下面第一条命令复测两窗，第二条校验临时试玩服务下实际下发的模块、配置和 Wasm，第三条供试玩。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.scan_worker --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/clock-resume.json --lock-cache --music-resume
.venv/bin/python -B -m tools.perf.check_compact_sidecar --lock-cache --merge-passes --async-music --music-resume --build build/fps-refscan-late/candidate
.venv/bin/python -m tools.perf.play_compact --lock-cache --merge-passes --async-music --music-resume --budget balanced
```

## 短视距下的音乐页和让出时间

[普通恢复](../reports/tes4-1.0.228-cb6aa2fb/path-phases-1-distance-120s-1920x1080-76eefdad55d6-local.json)和[补页后提升优先级](../reports/tes4-1.0.228-cb6aa2fb/path-resume-1-distance-120s-1920x1080-76eefdad55d6-local.json)均采用 120 秒、1080p、短视距、后台寻路及相同的寻路探针。五个检查点朝向相同，最大水平偏差 1.60 个游戏单位。两轮为独立运行，期间还更新了 WebGPU 视图缓存、D3D9 纹理描述和状态写入代码。普通恢复轮额外提取过一张检查缩略图。因此下表只描述两轮观测，不能单独归因整帧变化。

| 指标 | 普通恢复 | 提升优先级 |
| --- | ---: | ---: |
| 收到音乐页的帧数 / 总 B | 44 / 2,883,584 | 44 / 2,883,584 |
| 这些帧累计让出 ms | 609.9 | 396.0 |
| 这些帧中单帧累计让出最长 ms | 66.6 | 22.0 |
| 其中累计让出超过 20 ms 的帧 | 6 | 1 |
| 其他帧中累计让出超过 20 ms 的帧 | 0 | 0 |
| 音乐最低提前量 ms / 欠载 | 2,677 / 0 | 2,692 / 0 |
| 整轮平均 FPS / 最慢 1% FPS | 48.79 / 20.81 | 48.73 / 19.93 |
| 整轮超过 50 ms 的帧数 | 18 | 18 |

[新增记录](../tools/perf/path_resume.py)只在读取未结束时记录后台任务。试验轮有 50 次后台让出，44 次在任务完成前实际提升优先级。最长一次 21.8 ms，总计 404.4 ms。单帧可以有多次让出，也可能在收页前一帧已经开始等待读取。此项与按到达帧聚合的 396 ms 统计口径不同。音乐欠载由自动检查统计，未试听。这个选项保留为可选项。整体帧率仍受其他因素限制。

按[寻路复现说明](path-burst.md#复现)准备好两份引擎。以下命令可重新采样，输出必须使用新路径。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_phases --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --background 1 --output build/phase-audio-control.json
.venv/bin/python -B -m tools.perf.path_resume --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --output build/phase-audio-resume.json
.venv/bin/python -B -m tools.perf.music_pages build/phase-audio-control.json build/phase-audio-resume.json
.venv/bin/python -B -m unittest tests.test_path_resume tests.test_music_pages
```

## 只在音乐缓冲充足时提前恢复

本地试玩器可选择 `--music-timer`，它会同时打开 `--music-resume`。如需恢复原来的补页完成后再升优先级，用 `--music-resume` 替换 `--music-timer`。两者都省略则保留原调度。此开关按会话生效。

仅在音乐读取尚未完成、所有活跃曲目均在播放且已有至少三秒音频数据时，为同一个后台任务安排 2 ms 定时器。定时器和曲目读取完成事件都可以将该任务提升至普通优先级，只有先到的生效。仍须等待浏览器实际执行任务，2 ms 并非恢复耗时上限。连续四次定时提升后，若没有曲目读完新页，恢复原后台调度。未开始播放、缓冲不足、缺少调度接口时不会启用定时提升。不改变文件读取、音频采样、游戏时钟和限速器。

本地运行以下校验命令，首次请求包括压缩引擎和三页音频，复用缓存时只请求元数据。实测请求量分别为 16,436,547 和 18,458 B，冷启动每 100 ms 和 1 秒发起量峰值为 262,144 和 2,085,380 B。该校验还检查试玩器脚本、配置和辅助模块，结束后清理临时服务及构建。它不包含完整存档加载。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar \
  --lock-cache \
  --merge-passes \
  --async-music \
  --music-timer \
  --cold-spike \
  --background-pathing \
  --lean-engine \
  --short-distance \
  --reduced-lighting \
  --check-stream
```
