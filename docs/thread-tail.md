# 角色标志读取的两块合并

[跨角色访问分析](path-handoff.md)在一次长帧里看到了 7,369 次线程查询。本次用普通转镜帧验证这个热点是否普遍。

## 实现和验证

[构建器](../tools/perf/thread_tail.py)从冷入口构建开始，锁定生成源码的摘要。保留 `0x4529a0` 里的实际线程查询、导入计数与调度机会。只在返回 `0x4529b2` 后合并比较和两条返回分支之一。两路分别读取 1 字节和 4 字节，保留高位、AF、返回地址、上一块 PC 和指令块预算。监视、脏区、异常、栈或对象越界、特殊返回地址和预算不足时走原入口。

[差分测试](../tests/perf/thread_tail.test.mjs)在同一实例执行 135 组对照，83 组命中合并路径。另从真实调用处分别进入两条分支，各开关状态均恰好查询一次。已有故障和替换内存基址这两项保护只做过静态检查。

[计时工具](../tools/perf/thread_tail_pair.py)在本机 Chrome 同一实例内切换。进场时关闭，计时后每 30 秒更换顺序。每窗检查所有帧的开关与计数，舍去前 32 帧与最后不足八帧的组。组差为原路径四帧平均耗时减合并路径四帧平均耗时，正数表示节省。另算扣除前台等待与主动让出的组差。保留合并路径计数成本。两侧沿用相同的短视距、简化光照、后台寻路和异步音乐。测试使用本机资源，未模拟公网或 R2。

## 先验收益量级

[独立两块计时](../tools/perf/thread_tail.mjs)用真实 Wasm、固定的栈和对象字段。五个 Node 进程，每侧一次执行 20 万次，同一进程先预热三组再轮换顺序取十五组。以配对 CPU 时间差的中位数再跨进程取中位数。线程号相等时每次节省 0.215 ns，五个进程中两个方向为负。线程号不等时节省 13.79 ns，五个进程均为正。浏览器启动阶段同机有并行任务，短测包含共同的寄存器重置与 Wasm 进出开销。即使将 7,369 次查询全部按后一种代价换算，量级也只有约 0.10 ms。这些数字不能当作实测帧耗改善。

## 转镜验收

两次交替测试在第 90 秒和第 60 秒分别检测到相对首帧水平位移 29.24 和 72.12，均超过 10，整轮作废。控制实验保留同一 Wasm 和探针，将所有帧的选择器固定为关闭。起始 XY 为 (47159.20, 83042.30)，30 秒为 (47159.34, 83042.34)，第 2,815 帧约 60 秒时为 (47236.88, 82975.60)，水平位移 102.39，音乐欠载 0。原返回路径也能触发这个现象。三轮都未进入正式帧率统计，没有放宽阈值或回写玩家位置。

现在浏览器每个检查点直接核对首帧 XY，失败时包括上一位置和当前位置。可选[位移诊断](../tools/perf/soak_drift.mjs)每隔至少 250 ms 采一次，仅在检查失败时输出首次超过 1 单位之前至多四行、当时及之后至多五行。列依次为帧、累计毫秒、区间最长帧耗、游戏成功读取键盘次数、区间内按下的 WASD 掩码（1、2、4、8）、X、Y、Z、朝向、水平位移和最多两个接触面。接触面含碰撞层、法线和距离，读取异常记为 null。只检查游戏内虚拟键盘，诊断轮单独标记。

## 位置检查通过的诊断轮

[第四轮记录](../reports/tes4-1.0.228-cb6aa2fb/thread-tail-diagnostic-120s-1920x1080-9f749201b809-local.json)的五个采样点 XY 完全相同，未重现漂移。前三轮异常的原因仍未确定。诊断轮同时运行两种路径，包含额外检查。5,319 个间隔的均速为 44.32 FPS，最差十秒 30.0 FPS，P99 为 61.90 ms，最慢 1% 为 9.25 FPS。音乐最低提前量 2,698 ms，欠载 0。没有试听。没有达到稳定帧率目标。

| 顺序 | 合并更快的组 | 原版 / 合并平均 ms | 组差中位数 ms | 扣等待和让出后 ms |
| --- | ---: | ---: | ---: | ---: |
| ABBABAAB | 168 / 315 | 23.104 / 23.185 | 0.124 | 0.025 |
| BAABABBA | 168 / 332 | 21.804 / 21.595 | 0.025 | 0.025 |

全部 2,658 个启用帧中共命中 125,771 次，125,714 次走线程号相等分支，只有 57 次走另一支。两种顺序完整组的每帧命中中位数均为 46。最高的第 4,515 帧为 371 次。两种顺序下均值变化方向相反。**保留原返回路径。**

- 最长的第 1,371 帧为 548.5 ms。它正好在检查点之后，准备占 502.0 ms，其中进度请求占 464.1 ms，图像读回占 32.5 ms。进度回报在服务端同步读取进程树，网络往返和排队也计入。这一帧仍计入完整成绩。
- 第 2,674 帧用时 305.0 ms，等待 0，主动让出 2.4 ms，仅命中 46 次。第 4,511 帧锁命中 94,934 次，用时 142.8 ms。下一步应把检查点延迟和窗口内的长帧分开跟踪。

## 本机复测

准备同版源码、对象缓存与室外闸门存档后，使用新的空输出路径。末条命令加 `--baseline` 可关闭合并，加 `--diagnose` 仅用于诊断。各轮应使用不同的输出文件名。

```sh
.venv/bin/python -B -m tools.perf.thread_tail --output build/fps-thread-tail/candidate --control
REOBLIVION_THREAD_TAIL=build/fps-thread-tail/candidate node --test tests/perf/{thread_tail,soak_drift}.test.mjs
node tools/perf/thread_tail.mjs build/fps-thread-tail/candidate
.venv/bin/python -B -m unittest tests.test_thread_tail_pair
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.thread_tail_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-thread-tail/candidate --output build/actor-timing.json
```

## 分离进度回报和内存采样

上述诊断完成后，[快速测试](../tools/perf/quick_soak.py)改用一个后台线程顺序采集浏览器进程树的 RSS。收到检查点时提交任务，前几次无需等待进程列表就能回复。结束时必须等最后一次采样完成后才能允许 Chrome 退出。采样失败、缺失、重复或超时都不能当作有效成绩。各点另记 `rssQueueMs` 和 `rssSampleMs`，采到的内存可能稍晚于对应画面。原始帧间隔与检查点时间仍按实际记录，不作抵扣。

独立本机 Chrome 回环测试每隔 100 ms 提交一次，共五次。前四次响应 2.4、4.0、1.6、1.6 ms，实际采集分别耗时 18.8、23.2、20.7、17.7 ms。最后一次等待采样，响应 20.5 ms。五次均包含浏览器及子进程。此测试未加载游戏，尚未用这一版采样器重测 120 秒整轮。

### 限速路线复测后台采样

[120 秒实测](../reports/tes4-1.0.228-cb6aa2fb/outdoor-cold-async-rss-io3-120s-1920x1080-76eefdad55d6-local.json)采用 1080p、精简冷入口、短视距、简化光照、后台寻路、音乐计时器和三页读取。资源按原始页传输，引擎单独加载，使用本机 HTTP。此轮载入的宿主还没有新的信号量检查。五个 RSS 样本都包含浏览器及其子进程，队列等待均低于 0.53 ms。每个窗口的首个间隔含上个检查点的进度请求耗时，下表据此配对。

| 检查点秒 | 内存采集 ms | 下一窗口记录的进度请求 ms |
| ---: | ---: | ---: |
| 0 | 35.68 | 2.3 |
| 30 | 20.04 | 6.3 |
| 60 | 26.39 | 7.6 |
| 90 | 30.83 | 4.6 |
| 120 | 22.17 | 计时已结束 |

本轮每次中间请求都在对应进程扫描完成前回复。上次 464.1 ms 的进度请求没有再出现，当时没有记录单次扫描耗时，无法确定其中有多少来自扫描。全程 5,902 帧间隔，均速 49.17 FPS，最差十秒 40.0 FPS，P99 为 48.40 ms，最慢 1% 为 10.22 FPS。平均帧耗 20.34 ms，扣除显式等待与让出后仍为 19.69 ms。

- 进场前请求 214,909,505 B，转镜请求 14,417,920 B。100 ms 和 1 秒请求峰值分别为 262,144 和 2,097,152 B，实收峰值为 458,752 和 2,162,688 B。请求限额不约束响应同时到达。音乐最低提前量 2,697 ms，欠载 0，未试听。
- 第 2,010 帧为 251.0 ms，有 11 页音效到达，显式等待 224.2 ms。第 5,033 帧为 147.301 ms，命中 95,250 次锁操作，显式等待 0。两者需要分开处理。

```sh
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-rss-check/base && .venv/bin/python -B -m tools.perf.lean_engine --build build/fps-rss-check/base --output build/fps-rss-check/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.outdoor_io --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine cold --music-timer --build build/fps-rss-check/candidate --output build/async-rss.json
.venv/bin/python -B -m unittest tests.test_quick_soak tests.test_outdoor_io
```
