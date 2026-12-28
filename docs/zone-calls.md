# 热区间直接调用与返回

[生成器](../tools/perf/zone_calls.py)基于 1.0.228 的栈合并版和[普通帧入口采样](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)。只处理跨 512 字节区的静态 CALL，返回地址必须是调用区内的热入口。由被调地址遍历该区内已知后继，最多八块，需要至少一处 RET，遇到嵌套调用则拒绝。排除早前有异常差异的 `0x723e00` 区。按首窗调用点计数选出 32 处，首窗 19,244 个源 PC 样本，留出窗 19,134 个，分别占所有样本的 1.28% 和 1.24%。源块命中不保证一次 CALL 和 RET 都能直接连通。

## 快速路径与回退

A 使用 `run_prefix`，B 仍用 `run`。调用方先执行原有压栈和跳转。剩余预算足够、没有故障、监视和脏区均关闭且实际 EIP 命中时，扣一块预算后进入内联的被调区。区内使用当前选中的译文，读取真实返回栈。若实际退役 PC 属于已核实的返回块，返回地址也正好匹配调用方续点，才扣减下一块预算并在本区继续。其他出口正常返回调度器。复制被调区时还没有插入任何跨区优化，避免生成递归链。

初版 `6ea7af73756b` 通过 71,944 组单块检查，但多块差分发现 4 个相同的陷阱现场差异。调用方 `0x7584a0`，预算 6，种子 1、3、5、7，返回后执行 `0x7584b5` 越界。客体 EIP 相同，试验版的 last 停在 `0x961137`。外层调度器在进入新块前就会记录目标地址，区内直接续接漏了这次更新。该版未进浏览器，已清理。

修正版 `58554b5a4586` 在调用和返回两处跨区入口显式写入 previous，使用 volatile 保证正常返回时可能被覆盖的写入在陷阱前仍然可见。配对模块 128,464,537 字节，客体基址、寄存器位置和内存大小均与默认构建一致。

## 验证

- [小型测试](../tests/test_zone_calls.py)覆盖 1,792 组预算、故障、监视开关、改写返回栈及旁路出口组合，额外核对被调入口及返回续点执行时已发布的地址。
- [单块差分](../tools/perf/arena_entries.mjs)覆盖 8,993 个有界热入口的 71,944 组输入，71,646 次预算耗尽、270 次相同陷阱和 28 次其他相同退出。49 个含不定次重复的入口不参加。
- [多块差分](../tools/perf/call_entries.mjs)在两份独立实例中从每个调用点用 8 组输入逐步增加预算，最长 10 块。只延伸到已知被调路径和第一个返回续点。[输入检查](../tools/perf/call_entries.py)按函数摘要核对 6 处重复指令均在块内设置 9 或 13 次。实际检查 934 项，256 次到达被调入口，178 次到达匹配的返回，174 次成功执行续点，4 次陷阱状态相同。覆盖 32 个调用点，其中 24 个至少一次成功执行续点。比较 CPU、PC、停止状态、最后块、12 KiB 测试区、零页和前置 64 字节的变化，没有遍历整个地址空间。

```sh
.venv/bin/python -m unittest tests.test_zone_calls
.venv/bin/python -m tools.perf.zone_calls --output build/fps-calls/corrected
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-calls/corrected
.venv/bin/python -m tools.perf.call_entries | node tools/perf/call_entries.mjs build/fps-stack-single/candidate build/fps-calls/corrected
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-calls/corrected --resolution 1920x1080 --report --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io
```

## 室外实绘结果

[配对数据](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-58554b5a4586-wakes-pages-paired-poll-local.json)来自 Chrome 159、本地镜像和 1920×1080 输出，包含[材质绑定描述符复用](gpu-material-entries.md)。两端共用同一套 JS。出门、自动存档、重启读档和步行通过，音乐以静音输出运行，两次启动均未记录欠载。加载期运行了测试，计时前结束。全段 60.049 秒，1,564 个间隔，混合 26.05 FPS。40 帧超过 50 ms，5 帧超过 100 ms，最长 126.3 ms。全部超过 16.67 ms。

每窗按 ABBABAAB 交替，每组四帧 A 的均值减去四帧 B 的均值。负值表示 A 更快。各窗不计前 32 帧和不足八帧的尾组。单位为 ms。

| 窗口 | 组数 | A / B 平均 | 组差中位数 | 减等待和让出后 | P95 A / B | P99 A / B |
|---|---:|---:|---:|---:|---:|---:|
| 前窗 | 92 | 38.028 / 38.975 | −0.638 | −0.775 | 42.1 / 43.0 | 54.2 / 71.5 |
| 后窗 | 94 | 37.622 / 38.059 | −0.350 | −0.425 | 40.5 / 43.1 | 75.7 / 53.0 |
| 合计 | 186 | 37.823 / 38.512 | −0.400 | −0.588 | 41.7 / 43.1 | 54.3 / 57.2 |

两侧各 744 帧，可编程绘制 A 619,371 次，B 619,376 次。扣除等待和让出后 A 在 134 组用时较少，B 在 49 组用时较少。后窗 A 的 P99 高出 22.7 ms。尚无反序与独立入口的实绘结果，暂保留原默认构建。

## 窗口开销

[测试端](../tests/host/exterior_soak.mjs)在保留完整计时的同时，用同一时钟记录每窗首个间隔和开始执行前的准备时间。读回和进度请求均计入准备时间。进度请求包含服务端 RSS 采样及请求往返。仅将每窗首个间隔单列，其余帧连续计算，不删除任何普通慢帧。首窗首间隔是启动时间到第一次 Present，次窗首间隔从上一窗最后一次 Present 起算。

| 窗口 | 首间隔 ms | 准备 ms | 其中读回 ms | 其中进度请求 ms | 其余间隔数 | 其余 FPS | 其余最长 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| 前窗 | 101.0 | 26.5 | 0.0 | 24.8 | 773 | 25.79 | 126.3 |
| 后窗 | 111.6 | 74.1 | 24.5 | 44.6 | 789 | 26.42 | 103.6 |

前窗首间隔减去准备时间仍有 74.5 ms。后窗对应值 37.5 ms。不能将验收开销直接当作游戏加载卡顿，也不能用它解释其他三个超过 100 ms 的间隔。

## 独立入口和升级带宽

两种模式均导出单个运行入口，未改变默认配置。第一种把被调区的副本直接内联到调用方。在 driver.cpp 中复用现有的栈特化与浮点辅助函数，逐字检查已有的同名热块译文。第二种保留跨区调用和返回续点检查，改为直接调用当前路由中的原区函数，避免复制被调区。这批 32 处的被调区与调用区恰好没有重叠。对被调区找不到唯一的有效函数名时拒绝构建。

```sh
.venv/bin/python -m tools.perf.zone_calls --single --output build/fps-calls/single
.venv/bin/python -m tools.perf.zone_calls --direct --output build/fps-calls/direct
set -eo pipefail
for dest in build/fps-calls/single build/fps-calls/direct; do
  .venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate "$dest"
  .venv/bin/python -m tools.perf.call_entries | node tools/perf/call_entries.mjs build/fps-stack-single/candidate "$dest"
  node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate "$dest"
done
node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate build/fps-calls/direct --stream
```

两个版本均通过 71,944 项单块和 934 项多块差分，寄存器和客体基址与默认版一致。直接调用版独立复建后的摘要相同。以下包含发布描述和索引，单位为字节。升级以完整的 d8300c31d256 旧缓存为前提，旧版采用固定分块。

| 方式 | 摘要前缀 | 原始 Wasm | 固定边界冷读 | 沿旧块边界冷读 | 旧块复用 | 有旧缓存升级 |
|---|---|---:|---:|---:|---:|---:|
| 内联副本 | 42f20263fb16 | 128,297,399 | 17,615,874 | 17,624,605 | 6 / 124 | 14,927,403 |
| 直接调用 | a6482269d257 | 128,201,233 | 17,594,401 | 17,601,571 | 117 / 125 | 1,200,925 |

内联副本在驱动中额外生成六个函数体，含两种 reob_x87_binary、fpush_st、fto_float、dot_product 和 shr8_f。后续调用编号变化，导致许多代码块不能命中旧缓存。在 23 个调用区上尝试编译器 flatten 属性得到相同 Wasm 摘要，因此未保留此选项。

[直接调用版的加载报告](../reports/tes4-1.0.228-cb6aa2fb/engine-upgrade-d8300c31d256-a6482269d257-local.json)在本地使用模拟 OPFS、平衡档调度器、真实 Zstd 和 Wasm 编译器验证。无缓存 192 次 Range，升级时传输 14 次 Range，复用 16,400,646 字节，升级请求量比新版本冷读低 93.18%。每次最多 131,072 字节。再次加载只取 19,905 字节索引，无引擎 Range。未计入解码器引导的 60,900 字节、实际网络开销和游戏资源。两版结果适用于这组构建，额外的函数和链接顺序都可能改变升级所需传输量。

## 独立直接调用版实绘

[Chrome 159 验收](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-a6482269d257-wakes-pages-poll-local.json)使用 a6482269d257、原生 1920×1080 和默认画质。本轮没有交替内核或开启 CPU 采样。出门、自动存档、重启、继续和步行通过。加载期间另有编译和回归测试，计时前已结束。音乐以静音输出运行，两次启动的缓冲欠载均为零。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-calls/direct --resolution 1920x1080 --report --restart --soak-seconds 60 --poll-soak --frame-io
.venv/bin/python -m tools.perf.long_frames reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-a6482269d257-wakes-pages-poll-local.json
```

| 窗口 | 间隔 | FPS | P95 ms | P99 ms | 最长 ms | >50 ms | 首帧内准备 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| 前窗 | 811 | 26.97 | 40.3 | 48.6 | 81.3 | 7 | 32.0 |
| 后窗 | 771 | 25.71 | 49.5 | 72.3 | 94.2 | 38 | 50.6 |

完整 60.057 秒有 1,582 个间隔，26.34 FPS，平均 37.96 ms，均超过 16.67 ms。没有超过 100 ms 的帧。单列两次窗口首帧后各窗为 27.00 和 25.76 FPS。显式等待合计 252.2 ms，主动让出 373.7 ms。扣除这两项后仍有 36 帧超过 50 ms，其中 34 帧没有资源页到达。该会话验证了独立版能实绘，不能用来推断相对独立默认版的净收益。它和上述配对版的被调区实现不同，无法直接套用配对帧差。实测后临时模块和对象清单均已清理。

## 按源区成本选取 70 个调用点

[选址工具](../tools/perf/call_coverage.py)先核对普通帧采样和栈合并版的哈希，再从 Wasm 名称节和代码段读取每个区的函数体字节数。仅用训练窗按区内所有合格调用点的采样次数除以字节数降序排列，按整区纳入，最多 112 KiB。这个预算只约束原函数体之和，额外检查和路由也要占用空间。

静态遍历在遇到嵌套调用时停止探索该分支，仍可从其他分支识别可达的 RET。保留原有预算和状态检查，只有运行时返回块和真实返回地址同时命中才能直连续点。两个源区也被其他调用点引用。所有快速调用都以原始路由中的符号为目标，避免试验代码自身再递归调用。缺少或重复的路由、引用试验符号都会使生成失败。

选中 33 个区共 70 处，训练窗 30,240 个源块样本，留出窗 29,877 个，占留出窗跨热区直接调用源样本的 37.3%。旧 32 处方案在同一留出窗有 19,134 个。覆盖数无法给出运行时续接成功率或节省的毫秒数。

```sh
.venv/bin/python -m unittest tests.test_zone_calls tests.test_call_coverage
.venv/bin/python -m tools.perf.call_coverage --list compact
.venv/bin/python -m tools.perf.zone_calls --compact-pair --output build/fps-calls/compact-pair
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-calls/compact-pair
.venv/bin/python -m tools.perf.call_entries --compact | node tools/perf/call_entries.mjs build/fps-stack-single/candidate build/fps-calls/compact-pair
```

配对模块 `f5ae00b5098e` 共 128,378,687 字节，客体基址、寄存器位置和内存大小与栈合并版相同。71,944 组单块差分通过，含 270 组相同陷阱和 28 组其他相同退出。两个入口方案都通过 2,284 组多块差分，560 次进入被调入口，400 次返回地址匹配，396 次成功执行续点，4 次相同陷阱。61 个调用点至少执行一次续点。另有 72 次在嵌套调用处停止延伸。探针最多执行 11 块，检查范围和前文的多块差分相同。

### 独立版的分块代价

```sh
.venv/bin/python -m tools.perf.zone_calls --compact --output build/fps-calls/compact
set -eo pipefail; .venv/bin/python -m tools.perf.call_entries --compact | node tools/perf/call_entries.mjs build/fps-stack-single/candidate build/fps-calls/compact
node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate build/fps-calls/compact
```

独立版 `f6b0defab4f3` 共 128,217,207 字节，也通过 71,944 组单块差分。冷读按固定边界为 17,607,980 字节，沿旧块边界为 17,610,821 字节。假定旧版缓存完整，沿旧块边界仍需 14,913,619 字节，仅复用 6 / 124 块。以上按本地压缩数据和索引计算。按区地址归一化 Wasm 函数名后，具名函数从 420,998 增至 421,000，正好在 `0x6c4400` 和 `0x701200` 各增加一份。两区同时作为调用方和被调方，独立版保留了两份原始区，后续大批函数编号发生变化。相比独立 32 处方案，这个版本的升级流量高约 13.7 MB。

## 32 处直接调用的正反序实绘

配对版 `9d4591e886c2` 共 128,368,066 字节。71,944 组单块和 934 组多块差分均通过。A 用原区符号直接调用，B 用栈合并版的分派。两轮均使用 Chrome 159、1920×1080、默认画质和相同的宿主 JS。每轮独立出门、自动存档、完全重启后继续并步行。加载阶段有其他测试与编译，采样阶段停止。音乐静音输出，两轮共四次启动的缓冲欠载均为零。

```sh
.venv/bin/python -m tools.perf.zone_calls --direct-pair --output build/fps-calls/direct-pair
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-calls/direct-pair --resolution 1920x1080 --report --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-calls/direct-pair --resolution 1920x1080 --report --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io --reverse-pair
```

每窗先去掉 32 个间隔，再取完整八帧组。组差按 A−B 计算，负数表示 A 快，余差再扣除显式等待和主动让出。单位 ms。两列尾部分位数来自对应侧所有入组间隔。

| 次序 | 组数 | A / B 均值 | 前 / 后窗组差中位 | 总组差中位 | 余差中位 | P95 A / B | P99 A / B |
|---|---:|---:|---:|---:|---:|---:|---:|
| [ABBABAAB](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-9d4591e886c2-wakes-pages-paired-poll-local.json) | 186 | 38.344 / 38.466 | +0.175 / −0.038 | +0.050 | +0.113 | 44.4 / 43.5 | 53.7 / 71.0 |
| [BAABABBA](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-9d4591e886c2-wakes-pages-reverse-paired-poll-local.json) | 177 | 40.393 / 40.278 | +0.025 / −0.025 | 0.000 | −0.100 | 48.6 / 47.8 | 71.6 / 60.6 |

计入所有间隔后，正序 60.056 秒有 1,560 帧，25.98 FPS，34 帧超过 50 ms，6 帧超过 100 ms，最长 153.7 ms。反序 60.074 秒有 1,486 帧，24.74 FPS，59 帧超过 50 ms，1 帧超过 100 ms，最长 106.3 ms。没有达到 16.67 ms 的帧。正序第 1,377 帧的 106.8 ms 中有 61.3 ms 显式等待，单次 ReadFile 达 59.3 ms。最长的 153.7 ms 那帧没有显式等待。

正序 A 少 7 次可编程绘制，反序多 14 次。组差中位数没有显示提速，均值和 P99 优劣随次序反转。保留栈合并版默认入口。

## 只内联两个重叠区

`--inline-shared` 保留全部 70 处选择。对于两侧都出现的区，直接把插入快速调用之前的原函数体内联到调用方，避免额外保留两个区函数。其余被调区仍用当前路由中的原始函数。这样即使调用关系形成环，生成器也不会无限递归。此处只测独立版，后面的普通直接调用配对结果不能用于推断这一版的帧率。

```sh
.venv/bin/python -m unittest tests.test_zone_calls && .venv/bin/python -m tools.perf.zone_calls --compact --inline-shared --output build/fps-calls/compact-shared
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-calls/compact-shared
set -eo pipefail; .venv/bin/python -m tools.perf.call_entries --compact | node tools/perf/call_entries.mjs build/fps-stack-single/candidate build/fps-calls/compact-shared
node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate build/fps-calls/compact-shared --stream
```

独立版 `9064ff8f6455` 共 128,212,467 字节。归一化区名之后的具名函数及各自数量与基线相同，共 420,998 个。通过相同的 71,944 组单块、2,284 组多块差分，包括 72 次嵌套停止。相比全部直接调用版，原始文件只缩小 4,740 字节，在已有完整旧版缓存时少传 13,710,048 字节。

[本地加载验证](../reports/tes4-1.0.228-cb6aa2fb/engine-upgrade-d8300c31d256-9064ff8f6455-local.json)沿用旧分块边界，以 d8300c31d256 缓存、模拟 OPFS、真实 Zstd 解码和 WebAssembly 编译器测试。含索引，另计解码器引导 60,900 字节。不包含游戏数据和实际网络协议开销。

| 场景 | 请求字节 | Range 次数 | 最大 Range 字节 |
|---|---:|---:|---:|
| 冷读 | 17,604,217 | 192 | 131,072 |
| 有旧版缓存 | 1,203,571 | 14 | 131,072 |
| 有同版缓存 | 19,906 | 0 | 0 |

升级时复用 117 / 125 个块，合计 16,400,646 字节。按同样边界，传输量比冷读低 93.16%。未改默认试玩构建或部署。

## 70 处跨区调用的实绘

[配对版](../tools/perf/zone_calls.py)使用普通紧凑直接调用 `f5ae00b5098e`，A 为直接调用，B 为原分派。两侧都使用[减少索引绘制重复解包](device-draw-entry.md)后的宿主。相同 1080p 默认画质和 60 秒室外转镜流程。所有帧用于 FPS 和长帧计数，组间差沿用 32 处对照的窗口切分，负数表示 A 更快。时间单位 ms。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-calls/compact-pair --resolution 1920x1080 --report --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-calls/compact-pair --resolution 1920x1080 --report --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io --reverse-pair
```

| 次序 | 组数 | A / B 均值 | 前 / 后窗组差中位 | 总组差中位 | 余差中位 | P95 A / B | P99 A / B |
|---|---:|---:|---:|---:|---:|---:|---:|
| [ABBABAAB](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-f5ae00b5098e-wakes-pages-paired-poll-local.json) | 177 | 40.321 / 40.556 | −0.388 / −0.425 | −0.400 | −0.400 | 47.5 / 47.1 | 63.5 / 63.2 |
| [BAABABBA](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-f5ae00b5098e-wakes-pages-reverse-paired-poll-local.json) | 186 | 38.128 / 38.736 | −0.625 / −0.775 | −0.725 | −0.650 | 41.4 / 43.4 | 60.1 / 63.4 |

| 次序 | 全部间隔数 | 时长 s | 混合 FPS | 超过 50 ms | 超过 100 ms | 最长 ms |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 1,480 | 60.045 | 24.65 | 59 | 6 | 166.6 |
| BAABABBA | 1,557 | 60.052 | 25.93 | 40 | 3 | 220.8 |

均通过出门、自动存档、重启继续及移动检查。加载期间另有编译和回归测试，采样前已结束。静音音乐四次启动均无欠载。四个窗口的组差中位数均为负，扣除等待和让出后 A 在 241 组较快，B 在 117 组较快，5 组持平。正序和反序的入组可编程绘制总量 A 分别多 22 和 23 次。

普通组有重复可见的改善，但正序 P95 和 P99 略长。反序第 1478 帧 A 用了 220.8 ms，显式等待为零，主动让出 5.4 ms。两轮都没有间隔达到 16.67 ms。混合 FPS 不能当成 A 单独运行的帧率。此处未测试只内联两个重叠区的独立版帧耗，保留默认入口。两种次序结束后已清理配对构建。
