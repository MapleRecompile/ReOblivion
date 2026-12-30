# 六项组合的本机试玩与帧耗验证

## 启动

按[本机交互试玩](development.md#本机交互试玩)准备 1.0.228 个人镜像、构建与工具链。仓库根目录执行如下命令。启动器在临时目录内生成组合版、检查完整构建和驱动、裁剪后核对精简版，再提供本机服务。退出时清理该目录。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --combined --lean-engine --short-distance --budget balanced
```

- `--short-distance` 关闭高草、水面反射、远景建筑和树木，并限制物体淡出距离。去掉它可恢复原画质。下文结果仅对应短视距。
- 将 `--combined` 换成 `--cold-spike` 恢复对照引擎。不要叠加位图单项或其他实验引擎。使用 `--build` 复用时传入完整构建目录，保留 `--lean-engine` 由启动器校验并裁剪。
- 这是本地可选项。未修改游戏文件，也未向 R2 或 VPS 发布任何资源。

## 先验证语义，再计时

[组合生成器](../tools/perf/combined.py)先生成带冷入口和类型未命中优化的驱动，再加逐行类型扫描、固定位图查询、父状态查询、LOD 距离计算和匹配查询。首轮无法证明类型必定未命中时，原循环内仍可用逐行优化。六条路径分别检查自身适用条件，保留原译块回退。

[距离计算](../tools/perf/lod_math.inc)从 0x4990b4 的默认类型路径进入。检查内存界限、栈别名、观察状态、浮点栈、NaN 和余下块数。夹到下限需要多执行一块，预算不足时恢复状态并回退。保持中间单精度落栈、x87 物理槽和比较标志。[独立 Wasm 验证](../reports/tes4-1.0.228-cb6aa2fb/lod-math-checks-local.json)含 5,441 次检查。单线程微测两种分支分别从 73.9 降至 37.7 ns、87.0 降至 35.3 ns。不能按这个比例推算整帧收益。

[可切换版本](../reports/tes4-1.0.228-cb6aa2fb/combined-control-checks-local.json)与[无探针版本](../reports/tes4-1.0.228-cb6aa2fb/combined-release-checks-local.json)各通过 100,360 次热入口、18,681 次冷入口检查，覆盖 214 个分支和 128 次故障检查。每版另跑 63,159 次专项检查，比较寄存器、内存、预算和故障结果。前者允许按项开关，后者不依赖探针导出。

## 同一实例开关对照

[两窗各 30 秒](../reports/tes4-1.0.228-cb6aa2fb/combined-distance-60s-1920x1080-094375ba062c-local.json)，每窗丢弃开头 32 帧和末尾不完整组。A 全关，B 全开。组差为每组 A 平均帧耗减 B 平均帧耗。正值表示组合较快。

| 顺序 | B 更快的组 | 组差中位数 | 平均帧耗 A → B | P99 A → B |
| --- | ---: | ---: | ---: | ---: |
| ABBABAAB | 111 / 166 | 0.275 ms | 22.126 → 21.801 ms | 47.1 → 46.8 ms |
| BAABABBA | 93 / 158 | 0.2875 ms | 23.112 → 23.079 ms | 40.1 → 48.1 ms |

两个窗口每个 B 帧平均命中位图查询约 5,114 次，距离计算约 829 次，父状态约 454 次，逐行类型扫描约 150 次，匹配查询约 94 次，类型未命中约 1 至 3 次。第二窗 P99 增加了 8 ms，尚无稳定改善慢帧的证据。

## 当前试玩版 120 秒独立运行

[内联组合版实测](../reports/tes4-1.0.228-cb6aa2fb/combined-inline-distance-120s-1920x1080-7a071cbb656d-local.json)与历史对照通过进场与镜头可比性检查。平均 **50.15 FPS**，最差十秒 45.6 FPS。P95 为 23.4 ms，P99 为 32.6 ms。6,020 帧中有 6,012 帧超过 16.67 ms，四窗平均为 52.17、48.61、50.42、49.42 FPS。与初版组合的平均帧率接近，低于历史对照的 53.74 FPS。保留可选开关。

第 5,145 帧是唯一超过 100 ms 的帧，耗时 231.0 ms，绘制 375 次，锁缓存命中 246,350 次，文件等待为零，主动让出 0.4 ms，未收到资源页。全程 76 帧收到页面，共 14,155,776 B，其中音效 11,272,192 B，音乐 2,883,584 B。单帧最多 851,968 B。音乐最低缓冲 2,700 ms，欠载 0 次，未人工试听。

### 逐帧计算 60 Hz 超时

[分析器](../tools/perf/frame_budget.py)对每帧仅累计超过 1/60 秒的部分，先从当帧超时中扣除显式等待与主动让出，最多扣到零。再按原始帧耗是否超过 50 ms 划分余量。各项之和等于总超时，单位为毫秒。这个计算无法区分未计时的系统调度与 CPU 执行时间。

| 构建 | 总超时 | 等待和让出 | ≤50 ms 帧的剩余超时 | >50 ms 帧的剩余超时 |
| --- | ---: | ---: | ---: | ---: |
| 历史冷入口 | 12,546.3 | 1,240.5 | 10,810.0 | 495.8 |
| 初版组合 | 19,468.6 | 1,527.9 | 16,394.6 | 1,546.0 |
| 当前内联组合 | 19,701.1 | 1,361.9 | 17,344.3 | 994.9 |

当前版 88.04% 的超时来自 50 ms 以内帧的剩余部分。扣除全部等待和让出后平均仍需要 19.71 ms。下一步优先测普通帧的 CPU 和分派开销，同时单独追踪锁操作突增的触发条件。

```sh
.venv/bin/python -B -m tools.perf.frame_budget --excess reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json reports/tes4-1.0.228-cb6aa2fb/combined-distance-120s-1920x1080-637deb5e334e-local.json reports/tes4-1.0.228-cb6aa2fb/combined-inline-distance-120s-1920x1080-7a071cbb656d-local.json
```

## 初版组合 120 秒独立运行

[无探针精简版](../reports/tes4-1.0.228-cb6aa2fb/combined-distance-120s-1920x1080-637deb5e334e-local.json)通过[历史对照](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)的进场与镜头可比性检查。两次独立运行的机器负载可能不同，不能据此把差额完全归给某个优化。

| 1080p 短视距 | 平均 FPS | P95 | P99 | 最慢帧 |
| --- | ---: | ---: | ---: | ---: |
| 历史冷入口 | 53.74 | 20.2 ms | 27.2 ms | 239.6 ms |
| 六项组合 | 50.27 | 23.2 ms | 36.4 ms | 246.4 ms |

- 四个窗口平均为 49.59、49.77、51.25、50.47 FPS，最差连续十秒 44.9 FPS。6,034 帧里 6,027 帧超过 16.67 ms。平均文件等待 0.098 ms、让出 0.155 ms。即使直接扣除两者，平均仍有 19.64 ms，距 60 FPS 差约 2.97 ms。
- 五帧超过 100 ms。第 2,691 帧收到 64 KiB 音乐页，主动让出 96.7 ms，不能把整段延迟都归因于下载。最慢的第 5,129 帧绘制 371 次，锁缓存命中 259,658 次，前台等待为零，主动让出 0.3 ms，没收到资源页。接下来应分别检查普通帧的 CPU 热点和这一类锁操作突增。
- 运行窗口内有 76 帧收到资源页，音效 11,730,944 B、音乐 2,906,907 B，单帧最多 1 MiB。这里按 Worker 收到页面的帧归组，无法直接得出公网带宽峰值。音乐最低缓冲 2,700 ms，欠载 0 次，未做听感验收。

## 引擎分块

[平衡档加载记录](../reports/tes4-1.0.228-cb6aa2fb/combined-stream-local.json)使用同一份栈合并版作为分块参考。初版组合的精简 Wasm 为 119,398,444 B，首次加载含索引 16,249,250 B，缓存完整时仅请求 18,307 B。每段至多 128 KiB，首次加载请求峰值为 330,727 B / 100 ms 和 2,152,114 B / 1 s。从精简冷入口升级只复用 7 / 115 块，请求 13,275,754 B。引擎与游戏资源分开统计。

### 保留函数编号后的更新

当前 `--combined` 使用 `--inline-helpers` 生成的版本。前一版把 `state_parent`、`lookup_match` 和 `fto_float` 编成了三个额外的独立函数。链接后许多没有改逻辑的函数引用也发生变化，导致大部分引擎块无法复用。现在只在组合驱动里把两个查询和 LOD 的四处转换内联，保留共享头文件及其他翻译单元。

用 `tools.perf.driver_sizes.inspect` 对照带名称的冷入口构建，函数总数从 421,081 回到 421,078，所选具名函数中与对照版字节不同的数量从 653 降至 19。该统计只涉及检查工具选中的函数。[内联版的专项、入口和故障校验](../reports/tes4-1.0.228-cb6aa2fb/combined-inline-checks-local.json)结果和前一版一致。

[实际加载器复测](../reports/tes4-1.0.228-cb6aa2fb/combined-inline-stream-local.json)使用同一个旧版缓存和分块参考。下表是引擎传输字节数，含索引。升级一列均从同一旧版出发。

| 目标引擎 | 冷启动 | 升级 | 复用块 | 完整缓存 |
| --- | ---: | ---: | ---: | ---: |
| 初版组合 | 16,249,250 | 13,275,754 | 7 / 115 | 18,307 |
| 内联组合 | 16,243,337 | 883,423 | 110 / 116 | 18,458 |

内联组合升级只请求 10 个数据段和两份元数据，比初版节省 93.35%。冷启动请求峰值为 337,645 B / 100 ms、2,152,114 B / 1 s，最大数据段 128 KiB。这是本机限速加载器的结果，不能代表远端缓存和公网抖动。

## 复现顺序

以下命令假定从空输出目录开始。已有同一版本的冷入口构建可以直接复用。先执行代码校验，再依次单独运行各次计时，避免并行构建影响帧耗。

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.lod_math --control --output build/fps-lod-math/candidate
node tools/perf/lod_math.mjs build/fps-cold-spike/candidate build/fps-lod-math/candidate --bench
.venv/bin/python -B -m tools.perf.combined --control --output build/fps-combined-control/candidate
.venv/bin/python -B -m tools.perf.combined --output build/fps-combined-release/candidate
.venv/bin/python -B -m tools.perf.combined --inline-helpers --output build/fps-combined-inline/candidate
for probe in lod_math state_parent type_scan type_miss bitmap_wrappers lookup_match; do
  node "tools/perf/$probe.mjs" build/fps-cold-spike/candidate build/fps-combined-control/candidate
  case "$probe" in
    bitmap_wrappers|lookup_match) mode=() ;;
    *) mode=(--release) ;;
  esac
  for candidate in build/fps-combined-release/candidate build/fps-combined-inline/candidate; do
    node "tools/perf/$probe.mjs" "${mode[@]}" build/fps-cold-spike/candidate "$candidate"
  done
done
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-combined-release/candidate --output build/fps-combined-lean/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-combined-inline/candidate --output build/fps-combined-inline-lean/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --lock-cache --merge-passes --async-music --combined --lean-engine --short-distance --build build/fps-combined-inline/candidate
.venv/bin/python -B -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-combined-control/candidate --output build/comapp-local.json --sha256 094375ba062cb8b5bfa12d5c67072ad7f6c4b75f49a8a0915da8f49bb2ba4b90 --mode combined --short-distance
.venv/bin/python -B -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-combined-lean/candidate --output build/lean6app-local.json --sha256 637deb5e334edc0b1854c7fcb7857a7525c4dfb54d0a9d9a7f899d7dbb6f0c7e --seconds 120 --preset distance
.venv/bin/python -B -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-combined-inline-lean/candidate --output build/stabApp-local.json --sha256 7a071cbb656db39a6c135d8e68bd4eced77abda46513c26f823326f2bbfe839c --seconds 120 --preset distance
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-cold-spike/candidate --output build/fps-compare-lean/candidate
node tools/perf/engine_reuse.mjs build/fps-compare-lean/candidate build/fps-combined-lean/candidate --stream --anchor build/fps-stack-single/candidate
node tools/perf/engine_reuse.mjs build/fps-compare-lean/candidate build/fps-combined-inline-lean/candidate --stream --anchor build/fps-stack-single/candidate
.venv/bin/python -B -m unittest tests.test_engine_combination tests.test_lod_math tests.test_locked_pair
node --test tests/perf/reference_build.test.mjs
```

## 固定浏览器脚本的两次户外复测

沿用同一份门口存档、插件列表、1080p 和短视距。开启简化灯光、后台寻路、音乐补页后恢复优先级、合并渲染通道及四槽锁缓存。先跑内联组合，再跑冷入口版本。第一次启动前冻结两轮的 JavaScript 路由字节，另行计算路径和脚本内容的组合摘要。两轮均无额外角色探针，保留整个 120 秒的转镜间隔。局部资源逐页读取，未开启三页并发或网络限速。此组数据不能单独归因到某次 JS 修改。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.outdoor_engine \
  --engine inline \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --build build/fps-combined-inline-lean/candidate \
  --output build/inline-outdoor.json \
  --second-build build/fps-compare-lean/candidate \
  --second-output build/cold-outdoor.json
.venv/bin/python -B -m unittest tests.test_outdoor_engine
```

| 引擎 | 帧间隔数 | FPS | 最慢 10 秒 FPS | P99 毫秒 | 最慢 1% FPS | 最长毫秒 | 超过 50 毫秒 |
|---|---:|---:|---:|---:|---:|---:|---:|
| [内联组合](../reports/tes4-1.0.228-cb6aa2fb/outdoor-inline-120s-1920x1080-7a071cbb656d-local.json) | 6,910 | 57.57 | 53.50 | 28.601 | 23.96 | 147.300 | 14 |
| [冷入口](../reports/tes4-1.0.228-cb6aa2fb/outdoor-cold-120s-1920x1080-76eefdad55d6-local.json) | 6,632 | 55.25 | 50.40 | 30.601 | 22.54 | 149.301 | 16 |

两次起点一致，转镜检查点最大水平距离为 3.853，朝向一致。内联组合在这对顺序测量中平均少 0.729 ms/帧，P99 少 2 ms，最慢 10 秒多 3.1 FPS。两次均未通过稳定性四项要求。本轮未反转运行顺序，两次收到的资源量也有差异，不能排除预热、背景负载与场景变化。保留原默认选择。

两版音乐最低提前量分别为 2,700 和 2,672 ms，均无音乐缓冲欠载。最长帧分别为第 5,934 和 5,736 帧，锁计数 115,952 和 115,807，显式等待均为 0。以每帧 1/60 秒为限，分别累加每个慢帧的超出部分，不扣快帧富余时间。内联组合共超出 7,135 ms，其中没有收到资源页、帧耗不超过 50 ms、再扣除等待和主动让出的部分占 5,173 ms（72.5%）。冷入口相应值为 7,925 / 10,067 ms（78.7%）。因此即使把大尖峰和补页解决，普通帧仍应优先优化。[复核脚本](../tools/perf/outdoor_engine.py)同时核对时序、相机、渲染和音频。

## 七项组合的本地试玩

把[五块几何变换](compose-transform.md)加入现有六项内联版。新增 `--combined-transform` 与 `--combined` 互斥，两者都保留原来的冷入口与回退。启动器核对整个 Wasm、驱动对象、末尾 prefix.cpp、精简前后配对和其他翻译对象。几何合并保留原控制字、方向、预算、栈和输入范围检查。默认构建不变。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music \
  --music-timer --combined-transform --lean-engine --short-distance --reduced-lighting \
  --background-pathing --budget balanced-audio
```

使用[本地三页入口](http://127.0.0.1:8937/#balanced-audio-engine-io3)。短视距和简化光照均影响画质，去掉相应参数即可恢复。服务器仅绑定回环地址。测试时可传入完整的 `--build build/fps-locks/seven-full` 来复用构建。精简版由启动器现场生成和核对，停止时清理。

### 组合回归

[执行报告](../reports/tes4-1.0.228-cb6aa2fb/combined-transform-checks-local.json)与延后链接扫描版对照 100,360 次热入口和 18,681 次冷入口，最终客体区一致。另覆盖 214 个分支和 128 次故障对照，含 64 次相同陷阱。六项专项共 63,159 次，与原冷入口版核对。精简后再与精简冷入口版比较 1,974 次几何变换，含完整 1 GiB 内存比较。未纳入未确认长度的 REP 入口。

[本机 HTTP 验收](../reports/tes4-1.0.228-cb6aa2fb/combined-transform-stream-local.json)通过实际试玩服务器提供压缩分块。本轮只请求引擎和三页音频，使用 Node 读取和实例化。缓存夹具模拟重启，未计入其他进场资源、脚本和 HTTP 头。

| 阶段 | 引擎与索引 B | 音频 B | 最大单段 B | 100 ms 请求峰值 B | 1 s 请求峰值 B |
|---|---:|---:|---:|---:|---:|
| 冷启动 | 16,253,139 | 196,608 | 131,072 | 262,144 | 2,065,539 |
| 暖缓存 | 18,307 | 0 | 0 | 18,307 | 18,307 |

精简后 119,402,751 B，编码后 16,234,832 B。暖缓存只取引擎索引。冷暖校验均通过，临时服务器和目录已释放。本轮未上传任何内容。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --late --output build/fps-locks/ref
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-locks/base
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-locks/base --output build/fps-locks/cold
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/fps-locks/seven-full
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-locks/seven-full --output build/fps-locks/seven
.venv/bin/python -B -m tools.perf.combined_transform_check --reference build/fps-locks/ref --cold build/fps-locks/base --lean-cold build/fps-locks/cold --trial build/fps-locks/seven-full --lean-trial build/fps-locks/seven --output build/combined-transform-checks.json
.venv/bin/python -B -m tools.perf.check_compact_sidecar --build build/fps-locks/seven-full --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --check-stream
```

### 七项组合 1080p 独立转镜

[完整记录](../reports/tes4-1.0.228-cb6aa2fb/outdoor-combined-transform-timer-io3-120s-1920x1080-16ad377fe41f-local.json)使用七项精简构建，带[短批次 WebGPU 资源记录](gpu-short-batches.md)，开启短视距、简化光照、后台寻路、异步音乐、计时唤醒和三页限速。Chrome 启动至转镜前请求 214,778,433 B 资源，转镜再请求 14,416,876 B，其中音效 11,534,336 B，音乐 2,882,540 B。此项统计来自测试用资源读取器，Wasm 由独立本地路由提供，不能把这次传输和上一项 HTTP 验收合并为同一次启动。

| 时间窗口 | 前 30 秒 | 30–60 秒 | 60–90 秒 | 90–120 秒 |
|---|---:|---:|---:|---:|
| 帧数 | 1,474 | 1,527 | 1,512 | 1,515 |
| FPS | 49.08 | 50.91 | 50.41 | 50.47 |
| 显式等待 ms | 1,146.6 | 582.1 | 835.9 | 505.9 |

全程 6,028 帧，平均 50.22 FPS，最差十秒 47.1 FPS，P99 为 38.3 ms，最慢 1% 为 9.69 FPS。四项均未通过。每帧扣掉等待与主动让出后仍为 19.145 ms，离 60 FPS 差 2.478 ms。未收页且原始帧间隔不超过 50 ms 的帧，扣除暂停后仍贡献 13.96 秒超额时间，占全部 19.77 秒的 70.6%。独立启动时负载和资源需求有波动，不能将其与五块变换单项的帧率差解释为净收益。

- 第 1,725 帧 293.0 ms，显式等待 259.6 ms，收到 768 KiB 音效。全程请求峰值 256 KiB/100 ms 和 2 MiB/s，到达峰值 448 KiB/100 ms 和 2.0625 MiB/s。
- 第 5,192 帧结束于 102.643 秒，53,728 次缓存锁进出，耗时 149.1 ms，未收页，无显式等待，主动让出 0.4 ms。
- 音乐余量最低 2,687 ms，欠载为零。85 次音乐让出有 6 次超过 20 ms，均有优先级提升，只有 3 次所在帧同时收到音乐页。第 5,954 帧让出 239.4 ms，其中 239.3 ms 为音乐调度，收到一页音乐。时间重叠不足以确定耗时属于读取、回调还是任务排队。这次没有线程时钟或人工听感记录。

```sh
.venv/bin/python -B -m tools.perf.outdoor_io --engine combined-transform --music-timer \
  --chrome "$CHROME" --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --build build/fps-locks/seven --output build/seven-outdoor.json
```
