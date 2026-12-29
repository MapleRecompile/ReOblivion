# 转镜时逐区优化的覆盖上限

[1080p 独占采样](../reports/tes4-1.0.228-cb6aa2fb/soak-cpu-173-1920x1080-d8300c31d256.json)两窗扣除 idle 后有 65,529 和 66,551 个样本。按热区函数独占样本降序，前十区重合九个。报告只保留前十、区域数与总命中，无法恢复前 50 或 100 名的精确名单。

| 区数 | 前窗排名在前窗 | 后窗排名在后窗 | 固定前窗名单在后窗 |
|---|---:|---:|---:|
| 10 | 10.60% | 10.32% | 9.71%–10.30% |
| 50 | 12.00%–34.47% | 11.70%–34.12% | 9.71%–34.12% |
| 100 | 13.76%–44.23% | 13.43%–43.96% | 9.71%–43.96% |
| 全部热区 | 45.62% | 45.35% | — |

同窗下界将其余样本尽量均分，上界按第十名计数填满，且每个已观测区至少留一个样本。跨窗只确定九区合计 6,461 个，缺失的第十区可有 0–396 个。更大名单以上述九区为下界、后窗自己的前 N 名为上界。两窗各至少需要 31 区才可能覆盖热区自身的一半。即使把所有热区算上，也覆盖不了非空闲样本的一半。

[另一次同版本 Worker 线程计时](../reports/tes4-1.0.228-cb6aa2fb/worker-soak-1920x1080-d8300c31d256-local.json)共 762 帧，平均 38.028 ms，达到 60 FPS 平均预算需要减少 56.17%。若后窗样本占比能代表该轮 CPU 时间且其他成本不变，固定前十区加速两倍可省约 1.85–1.96 ms。即使完全消除全部区内执行仍约需 20.78 ms，还需降低分派、宿主或其他开销。采样频率、空档及插桩会改变分布，跨轮折算不能当作实测加速或逐帧保证。

复核用 `.venv/bin/python -m tools.perf.zone_ceiling` 和 `.venv/bin/python -m unittest tests.test_zone_ceiling`，仅离线读取汇总报告。

## 紧凑版与标量辅助模块

[完整区计数](../reports/tes4-1.0.228-cb6aa2fb/player-cpu-1920x1080-9064ff8f6455-local.json) 使用原版 1.0.228、1080p 和紧凑版 9064ff8f6455，开启标量辅助 Wasm，使用独立 Continue 存档。菜单观察器在转镜前解除，进入游戏引擎时两个入口均直接使用导出的 run。每个 30 秒窗口只统计第 10–25 秒的 V8 栈顶。目标按首窗命中次数降序、平票按 PC 升序确定，验证时不重新排名。共 1,065 个区至少在一个窗口被采到。音乐欠载 0。

| 首窗选区 | 训练命中 / 63,483 | 留出命中 / 65,051 | 留出占比 |
| --- | ---: | ---: | ---: |
| 10 | 7,395 | 7,601 | 11.68% |
| 50 | 15,540 | 16,000 | 24.60% |
| 100 | 20,024 | 20,440 | 31.42% |
| 200 | 24,176 | 24,868 | 38.23% |
| 500 | 27,870 | 28,400 | 43.66% |
| 全部 | 29,018 | 29,787 | 45.79% |

最高的两个区为 0x41cc00 和 0x717000。即使前 100 个区的独占耗时都能减半，按留出样本等权估算也仅能消去约 15.7% 的非空闲时间。分派另占 7,343 / 65,051。JS、引擎与其他 Wasm 仍需单独优化。采样本身改变耗时，不得将该轮耗时当作普通试玩帧率。以下命令仅在本机运行，完成后销毁临时构建和原始采样。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.player_cpu --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --output build/player-cpu.json
```

## 连续常量与数学批处理的跨频率复验

[173 µs 采样](../reports/tes4-1.0.228-cb6aa2fb/math-cpu-1920x1080-e498f94dc7f1-local.json)和[733 µs 采样](../reports/tes4-1.0.228-cb6aa2fb/math-cpu-733-1920x1080-e498f94dc7f1-local.json)均用 e498f94dc7f1、fedbefe728d1、Chrome 159 和 1080p。每轮在两个半分钟窗口中分别取第 10–25 秒。将 173 µs 第一窗的热区按独占命中数降序、同数按 PC 升序排列。下表每一行都使用这一份名单，分母为该窗除空闲以外的全部样本。分派和 JS 单列。缺口列表示相邻采样间隔超过 1 ms 的次数。

| 间隔及窗口 | 非空闲样本 | 缺口 | 前 10 | 前 50 | 前 100 | 全部热区 | 分派 | JS |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 173 µs 前窗 | 9,108 | 1,694 | 9.38% | 21.83% | 29.27% | 43.18% | 9.87% | 21.66% |
| 173 µs 后窗 | 26,033 | 1,342 | 9.30% | 21.86% | 29.03% | 45.24% | 10.21% | 20.70% |
| 733 µs 前窗 | 10,789 | 2,036 | 9.60% | 22.54% | 29.16% | 46.07% | 9.99% | 20.97% |
| 733 µs 后窗 | 8,352 | 2,540 | 9.91% | 22.63% | 29.77% | 45.85% | 10.23% | 20.03% |

各自重新排名时，四窗前十的交集为 0x933a00、0x717000、0x934400、0x6dfe00、0x708800 和 0x41cc00。[可编程绘制](../web/gpu/programmable.mjs)在四窗的 JS 文件中均排第一，占全部非空闲样本 4.24%–4.49%。主要位置包括 draw 和 pack 的函数入口。这些位置还包含各函数内部工作，不能由此确定某条语句耗时。

采样期间每帧平均 54.05–91.07 ms，显著高于[不采样时的 31.50 ms](batch-coverage.md#数学与常量组合独立计时)。降低频率后仍有长采样间隔。以上用于选择进一步检查的代码，不能把样本占比直接乘入试玩帧时间来宣称收益。两轮音乐欠载均为零。每窗的 counts30s 记录整个 30 秒的调用次数，采样只覆盖其中 15 秒。

下一轮可同时检查 0x933a00 周边的实测调用链、分派，以及 [draw](../web/gpu/programmable.mjs#L453) 和 [pack](../web/gpu/programmable.mjs#L37) 中的重复状态检查与字节复制。保留每次写入后的读回、源缓冲复用、绘制次序和设备状态检查，并使用无采样的双序计时验收。即使将这份固定的前 100 个区提速一倍，若样本近似代表用时且其他开销不变，估计也只能减少总耗时的约 15%。

```sh
# 按 docs/lookup-batch.md 准备独立查表版、原版镜像和专用测试存档
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.constant_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-vlook/candidate --output build/math-cpu.json --math --cpu
.venv/bin/python -m tools.perf.constant_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-vlook/candidate --output build/math-cpu-733.json --math --cpu --interval 733
.venv/bin/python -m tools.perf.zone_ceiling --rates build/math-cpu.json build/math-cpu-733.json
```
