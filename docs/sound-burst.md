# 第 2070 帧的音效请求下限

[室外转镜记录](sound-compact-turn.md)里，第 2070 帧耗时 241.1 ms，显式等待 217.5 ms。[回放测试](../tests/r2/sound_burst.mjs)从报告的逻辑偏移和长度还原六次读取，扣除已交付的重叠页，再核对交付清单。第 537 页先于第 536 页到达，不能照到达顺序排队。

测试使用实际的 `createSession` 和 `balanced-audio`，模拟 206 响应。假设初始额度已满，14 页全部未命中，无其他流量，三路并行，每次读取完成后才提交下一次。每页从发出到返回固定耗时 d，时钟步长 1 ms。模拟偏移只用于区分页，长度来自本机镜像的双块差分编码。没有取两段音效之间的页。

| 新增逻辑页 | 533–535 | 536–537 | 538–539 | 540–541 | 464–466 | 467–468 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 逐页向上取整的 4 KiB 份数 | 36 | 28 | 25 | 21 | 25 | 18 |

前五次共需 135 份，两个 100 ms 窗口最多允许 128 份。调度器额外保留 1 微秒，整数毫秒时钟上同一份额度至少隔 101 ms 才能复用。第五次读取至少有一页要等到 202 ms 或更晚才能发出，随后还需等这页和第六次读取返回。六次串行读取本身也至少耗时 6d。下表各点均达到这两个下限中的较大值，保持现有调度策略。

| d（ms） | 1 | 5 | 20 | 40 | 80 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 回放总耗时（ms） | 204 | 212 | 242 | 282 | 480 |

这个下限仅适用于上述模型。实际记录没有逐页网络起点，缓存、其他请求、响应抖动和浏览器计时精度均会影响结果。不能据此推断实测等待的具体构成或帧率收益。

## 复现

在项目根目录执行 `node --test tests/r2/sound_burst.mjs`。以下可选步骤从本机镜像核对 14 页的编码长度，总计 606,406 B。

```sh
.venv/bin/python -B - <<'PY'
from pathlib import Path
from tools.image.source import open_source
from tools.perf.sound_demand import PAGE, SOUNDS
from tools.pack.assets import encode_sound

with open_source(Path('../retro-gaming-site/game/oblivion.img'), image=True) as source:
    sizes = {}
    for p in [*range(533,542), *range(464,469)]:
        raw = source.read_at(SOUNDS, p*PAGE, PAGE)
        sizes[p] = len(encode_sound(raw, compact=True)[1])
    print(sizes, sum(sizes.values()))
PY
```
