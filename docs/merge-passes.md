# WebGPU 跨通道合并提交

在[本机试玩](development.md#本机交互试玩)使用 `--merge-passes`。仍逐次执行客体绘制、深度切换、清屏和 Present。保持 1920×1080 和原画质。该选项无需重编 Wasm，不改变资源分块、存档或 Mod 配置。

```sh
.venv/bin/python -m tools.perf.play_compact --inline-math --merge-passes --budget balanced
```

## 提交时机

1. [显示设备](../web/gpu/display.mjs)负责确定附件、绑定显式深度和处理清屏。[可编程渲染器](../web/gpu/programmable.mjs)在切换附件时结束当前 pass，可以复用命令编码器。新的 pass 从头绑定管线、顶点、索引、视口、裁剪和常量偏移。清屏保留独立 pass，使用原有 loadOp 和 storeOp。
2. 整个编码器共用尚未提交的资源集合。旧通道用过的纹理、顶点及索引缓冲仍然受保护。写入或释放冲突资源、替换临时深度、常量缓冲回绕、切换到固定管线、显式 flush、读回、Present 和关闭时提交。常量只上传上次提交后增加的范围，回绕时重置复用状态。
3. `batch=false` 时不跨通道合并。试玩器在[开场牢房](prison-draws.md)自动开启，其他场景按启动配置开启，默认关闭。[对照脚本](../tools/perf/merge_soak.py)在 Present 后切换，使用同一 Worker、Wasm、设备和管线缓存。切换前先清空待提交的工作。

## 同一实例的两种顺序

[室外对照记录](../reports/tes4-1.0.228-cb6aa2fb/gpu-merge-pair-1920x1080-ec00c32b8cf3-local.json)使用 1.0.228 同一存档，主 Wasm `ec00c32b8cf3`，保持持续批处理、引用扫描、状态与数学路径开启。每个 30 秒窗口去掉开头 32 帧和结尾不完整组，每边留下 492 帧。A 为原路径，B 合并提交。每行的时间差为 123 组中各自四帧均值之差的中位数，正值代表节省时间。

| 顺序 | 可编程绘制 A / B | 提交 A / B | 常量上传 A / B | B 较快组 | A−B ms | 扣等待和让出后 ms |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 410,317 / 410,306 | 16,871 / 2,102 | 13,429 / 1,624 | 107 | 1.05 | 0.95 |
| BAABABBA | 412,254 / 412,257 | 16,876 / 2,110 | 13,433 / 1,622 | 112 | 1.00 | 1.05 |

表中提交只计可编程绘制及清屏，不含固定管线、最终画布复制和测试读回。两种顺序的每帧提交中位数均从 34 次降至 4 次，常量上传从 27 次降至 3 次。两组每边各清屏 2,958 次。保留逐帧计数和原显存快照，报告分别用 `passCounts` 和 `gpu` 保存。

| 顺序 | 均值 A / B ms | P95 A / B ms | P99 A / B ms | 最慢 1% A / B FPS | >50 ms A / B |
|---|---:|---:|---:|---:|---:|
| ABBABAAB | 29.974 / 29.043 | 33.5 / 31.2 | 40.6 / 40.2 | 22.84 / 17.64 | 0 / 3 |
| BAABABBA | 29.874 / 28.742 | 31.9 / 30.8 | 39.6 / 39.4 | 21.80 / 22.70 | 1 / 1 |

首窗最慢 1% 变差。B 最慢的五帧中，四帧超过本组中位数的部分主要由等待构成，一帧主要由主动让出构成。两窗入选帧扣除这两项后都没有超过 50 ms 的间隔。这个拆分不能排除提交时机对等待的影响。音乐最低提前 2,695 ms，缓冲欠载为零。

## 独立进程的 60 秒复测

三次测试分别启动隔离 Chrome，先测临时画质，再测原画质合并，最后测原画质对照。两列以斜线分开的数值依次对应前后两个 30 秒窗口。每轮都完成任务、位置、存档、画面与音频检查。

| 设置 | 平均 FPS | P95 ms | P99 ms | 最慢 1% FPS | 最差 10 秒 FPS | 超过 50 / 100 ms 帧数 |
|---|---:|---:|---:|---:|---:|---:|
| [原画质](../reports/tes4-1.0.228-cb6aa2fb/ini-control-1920x1080-ec00c32b8cf3-local.json) | 33.29 | 34.2 / 31.3 | 47.9 / 40.5 | 14.73 / 18.98 | 32.4 / 33.5 | 14 / 0 |
| [原画质合并](../reports/tes4-1.0.228-cb6aa2fb/gpu-merge-time-1920x1080-ec00c32b8cf3-local.json) | 36.30 | 31.1 / 29.8 | 37.2 / 35.9 | 21.14 / 20.88 | 34.3 / 36.5 | 7 / 0 |
| [临时画质，未合并](../reports/tes4-1.0.228-cb6aa2fb/ini-combined-1920x1080-ec00c32b8cf3-local.json) | 38.48 | 30.4 / 27.4 | 43.2 / 39.0 | 17.88 / 14.11 | 36.5 / 37.8 | 11 / 2 |

- 原画质两轮的可编程绘制约为每帧 833–838 次。合并后每帧上传次数由 27.3 次降到 3.3 次，每帧上传量从约 817 kB 变成约 821 kB。这里的上传是本机 GPU 常量写入。两轮试验期资源读取分别为 10,289,152 和 8,650,752 B，不能把差额算作渲染改动节约的带宽。
- 原画质合并轮音乐最低提前 2,691 ms，未发生欠载。最长一帧 79.7 ms。2,180 个间隔全部超过 16.67 ms，去除显式等待和让出后均值仍为 27.31 ms。独立测试会受进程负载等因素影响，用交替试验估算收益。暂不默认开启。
- [临时画质测试](../tools/perf/ini_soak.py)只替换一次性会话读出的个人 INI 值。游戏各读取一次，草地效果和水面反射从 1 改为 0，物体淡出倍数从 5 改为 3，三项写入均为零。绘制降到每帧 600–602 次。该轮不能作为原画质验收，也无法区分三个设置的单项贡献。第 2,272 帧长 292.7 ms，其中 IGraphBuilder.RenderFile 的首次音乐读取等待占 262.5 ms。未观察到音乐缓冲欠载。

## 复测

按[扫描版](reference-scan.md#复测步骤)准备原版镜像、私有存档及延后链接的引擎目录。使用空白输出路径。逐个运行下列程序，避免在计时阶段并行构建。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.merge_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/merge-pair.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d
.venv/bin/python -m tools.perf.ini_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/merge-time.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --preset control --merge-passes
.venv/bin/python -m tools.perf.ini_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/merge-control.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --preset control
.venv/bin/python -m tools.perf.ini_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/ini-combined.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --preset combined
.venv/bin/python -B -m tools.perf.reference_tail build/merge-pair.json
.venv/bin/python -B -m tools.perf.frame_budget build/merge-control.json build/merge-time.json build/ini-combined.json
.venv/bin/python -B -m tools.perf.check_compact_sidecar --inline-math --merge-passes --build build/fps-refscan-late/candidate
```

[真实着色器像素测试](../tests/host/program_pair.mjs)对两组着色器分别运行即时提交、原有批处理、跨通道合并。合并版强制更换同一附件的视图，第二次绘制只覆盖角落，读回中心像素仍为第一次绘制的红色，两个通道仅提交一次。深度、混合等读回也与另两条路径一致。默认图形回归另检查画布、离屏目标、纹理上传及深度。可用以下命令复查。

```sh
for arg in '' '--next-pair'; do
.venv/bin/python -B -m tools.accept_program_pair --image ../retro-gaming-site/game/oblivion.img --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' $arg
done
.venv/bin/python -B -m tools.accept_graphics --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

## 合并提交后直接写入常量暂存区

[本机双序对照](../reports/tes4-1.0.228-cb6aa2fb/gpu-direct-uniform-pair-1920x1080-ec00c32b8cf3-local.json)固定原画质 1920×1080、扫描引擎、内联数学和合并提交。保持锁缓存和异步音乐关闭。A 先打包到单独缓冲，再比较和复制。B 在长度改变，或未被着色器默认值覆盖的寄存器位样确定改变时，直接写入已预留的暂存区。无法确定时仍走 A。帧边界切换不触发额外提交。每窗去掉最初 32 帧和不完整组。

| 顺序 | 每边帧数 | B 每帧直接写入均值 | B 较快组数 | 节省中位数 ms | 扣等待和让出后 ms | P99 A / B ms | 最慢 1% A / B FPS |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 500 | 596.2 | 57 / 125 | −0.100 | −0.125 | 36.5 / 38.6 | 25.84 / 18.92 |
| BAABABBA | 504 | 596.5 | 62 / 126 | −0.025 | +0.025 | 40.9 / 36.0 | 17.50 / 22.71 |

合计 598,719 次直接写入。两窗 B 比 A 分别少 16、14 次绘制，提交次数分别多 6、少 7 次。音乐最低提前 2,700 ms，欠载 0。典型帧耗没有改善。保留[实验补丁](../tools/perf/direct_uniforms.patch)，仅在复测时应用到临时副本，默认试玩器不带额外检查。补丁生成结果已与测量时的两个脚本逐字节核对。

[差分测试](../tests/perf/direct_uniforms.mjs)在 16、64、256 字节对齐和两种通道合并状态下，比较提交时每次绘制实际绑定的内容与上传字节，包括填充、偏移、回绕、默认常量、NaN 位样和负零。按上节准备环境并使用新输出路径。

```sh
.venv/bin/python -B -m unittest tests.test_merge_soak tests.test_reference_tail
.venv/bin/python -m tools.perf.merge_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/direct-pair.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --direct-uniforms
.venv/bin/python -B -m tools.perf.reference_tail build/direct-pair.json
```

## 同一编码器内重复采样的纹理

[可编程渲染器](../web/gpu/programmable.mjs)按采样列表位置记录上次登记过的 GPUTexture。连续绘制在同一位置仍使用同一纹理时，跳过重复的 `Set.add`。比较实际纹理对象，不能依赖包装对象或纹理视图。旧纹理保留在当前编码器的已用集合中，因此切换绑定或结束通道后修改旧纹理仍会先提交。提交后清空各位置的记录，下一次绘制重新登记。

[资源依赖测试](../tests/host/program_cache.test.mjs)覆盖合并通道、在同一包装对象上更换纹理、共享视图、空槽、旧纹理修改触发提交，以及新编码器重新登记。可用 `node --test tests/host/program_cache.test.mjs` 复核。
