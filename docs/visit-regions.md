# 按入口访问频率扩展室外热区

之前的 [723 区构建](walk-chrome.md#更新译块后的双向实绘对照)按区内静态边选址。单块返回、动态目的地较多的块及跨区调用也会频繁进入冷区。新试验把同一源 PC 发往不同目的地的样本相加。只在第一半样本命中至少两次且位于现有路由页范围内时加入该 PC。保留所有原热块。完整地址匹配、客体指令、预算、故障、单步路径和冷区回退规则沿用现有构建器。源映射、基线驱动与热区文件摘要不符就拒绝扩展。

[选址记录](../reports/tes4-1.0.228-cb6aa2fb/walk-visits.json)由 `be6dc3f5` 读取同一闸门快存，跳过室外首个步行间隔，43 个间隔共 30,551 次绘制。退役块采样周期为 128，总共 732,696 个样本，按执行次序均分。添加 3,990 个入口，合计 9,042 个入口、1,439 个区。前半段命中 29,226 / 33,190 个原冷区样本，后半段命中 26,662 / 33,608 个，约 79.3%。覆盖率不等于可消除的分派时间。

独立候选 `ad8d5668` 为 128,036,627 字节，比原 723 区构建多 1,926,910 字节。384 个对象只有 driver.cpp 与 regions.cpp 的摘要改变。用 603 个安全寄存器入口、四种寄存器初值比对，2,412 个单步和 349 个双步通过。其中 1,864 个单步需要宽索引。另通过 112 项实际 Wasm 启动后回归。双步仅检查同区内可以安全继续执行的后继。

## 复现

在已有 723 区源码与构建的本机运行。选址可复用报告。独立复采样可将输出写到临时目录，再替换 `selection` 变量。重采样受每次运行路线和执行时序影响。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
export key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
work=$(mktemp -d)
selection=reports/tes4-1.0.228-cb6aa2fb/walk-visits.json
# .venv/bin/python -m tools.perf.visit_regions build/fps-wide/source build/fps-wide/candidate \
#   --from-wasm "$key" --minimum 2 --output "$work/visits.json"
.venv/bin/python -m tools.perf.steady_regions --source build/fps-wide/source \
  --expand "$selection" --output "$work/source"
JOBS=1 .venv/bin/python -m tools.build_client --source "$work/source" \
  --output "$work/candidate" --cache build/obj-cache
node tools/perf/steady_wide.mjs build/fps-wide/candidate "$work/candidate" "$work/source" "$selection"
node tests/post_window.mjs "$work/candidate"
```

## 在同一浏览器进程和游戏状态中交替执行

以下命令沿用上面的路径、环境和同一份存档。参数 `--paired-soak` 隐含 `--poll-soak`，只接受本地配对构建，普通试玩服务仍拒绝带额外对象的试验模块。

```sh
.venv/bin/python -m tools.perf.paired_walk build --prefix build/fps-wide/source \
  --steady "$work/source" --output "$work/pair" --cache build/obj-cache
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm "$key" --paired-soak --soak-seconds 90 --dispatch "$work/pair" --report
```

[A/B 原始记录](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-90-367509eae7f8-paired-poll-local.json)来自 `367509ea`。同一份 Wasm 包含 A（`run_prefix`，723 区）与 B（`run`，1,439 区）。Chrome 159 WebGPU 640×480。读取闸门快存后出门，重启 Chrome 并 Continue，再原地转向。只有转向窗口交替执行，之前的流程均使用 B。短步行 `timing` 不参与 A/B。普通按需游戏页，无额外限速，音频静音。

每个窗口按 ABBA 再 BAAB 的顺序轮替，在一次 Present 后切换下一间隔的入口，CPU、内存、调度器、设备和原版时间连续推进。每行数据依次为间隔微秒、驱动调用次数、可编程绘制次数、显式等待读取微秒及主动让出微秒。校验间隔数、总时长、读取和让出时间后，每个 30 秒窗口略过前 32 个间隔，仅比较剩余完整八帧组，避免首次编译和内存检查集中在某一侧。长帧照计。用 `tools.accept_exterior.pair_summary` 对报告 `reload.soak` 重新计算。

| 窗口 | 组数 | B 较快的组数 | A 均值 ms | B 均值 ms | A P95 ms | B P95 ms | 组内节约中位数 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| 0–30 秒 | 89 | 83 | 41.538 | 38.267 | 50.2 | 45.0 | 3.025 |
| 30–60 秒 | 96 | 90 | 38.465 | 36.128 | 41.1 | 39.3 | 2.375 |
| 60–90 秒 | 89 | 85 | 41.805 | 38.271 | 51.5 | 45.4 | 2.875 |
| 合并 | 274 | 258 | 40.548 | 37.519 | 47.7 | 43.6 | 2.800 |

两侧各 1,096 个间隔。平均间隔下降 7.47%，P50 从 39.3 到 36.6 ms，各有两个间隔超过 100 ms。绘制次数为 796,480 和 796,166，驱动调用次数为 66,376,440 和 66,369,708。分别扣掉显式等待读取与主动让出的时间后，平均间隔为 40.050 和 37.174 ms。完整 90.074 秒含预热共 2,301 个间隔，全部超过 25 ms。两次启动的音乐欠载计数均为零。

该对照只衡量同一实例中复用相同设备、内存和缓存的交替负载。两个内核预热程度、代码布局和每帧负载仍有差异。配对模块不能交给试玩页，需在独立模块复核。

## 从当前基础源码单独构建

已具备 1.0.228 的 `generated/post`、`build/post` 和 emsdk 7.0.5 时，首次生成新构建只需运行以下命令。不要在已有目标目录上重复执行。

```sh
.venv/bin/python -m tools.perf.play_dispatch
```

脚本由基础源码合并室外前缀、稳定段、宽索引和访问频率四轮选址，直接生成最终 C++ 与 Wasm，无需本地快存、Chrome 或逐个编译中间版本。正常输出在 `build/fps-visits/candidate`。加 `--variant wide` 可仅生成 `build/fps-wide/candidate` 的 723 区版本。加 `--output` 可指定全新目录用于复核。构建保留本机对象缓存，自动清理临时源码。仅当基础 Wasm、候选对象差异及最终 Wasm 均通过[固定版本校验](../tools/perf/dispatch_builds.json)才移入目标目录。

本机复建 1,439 区版后，`objects.json` 和 `oblivion.wasm` 分别与逐级生成结果逐字节相同。723 区版对照了源码清单中的所有文件摘要，均与已测源码相同。此流程仅适用于已验证的版本。如果加入新译块，应重新核对选址与实际游戏路径、复测性能，再更新固定摘要。

## 独立构建持续验证

[1,439 区版实测](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-90-ad8d5668558d-poll-persistent-io3-local.json)使用 `ad8d5668`，与[上轮 723 区版](player-page-cache.md#试玩轮询下的-90-秒城外转向)使用相同的资源设置和 90 秒转镜脚本。开启独立读取 Worker、三页窗口、持久缓存和 2 MiB/s 的平衡档。Wasm 通过单独端点传输。实际复测在前述 `tools.accept_exterior` 命令中用 `--persistent-io3 --poll-soak` 替换 `--paired-soak`，并改用 `--dispatch build/fps-visits/candidate`。

| 时段 | 间隔数 | FPS | 段内最低 10 秒 FPS | P95 ms | 最长 ms | 超过 100 ms | 等待读取 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| 0–30 秒 | 768 | 25.54 | 23.8 | 43.3 | 474.7 | 12 | 2,670.8 |
| 30–60 秒 | 789 | 26.31 | 24.4 | 42.1 | 320.5 | 10 | 1,319.0 |
| 60–90 秒 | 835 | 27.85 | 26.9 | 40.2 | 189.8 | 5 | 521.0 |

总计 90.038 秒、2,392 个间隔，平均 26.57 FPS，37.64 ms/间隔。上一轮为 23.89 FPS，41.85 ms/间隔。两次独立运行还存在宿主优化、并发负载与调度差异，单项收益以上述交替实验为准。长帧仍在，超过 100 ms 的间隔 27 个，上次 26 个。本次所有间隔超过 25 ms，距离全程 60 FPS 仍远。读取等待和主动让出共 5,061.5 ms，直接扣掉两者仍约 35.53 ms/间隔。

首次出门的 44 个步行间隔为 16.90 FPS，期间并行运行了其他测试。自动存档为 737,194 字节。重启后 Continue 步行 25.20 FPS，之后的 90 秒转向期间没有并行构建或游戏回放。重启至测试结束共需 237,057,465 字节资源，持久缓存命中 3,343 页、218,969,529 字节（92.37%），实际请求 18,087,936 字节，滚动一秒峰值 1,048,576 字节。两轮静音音乐欠载计数均为零。

## 本机试玩和回退

`node tools/play.mjs` 读取已测的 `build/post` 清单，按以下顺序选择本机已有的构建。仅提升交互入口，不覆盖基础产物、导出或诊断设置。

1. 优先 `build/fps-stack-single/candidate` 的 [1,439 区栈合并版](stack-groups.md#独立版-webgpu-验证)。
2. 缺失或校验失败时尝试 `build/fps-pair-store-single/candidate` 的 [1,439 区点积与成对存储组合版](x87-pair-store.md#单入口构建与独立差分)。
3. 接着尝试 `build/fps-dot-single/candidate` 的 [1,439 区点积版](x87-shapes.md#独立构建)。
4. 如果缺失、未通过完整摘要或对象校验，尝试 `build/fps-visits/candidate` 的 1,439 区版。
5. 接着尝试 `build/fps-wide/candidate` 的 723 区版。
6. 其余情况下按原流程校验 `build/post`。基线有更新时直接走此路径。

可用 `REOBLIVION_PLAY_DISPATCH=build/fps-pair-store-single/candidate node tools/play.mjs` 切回原组合版，用 `REOBLIVION_PLAY_DISPATCH=build/fps-dot-single/candidate node tools/play.mjs` 切回点积版，用 `REOBLIVION_PLAY_DISPATCH=build/fps-wide/candidate node tools/play.mjs` 强制选择 723 区，或用 `REOBLIVION_PLAY_DISPATCH='' node tools/play.mjs` 切回基线。指定非空目录时严格校验且不替换用户所选版本。请重启进程切换，原端口可继续使用原存档。

以下两行保留 Zstd 1 级历史测量。当前引擎使用 [Zstd 8 级](play-engine.md#引擎压缩等级)。

| 构建 | 原始 Wasm 字节 | Zstd 包字节 | 两个索引字节 | 压缩合计字节 |
|---|---:|---:|---:|---:|
| 723 区 | 126,109,717 | 21,778,499 | 18,343 | 21,796,842 |
| 1,439 区 | 128,036,627 | 22,259,939 | 18,631 | 22,278,570 |

按 `playEngine` 的实际发布信息和包目录计算，压缩冷启动多传 481,728 字节，约 2.21%。不含脚本、解码器和游戏资源。另用 `node tools/accept_play_stream.mjs 18965` 验证平衡档原始 Wasm 和 32 个 64 KiB 页面合计下载 130,133,779 字节。页面用时 1.08 秒，Wasm 用时 65.40 秒，条件请求返回 304。接收端 100 ms 与 1 s 滚动峰值分别为 327,680 与 2,162,688 字节，后一项比 2 MiB 多一个 64 KiB 页。按发送节奏限速无法保证每一个接收窗口恰好等于预算。
