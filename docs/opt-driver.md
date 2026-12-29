# 1080p 引擎对照与精简分块

## 启用与回退

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.play_compact --lock-cache --merge-passes --async-music --budget balanced --lean-engine
```

本地 1.0.228 扫描版、状态批处理、内联数学和锁缓存共用一个主模块。选用 `--scan`、`--states`、`--inline-math` 或 `--lock-cache` 其中之一时可加 `--lean-engine`。启动器从完整扫描构建生成临时副本，校验原始摘要、精简后摘要、构建记录和脚本。退出时删除临时副本。去掉选项即可恢复带函数名的调试版本。原始游戏文件、资源目录、存档和 Mod 配置无需转换。

[精简工具](../tools/perf/lean_engine.py)只跳过自定义节 `name`、`producers` 和 `.debug_*`。标准节连同原始长度编码逐字节复制，保留其余自定义节。主模块从 128,216,072 B 减到 119,261,682 B，少 8,954,390 B。此选项只针对传输，不依赖下文的 Binaryen 实验。

## 分块复用

[本机加载记录](../reports/tes4-1.0.228-cb6aa2fb/opt-driver-builds-local.json)使用 `ec00c32b8cf3` 作为已缓存版本，沿用 `d8300c31d256` 的分块边界。按 balanced 档每秒 2 MiB，最大数据段 128 KiB。以下字节数含引擎目录，不含游戏资源、脚本和 HTTP 头。没有连接 R2 或 VPS。

| 主模块 | 冷加载 B | 升级复用 | 升级 B | 缓存完整后 B |
| --- | ---: | ---: | ---: | ---: |
| 原扫描版 | 17,606,413 | — | — | 20,051 |
| 仅重编码 | 17,579,873 | 118 / 124 | 1,178,187 | 19,759 |
| 控制流优化 | 17,578,838 | 118 / 124 | 1,177,152 | 19,759 |
| 精简版 | 16,213,442 | 115 / 116 | 294,749 | 18,455 |

精简版首次下载减少 1,392,971 B（7.91%）。从扫描版升级只发 5 个请求，其中 3 个是数据范围请求。若重新按固定长度切分，升级估算要下载 15,357,947 B。完全命中后无需读取数据范围。冷加载时，任意 100 ms / 1 s 内请求峰值为 326,235 / 2,134,155 B。调度器允许短时突发。数字来自本机加载器，未测跨区网络延迟和游戏资源并发。

## 函数级试验

[构建工具](../tools/perf/opt_driver.py)在固定的 421,000 个函数中选择 1,477 个驱动、热区和辅助函数。未选函数在中间文件中暂用占位体，最终从原版逐个恢复。仅使用函数内变换，核对每个索引的唯一名称、类型和模块接口，最后由 Node 编译验证。未开启浮点放宽或忽略陷阱的优化。原始选中函数体合计 4,132,210 B。

| 参数 | 改变的函数 | 所选函数体 B | 整体 B |
| --- | ---: | ---: | ---: |
| `encode` | 1,418 | 4,046,991 | 128,097,993 |
| `stack` | 1,418 | 4,046,991 | 128,097,993 |
| `locals` | 1,449 | 4,040,352 | 128,091,351 |
| `cse` | 1,449 | 4,040,356 | 128,091,355 |
| `flow` | 1,466 | 3,969,381 | 128,020,376 |

`stack` 与 `encode` 产物逐字节相同。其余四种独立产物与精简版均对照原扫描版。每个产物通过 [100,360 项入口差分](../tools/perf/driver_entries.mjs)，含 622 项相同陷阱，排除 49 个无界 REP 入口。另通过 [18,681 项补充差分](../tools/perf/optimized_entries.mjs)，覆盖 3,131 个额外冷入口，含 140 项相同陷阱及恢复检查。最终比较完整 1 GiB 客体内存。测试不能证明任意输入等价。只选仅重编码、控制流优化和精简版做独立浏览器复测。

## 1080p 室外转镜

同一外景存档、原画质、锁缓存、合并提交、异步音乐。每个引擎单独启动 Chrome，在读档后记录两个相邻 30 秒窗口。[记录器](../tools/perf/opt_soak.py)以微秒向上取整记录每次 Present 间隔，核对绘制次数、等待和让出。全程包含长帧，稳态列仅剔除每窗前 32 帧。按总帧数除以总时间算 FPS，分位数和最慢 1% 在合并后的全部间隔上计算。

| 记录 | 帧数 | FPS | 稳态 FPS | 均值 ms | P95 ms | P99 ms | 最慢 1% FPS | 超 50 ms | 最长 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| [baseline](../reports/tes4-1.0.228-cb6aa2fb/opt-baseline-1920x1080-ec00c32b8cf3-local.json) | 2,078 | 34.62 | 34.68 | 28.89 | 31.10 | 41.90 | 18.55 | 10 | 79.60 |
| [encode](../reports/tes4-1.0.228-cb6aa2fb/opt-encode-1920x1080-016a63685398-local.json) | 2,086 | 34.74 | 34.85 | 28.79 | 32.50 | 41.50 | 18.31 | 10 | 96.00 |
| [flow](../reports/tes4-1.0.228-cb6aa2fb/opt-flow-1920x1080-bfd347ac95b8-local.json) | 1,862 | 31.01 | 31.03 | 32.25 | 36.30 | 46.50 | 15.48 | 18 | 90.10 |
| [lean](../reports/tes4-1.0.228-cb6aa2fb/opt-lean-1920x1080-6c0132724c77-local.json) | 2,031 | 33.82 | 33.96 | 29.57 | 33.10 | 41.50 | 17.81 | 11 | 80.30 |
| [lean-120s](../reports/tes4-1.0.228-cb6aa2fb/opt-lean-120s-1920x1080-6c0132724c77-local.json) | 4,130 | 34.40 | 34.48 | 29.07 | 31.70 | 40.40 | 16.78 | 15 | 334.50 |

[逐帧分析](../tools/perf/opt_residual.py)将每帧显式等待和主动让出从实测间隔中扣除。剩余时间包括客体执行、宿主、调度等，无法据此单独归因 CPU 或推算拆分 Worker 的收益。超预算按每帧精确的 1/60 秒比较。资源字节是观测阶段交付给游戏的页，与启动时的引擎下载分开统计。

| 记录 | 音乐最小提前 ms | 欠载 | 资源页 B | 等待合计 ms | 让出合计 ms | 剩余仍超预算帧 | 扣除后 FPS | 平均仍差 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| baseline | 2,683 | 0 | 9,919,259 | 323.8 | 289.4 | 2,078 | 34.97 | 11.93 |
| encode | 2,682 | 0 | 10,158,080 | 322.5 | 338.9 | 2,086 | 35.12 | 11.80 |
| flow | 2,700 | 0 | 9,175,040 | 315.5 | 347.4 | 1,862 | 31.36 | 15.22 |
| lean | 2,700 | 0 | 9,240,576 | 316.3 | 302.1 | 2,031 | 34.17 | 12.60 |
| lean-120s | 2,678 | 0 | 14,745,600 | 417.6 | 668.7 | 4,130 | 34.71 | 12.14 |

四种构建各跑一轮 60 秒。另对精简版独立跑一轮 120 秒，分成四个相邻窗口。启动和读档不计入转镜时间。各次使用 HeadlessChrome 159，逐个启动，进程间的波动和偶发长帧不能直接归因于 Wasm 变换。两种重编码候选均不进入试玩器，精简版保留可选。音频检查包括非零音乐样本和缓冲计数，未作全程听感验收。

原扫描版平均等待和让出合计仅约 0.30 ms/帧。即使全部消去，平均仍差 11.93 ms。应优先减少每帧常规计算，另查超过 50 ms 的尖峰。只测了固定室外转镜。尚未完成 [P1](plan/ReOblivion-static-recompilation-plan.md) 要求的各方案至少五次预热后有效 120 秒、跨场景和 Mod 回归。

精简版 120 秒复测的四窗依次为 33.68、33.97、35.21、34.74 FPS。第 3,463 帧为 334.5 ms，执行 856 次绘制，等待 0，主动让出 0.1 ms，未收到资源页。本轮没有记录当帧调用栈，原因未定。保留该帧参与最慢 1% 计算。下一步可对照[条件分支标志覆盖统计](state-access.md#条件分支上的标志覆盖)筛选影响普通帧的路径。

## 本地复现

需要仓库已有的 stack-single 构建、本地生成代码、相同工具链及浏览器测试存档。使用全新的输出目录，从项目根目录运行。选中一个候选后依次差分、检查缓存并单独计时。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-refscan-late/candidate --output build/fps-opt-lean/candidate
.venv/bin/python -B -m tools.perf.opt_driver --output build/fps-opt-encode/candidate --mode encode
.venv/bin/python -B -m tools.perf.opt_driver --output build/fps-opt-flow/candidate --mode flow

base=build/fps-refscan-late/candidate
trial=build/fps-opt-lean/candidate
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs "$base" "$trial"
node tools/perf/optimized_entries.mjs "$base" "$trial"
node tools/perf/engine_reuse.mjs "$base" "$trial" --stream --anchor build/fps-stack-single/candidate

.venv/bin/python -m tools.perf.opt_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-opt-lean/candidate --output build/opt-lean-local.json --sha256 6c0132724c772876eb13a3cfe9c3ada4232224fc0a366fca15063110ca7d23bc
# 独立四窗复测
.venv/bin/python -m tools.perf.opt_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-opt-lean/candidate --output build/opt-lean-120s-local.json --sha256 6c0132724c772876eb13a3cfe9c3ada4232224fc0a366fca15063110ca7d23bc --seconds 120
.venv/bin/python -B -m tools.perf.opt_residual build/opt-lean-local.json build/opt-lean-120s-local.json
.venv/bin/python -B -m unittest tests.test_opt_residual tests.test_opt_driver tests.test_lean_engine tests.test_opt_soak tests.test_opt_records
```

如要对照其他引擎，同时替换构建目录、输出路径和 SHA-256。基线使用原扫描构建。构建摘要和 Binaryen 参数可在分块记录的 `builds` 中核对。
