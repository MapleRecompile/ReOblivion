# 九页音效读取的最早完成时间

**保留按调用范围取页。** [最新转镜](outdoor-tail.md)的第 600 帧收到 589,824 B 音效，耗时 251.7 ms。线程 1 在同一处 ReadFile 等待 14.6、90.9、8.6、103.7 ms，合计 217.8 ms。这份记录缺少逐次读取偏移和逐页发起时间，无法确定具体文件成员，也不能认定九页都在这一帧发起。

[另一次原始页回放](../reports/tes4-1.0.228-cb6aa2fb/lock-reuse-sounds-io3-120s-1920x1080-76eefdad55d6-local.json)第 1120 帧同样收到九页，四次 ReadFile 等待 21.0、92.6、35.7、74.2 ms，合计 223.5 ms。这里有完整的音效读取序列，可以直接重放。从 Sounds.bsa 偏移 2,259,269 开始，依次读四次 131,072 B，再读 11,776 B 和 512 B。按 64 KiB 页边界换算，前四次各新增 3、2、2、2 页，末两次均命中。新页为第 34 到 42 页，页号从零开始。

## 只改变请求可见时间

[回归](../tests/r2/sound_deadline.mjs)用实际资源读取器、三页窗口和 balanced-audio 调度器。先空闲 500 ms 取得满额度，每毫秒推进一次时钟，无其他流量或缓存探测。每次传输的响应延迟固定。逐次版按原始调用顺序等待，另一个版本假定在第一次读取时就已经知道同帧所有调用，将它们一起提交。两者都检查发起的页号顺序、无重复传输、起止字节数、模拟数据内容、100 ms 和 1 s 峰值。

| 每页延迟 ms | 散页逐次 ms | 散页预知全部 ms | 差分逐次 ms | 差分预知全部 ms |
|---:|---:|---:|---:|---:|
| 5 | 207 | 207 | 111 | 106 |
| 10 | 212 | 212 | 121 | 111 |
| 20 | 222 | 222 | 141 | 121 |
| 40 | 242 | 242 | 181 | 141 |
| 80 | 341 | 282 | 320 | 240 |

散页最多每 100 ms 发起四页。即便在起点一起提交，第一、五、九页最早也只能在第 0、101、202 ms 发起，包含窗口留出的 1 µs 和模拟时钟取整。逐次读取先发三页，延迟 ≤40 ms 的四组仍能赶上同一第九页时刻。这说明仅合并同帧已知区间很难解决此类低延迟九页等待。每页 80 ms 时确有改善空间，仍需找到上层已经承诺读取的范围。

[原版调用链](sound-callers.md)每次只承诺当前缓冲的补充。播放器在 WinMM 读取时还不能确定下次是否继续，读取也可以失败。将归档成员长度直接当成读取意图，或[每次另取两页](audio-window.md#同一次读取的窗口数量)，均无法保证零额外请求。当前记录也没有能提前一帧证明需求的信号。

差分列只模拟把九页逐页替换为[音效差分编码](packing.md#可选的逐页音效差分)后的字节量。共 351,965 B，按 4 KiB 计入滚动窗口为 368,640 B。使用相同的独立请求，未模拟压缩包索引、Range 合并、解码或服务器限速。收益只适用于这组页和假设，不能用于推断第 600 帧的实际提升。

## 复现

```sh
node --test tests/r2/{sound_deadline,audio_window,audio_siblings}.mjs
```

回归只读历史记录，响应采用合成字节。以下命令可用本机原版镜像复核逐页长度和解码一致性，无需生成资源包。

```sh
.venv/bin/python -B - <<'PY'
from pathlib import Path
from tools.image.resources import _File
from tools.image.source import open_source
from tools.pack import assets
from tools.perf.sound_demand import SOUNDS, PAGE
with open_source(Path('../retro-gaming-site/game/oblivion.img'),image=True) as source:
    archive = _File(source,SOUNDS)
    lengths = []
    for i in range(34,43):
        raw = archive.read(i*PAGE,PAGE)
        codec,payload = assets.encode_sound(raw)
        assert assets.decode(payload,codec,PAGE) == raw
        lengths.append(len(payload))
    print(lengths,sum(lengths),sum((n+4095)//4096*4096 for n in lengths))
PY
```
