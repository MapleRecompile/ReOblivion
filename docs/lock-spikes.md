# 精简版逐帧 Worker 时钟

[独立运行](opt-driver.md)中曾出现 334.5 ms 的间隔，等待为零，未观察到资源页送达。那一轮没有线程时间戳，无法事后判断原因。这里对同一精简引擎和室外存档重新采样。仅用于定位，保留之前无追踪版本的计时。

## 口径

[采集器](../tools/perf/lock_spikes.py)沿用 1080p、锁缓存、合并提交与异步音乐。在浏览器的第一个转镜检查点启动追踪，记录第 32 帧和后续每次 Present 的时间戳。从第 33 帧开始，每行有相邻两次标记的时间差和该游戏 Worker 消耗的线程 CPU 时间。覆盖四个相邻的 30 秒窗口。保留绘制、锁命中、轮询、等待和资源页计数。追踪只保留本次会话的标记与相关事件区间，不保存游戏数据或其他页面内容。

[复核工具](../tools/perf/lock_worker_budget.py)逐窗检查每帧编号、标记和 Present 的时间差、线程时间、计数以及长帧清单。普通帧指每个窗口去掉前 32 帧及最后一帧，保留其余全部长帧。将显式等待和主动让出都扣除后仍超过 50 ms 的连续片段，尽量与同窗紧邻且等长的片段比较。要求对照的每帧都不超过 50 ms、两个片段的总绘制次数相差不超过慢段的 5%，且对照不重复使用。扣减仅用于筛选慢段。线程 CPU 与墙钟的差可能包含等待、让出和操作系统调度，不能再加一次这些时间。

## 约第 101 秒的尖峰

[本轮记录](../reports/tes4-1.0.228-cb6aa2fb/lock-spikes-120s-1920x1080-6c0132724c77-local.json)的第 3,193 帧是线程耗时、Present 间隔和锁命中数各自的最大值。前一帧同样绘制 855 次。两帧都没有补页或显式等待。

| 帧 | Present ms | 线程 CPU ms | 锁命中 | 轮询调用 | 逻辑步 | 主动让出 ms |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 3,192 | 28.000 | 27.952 | 11,443 | 5,720 | 68,631 | 0 |
| 3,193 | 405.901 | 405.730 | 266,978 | 14,412 | 341,207 | 0.5 |

长帧的追踪标记相隔 405.936 ms，墙钟减线程 CPU 仅 0.206 ms。与游戏线程上分类出的 GC 事件重叠 0.655 ms，未观测到相交的 Wasm 编译或 JS 编译事件。这些事件的持续时间按并集计算，可能和其他指标重叠。相同窗口内其余帧在内的锁命中中位数为 11,443，绘制次数中位数为 855。

[未追踪的 120 秒复测](../reports/tes4-1.0.228-cb6aa2fb/opt-lean-120s-1920x1080-6c0132724c77-local.json)也在约第 101 秒出现唯一一个超过 100 ms 的间隔。该轮第 3,463 帧绘制 856 次，锁命中 263,222 次，所在窗口中位数 11,459。两轮游戏工作量都突然增加。锁命中计数无法证明时间主要花在临界区，也不能直接判断是哪项游戏任务。较早的[长帧栈采样](spike-cpu.md)发现低频块与分派样本占比同时上升，故选取这些路径做下一项对照。

## 普通帧

| 观测范围 | 帧数 | 墙钟均值 ms | 线程 CPU 均值 ms | CPU 中位 ms | CPU P95 ms | CPU 超过 50 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 所有完成追踪的帧 | 3,801 | 31.289 | 31.031 | 30.545 | 34.025 | 12 |
| 普通帧 | 3,701 | 31.255 | 31.016 | 30.536 | 34.037 | 9 |
| 普通帧中没有补页和等待的帧 | 3,523 | 30.982 | 30.785 | 30.477 | 33.343 | 1 |
| 扣除等待和让出后仍超过 50 ms 的普通帧 | 8 | 103.677 | 85.736 | 40.703 | 405.730 | 1 |
| 同窗相邻对照 | 8 | 30.963 | 30.682 | 31.163 | 33.147 | 0 |

3,801 个间隔的线程 CPU 时间全部超过每帧 1/60 秒。即使在未收到资源页且不等待的普通帧中，CPU 中位值仍约为预算的 1.83 倍。仅处理偶发尖峰不足以稳定达到目标。音乐缓冲欠载 0，未试听。该测试没有分离每个函数的独占时间。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-refscan-late/candidate --output build/fps-opt-lean/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.lock_spikes --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-opt-lean/candidate --output build/lock-spikes.json --sha256 6c0132724c772876eb13a3cfe9c3ada4232224fc0a366fca15063110ca7d23bc
.venv/bin/python -B -m tools.perf.lock_worker_budget build/lock-spikes.json
```
