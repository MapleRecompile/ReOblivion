# 合并相邻的写监视与脏区检查

[七项组合](combined.md)的 Wasm 在一次普通写入后检查监视长度和脏区数量。两个 32 位字段相邻，地址分别为 1,080,994,628 和 1,080,994,632。原实现分别读出两个值，做按位或，再判断结果是否为零。任意一位非零都会进入原有的慢路径。

## 改写边界

[私有生成器](../tools/perf/store_pair.py)只接受七项完整引擎的精确摘要。该模块没有外部导入，使用单线程私有内存，两个字段均在预分配范围内。对连续指令中的上述表达式，改为从较低地址执行一次对齐提示为四字节的 i64.load，再执行 i64.eqz。读入的八个字节全零时才返回真。只使用这一布尔结果。没有复制、缓存或省略任何后续监视和脏区处理。多线程共享内存或改变字段布局时须重新验证。

- 先从 run 递归检查已命名热区及其助手的直接调用，只在指令边界匹配完整的两个读取、按位或及判零指令。遇到未知指令即停止生成。不处理单独的 OR、包含第三个标记的表达式或未纳入扫描的冷单元。
- 全部已命名函数体中能找到 12,568 处对应的判零后分支字节序列。实际按调用关系和指令边界选中 12,185 处判零表达式。保留原指令和控制分支用作对照，另生成 1,124 份函数副本，包括需要改写调用目标的上层函数。副本中的函数体合计减少 121,850 B。包含两套路径的试验模块会变大。
- run 外层统一计数并选择对照或试验入口，均保留一次直接调用。只修改副本内的目标编号，重定位宽度保持五字节。保留原有停止、预算、写入先后、异常和 CPU 状态。开关默认关闭。

## 对照结果

[完整记录](../reports/tes4-1.0.228-cb6aa2fb/store-pair-entries-2d187f4bd9eb-local.json)含 100,360 组通用检查、88 组路由检查，最终 1 GiB 客体内存一致。排除原先未证明有界的 49 个 REP 入口。另有 [2,968 组写入专项](../tools/perf/store_pair_check.mjs)，含 2,636 组成对监视陷阱。覆盖 0x87eacd 的 72 个绝对写入和四个间接调用点，含栈边界、非对齐、重叠、只开监视、仅启用脏区、同时开启两个标记及关闭后恢复。未发现差异。

```sh
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/store-probe/seven-full
.venv/bin/python -B -m tools.perf.store_pair --base build/store-probe/seven-full --output build/store-probe/trial
node tools/perf/store_pair_check.mjs build/store-probe/seven-full build/store-probe/trial
.venv/bin/python -B -m unittest tests.test_store_pair tests.test_locked_pair tests.test_paired_clock
```

## 同实例与精简构建

较早的[全模块试验](watch-pair.md)在冷入口版上另行修改过热区和冷区。这里仅修改七项引擎中从 run 直接或间接调用的指定热区和助手。未将旧版的冷函数改写叠加进来。

[Chrome 1080p 交替开关](../reports/tes4-1.0.228-cb6aa2fb/store-pair-1920x1080-2d187f4bd9eb-local.json)使用短视距，每段 30 秒，略去开头 32 帧及末尾不完整的八帧组。每组 A、B 各四帧先取均值，再统计 A 减 B 的组间中位数，正数表示节省时间。

| 顺序 | 组数 | B 的 CPU 更快组数 | CPU 组差 ms | 帧耗组差 ms | 扣除暂停的组差 ms | 平均帧耗 A → B ms | P99 A → B ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 157 | 104 | 0.290 | 0.375 | 0.350 | 23.375 → 22.800 | 42.6 → 40.5 |
| BAABABBA | 156 | 102 | 0.384 | 0.425 | 0.438 | 23.299 → 23.343 | 41.5 → 50.0 |

音乐最低缓冲 2,700 ms，调度欠载为零。虽然两段组差都有改善，第二段平均值和 P99 上升，保留可选开关。这个测试中两组每一帧的线程 CPU 时间均超过 60 Hz 的帧预算。

[精简生成器](../tools/perf/store_release.py)从同一七项完整构建直接改写这 12,185 个位置，不再复制函数、增加探针或改变调用目标。保留全部原导出和函数编号，移除名称和调试节。精简版由 119,402,751 B 减至 119,280,895 B，减少 121,856 B，含函数体长度编码变化。[独立对照](../reports/tes4-1.0.228-cb6aa2fb/store-lean-entries-ae8bf5ca791f-local.json)对精简成品重测全部 100,360 组通用、88 组路由及 2,968 组写入样例。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.paired_clock --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --mode store-pair --build build/store-probe/trial --output build/store-pair.json
.venv/bin/python -B -m tools.perf.store_release --build build/store-probe/seven-full --output build/store-probe/release
node tools/perf/store_pair_check.mjs build/store-probe/seven-full build/store-probe/release --release
```

### 本地试玩

使用如下组合。去掉 `--store-pair` 恢复原七项精简版。传给 `--build` 的路径须指向七项完整引擎，省略该参数可让启动器自行生成。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --build build/store-probe/seven-full --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --budget balanced-audio
```

## 继承上一版的分块边界

[引擎打包器](../tools/engine_anchors.mjs)原来将两版都对齐到 stack-single。七项精简版前 107 块恰为固定 1 MiB，后续有一段 160,610 B 的短块。改写后，前 5 MiB 内的代码变短，后面的字节随之整体前移。仅以 stack-single 作为共同参照时，七项版的前 107 块几乎无法复用。

现在启动器对该选项传入已校验的七项完整引擎作为中间参照。服务端先沿用旧方式恢复中间版本的分块位置，再从这些位置取满 1 MiB 的块，在精简成品里逐字节寻找。短块占据原有位置并参与文件校验。额外的本地读取只在生成此版本的引擎包时进行。没有增加客户端前置请求，也无需在客户端保留父版本文件。新旧对象目录都独立描述完整引擎，缓存只按块摘要复用。其他选项继续使用原方式。

| 同一七项精简版缓存 | 复用块数 | 首次传输 B | 升级传输 B | 完整命中 B |
|---|---:|---:|---:|---:|
| [只参照 stack-single](../reports/tes4-1.0.228-cb6aa2fb/store-lean-stream-ae8bf5ca791f-local.json) | 7 / 115 | 16,254,163 | 13,280,667 | 18,308 |
| [继承中间版布局](../reports/tes4-1.0.228-cb6aa2fb/store-lean-parent-stream-ae8bf5ca791f-local.json) | 110 / 115 | 16,251,096 | 878,275 | 18,306 |

两份记录用同一旧版缓存初态和同一新版 Wasm 摘要。通过本地加载器、Zstd 解码、缓存、摘要检查和实例化。仅计算引擎对象及元数据，不含游戏资源。该 93.4% 的节省适用于本次升级。

```sh
.venv/bin/python -B -m tools.perf.lean_engine --build build/store-probe/seven-full --output build/store-probe/seven-lean
node tools/perf/engine_reuse.mjs build/store-probe/seven-lean build/store-probe/release --stream --anchor build/fps-stack-single/candidate
node tools/perf/engine_reuse.mjs build/store-probe/seven-lean build/store-probe/release --stream --anchor build/fps-stack-single/candidate --parent build/store-probe/seven-full
.venv/bin/python -B -m tools.perf.check_compact_sidecar --build build/store-probe/seven-full --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --check-stream
```

本地回环 HTTP 复核中，冷启动引擎传输 16,251,096 B，加上 3 个 64 KiB 资源页共 16,447,704 B。共发起 172 个范围请求，单次最大 128 KiB，滚动 100 ms / 1 s 请求峰值为 262,144 / 2,065,539 B。热启动只请求 18,306 B 元数据，没有范围请求。检查器已回收临时目录。这里仅检查引擎与三个资源样本页，完整室外加载另计。

## 1080p 无探针室外 120 秒

[完整回放](../reports/tes4-1.0.228-cb6aa2fb/outdoor-store-pair-io3-120s-1920x1080-ae8bf5ca791f-local.json)使用 1.0.228、Chrome、1920×1080、上述精简成品、短视距、降低光照和后台寻路。开启锁缓存、合并绘制、异步音乐和计时唤醒。引擎单独加载，游戏资源通过本机 HTTP 按三页窗口读取，使用 balanced-audio 限速。本次使用原始散页，未测压缩音效包及远端服务。

准备约 196.56 秒，随后四个约 30 秒窗口各有 1,663、1,563、1,450、1,480 帧，共 6,156 帧。与[上次独立启动](outdoor-tail.md)的 49.83 FPS 相比，场景状态、调度和宿主代码均可能变化，不能将两次差值归因于合并写监视。

| 指标 | 验收值 | 实测 |
|---|---:|---:|
| 平均 FPS | ≥59.4 | 51.29 |
| 最差连续十秒 FPS | ≥59 | 44.4 |
| P99 帧耗 ms | ≤18 | 35.5 |
| 最慢 1% FPS | ≥55 | 11.75 |

转镜前请求 214,712,897 B 游戏资源，转镜新增 14,062,028 B，含音效 11,141,120 B、音乐 2,920,908 B。滚动 100 ms / 1 s 请求峰值为 256 KiB / 2 MiB，到达峰值为 320 KiB / 2.0625 MiB。音乐最低缓冲 2,698 ms，调度欠载为零，未试听。

平均每帧 19.497 ms，扣除显式等待 0.419 ms 和主动让出 0.187 ms 后剩余 18.891 ms，距 60 Hz 仍差 2.225 ms。剩余时间包括系统调度。原始帧耗不超过 50 ms 且未收到资源页的帧，扣除暂停后贡献 12,743.552 ms 超额，占全部 17,600.503 ms 超额的 72.4%。优先减少[常规帧的分派和热区执行成本](outdoor-cpu.md)。

按[慢帧重排方法](outdoor-tail.md)扣除暂停后，最慢 62 帧中仅一帧收页，合计耗时 2,688.723 ms。第 306 帧总耗时 277.801 ms，等待 234.8 ms，收到 576 KiB 音效和 64 KiB 音乐。第 2,949 帧未收页，扣除主动让出后仍耗时 210 ms。第 5,307 帧有 54,096 次锁操作，耗时 152.9 ms，显式等待为零。后两帧的具体瓶颈仍需分开确认。

先按上文生成精简构建，并准备[相同的存档](combined.md)。使用未占用的输出路径。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.outdoor_io --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --engine store-pair --music-timer --build build/store-probe/release --output build/store-outdoor.json
.venv/bin/python -B -m unittest tests.test_frame_budget tests.test_outdoor_io
```
