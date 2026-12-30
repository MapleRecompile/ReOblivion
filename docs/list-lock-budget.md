# 第 5,370 帧与整轮锁命中预算

[两轮 1080p 转镜](list-miss.md)的逐帧 `locks` 来自 [lockCount](../tools/perf/lock_cache.py)，只合计 Wasm 四槽缓存完成的进入和释放。JS 回退、阻塞时间、锁内代码的耗时都不能从该值读出。

按每帧间隔扣除显式等待与主动让出，剩余墙钟时间仍含系统调度。逐帧计算超过 1/60 秒的部分，快帧不抵消慢帧。取一万次命中作筛选线，约为两轮逐帧中位数的两倍。保留收页帧和检查点开销。

| 构建 | 中位命中 | 至少一万次的帧 / 总帧 | 这些帧超时 / 全程超时 ms | 占比 | 峰值帧 | 命中 | 峰值帧剩余 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| store-pair | 4,607 | 6 / 6,044 | 175.60 / 15,662.57 | 1.12% | 5,046 | 73,994 | 135.400 |
| list-miss | 4,609 | 7 / 6,298 | 177.24 / 10,472.58 | 1.69% | 5,370 | 95,599 | 131.601 |

第 5,370 帧结束于 103.2054–103.2061 秒，无收页。若只靠缩短缓存命中路径填平这帧的 114.934 ms 缺口，平均每次要省 1,202 ns。这个数是目标，未测得实际单次成本。即使把七帧全压回预算，其他帧仍累计超出 10.29 秒。该上限只针对这七帧，不适用于同时改善普通帧的优化。

下一轮可沿用[峰值定位](outdoor-spike.md)的 96–108 秒窗口，在 list-miss 同一轮同时记录[锁来源](path-lock-sources.md)和线程采样。把分配及释放的返回点 0x401a67、0x401d11 与查找 0x41cd8e 分列，检查峰值帧中 0x63474d 附近的角色队列检查与分配调用栈。分开报告 JS 与缓存命中，避免拿另一轮峰值的调用点比例外推本帧。现有数据不足以支持改变锁同步或淘汰策略。

## 在仓库根目录复算

```sh
.venv/bin/python -B - <<'PY'
import json
from statistics import median
from tools.analyze.pe import REPORT
from tools.perf import outdoor_spike, turn_delays

for engine, sha in [('store-pair', 'ae8bf5ca791f'), ('list-miss', '7059923b76d0')]:
    label = 'store-pair-registers' if engine == 'store-pair' else engine
    data = json.loads((REPORT/f'outdoor-{label}-io3-120s-1920x1080-{sha}-local.json').read_bytes())
    turn_delays.summarize(data, engine)
    print(engine, outdoor_spike.locate(data))
    rows = turn_delays.frames(data['reload']['soak'])
    peak = max(rows, key=lambda r: r['locks'])
    busy = [r for r in rows if r['locks'] >= 10000]
    def excess_ms(group):
        return sum(max(0, 3*r['residual']-50000) for r in group)/3000
    print(median(r['locks'] for r in rows), len(busy), len(rows),
          excess_ms(busy), excess_ms(rows), 100*excess_ms(busy)/excess_ms(rows))
    print(peak, excess_ms([peak])*1e6/peak['locks'])
PY
```
