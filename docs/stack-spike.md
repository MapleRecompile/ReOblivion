# 栈合并与长帧热区扩展

## 构建依赖

使用 1.0.228 的 `generated/post` 和 [1,439 区栈合并版](stack-groups.md#独立版-webgpu-验证) `d8300c31d256` 作为对照。沿用[长帧实验](spike-cpu.md)在 `d9d2d7b2943e` 采集的原始直方图，固定训练阈值为 8。测试回放不参与选址。

[生成器](../tools/perf/zone_stack_spike.py)核对直方图、训练构建、源码映射及栈合并版摘要。先恢复点积、成对存储及栈合并，再增加 559 个入口。总计 9,601 个入口和 1,486 个区，其中 47 个新区，30 个原区扩展。扩区重新生成区内跳转，原有 182 个入口中 157 个已在栈合并区内，逐字复用这些入口的原函数体。其余栈区维持原路由。新入口只用已翻译指令，不对其追加栈特化。

```sh
.venv/bin/python -m tools.perf.zone_stack_spike --output build/fps-stack-spike/pair --paired
.venv/bin/python -m tools.perf.zone_stack_spike --output build/fps-stack-spike-single/candidate
set -eo pipefail
for candidate in build/fps-stack-spike/pair build/fps-stack-spike-single/candidate; do
  .venv/bin/python -m tools.perf.spike_entries reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --stack --minimum 8 --two | node tools/perf/spike_entries.mjs build/fps-stack-single/candidate "$candidate" --branches
  .venv/bin/python -m tools.perf.stack_entries | node tools/perf/stack_entries.mjs build/fps-pair-store-single/candidate "$candidate"
done
candidate=build/fps-stack-spike-single/candidate
node tools/perf/zone_stack.mjs build/fps-stack-single/candidate "$candidate"
node tools/perf/zone_pair_store.mjs build/fps-dot-single/candidate "$candidate"
node tools/perf/zone_dot.mjs build/fps-visits/candidate "$candidate"
```

生成目录需要预先不存在。构建完成即清理临时源码。配对版 `9721e827e4df` 增加一个独立编译单元，`run` 继续使用原栈合并版，`run_prefix` 使用扩区版。单入口版 `af3623da9399` 只有 `driver.cpp` 对象相对栈合并版发生变化，保留 `run`。两个版本都不改基础快照。

## 正确性和带宽

- 两版各执行 5,928 组独立内存差分。559 个新增入口和 182 个原入口均通过八组单步测试，包含 `0x72f872` 的双向复制和四种对齐。比较退出原因、当前与上个 PC、CPU 和测试内存。
- 两块预算测试只选所有出口均可控、至少一端为新增入口的同区直接跳转。每次先单步核对目标，然后重放两块。两版各 130 个源块，原有 1,040 组输入覆盖 183 条边，另 31 组定向输入覆盖余下 31 条，总计 214/214，无异常或跳过。这只覆盖筛选后的直接跳转，不包含任意间接目标。
- 各对照成对存储版复核 1,628 个栈入口。13,024 组中 12,914 组正常耗尽预算，102 组触发相同异常，8 组其他退出。另 8 组 `0x723e00` 末次读取异常的 ESP 和现场一致。未将所有异常算作正常覆盖。
- 单入口版额外通过 720 组栈边界、13,602 组成对存储和 20,013 组点积差分。未启用写监视钩子。
- 使用 [playEngine](../tools/play_engine.mjs) 按当时 Zstd 1 级计算单入口版首次传输量。原始 Wasm 为 128,325,248 字节，压缩分块 22,263,476 字节，两份索引 18,632 字节，合计 22,282,108 字节。相对栈合并版增加 38,487 字节，约 0.17%。两个目录按压缩摘要和长度求交集，123 个引擎块中没有可跨这两个版本复用的块。38,487 字节是两版冷启动流量之差，升级时仍需下载新引擎。相同版本且缓存完整时只重取索引。未改变游戏资源分块、缓存和限速。

## 同场景交替执行

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.spike_trial --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-spike/pair --output build/stack-spike-normal.json
.venv/bin/python -m tools.perf.spike_trial --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-spike/pair --output build/stack-spike-reverse.json --reverse
```

在本机 Chrome 159 WebGPU、640×480、未模拟限速的原始 Wasm 和按需分页下，出门、自动存档、重启读档和移动后连续转镜 120 秒。A 为扩区版，B 为栈合并版。沿用[长帧对照方法](spike-cpu.md#交换顺序复测)。普通帧按八帧分组，排除每段前 32 帧、不足八帧的尾部和含混合帧的组。长帧只比较第 80,000 次驱动进入之后的完整八批组，每批 512 次。批次包括宿主开销。

[正序 ABBABAAB](../reports/tes4-1.0.228-cb6aa2fb/spike-trial-9721e827e4df-8.json) 共 3,349 个间隔，27.90 FPS，45 帧超过 50 ms，5 帧超过 100 ms。第 2,875 帧用时 322.6 ms，331,510 次进入、771 次绘制、零异步等待、主动让出 9.3 ms。音乐缓冲欠载为零，浏览器静音。

| 正序样本 | 完整组 | A 较快 | B 较快 | A 平均 ms | B 平均 ms | A−B 组差中位数 ms |
|---|---:|---:|---:|---:|---:|---:|
| 普通帧 | 400 | 273 | 125 | 35.575 | 35.814 | −0.475 |
| 长帧内每批 | 61 | 41 | 17 | 0.384 | 0.474 | −0.050 |

[反序 BAABABBA](../reports/tes4-1.0.228-cb6aa2fb/spike-trial-9721e827e4df-8-reverse.json) 共 3,297 个间隔，27.46 FPS，52 帧超过 50 ms，5 帧超过 100 ms。第 2,817 帧用时 349.9 ms，308,963 次进入、770 次绘制、零异步等待、主动让出 0.8 ms。静音音乐欠载为零。

| 反序样本 | 完整组 | A 较快 | B 较快 | A 平均 ms | B 平均 ms | A−B 组差中位数 ms |
|---|---:|---:|---:|---:|---:|---:|
| 普通帧 | 393 | 276 | 114 | 35.870 | 36.460 | −0.575 |
| 长帧内每批 | 55 | 39 | 13 | 0.430 | 0.553 | −0.075 |

按未舍入的每批平均耗时，正序和反序分别节省 19.03% 和 22.35%。每轮只取一次峰值，两个入口在同一个长帧中交替执行。各组的执行路径、持续时间和调度干扰有差别。整体 FPS 同时包含两种入口，无法从每批耗时推算独立长帧的改善幅度。配对版完成复核后已清理。

## 独立版 WebGPU 验证

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.draw_waits --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-spike-single/candidate --output build/stack-spike-links.json
```

[独立回放](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-af3623da9399-wakes-pages-links-poll-local.json)使用单入口 `af3623da9399`，通过出门、自动存档、重启读档及 24 次移动轮询。Chrome 159 WebGPU，640×480，本机未模拟限速，原始 Wasm，持续转镜 120.062 秒。与压缩启动测试分别计时。

| 秒 | FPS | 段内最差 10 秒 FPS | P99 ms | 1% low FPS |
|---|---:|---:|---:|---:|
| 0–30 | 26.15 | 25.2 | 67.3 | 11.70 |
| 30–60 | 27.32 | 27.0 | 48.0 | 15.78 |
| 60–90 | 27.44 | 27.1 | 52.0 | 15.08 |
| 90–120 | 27.17 | 26.7 | 51.1 | 10.80 |

整体 3,244 个间隔，27.02 FPS，平均 37.011 ms。全部间隔超过 16.67 ms，55 帧超过 50 ms，4 帧超过 100 ms。第 2,775 帧为最长的 279.2 ms，零异步等待、零页传输、主动让出 0.5 ms。第 1,538 帧有 18.7 ms 等待和 38.4 ms 让出。整个测量窗口仅记录一个尚未就绪的管线 Promise，持续 7.2 ms。两次启动音乐缓冲欠载计数均为零，静音未试听。

### 栈合并版同期复测

独立版低于此前栈合并版的 29.95 FPS。随即用相同脚本、相同存档和相同分辨率[重测原栈合并版](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d8300c31d256-wakes-pages-links-poll-repeat-local.json)。仅将上述命令的 `--build` 改为 `build/fps-stack-single/candidate`，输出另取新文件名。

| 秒 | FPS | 段内最差 10 秒 FPS | P99 ms | 1% low FPS |
|---|---:|---:|---:|---:|
| 0–30 | 28.63 | 27.7 | 55.1 | 11.59 |
| 30–60 | 28.73 | 27.6 | 53.3 | 11.98 |
| 60–90 | 28.66 | 27.0 | 71.1 | 10.26 |
| 90–120 | 28.79 | 28.0 | 54.7 | 9.72 |

120.055 秒共 3,446 个间隔，平均 34.839 ms，合 28.70 FPS。53 帧超过 50 ms，9 帧超过 100 ms。最长 353 ms，两次启动音乐缓冲欠载均为零。

**结论为保留栈合并版。** 扩区版长帧少于同期对照，两个方向的配对测试也显示局部节省，但单入口版四段平均帧率均较低，全程相差约 1.68 FPS。分开的 Chrome 进程可能有不同的编译层级、机器负载和场景轨迹，无法单独据此判定扩区导致回退。当前不足以证明试玩版有净收益。两份实验模块已清理，复测时按页首命令重建。后续可按普通帧与长帧共同命中的区分批选址，并从同一快照重复交错运行独立版。
