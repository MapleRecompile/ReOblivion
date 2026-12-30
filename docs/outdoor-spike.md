# 三页读取下的室外锁峰采样

## 为什么按时间选窗口

用[定位工具](../tools/perf/outdoor_spike.py)核对改动前仓库的 25 份 1080p、三页读取、120 秒室外记录。覆盖不同引擎、探针和页面缓存状态。选择每次转镜内锁操作次数最多的第一帧，帧号在 4,041 到 5,677 之间，结束时间却都在开始后 101.964 到 103.453 秒内。测得 53,324 到 115,935 次操作，耗时 129.601 到 226.700 ms。所有峰值帧显式等待均为零，仅两帧各收到一页 64 KiB 音乐。各版本的锁批处理方式可能不同，不根据次数折算 CPU。

定位时核对四个窗口的全部锁计数、每帧耗时与收页记录。帧耗向上取整到微秒，从 90 秒检查点的原始时间开始累加得到峰值帧结束时间上界。每累加一帧再为下界减一微秒。历史记录中这一误差不足 1 ms。[原版角色更新阈值](path-clock.md)已另有探针证据，单凭时间重合不能证明此次所有开销都来自该分支。

```sh
.venv/bin/python -B - <<'PY'
import json
from tools.analyze.pe import REPORT
from tools.perf.outdoor_spike import locate
for path in sorted(REPORT.glob('*io3-120s-1920x1080-*.json')):
    data = json.loads(path.read_bytes())
    if 'pathTrial' not in data:
        continue
    bounds, frame = locate(data)
    print(path.name, bounds, frame, data['pathTrial']['mostLocks']['locks'])
PY
```

## 采样方法

使用[七项带符号构建](outdoor-cpu.md)，保持相同限速、短视距、降低光照、合并绘制、锁缓存、后台寻路、异步音乐与定时提升。临时注入的代码只在室外 96–108 秒打开游戏 Worker 的 V8 采样。另在此时段挑选锁次数最高的帧，记录其 Present 时间。若与 120 秒全局峰值的帧号或计数不符，拒绝输出。

复用[双时钟标记](spike-cpu.md)，在所有可行的偏移下取共同属于峰值帧的时段，再各去掉 1 ms。前后约 100 ms 不取样，对照各取 900 ms。只保留分组和前 30 个独占栈顶计数，原始时间线及隔离浏览器目录自动清理。样本数受调度、采样间隔和探针开销影响，不能直接乘以请求间隔得出耗时。此测试不用于稳定帧率验收。

```sh
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/late-outdoor-named
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.outdoor_spike --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --interval 173 --build build/late-outdoor-named --output build/outdoor-spike.json
.venv/bin/python -B -m unittest tests.test_outdoor_spike tests.test_outdoor_cpu tests.test_spike_cpu tests.test_slow_cpu
```

## 1080p 实测

[本机采样](../reports/tes4-1.0.228-cb6aa2fb/outdoor-spike-173-io3-120s-1920x1080-f4c42011dcec-local.json)使用 Chrome 159，采样请求间隔 173 µs。第 5,844 帧结束于第 102.578 秒，95,625 次锁操作，306 次可编程绘制，耗时 152.1 ms，显式等待为零，主动让出 0.2 ms，未收页。音乐最低缓冲 2,673 ms，欠载零次。开始采样本身占用约 263 ms，远离所选三个区间。

| 独占栈顶 | 前 900 ms | 峰值帧内部 | 后 900 ms |
|---|---:|---:|---:|
| 全部样本，含空闲 | 3,850 | 669 | 3,946 |
| 主分派 run 与 dispatch | 14.00% | 19.58% | 15.26% |
| 热区 zone | 45.19% | 26.01% | 41.18% |
| 冷单元入口 unit | 6.42% | 25.11% | 7.17% |
| 冷译块 fn | 9.87% | 14.05% | 10.36% |
| JS | 11.90% | 4.93% | 10.59% |

峰值帧内 run、dispatch 和额外的 cold_spike 分别为 85、46、42 个样本。冷单元中 `unit_00630000` 排首位，25 个样本。完整构建中函数号 187431，函数体长 67,923 B，2,000 个不同的直接调用目标。对应生成源码 `generated/post/src/blocks_00230000.cpp` 的入口从 0x630000 到 0x635373，包含[角色队列检查](path-clock.md)返回点 0x63474d。25 个样本只定位到单元内的选择逻辑，不能归给某一条路径。[全局 PC 过滤试验](cold-map.md)曾让普通帧变慢，因此下一步只在已选中该单元之后测试局部映射。

## 单元内部的分派微测

[构建脚本](../tools/perf/unit_probe.py)校验七项完整构建的摘要，从同一个 Wasm 提取上述单元的函数体。保留原分支结构和调用操作数宽度，把实际译块替换成共用的记录函数。记录函数将目标地址和收到的上下文参数按位异或，写入可观察的全局变量。[Node 检查器](../tools/perf/unit_probe.mjs)用独立地址集合验证三个入口的返回值和记录。覆盖全部 2,000 个目标、19,364 个区内空洞、两端相邻地址及 6 个边界与回绕输入，合计 64,116 次。此检查不执行译块或改变游戏内存。

- 局部查表先无符号检查地址范围，按字节偏移读一个从 1 开始的 16 位编号。0 代表空洞，有效编号通过函数表间接调用。
- 直接分支表以同样的偏移索引 `br_table`。越界和空洞返回失败，命中时直接调用。函数体 70,621 B，比原版多 2,698 B。没有测量整包压缩大小。

按[旧峰值 PC 样本](spike-cpu.md)排除已经覆盖的 9,042 个热入口和 559 个附加入口后，在该单元取留出组的 237 个样本，共 126 个不同地址。重复 1,024 遍，固定种子打乱。各实现每轮 242,688 次命中，交换先后顺序，预热 8 轮，再测 20 轮。用 Node 25.6.0 线程 CPU 计时，6 个独立进程。各进程分别取耗时和配对差的中位数，再跨进程取中位数。

| 实现 | 每次 ns | 相对原版节省 ns | 快于原版的轮次 |
|---|---:|---:|---:|
| 原分支结构 | 21.95 | — | — |
| 16 位编号与间接调用 | 24.06 | −2.19 | 1 / 120 |
| 直接分支表 | 20.91 | 1.08 | 109 / 120 |

计时包括 JS 到 Wasm 调用和记录，不含真实译块、原执行顺序和整引擎的代码缓存压力。旧采样也不代表本次峰值的实际调用次数。按配对差估算，仅此单元要省 1 ms 约需 93 万次命中。保留原版。若后续扩大试验，应先用实际峰值帧测量各单元的命中次数，再评估是否值得增加代码体积。

```sh
.venv/bin/python -B -m unittest tests.test_unit_probe
for run in 1 2 3 4 5 6; do
  .venv/bin/python -B -m tools.perf.unit_probe --build build/late-outdoor-named --bench
done
```
