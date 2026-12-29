# 只在音乐缓冲充足时提前排一次普通任务

[三份已通过检查的压缩包回放](audio-window.md#同源重启并核对音频唤醒)中，按 `musicWakes` 的 `cause == "timer"` 且 `resumeUs > 20000` 筛选，A 首次、B 首次、B 重启分别有 4、5、3 次。全部发生在 `streak == 0`，最小余量 5,965 ms。B 重启第 4,059 帧在 141.5 ms 时才执行定时提升，同刻执行任务并恢复。这些记录无法判断当时 Worker 是否有机会更早执行普通任务。

[候选路由](../tools/perf/audio_deadline.py)只在所有活跃曲目均在播放且最小余量至少 5 秒、连续提升次数为零时，直接提交一次 user-visible 的 postTask。5 秒是实验阈值，低于通常触发补页的 6 秒，高于定时提升要求的 3 秒。仍要等待任务实际运行。直排计入原有四次上限，之后最多再定时提升三次，直到读页取得进展。读页完成仍能提升尚在等待的后台任务。没有改动播放、采样、读页或默认试玩器。

[此前试验](worker-yield.md#音乐优先级对照)允许连续两次普通任务，随后回到纯后台，最长读取从 31 增到 139 ms。新方案同样可能延迟读取回调，需一起比较读取耗时、最小余量、欠载、帧耗和让出次数。以上旧记录只用于选择实验条件，未实测新方案的速度或听感。

## 验证

```sh
.venv/bin/python -B -m unittest tests.perf.audio_deadline tests.test_music_wake
```

对照组继续用 `music_wake.instrument(routes)`。实验组在同一位置改用 `audio_deadline.instrument(routes)`。也可以按[重启步骤](audio-window.md#同源重启并核对音频唤醒)准备环境和独立输出前缀，再执行以下命令。仅本进程内替换安装函数。

```sh
.venv/bin/python -B - <<'PY'
import os
from pathlib import Path
from unittest.mock import patch
from tools.perf import audio_deadline, music_wake, packed_revisit

with patch.object(music_wake, 'instrument', audio_deadline.instrument):
    packed_revisit.run(Path(os.environ['REOBLIVION_IMAGE']), Path(os.environ['CHROME']),
                       os.environ['SEED_SHA'], Path(os.environ['LEAN_BUILD']),
                       Path('build/packs-sound'), Path('build/audio-deadline'))
PY
```

每窗 `musicDirect` 与 `musicWakes` 逐行对应。直排时 `armed=false`、`cause="none"`，读页可能在任务前完成并留下 `readyUs`，不会增加提升计数。用 `audio_deadline.summarize(data['reload']['soak'])` 单独检查直排次数、总时长、最长时长和超过 20 ms 的次数。通用 `music_wake.delays` 已把这些行计入 `ineligible`，不要重复相加。
