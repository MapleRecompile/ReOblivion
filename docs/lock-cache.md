# 在 Wasm 中缓存临界区

```sh
.venv/bin/python -m tools.perf.play_compact --lock-cache --merge-passes --async-music --budget balanced
```

`--lock-cache` 是独立的引擎选项，包含 [`--inline-math`](inline-math.md) 的全部功能。要单独回退锁缓存，把它换成 `--inline-math`。图形提交合并和音乐异步启动各有独立开关。保持原版画质、存档和资源读取策略。

## 适用边界

- 当前一个游戏 Worker 内协作调度。四个槽保存在[辅助模块](../tools/perf/lock_cache.inc)的私有 Wasm 全局变量中，每个实例独立。这一设计依赖同一时刻只有一个客体线程执行。若以后并行运行客体线程，需要重新设计原子操作和所有权。
- 第一次成功调用经过 JS，随后按完整地址匹配。只对已验证的 EnterCriticalSection 和 LeaveCriticalSection 桩尝试加速。先快照栈上返回地址和参数，再核对线程、边界、所有者与递归深度。成功时写回 24 字节镜像与寄存器，仍计入原调度步数。客体覆盖镜像不影响锁的实际所有权。
- [JS 适配](../tools/perf/lock_cache.py)在竞争、探测、删除或超出 32 位递归深度时读取当前状态。等待判断直接查询槽中所有者。按先进先出顺序淘汰，关闭时同步到记录表。删除后同地址新建不继承旧槽。测试覆盖栈与镜像重叠、陷阱恢复、竞争重试、同地址重建、深度溢出和共用线性内存的独立实例。
- 启动器校验主引擎及辅助模块摘要。辅助模块准备失败沿用 JS 批处理。只有成功启用后才以私有脚本替换 `critical.mjs`。服务启动前验证整包摘要、已知文件名和主引擎。默认试玩路径不替换此文件。

## 同实例对照

[配对记录](../reports/tes4-1.0.228-cb6aa2fb/lock-cache-pair-1920x1080-ec00c32b8cf3-local.json)使用 1.0.228、1920×1080 原画质、室外存档转镜、本机 Chrome 和静音实时 Web Audio。两个分支固定使用同一主 Wasm、辅助模块、内联数学和合并提交，保持音乐同步启动。A 关闭槽，B 开启槽。每窗 30 秒，去掉开头 32 帧与末尾不足八帧的组，保留两侧各 504 帧。先求组内四帧均值之差，再取组间中位数。正值表示节省。

| 顺序 | B 命中/帧 | B 更快组数 | 节省 ms | 扣等待和让出后 ms | 绘制次数 A / B |
|---|---:|---:|---:|---:|---:|
| ABBABAAB | 11,291 | 85 / 126 | 0.363 | 0.438 | 420,295 / 420,300 |
| BAABABBA | 11,327 | 89 / 126 | 0.425 | 0.450 | 422,328 / 422,301 |

| 顺序 | 均值 A / B ms | P95 A / B ms | P99 A / B ms | 最慢 1% A / B FPS | >50 ms A / B |
|---|---:|---:|---:|---:|---:|
| ABBABAAB | 29.025 / 28.577 | 32.1 / 31.5 | 42.5 / 35.5 | 19.99 / 20.80 | 2 / 1 |
| BAABABBA | 28.783 / 28.453 | 31.8 / 30.9 | 37.1 / 38.6 | 22.91 / 20.81 | 1 / 2 |

反序最慢 1% 回退。扣除显式等待与主动让出后再排序，两窗 P99 分别从 34.8 降到 33.9 ms、从 34.9 降到 34.6 ms。等待也会影响玩家体验，保持默认关闭。音乐最低提前 2,666 ms，欠载 0。

## 本机启动与传输

主 Wasm 沿用 `ec00c32b8cf3`，从内联数学版升级时无需补充主引擎分块。嵌入式辅助 Wasm 从 4,265 B 增至 5,285 B。两种启动方式都读取 runtime、startup、locals 和 critical 四个脚本。用相同的文件范围核算，四个脚本的 UTF-8 原文从 47,814 增至 50,879 B，增加 3,065 B。逐文件 Brotli 质量 5 离线估算从 16,990 增至 18,049 B。本地脚本按原文传输。

[实收脚本测试](../tools/perf/check_compact_sidecar.py)分别以组合开关与回退配置启动本地 HTTP 服务。组合模式在冷锁上调用两次进入和两次退出，首次走 JS，随后三次命中，发生四次调度步骤，两种调用计数分别为 2。回退配置收到原始 critical 脚本。两次关闭后临时会话和端口均已释放。

## 独立 60 秒转镜

保留完整窗口和所有长帧。第一轮从菜单启用锁缓存和合并提交。第二轮再启用异步音乐。每列两个数值依次为前后 30 秒。进程间存在负载差异，判断锁缓存的收益以同实例配对为准。

| 路径 | 平均 FPS | P95 ms | P99 ms | 最慢 1% FPS | 最差 10 秒 FPS | 超过 50 / 100 ms | 资源读取 B |
|---|---:|---:|---:|---:|---:|---:|---:|
| [同步音乐](../reports/tes4-1.0.228-cb6aa2fb/lock-cache-time-1920x1080-ec00c32b8cf3-local.json) | 34.18 | 31.7 / 31.9 | 38.2 / 44.4 | 20.80 / 16.64 | 33.6 / 33.3 | 10 / 0 | 9,633,792 |
| [异步音乐](../reports/tes4-1.0.228-cb6aa2fb/lock-cache-async-1920x1080-ec00c32b8cf3-local.json) | 35.34 | 31.8 / 30.4 | 37.7 / 38.6 | 18.47 / 20.44 | 34.2 / 35.4 | 7 / 0 | 9,371,648 |

两轮音乐欠载都是零，最低提前 2,694 和 2,700 ms。异步轮两次启动的最大首次读取为 5 ms。草地、水面反射和物体淡出系数保持 1、1 和 5.0000。读取量仅统计转镜窗口，不包括菜单和启动，不代表远端缓存的节约量。

用 [frame_budget](../tools/perf/frame_budget.py) 的 `pageReceipts` 分解资源读数。同步轮音效 8,192,000 B，音乐 1,441,792 B，共 43 帧收到资源页，峰值 896 KiB。异步轮音效 7,929,856 B，音乐 1,441,792 B，共 44 帧收到资源页。只在这些帧中计算，P95 和峰值都是 576 KiB，首次达到峰值在第 51 帧。两轮语音和其他资源均为零。转镜发生在读档后，不能推广到跨区加载。这里统计游戏 Worker 收到缓存页的时刻，读取与处理可以重叠。检查实际网络节流仍须用[资源请求记录](page-recovery.md)对齐传输时间，不能由这些数字推算每秒网络峰值或将差异归因于异步启动。

异步轮 2,122 个帧间隔全部超过 16.67 ms，最长 84.7 ms。扣掉显式等待与主动让出后仍有 4 帧超过 50 ms，平均 28.04 ms，离 60 FPS 预算还有 11.38 ms。不能通过消除这两项等待达到目标。两轮都只测了同一存档转镜，未覆盖移动、战斗、换区和 Mod 组合。

## 复测步骤

按[扫描引擎复测步骤](reference-scan.md#复测步骤)准备构建和专用存档。使用新输出路径，分别运行，计时阶段避免并行高负载作业。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.lock_cache --build build/fps-refscan-late/candidate
.venv/bin/python -B -m tools.perf.check_compact_sidecar --lock-cache --merge-passes --async-music --build build/fps-refscan-late/candidate
.venv/bin/python -m tools.perf.lock_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/lock-pair.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d
.venv/bin/python -m tools.perf.lock_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/lock-time.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --timing
.venv/bin/python -m tools.perf.lock_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/lock-async.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --timing --async-music
.venv/bin/python -m tools.perf.reference_tail build/lock-pair.json
.venv/bin/python -m tools.perf.frame_budget build/lock-time.json build/lock-async.json
```

## 组合开关下的游戏线程采样

[独立 CPU 报告](../reports/tes4-1.0.228-cb6aa2fb/lock-cache-cpu-733-1920x1080-ec00c32b8cf3-local.json)在两个 30 秒窗口中各取第 10–25 秒，指定间隔 733 µs。按首窗非空闲栈顶命中数排列 512 字节热区，相同计数按地址升序，固定这份名单复核后窗。占比均以当窗非空闲样本为分母。

| 窗口 | 非空闲样本 | 前 10 区 | 前 50 区 | 前 100 区 | 全部热区 | 分派 | JS | GC |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 首窗 | 13,338 | 11.23% | 25.99% | 34.32% | 49.24% | 11.67% | 15.98% | 0.35% |
| 后窗 | 13,452 | 11.69% | 25.68% | 33.34% | 49.25% | 11.28% | 16.55% | 0.33% |

- 两窗前四区均为 `0x933a00`、`0x41cc00`、`0x717000` 和 `0x6dfe00`，次序稍有差异。H1 的单项快路径不易覆盖大部分帧耗。后续优先检查跨区共享的访存和分派逻辑。若试验在进入 run 时检查写监视和脏区状态，应保留开启观察器时的原版执行路径，复查[先前发现的陷阱寄存器差异](zone-writes.md)。
- 两窗 JS 样本最多的文件都是 `programmable.mjs`，分别占全部非空闲样本的 3.78% 和 3.89%。栈顶常见函数为该文件的 draw 及 `d3d_draw.mjs` 第 46 行的函数。采样行号对应加入直接写入实验之前的代码，指向函数声明，无法断言某条语句的开销。
- 每帧约 67,086 / 67,201 次逻辑步，批量轮询 5,614 / 5,634 次，Wasm 锁命中 11,240 / 11,275 次。计数来自整个 30 秒窗口。两窗间隔超过 1 ms 的采样各有 12,929 和 13,016 次，实际频率低于指定值。采样仅用于定位，帧率取上面的无 CPU 探针运行。音乐欠载 0。

```sh
.venv/bin/python -m tools.perf.lock_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/lock-cpu.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --timing --async-music --profile-us 733
```
