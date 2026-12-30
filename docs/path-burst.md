# 室外长帧内的多次寻路

[离线复核](../tools/perf/path_burst.py)把[候选链表](frontier.md)的上层返回点 `0x674594` 追到了每次搜索进入临界区的调用点。在已生成 `generated/post` 的工作区执行 `.venv/bin/python -B -m tools.perf.path_burst`。三份旧回放使用相同的游戏 Wasm。下表每行是一帧，前三行只代表各自 30 秒窗口内导入次数最多的帧。

| 来源 | 帧 | ms | 搜索入口 | 查找入口 | 共用加锁包装 |
| --- | ---: | ---: | ---: | ---: | ---: |
| [转镜](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d9d2d7b2943e-wakes-pages-spikes-poll-local.json)第一窗 | 348 | 35.7 | 0 | 101 | 6 |
| 第二窗 | 1147 | 36.5 | 0 | 101 | 6 |
| 第三窗 | 2342 | 35.1 | 0 | 102 | 6 |
| 第四窗 | 3102 | 306.3 | 77 | 65,929 | 6 |
| [另一次 CPU 采样](../reports/tes4-1.0.228-cb6aa2fb/spike-cpu-d9d2d7b2943e-100.json) | 3097 | 380.3 | 94 | 80,220 | 6 |

`0x674a20 → 0x674550 → 0x669ef0`。在参数有效、两端不同的路径上，`0x669f8e` 通过 `0x401010` 进入 `0xae4f80`，返回 `0x669f9d` 后调用 `0x66a810` 清空搜索表，再开始初始枚举。邻接循环回到 `0x66a038`，不会每扩展一个节点都重新计数。[导入记录](../tools/perf/import_spikes.mjs)保留前 20 个不同返回点，以上各帧均少于 20 个且未丢记录。查找入口取 `0x41cd8e`，共用包装取 `0x497b2a`。搜索次数不等于不同角色数或成功数，也无法据此断定所有查找都来自寻路。尚未定位游戏为何在这个时刻集中请求。

## 可检验的游戏设置

1.0.228 的 `0x9c20a0` 将默认值 0 和 `0xa3164c` 的 `bBackgroundPathing:PathFinding` 传给 `0x4042f0`，目标是 `0xae512c`。在 `0x630e8e`、`0x63111c`、`0x631dae` 和 `0x63771f`，零值分支直接调用 `0x674a20`，另一边调用 `0x66d400` 提交和 `0x66ca30` 取结果。[独立块采样](../reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json)在直接调用块 `0x631e1b` 有一个样本。稀疏采样无法按调用点分摊前两次回放的搜索次数。

打开后台寻路仍可能同步执行。提交函数在 `0x66d609` 检查标志，非零且任务状态不为 2 时可在 `0x66d629` 直接调用 `0x66c3d0`，后者经 `0x66c42b` 回到同一搜索链。判断后台分支有无生效时可同时观察这条返回链和 `0x66d662` 的后台启动路径。不可直接跳过搜索或复用别的角色的搜索表。

## 本机试玩

按[本机交互试玩](development.md#本机交互试玩)准备工具链、镜像与基础构建。在仓库根目录运行以下命令。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --cold-spike --background-pathing --lean-engine --short-distance --budget balanced
```

`--background-pathing` 只对本次个人配置中已存在的寻路键生效。移除选项并重启即可恢复个人值，不需要重做存档。可单独使用，也可与短视距组合。进入游戏后标题栏会显示“后台寻路”。游戏在会话内写回该键时，以写入值为准。安装目录的配置、其他设置和原始 INI 字节保持独立。

游戏使用自身的后台寻路线程。宿主仍在同一个浏览器 Worker 中协作调度这些客体线程。可能改变角色取得结果的时机。尚未验证所有 NPC 行为、战斗场景、长期任务或 Mod，暂不默认开启。

## 120 秒转镜对照

使用同一份 1.0.228 精简冷入口引擎、存档、锁缓存、异步音乐、合并提交和 1920×1080 短视距。两次从同一水平坐标起步，五个检查点的水平偏差最大 0.255 个游戏单位，视角一致。游戏各读取一次原值 0，分别得到 0、1，没有写回。

| 项目 | [关闭](../reports/tes4-1.0.228-cb6aa2fb/path-trace-0-distance-120s-1920x1080-76eefdad55d6-local.json) | [开启](../reports/tes4-1.0.228-cb6aa2fb/path-trace-1-distance-120s-1920x1080-76eefdad55d6-local.json) |
| --- | ---: | ---: |
| 平均 FPS | 47.39 | 50.86 |
| P95 / P99 帧耗 | 29.7 / 42.7 ms | 23.0 / 31.9 ms |
| 最慢帧 | 250.4 ms | 130.5 ms |
| 超过 50 / 100 ms 的帧数 | 34 / 5 | 18 / 2 |
| 最忙帧锁缓存命中 | 239,644 | 74,747 |
| 搜索进入次数，主线程 / 其他线程 | 80 / 0 | 0 / 79 |
| 出现搜索的帧数 | 1 | 79 |
| 运行结束时客体线程数 | 3 | 4 |
| 音乐欠载 / 最低缓冲 | 0 / 2,696 ms | 0 / 2,667 ms |

[计数器](../tools/perf/path_trace.py)在锁操作成功提交后按返回点和线程号分类。只记录经过批处理的进入操作，包括槽命中和 JS 成功处理的未命中。不能证明所有搜索都完成或结果相同。两次独立运行的负载可能不同，尤其是前 100 秒尚未出现这些搜索，不能将整段平均 FPS 差额都归因于寻路。

- 关闭时，第 4,818 帧集中出现 80 次，耗时 250.401 ms。开启时，从第 5,215 到 5,293 帧，每帧出现一次，合计约 1.94 秒。第一个搜索帧仍需 130.5 ms，之后 78 帧最长 54.701 ms。两次的最慢帧均无显式文件等待。
- 开启后仍有 6,103 / 6,105 个间隔超过 16.67 ms。两次显式等待加主动让出分别占平均每帧 0.284 和 0.237 ms。进一步提速需要降低普通帧 CPU 开销，并查清第一帧中剩余的锁访问。
- 两轮计时期间的游戏页分别为 13,489,591 和 14,483,456 B，都是音效和音乐。计数按 Worker 收到的页面汇总，不能代替公网吞吐测试。音乐仅测缓冲计数。

## 复现

已有相同的完整和精简引擎时可跳过构建。计时依次运行，保持其他负载稳定。下列命令不改个人设置。另可使用 `tools.perf.path_trial` 跳过线程探针，但不能从未插桩结果推断搜索分布。

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate && .venv/bin/python -B -m tools.perf.lean_engine --build build/fps-cold-spike/candidate --output build/fps-compare-lean/candidate
.venv/bin/python -B -m unittest tests.test_path_burst
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --lock-cache --merge-passes --async-music --cold-spike --background-pathing --lean-engine --short-distance --build build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.path_trace --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --background 0 --output build/path-trace-0.json
.venv/bin/python -B -m tools.perf.path_trace --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --background 1 --output build/path-trace-1.json
```
