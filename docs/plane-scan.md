# 六个裁剪平面的整段试验

[跨频率样本](zone-ceiling.md#连续常量与数学批处理的跨频率复验)的四个窗口中，0x708800 都在前十。按 173 µs 两窗、733 µs 两窗排列，该区独占样本分别为 68/9,108、172/26,033、91/10,789 和 60/8,352，占非空闲样本约 0.66%–0.84%。还包括循环外入口与虚调用，不能全部算成裁剪成本。0x717000 的三个常用入口另有[矩阵](walk-cpu.md#矩阵与向量的-x87-临时值)、[成对写回](x87-pair-store.md)与[常量状态](fpu-constant.md)试验。

按[另一版本的普通帧采样](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)，每个 PC 的独立样本乘 512 再除以帧数。0x70895f 合流点估算每帧扫描数，0x708901 估算距离计算次数。0x7088f0 每轮读一次平面掩码，0x708942 清位前再读一次。

| 估计每帧次数 | 训练 398 帧 | 留出 394 帧 |
|---|---:|---:|
| 扫描 | 1,200 | 1,263 |
| 距离计算 | 2,682 | 2,730 |
| 掩码读取 | 5,759 | 5,811 |

这些是不同 PC 的边际估计。没有记录每次调用的掩码、首次剔除的平面或完整路径命中率。假定每次扫描都能优化，留出窗仍需每次节约约 792 ns 才能减少 1 ms/帧。采样受预算拆分和性能分析器影响，不能用两次采样的比值推导实际耗时。

## 计算和状态边界

[独立试验](../tools/perf/plane_scan.inc)从 0x7088f0 的 ECX=0 开始，到 0x70895f 完成。保留 0x708964 处的虚调用和 0x70896c 处的退出逻辑。只在 TOP=0、控制字 0x23f、无监视和故障、内存有效、写掩码不会覆盖后续输入时尝试。只适用于当前单线程私有内存。按原顺序做双精度的 z 项、x 项相加，再加 y 项、减偏移。禁用乘加收缩。比较满足 d ≤ −r 时立即拒绝，通过后 d ≥ r 时清位。输入为 binary32，有限输入的乘积和加减不会溢出 binary64。距离或半径非有限时重新执行原循环。

每个启用的平面都会覆盖物理槽 7、6、5，最终值分别为距离、负半径、距离。只提交最后一次的结果、空标签、整数缓存和比较状态。没有启用平面时不动 x87。拒绝时 AX 的状态字取自最后一次弹栈之前的 TOP=7。复用原 0x70895f 生成最终整数标志与 PC。掩码和球体只需各读一次，剔除前多次清位合为一次写入。先计算精确所需预算，再提交全部结果。检查失败时没有写入，包括在最后一个平面发现非有限数的情况。保留原始逐块预算耗尽和异常路径。

## 复核

```sh
.venv/bin/python -B -m tools.perf.plane_scan --counts-only
.venv/bin/python -B -m unittest tests.test_plane_scan
.venv/bin/python -B -m tools.perf.plane_scan --bench
```

前两条只读仓库内的报告。最后一条需要本地 generated/post、Emscripten 和 Node。[工具](../tools/perf/plane_scan.py)校验译文和 x86 头文件摘要，提取原区八个块，在临时目录内构建小模块。省略 --bench 仅做差分。[独立实例对照](../tools/perf/plane_scan.mjs)核对完整 CPU、上一块、剩余预算、观察计数、脏区、测试内存与陷阱。覆盖全部低六位掩码、预算切分、两种相切边界、非对齐、别名、不同 TOP 与控制字、非有限值、随机有限值、大数相消和越界。执行到上述两个出口前停止，未编译完整游戏或运行 Chrome。

## 小模块结果

7,952 组差分一致，3,218 组命中，40 组相同陷阱。样本权重的两项单测通过。一次 Node 进程内，每种合成路径预热 6 对、交替 21 对，每批 16,384 次，复位初始寄存器和掩码。表中时间为单次扫描的中位纳秒，节省按每对差值另取中位数。

| 合成路径 | 原区 | 候选 | 节省 | 候选更快 |
|---|---:|---:|---:|---:|
| 低六位全零 | 57.83 | 21.12 | 35.74 | 20/21 |
| 三个启用平面 | 134.34 | 26.03 | 108.30 | 21/21 |
| 全启用，均不清位 | 204.91 | 30.09 | 174.76 | 21/21 |
| 全启用，均清位 | 223.42 | 29.65 | 193.87 | 21/21 |
| 第一平面拒绝 | 39.67 | 23.05 | 16.43 | 21/21 |
| 第四平面拒绝 | 134.94 | 27.42 | 107.69 | 21/21 |
| 控制字不符回退 | 216.09 | 219.79 | −1.68 | 8/21 |

三平面样例若每帧执行 1,263 次，差值折合约 0.14 ms。首平面拒绝时节省少得多，控制字不符时有额外检查成本。没有实测完整游戏的命中率、分派或帧率，暂不改默认引擎。

## 完整引擎验证

[生成器](../tools/perf/plane_engine.py)检查当前查表版 driver.cpp 摘要。只在 0x7088f0 标签之后尝试整段扫描，可以从外层分派或区内前驱到达。成功时 0x70895f 的 CMP 已执行，直接复用它原有的预算、故障和两个出口判断。失败时还没提交任何写入，逐块执行旧译文。控制开关默认关闭，试玩命令 `--planes` 显式启用，其他版本不变。

- [通用检查](../tools/perf/driver_entries.mjs)用独立的 `ec00c32b8cf3` 基线，与两种链接方式分别对照。初始开关关闭，确认内存布局一致，各有 100,360 项有界执行结果相同，包括 622 次相同陷阱。最终客体内存逐页一致。49 个无法证明有界的重复指令入口未测。
- [专项检查](../tools/perf/plane_entries.mjs)在同一候选实例中交替切换开关，与基线比较 CPU、测试页、监视与脏区、停止原因和最后的 PC。21,056 组预算切分一致，包含 16 次相同陷阱。另有 56 次在扫描结束后多给一步，从原入口或前驱起步，核对通过时进入虚调用、剔除时执行函数尾和返回。共命中 925 次，关闭时命中为零。
- [实收脚本检查](../tools/perf/check_compact_sidecar.py)使用临时本机 HTTP 服务。未直接调用选择器，运行时自行开启，六位全清路径恰好消费 32 块，到达 0x708964 且命中加一。另复验引用、状态、数学、标量、常量及异常路径。检查完成后端口关闭，临时目录移除。

## 同一实例的帧率对照

[转镜记录](../reports/tes4-1.0.228-cb6aa2fb/plane-pair-1920x1080-f78a8618ef36-local.json)用 1.0.228、Chrome 159、1920×1080 和室外自动存档。主引擎为 `f78a8618ef36`。两边保持引用、状态、常量和 Wasm 数学批处理。每次 Present 后才为下一帧选择 A 逐块或 B 合并。两窗各 30 秒，预热 32 个间隔和尾部不完整组只用于核对计数。每个八帧组用四个 A 的均值减去四个 B 的均值，正数为节省，时间单位 ms。

| 顺序 | 每臂帧数 | B 每帧合并 | B 更快组数 | 组差中位数 | 扣等待和让出后 | 均值 A / B |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 472 | 1,195.82 | 60 / 118 | 0.025 | 0.075 | 30.68 / 30.53 |
| BAABABBA | 468 | 1,197.17 | 63 / 117 | 0.225 | 0.175 | 31.02 / 30.78 |

| 顺序 | P95 A / B | P99 A / B | 扣显式暂停后重排 P99 A / B | 最慢 1% A / B FPS |
|---|---:|---:|---:|---:|
| ABBABAAB | 32.9 / 33.1 | 42.1 / 39.4 | 34.2 / 33.7 | 19.19 / 20.96 |
| BAABABBA | 33.1 / 32.9 | 52.3 / 44.3 | 36.5 / 34.0 | 16.57 / 17.59 |

940 个入选 B 帧共命中 1,124,699 次，A 全程零命中。两窗 B 比 A 多 3 次和 1 次绘制。全窗混合平均 32.44 FPS，1,948 个间隔中有 13 个超过 50 ms，最长 87.3 ms，音乐欠载 0。首窗 B 的 P95 略高，组内胜率仅略过一半。单次实验不能证明其他地点或 Mod 组合有相同收益。

## 分块和增量传输

两个测速函数若直接定义在 driver.cpp，后续函数编号也会变化。沿固定分块的扫描版重定位时，第一版只能复用 6 / 124 块。将函数及计数变量定义移到 libc 后的 prefix.cpp，保留驱动中的声明和原裁剪代码，生成 `3f73b7b18a8f`。三个场景均用实际加载器、Zstd、临时缓存和本机内存响应，核对摘要、传输量和实例化。下表只计压缩引擎与目录。

| 分块基准 | 候选 | 复用块数 | 升级 B | 冷缓存 B | 热缓存 B |
|---|---|---:|---:|---:|---:|
| 从固定分块扫描版重定位 | 首版 | 6 / 124 | 14,912,508 | 17,611,380 | 19,759 |
| 从固定分块扫描版重定位 | 延后链接 | 118 / 125 | 816,401 | 17,611,813 | 19,902 |
| 两版都沿用试玩器的 stack-single 基准 | 延后链接 | 116 / 126 | 1,374,171 | 17,607,216 | 20,051 |

本机 `--inline-math` 升级至 `--planes` 应看第三行。旧缓存完整时，16 次 Range 请求加两次元数据请求共接收 1,374,171 B。冷启动单次 Range 最大 128 KiB，平衡档接收端 1 秒滑动峰值 2,152,114 B。此处未计脚本、解码器、音频和地图数据，未连接 R2。

## 延后链接版全程开启

[全程开启记录](../reports/tes4-1.0.228-cb6aa2fb/plane-time-1920x1080-3f73b7b18a8f-local.json)使用与试玩器相同的主 Wasm 和辅助模块，按本地专用存档加载，没有打开 CPU 采样。每帧都有命中，累计 2,200,604 次，1,837 个间隔历时 60.062 秒，平均 **30.59 FPS**。

| 窗口 | 平均 FPS | 最差 10 秒 FPS | 最慢 1% FPS | P95 / P99 ms | 平均合并次数 |
|---|---:|---:|---:|---:|---:|
| 前 30 秒 | 30.49 | 29.8 | 18.39 | 37.6 / 44.5 | 1,197.42 |
| 后 30 秒 | 30.68 | 30.0 | 17.00 | 37.6 / 46.4 | 1,198.44 |

所有间隔都超过 25 ms，13 个超过 50 ms。第 917 帧最长 100.7 ms，含 65.5 ms 检查点开销。扣除显式等待与主动让出后仍有 4 个间隔超过 50 ms，平均剩余墙钟时间 32.39 ms，离 60 FPS 还差 15.72 ms。音乐 63 包，最低提前量 2,694 ms，欠载 0 次，未进行扬声器听感检查。

先前[全程启用数学版](inline-math.md#关闭跟踪并全程开启)和[复测](driver-trial.md#1080p-室外计时)各为 32.96 和 31.72 FPS。两种引擎的独立测试在不同进程运行，不能仅凭这些均值归因。开关对照只支持小幅典型帧收益，因此保留可选项。暂不把这一处扩大到其他循环。

## 本机试玩和复测

按[引用扫描](reference-scan.md#复测步骤)准备本地生成文件和独立室外存档。试玩时只需以下命令，保留原来的页面分块读取、音频服务和 Mod 管理器。用 `--inline-math` 代替 `--planes` 可回到前一引擎。

```sh
.venv/bin/python -m tools.perf.play_compact --planes
```

复测请使用新目录和新报告路径。

```sh
set -eo pipefail
.venv/bin/python -B -m unittest tests.test_plane_scan tests.test_plane_engine tests.test_plane_soak tests.test_play_compact tests.test_reference_tail
node --test tests/perf/reference_build.test.mjs
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.plane_engine --output build/fps-plane-main/candidate
.venv/bin/python -B -m tools.perf.plane_engine --output build/fps-plane-late/candidate --late
for candidate in build/fps-plane-main/candidate build/fps-plane-late/candidate
do
  node tools/perf/plane_entries.mjs build/fps-refscan-late/candidate "$candidate"
  .venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs "$candidate"
  node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate "$candidate" --stream
done
node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate build/fps-plane-late/candidate --stream --anchor build/fps-stack-single/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --planes --build build/fps-plane-late/candidate
.venv/bin/python -m tools.perf.plane_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-plane-main/candidate --output build/plane-pair.json --sha256 f78a8618ef36822779521881421f0a9f9fc0b6ecaa7c831812f9f18235281188
.venv/bin/python -m tools.perf.plane_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-plane-late/candidate --output build/plane-time.json --sha256 3f73b7b18a8fae92ed0e44f93c4fb5559bbc0a6626249050164ee667733aaaf5 --timing
.venv/bin/python -B -m tools.perf.reference_tail build/plane-pair.json build/plane-time.json
```
