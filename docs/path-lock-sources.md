# 其他锁的高频调用点和 JS 占比

[上一轮](path-lock-mix.md)锁缓存操作最多的一帧有 21,096 次进入不属于额外数据锁。这个[独立实验](../tools/perf/path_lock_sources.py)保留原先的 lockMix，另给出 lockSources。仅修改测试进程的临时模块。使用同一份精简 cold 引擎、室外检查点与后台寻路配置。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
export REOBLIVION_SCALAR_BUILD=build/fps-locks/cold
.venv/bin/python -B -m unittest tests.test_path_lock_sources
.venv/bin/python -B -m tools.perf.path_lock_sources \
  --chrome "$CHROME" --from-wasm "$SEED_SHA" --build "$REOBLIVION_SCALAR_BUILD" \
  --io3 --music-timer --output build/path-lock-sources.json
.venv/bin/python -B -m tools.perf.path_lock_sources --replay build/path-lock-sources.json
```

## 统计范围

- `groups.ordinary` 是未收页且扣除显式等待和主动让出后不超过 50 ms 的帧，`slow` 是其余未收页帧，`received` 是全部收页帧。三者合计为 `all`。扣减后的墙钟时长仍可能包含系统调度。
- `peaks.mostCached` 取缓存进出最多的帧，`mostOperations` 取缓存与 JS 进出合计最多的帧，`mostJS` 取 JS 进出最多的帧。`near102s` 在结束时刻落入 95–110 秒的帧中找合计峰值。并列时选第一帧。峰值单帧也保留在其所属分组内。
- `jsShare` 是成功进入与释放中由 JS 完成的次数占比，分母为 `operations`。进入、释放分别看 `jsEnterShare` 和 `jsLeaveShare`。只统计启用锁缓存时的 Enter 和 Leave，排除未成功的竞争等待与 TryEnter。JS 包括未走批处理的成功调用。`jsColdEnter`、`jsColdLeave` 只统计 JS 完成时尚无驻留槽的次数。不能由 JS 占比直接推断缓存容量不足或 CPU 耗时。
- `ranked` 仅覆盖除 0xad5b00 以外的进入。两路在锁镜像写回前读取导入返回点，`cached` 与 `js` 分列。共用入口 0x497b2a 在栈偏移 8 命中已知上层返回点时，按 0x66c4c2、0x66c90c、0x66d46a、0x66ca59 分为队列检查、移除、提交、取结果。其他情况沿用导入返回点。只记录代码位置与次数，没有锁、对象或栈地址。

[辅助 Wasm](../tools/perf/path_lock_sources.inc)使用 32 个私有全局槽，按帧清空。缓存命中时无 JS 回调。只给当帧前十且至少出现八次的来源保存代码位置。其余已计来源合并为 `small`，槽满、单项计数溢出、栈校验失败或位置不在筛选区间的调用归入 `omitted`。整组按逐帧保留下来的分项累计，展示前十二项。来源次数是下界，整体 JS 比例不受裁剪影响。逐帧核对缓存与 JS 的非额外数据锁进入数，窗口末尾再核对累计进出次数。

短测使用真实导入桩，检查 JS 首次进入、缓存命中、镜像覆盖上层返回地址、满槽、跨帧清空和排名截断。历史报告回放使用合成来源行验证统计，不能作为实测结果。

## 1080p 室外转镜实测

[原始记录](../reports/tes4-1.0.228-cb6aa2fb/path-lock-sources-io3-120s-1920x1080-76eefdad55d6-local.json)使用 1.0.228、三页限速读取、音乐计时恢复与后台寻路。120 秒共 5,032 帧。平均 41.92 FPS，最差十秒 24.7 FPS，P99 为 59.1 ms，最慢 1% 为 7.74 FPS。每帧平均耗时 23.858 ms，显式等待占 0.747 ms，主动让出占 0.201 ms。即使扣掉这两项，仍比 60 FPS 预算多 6.242 ms。统计代码本身有成本，本次仅用来确定下一轮优化位置。

| 帧组 | 普通帧 | 第 4,376 帧 |
|---|---:|---:|
| 帧数 | 4,903 | 1 |
| 进出总次数 | 25,126,607 | 75,218 |
| JS 完成比例 | 8.22% | 1.66% |
| JS 进入次数 | 2,041,465 | 1,141 |
| JS 进入时未驻留 | 2,041,465 | 1,141 |
| 0x6f1a3f 缓存 / JS 进入 | 2,480,772 / 1,163,689 | 504 / 242 |
| 0x401a67 缓存 / JS 进入 | 384,734 / 38,044 | 8,885 / 87 |
| 0x401d11 缓存 / JS 进入 | 415,264 / 323 | 6,860 / 83 |

普通帧中，名称查找函数 0x6f1a10 在对象偏移 0x80 上加锁，返回到 0x6f1a3f。此处占已计 JS 进入的约 57%。[四槽缓存](../tools/perf/lock_cache.py)命中不刷新顺序。接下来区分首次出现和近期淘汰后重入，再决定缓存策略。

另有 76 帧收页、53 帧未收页且扣减后超过 50 ms。第 4,376 帧属于后者，结束于 102.706 秒，耗时 160.3 ms，等待为零、让出 0.1 ms。分配与释放共用锁 0xad4980，两处合计 15,915 次进入，占非额外数据锁进入的 71.3%，其中只有 170 次由 JS 完成。要定位上层调用和分配大小，无法从进入次数推算 CPU 时间或直接套用[另一轮的调用方](path-phases.md)。

转镜期间收到 10,616,832 B 音效和 2,920,908 B 音乐。全程请求峰值 256 KiB/100 ms、2 MiB/s，到达峰值 384 KiB/100 ms。音乐解码 12,591,360 帧，最低余量 2,686 ms，欠载为零。此记录没有单个客体 ReadFile 的切片计数。
