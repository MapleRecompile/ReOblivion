# 第 102 秒的查找调用与 Worker 让出

在[短视距档](approach.md#短视距档复测)的同一室外存档上复现了查找尖峰。两次带探针的运行分别在约 102.57 和 102.83 秒结束一帧集中处理，均无资源页送达、无显式等待。下面的值只用于定位问题。正式帧率仍应由关闭探针的构建给出。

## 上层调用

[定位工具](../tools/perf/lookup_parents.py)沿用[锁调用点](lock-sites.md)的两项匹配条件。成功进入 `0xad5b00` 且将返回 `0x41cd8e` 时，在锁镜像写回之前，以此刻栈指针为起点检查 36 字节范围。三个包装函数各有一个 PUSH 和一个 CALL，因此偏移 24 是包装函数内的返回地址，28 是键，32 是更上一级调用者的返回地址。这里不假设偏移 36 以上的含义。

- 只接受包装返回与键的三个组合。私有 Wasm 全局存储最多 96 种组合计数。每帧清空，按 30 秒窗口保存目标加锁次数最多的那一帧，同次数保留最早的一帧。
- 以固定摘要的源码映射核对三个直接入口和五个可能尾跳的入口，共 280 个 CALL 续点。未匹配的上层地址按包装函数计数，不输出原值。其他包装函数计入单独的汇总。有效栈窗口以外的输入和计数槽满另行报告。两份报告的四个峰值帧都没有栈窗口错误、槽满或无法识别的上层地址。
- [合成测试](../tests/perf/lookup_parents.mjs)包含临界区写回位置与上层地址重叠、末端越界、标签区分、97 个地址触发槽满及重置后锁仍保持原深度。

| 最后一窗查找峰值帧 | [原调度](../reports/tes4-1.0.228-cb6aa2fb/lookup-parents-distance-120s-1920x1080-76eefdad55d6-local.json) | [周期让出](../reports/tes4-1.0.228-cb6aa2fb/task-turn-distance-120s-1920x1080-76eefdad55d6-local.json) |
| --- | ---: | ---: |
| 帧号 | 5,202 | 4,647 |
| 耗时 ms | 269.6 | 311.5 |
| 绘制 | 371 | 371 |
| 目标加锁次数 | 69,625 | 65,975 |
| 同窗目标加锁次数中位数 | 99 | 99 |
| 三个指定包装函数 | 60,758 | 57,285 |
| 键 0x32 / 0x27 / 0x31 | 34,070 / 14,039 / 12,649 | 32,534 / 12,913 / 11,838 |
| 返回 0x4ae41b | 24,291 | 23,523 |
| 返回 0x4cdf0c | 7,755 | 7,110 |
| 返回 0x4ae46e | 4,113 | 3,838 |

第一名的译块 `0x4ae414` 把 EDI 传给 ECX，调用 `0x4cde00`，后者把 ECX 加 0x44 并尾跳到 `0x41d1b0`，以键 0x32 查询。返回 `0x4ae41b` 后又以同一 EDI 调用 `0x4cdf00`，其中有键 0x31 的查询。表中只统计成功经过指定加锁路径的次数，无法直接推算每个函数的总执行次数。该链可用于下一轮检验同一对象的多键查询，仍需保留两次调用之间的写入和线程切换语义。

## GPU 回调

两次都使用同一 1080p 精简引擎、存档、画质和步行节奏，最大水平位置差 4.34。[采集器](../tools/perf/queue_probe.py)在第 95 到 110 秒内每七帧尝试一次 `onSubmittedWorkDone`，最多允许八个待完成回调。回调延迟由 Present 时刻算至 Worker 处理完成通知，包含排队、执行和 Worker 调度。未在帧内等待队列。周期让出组在距离上次后台任务恢复至少 64 ms 后，把已有的下一次普通让出替换成后台优先级任务。原有音乐读取优先分支不变。

| 指标 | 原调度 | 周期让出 |
| --- | ---: | ---: |
| 有效 / 满槽跳过 / 失败 | 50 / 58 / 0 | 95 / 0 / 0 |
| 回调延迟中位数 ms | 2,107.45 | 39.7 |
| 最长回调延迟 ms | 8,575.7 | 82.8 |
| 120 秒平均 FPS | 50.78 | 44.76 |
| P99 帧耗 ms | 30.70 | 46.80 |
| 音乐欠载 | 0 | 0 |

原调度下，第 5,201 帧发出的观察在 1,846.9 ms 后才回调。多组八个请求在同一毫秒内一起返回，说明仅凭通知时间无法确定 GPU 何时完成。周期让出组增加 1,599 次后台优先级任务，能更及时处理通知，但未消除集中查找。单次跨进程运行无法把帧率变化全归因于调度。**试玩器保持原调度。**

## 复核

按[冷入口版说明](cold-spike.md)准备好精简引擎和本地自动档。在仓库根目录以新的输出路径运行。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.lookup_parents --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-cold-lean/candidate --output build/lookup-parents.json
.venv/bin/python -m tools.perf.lookup_parents --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-cold-lean/candidate --output build/task-turn.json --regular
.venv/bin/python -B -m unittest tests.test_lookup_parents tests.test_lookup_parent_records tests.test_queue_probe
.venv/bin/python -B - <<'PY'
import subprocess,os
from tools.perf.lookup_parents import prepare
from pathlib import Path
from tempfile import TemporaryDirectory
with TemporaryDirectory() as directory:
 prepare(Path(directory))
 subprocess.run(['node','--test','tests/perf/lookup_parents.mjs'],check=True,env={**os.environ,'REOBLIVION_PARENT_PROBE':directory})
PY
```
