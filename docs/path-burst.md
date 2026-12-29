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

## 临时对照

用[组合版](combined.md)的精简内联构建和同一存档。以下命令只向一次性 Worker 提供读取覆盖，保留短视距各项设置。要求模板原值为 0 或 1、实际读回指定值、没有对该键的写入。任一条件不满足则不接受成绩。

```sh
.venv/bin/python -B -m unittest tests.test_path_burst
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
for mode in 0 1; do
  .venv/bin/python -B -m tools.perf.path_trial --background "$mode" \
    --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
    --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
    --build build/fps-combined-inline-lean/candidate \
    --sha256 7a071cbb656db39a6c135d8e68bd4eced77abda46513c26f823326f2bbfe839c \
    --output "build/path-trial-$mode.json" || break
done
```

本轮仅在 Node 中验证临时 VFS 读写，并用已有时序验证统计。尚未运行上述浏览器对照。比较时应检查整段最大锁命中帧、最慢帧、超过 100 ms 的帧数和角色行为，排除工作延后或寻路失败。未更改试玩默认值。
