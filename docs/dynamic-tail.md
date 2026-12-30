# 动态目标尾调用实验

## 结论

1.0.228、1920×1080、短视距、同一 Chrome 实例。两个顺序下尾调用都更慢。保留生成器和回归样本，启动器不启用这条路径。命中率只说明目标预测是否准确，不能衡量额外代码、分支和计数器的代价。

| 8 帧顺序 | 完整组 | B 更快 | A−B 组差中位数 | 每个 B 帧命中 | 命中率 | P99 从 A 到 B |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 153 | 48 | −0.600 ms | 175,198 | 88.95% | 55.0 → 50.7 ms |
| BAABABBA | 155 | 35 | −0.775 ms | 177,444 | 89.02% | 57.5 → 79.2 ms |

[60 秒原始记录](../reports/tes4-1.0.228-cb6aa2fb/dynamic-tail-distance-60s-1920x1080-c7eb3911dce5-local.json)中，A 关闭预测，B 启用预测并计数。每窗去掉开头 32 帧和尾部残组。两窗的 A、B 绘制次数总差分别为 9 和 11。音乐缓冲最低 2,683 ms，未报告欠载。该结果仅适用于带探针的实现。

## 正确性依赖

1. [生成器](../tools/perf/dynamic_tail.py)读取普通帧采样、静态边和实测动态目标，按首窗次数选取每处至多两个跨区目标。排除已有故障差异的区和跳表风险区，优先保留已有特化调用。538 个区内的 1,368 个出口共留下 1,556 条边。
2. 只有原分派即将返回主循环、预算未用尽、无故障且 EIP 精确匹配时才扣除下一个译块的预算。先写入可观察的前驱地址，再用 Clang 的 `musttail` 尾调用进入目标区。预测失败继续原路径。
3. [真实 Wasm 返回探针](../tools/perf/tail_returns.mjs)对可构造的 425 条返回边逐一验证。覆盖关闭预测、监视、仅剩一个块、足够执行两个块的情况，1,700 次检查含 48 个陷阱。不能据此推断所有动态边都已逐条覆盖。
4. [构建校验记录](../reports/tes4-1.0.228-cb6aa2fb/dynamic-tail-checks-local.json)另含 100,360 次热入口、18,681 次冷入口、214 个分支覆盖及 128 次故障检查。浏览器对照要在入口校验通过后运行。

## 本地复现

按[本机交互试玩](development.md#本机交互试玩)准备原始构建与工具链。在仓库根目录运行，输出目录应为空。以下的 Chrome 路径适用于本次 macOS 主机。

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.dynamic_tail --control --output build/fps-dynamic-tail/candidate
.venv/bin/python -B -m tools.perf.tail_returns | node tools/perf/tail_returns.mjs
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-dynamic-tail/candidate --output build/dynapp-local.json --sha256 c7eb3911dce586c9c28cfaa7bff869eb4105a9653928766445a125ca345f7275 --mode dynamic-tail --short-distance
.venv/bin/python -B -m unittest tests.test_dynamic_tail tests.test_engine_combination tests.test_locked_pair
```
