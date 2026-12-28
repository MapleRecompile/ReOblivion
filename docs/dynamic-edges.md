# 室外间接调用与返回目标

[原始计数](../reports/tes4-1.0.228-cb6aa2fb/dynamic-edges-1920x1080-d8300c31d256-local.json) 采自 stack-single d8300c31d256，1080p 转镜 60 秒，使用玩家批处理。两个窗口各跳过 1 个超过 80,000 次入口的尖峰帧，分别留下 380、375 帧和 1,532,906、1,562,957 个块样本，音乐欠载 0。插桩改变运行时成本，不能用这些帧计数推算正常 FPS。

在约每 512 块一次的随机预算结束后，用最后执行块和当前 PC 记录边。只保留 9,042 个热地址内的目标。0 汇总其余目的地，仍计入分母。每个来源按 5–20 秒窗口挑一个命中至少 32 次且占比不低于 80% 的热目标，平票时取较小地址。35–50 秒的窗口仅用于验证。表中占比的分母包含未选择的来源。

| 类型 | 来源数入选 | 训练命中 / 同类样本 | 留出命中 / 同类样本 | 留出覆盖 |
| --- | ---: | ---: | ---: | ---: |
| 间接 CALL | 216 | 95,020 / 116,087 | 93,708 / 115,809 | 80.92% |
| 间接 JMP | 12 | 2,067 / 5,380 | 2,042 / 5,477 | 37.28% |
| RET | 213 | 67,658 / 190,260 | 66,837 / 189,074 | 35.35% |

先试间接 CALL。返回点用调用指令的真实后继和运行中的返回地址双重核对，避免把同一 RET 固定到一个调用方。以下命令要求工作区已有原始游戏镜像、关卡测试缓存和 stack-single 构建。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.dynamic_edges --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output build/dynamic-edges.json
```

## 59 处调用的配对构建

将训练命中门槛提高到 256，保留跨区、有同区热后继并能沿热分支走到 RET 的调用。遇到嵌套调用停止遍历。允许被调函数的第一块直接分支到另一个区，要求所有候选后继均在该区。这覆盖 0x6d817d → 0x6e03f0 → {0x6e0403, 0x6e0446}，真实返回点为 0x6d8197。59 个位置共预测命中 72,283 / 71,614 次（训练 / 留出）。这只统计去程，回程和整体耗时需另测。

生成器保留真实查表、压栈和目标校验。若观察开启、预算不足、出现故障或目标不符，交还原分派。实际进入每个新区域前都扣预算并发布最后入口，只有从已知 RET 到达原后继才局部续跑。

```sh
set -o pipefail
.venv/bin/python -m unittest tests.test_dynamic_edges tests.test_virtual_calls tests.test_zone_calls
.venv/bin/python -m tools.perf.virtual_calls --output build/fps-virtual/pair
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-virtual/pair
node tools/perf/virtual_entries.mjs build/fps-stack-single/candidate build/fps-virtual/pair
```

配对构建 1765d91a0f19 对照独立基线。8,993 个有界热入口各 8 种输入，71,646 次预算耗尽、270 次相同陷阱、28 次其他相同停点。排除 49 个不定长入口。另在 0x6d8117 和 0x6d817d 处构造虚表，逐步增加预算，对照分支、目标未命中、监视、脏区和越界。30 次一致，含 3 次相同陷阱。该定向检查只覆盖两个调用点，核对 CPU、测试内存、脏区、停点与异常，未比较全部客体内存。

## 与 70 处静态调用合并

`--with-compact` 合并两份互不重叠的调用点清单，在 58 个来源区内生成 129 个入口检查。9 个同时作为目标的来源区使用原始的内联副本，防止间接递归。两份清单分别来源于不同采样，静态部分是来源计数，间接部分是命中计数，不能用相加后的数值估计总命中率或 FPS。

```sh
set -o pipefail
.venv/bin/python -m tools.perf.virtual_calls --output build/fps-mix/pair --with-compact
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-mix/pair
.venv/bin/python -m tools.perf.call_entries --compact | node tools/perf/call_entries.mjs build/fps-stack-single/candidate build/fps-mix/pair
node tools/perf/virtual_entries.mjs build/fps-stack-single/candidate build/fps-mix/pair
```

配对构建 7a0b3f5bd06d 为 128,542,811 字节，含两种执行路径。71,944 次有界单块、2,284 次直接路径和 30 次虚表定向差分均一致。直接调用覆盖 70 处，有 61 处采到了匹配返回后的后继执行。

## 59 处间接调用独立对照

[实测报告](../reports/tes4-1.0.228-cb6aa2fb/quick-virtual-60-1920x1080-1765d91a0f19-batch-local.json) 使用 1765d91a0f19，`quick_soak --batch --alternate --soak 60`，1920×1080。A 为新内核，B 为原栈合并内核。各窗口舍弃前 32 个间隔及末尾不完整的八帧组。差值为组内均值 A−B 的中位数。扣除显式等待和让出后的差值仍包含抢占时间。

| 顺序 | 完整组 | A−B (ms) | 扣除后 (ms) | P50 A / B | P95 A / B | P99 A / B | 绘制 A / B |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 99 | −1.150 | −1.175 | 35.1 / 36.1 | 39.4 / 41.4 | 46.9 / 58.0 | 330567 / 330578 |
| BAABABBA | 96 | −1.200 | −1.150 | 35.8 / 36.8 | 41.7 / 43.5 | 52.6 / 54.1 | 323027 / 323022 |

两个顺序均改善，但同一次启动共享缓存和预热状态。包含所有间隔的混合计时共 1,633 帧、27.19 FPS，24 帧超过 50 ms，两帧超过 100 ms，最长 103.5 ms，音乐欠载 0。所有间隔仍超过 16.67 ms。此处未包含 70 个静态调用点。

## 单入口构建与分块

在合并版命令后加 `--single` 生成 53337ca4dae0，128,240,778 字节，三组差分 71,944 + 2,284 + 30 均一致。[分块升级验证](../reports/tes4-1.0.228-cb6aa2fb/engine-upgrade-d8300c31d256-53337ca4dae0-local.json) 对照 d8300c31d256，固定分块无复用，沿用旧边界也只复用 6 / 124 块，需下载 14,913,657 字节，冷启动 17,610,859 字节。加载器使用本地响应、模拟 OPFS 和真实解码及编译，另有 60,900 字节引导。本节不含游戏数据、网络请求头和远端部署。

归一化区名后发现原模块 420,998 个具名函数，合并版 420,999 个，额外的 `shr32_f` 导致大量后续调用编号随之变化。单看未压缩大小差异会漏掉这类升级回退。

### 恢复跨版本复用

仅对合并版 driver.cpp 中既有的 `shr32_f` 赋值表达式使用 Clang 语句级强制内联。其他文件、调用参数与求值次序保持原状。拒绝不能识别的移位调用形式。只在独立合并版使用，保留不强制内联的控制组。

```sh
set -o pipefail
.venv/bin/python -m tools.perf.virtual_calls --output build/fps-anchor/candidate --with-compact --single --anchor-indices
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-anchor/candidate
.venv/bin/python -m tools.perf.call_entries --compact | node tools/perf/call_entries.mjs build/fps-stack-single/candidate build/fps-anchor/candidate
node tools/perf/virtual_entries.mjs build/fps-stack-single/candidate build/fps-anchor/candidate
node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate build/fps-anchor/candidate --stream
```

[强制内联结果](../reports/tes4-1.0.228-cb6aa2fb/engine-upgrade-d8300c31d256-f7b15433fdf7-local.json) 为 f7b15433fdf7，共 128,240,605 字节，三组差分仍一致。具名函数同为 420,998 个，热区顺序仍有变化。沿旧边界可复用 117 / 125 块，含索引的更新量为 1,209,513 字节，较未修复版少 13,704,144 字节。冷启动为 17,610,159 字节，热启动索引为 19,906 字节。单次范围请求最多 131,072 字节。实测的是本地模拟，不包含真实 R2。

### 合并版帧率筛选

[129 处配对](../reports/tes4-1.0.228-cb6aa2fb/quick-mix-60-1920x1080-7a0b3f5bd06d-batch-local.json) 使用 7a0b3f5bd06d 和同样的 60 秒两序快测。两个顺序的 A−B 组内均值差的中位数均为 −1.00 ms，P95 分别由 40.7 降至 38.9、39.8 降至 38.4 ms。但 P99 分别由 52.3 升至 61.2、49.8 升至 53.0 ms。全部 1,647 个间隔混合为 27.42 FPS，最长 103.9 ms，音乐欠载 0。不能把两类调用的单项收益相加。保留实验构建，暂不替换默认入口。单入口强制内联版的升级测试不证明其独立帧率。

## 独立虚调用试玩版

仅保留 59 处虚调用，内联重叠区和移位表达式。该选项替代紧凑版的 70 处静态调用。两种模式均可用 `--sidecar`，游戏本体、脚本集合和分块校验分别锁定。沿用同一端口时使用同一浏览器存档，试验后按 Ctrl+C 删除会话。移除 `--virtual` 即恢复先前的紧凑版。需要原有 stack-single 构建及 emsdk。

```sh
.venv/bin/python -m tools.perf.play_compact --virtual --sidecar
```

下列命令仅用于独立复验，先生成可复用构建。临时端口验证会读取整个引擎摘要并对服务实际返回的脚本进行两组差分。指定的现有构建由调用方保留。

```sh
set -eo pipefail
.venv/bin/python -m tools.perf.virtual_calls --output build/fps-virtual-player/candidate --single --anchor-indices
node tools/perf/virtual_entries.mjs build/fps-stack-single/candidate build/fps-virtual-player/candidate
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-virtual-player/candidate
.venv/bin/python -m tools.perf.zone_hop_edges | node tools/perf/zone_hop_edges.mjs build/fps-stack-single/candidate build/fps-virtual-player/candidate
node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate build/fps-virtual-player/candidate --stream
.venv/bin/python -m tools.perf.check_compact_sidecar --virtual --build build/fps-virtual-player/candidate
```

a7ac99989bec 为 128,211,972 字节。71,944 次单块、13,728 次双块和 30 次虚表定向对照一致，双块覆盖 1,598 / 1,776 条已有静态边，虚表定向仍只覆盖两个调用点。实际回环服务的两项脚本差分通过，关闭后无遗留监听或会话目录。[本地升级验证](../reports/tes4-1.0.228-cb6aa2fb/engine-upgrade-d8300c31d256-a7ac99989bec-local.json) 以原栈合并版为旧缓存，复用 117 / 125 块，升级请求 1,203,743 字节，冷启动 17,604,389 字节，热启动 19,904 字节，解码器另计 60,900 字节。

### 1080p 独立试玩计时

[计时脚本](../tools/perf/player_cpu.py)沿用单入口试玩构建、标量辅助 Wasm、分批轮询、测试专用室外存档和 WebGPU 画面校验。计时模式关闭 V8 采样，进入转镜前解除自动菜单路由。两次都在独立的 Chrome 159 临时配置中从菜单 Continue，转镜前耗时约 124 秒，计时各 60 秒。先运行虚调用版，再运行紧凑版。每行的两个 P95、P99 和 1% low 分别来自前后两个 30 秒窗口。统计含准备和读回开销。

| 引擎 | 间隔 | FPS | 均值 ms | P95 ms | P99 ms | 1% low FPS | 超 50 / 100 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| [虚调用版](../reports/tes4-1.0.228-cb6aa2fb/player-time-1920x1080-a7ac99989bec-local.json) | 1,677 | 27.93 | 35.80 | 38.4 / 41.5 | 46.4 / 52.2 | 15.69 / 14.75 | 16 / 0 |
| [紧凑版](../reports/tes4-1.0.228-cb6aa2fb/player-time-1920x1080-9064ff8f6455-local.json) | 1,605 | 26.73 | 37.41 | 44.8 / 49.1 | 61.3 / 79.1 | 14.19 / 10.47 | 61 / 3 |

虚调用版最长 93.5 ms，紧凑版最长 111.5 ms。均无间隔达到 16.67 ms。两次音乐各有 62 个数据包，欠载 0。游戏收到的页数据分别为 8,847,360 和 10,289,152 字节，不等于外网传输量。两次均值相差 1.61 ms，但仅各一次启动，第二次的长帧较集中，尚未控制启动次序、资源需求和系统负载。不能将差值全部归因于分派，保持默认版本。按[帧预算工具](../tools/perf/frame_budget.py)扣掉主动等待和让出后，虚调用版仍需 35.42 ms，超过 60 FPS 预算约 18.76 ms。

```sh
# 先按上节构建虚调用版；两次测量串行执行。
.venv/bin/python -m tools.perf.zone_calls --compact --inline-shared --output build/fps-reference/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.player_cpu --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --output build/virtual-time.json --virtual --timing --build build/fps-virtual-player/candidate
.venv/bin/python -m tools.perf.player_cpu --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --output build/compact-time.json --timing --build build/fps-reference/candidate
```

去掉 `--build` 时会在临时目录构建并在结束后清理。工具仍需[快测存档](quick-soak.md)、stack-single、原版镜像、Chrome 和 emsdk。
