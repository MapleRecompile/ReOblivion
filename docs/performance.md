# P0 采集接口

在仓库根目录运行 `node --test tests/perf/*.mjs`。合成时钟测试验证统计口径，另有 [Chrome 场景实测](../reports/tes4-1.0.228-cb6aa2fb/frame-network.html)可离线检查请求、读取和帧间隔的对应关系。

- 每个场景创建 `createTelemetry({ build, profile, environment, trace })`（`web/telemetry.mjs`）。环境记录 CPU、GPU、浏览器版本、供电、刷新率、DPR、实际渲染尺寸、画质、路线及缓存模式。默认时钟是 `performance.now()`，自定义 `clock` 必须返回同一时间轴的单调毫秒数。正式测量和完整追踪分开跑，并对照关闭采集的开销。
- 每次实际呈现调用 `frame(frameId, visibleFrame, {scene, cell})`。观测号严格递增。游戏内容编号只在独立新画面时递增，重显沿用旧号，空帧、插值和页面动画传 `null`。调用时刻记为 present，需要用浏览器呈现轨迹核验。开启 trace 可附加 inputTime、guestBegin、submit、ioWait（毫秒）、uploadBytes、queueDepth。
- 调用 `io(frameId, kind, bytes, {cache, requestId})`，异步完成沿用发起帧号。read 记录逻辑读取与缓存状态。request 记录每次发起的编码载荷（含重试），arrival 记录每段实际到达的编码字节，cancel 记录未到达的剩余字节。trace 另保留 asset、offset。在途量按全局收支统计，调用方需正确配对各请求。
- 场景结束后将 `snapshot()` 传给 `tools/perf/metrics.mjs` 的 `frameMetrics` 和 `ioMetrics`。默认保留 16384 次呈现与 32768 个 I/O 事件。按需指定 frameCapacity、ioCapacity。覆盖后快照记录 dropped，统计函数拒绝不完整历史。长路线需另做分批导出。
- 平均帧率使用整个采集区间 (start, end]，起点帧作基准。最差 10 秒包含尾部停顿。帧间隔仅统计相邻独立新帧，1% low 取最慢 1%（向上取整）的平均间隔换算，连续漏刷按最长间隔和 60 Hz 估算。网络窗口单位为字节，除以窗长秒数得到 B/s。峰值按事件精确计算，P95 每 100 ms 取完整的左闭右开窗口，样本不足返回 null。

## 进入 WinMain 后首次窗口查询的成本

在构建补译候选后，指定 `REOBLIVION_IMAGE` 并运行 `node tools/bench/startup.mjs`。每次启动五个独立 Node 进程，逐个执行。先把验证过的模板载入内存并完成 Wasm 实例化，再计时到窗口查询通过断言。包括初始化、协作让出、配置读取及校验，排除了编译和磁盘读取。该测试无法衡量帧率。

本机 Node v25.6.0，候选 Wasm SHA-256 前缀 `31e70a3660bb`，前后均到达同一目标，818,569 次已处理事件，50 个不同符号或 CPU 查询。

| 版本 | 五次耗时（ms） | 中位数（ms） |
|---|---|---:|
| 逐次查找提供者 | 1382、1393、1378、1390、1374 | 1382 |
| 预绑定静态调用并简化参数读取 | 1146、1176、1181、1329、1324 | 1181 |

本次中位数下降约 14.5%。普通运行的服务集合随实例固定。调试器如需在执行中切换拦截点，声明 `mutableBindings: true`，每次按当前状态解析。堆、TLS、临界区、未实现调用的停点和栈校验仍由原处理器负责。

## 分派器的本地对照

最终 `--post-window` 导出按 4 KiB 客体代码地址页选择翻译单元。跨单元页再比较分界地址，连续单一归属页共享分支体。分片内部仍用完整 VA 匹配入口。未映射的指令、页内空洞和边界外地址保持原停止语义。分派页只影响 CPU 控制流，与资源传输使用的 64 KiB 页无关。

从相同的 arena 快照生成两个独立候选，输出目录选用尚不存在的路径。只读导出会拒绝覆盖既有不同快照。

```sh
.venv/bin/python -m tools.export.refine --post-window --baseline --source generated/arena1024 --output generated/binary
.venv/bin/python -m tools.export.refine --post-window --no-scene-regions --source generated/arena1024 --output generated/paged
./build.sh wasm --source generated/binary --output build/binary --cache build/obj-cache
./build.sh wasm --source generated/paged --output build/paged --cache build/obj-cache
node tools/perf/dispatch.mjs build/binary build/paged
```

- 构建器按实际编译单元和源码映射重建应有的分页分派表，拒绝不一致的代码和交叠区间。独立测试见 [test_page_dispatch.py](../tests/test_page_dispatch.py)，用编译后的分派与顺序区间判断逐地址对照。
- 本机 333,536 块、281 个翻译单元的对照快照，除清单外仅 `dispatch.inc` 不同。共核对 6,146,380 个地址。固定执行 1,048,576 次 0042D4C0 字符串扫描循环，交替顺序运行两版本。跳过 3 次预热后，各取 11 次的中位数。两轮分别为 46.39 → 7.50 ms、47.01 → 7.86 ms。检查计数耗尽处和读到终止符后的 PC、指针与低字节结果。
- 同版本本地镜像启动均运行到 004FDFE0，停止时八个通用寄存器和栈顶八个字相同。两次读取主文件均为 2,827 次、28,701,293 B，涉及 722 个页。模拟 Present 请求分别为 8 次和 5 次，受加载耗时影响。未由这些数字推算场景帧率或整段启动加速比。

### 把页分派内联到 Wasm 执行循环

在 `--post-window --inline-dispatch` 导出中将 4 KiB 页选择内联到 `run`，每个客体块少一次 Wasm 函数调用。编译期断言要求返回哨兵低于映像起点、整个映像位于导入桩之前。循环用一次无符号区间判断识别映像内 PC，只有区间外地址才检查哨兵、导入桩对齐和范围。页内仍按完整 PC 匹配入口，故障检查、预算、上一个块地址与调度边界不变。

单独对照分派器时加上 `--no-scene-regions`，保留原页分派与原地址检查。`--baseline` 仍选择二分查找。上面的二分对照以及下文早期短循环实验均使用旧页分派。两种页分派的复测命令如下，输出目录需与已有构建分开。

```sh
.venv/bin/python -m tools.export.refine --post-window --no-scene-regions --source generated/arena1024 --output generated/page-call
.venv/bin/python -m tools.export.refine --post-window --inline-dispatch --source generated/arena1024 --output generated/page-inline
./build.sh wasm --source generated/page-call --output build/page-call --cache build/obj-cache
./build.sh wasm --source generated/page-inline --output build/page-inline --cache build/obj-cache
node tools/perf/dispatch.mjs build/page-call build/page-inline
node tools/perf/scene_loops.mjs build/page-call build/page-inline
node tests/post_window.mjs build/page-inline
node tests/host/thread_context.mjs build/page-inline
node tests/host/cpu.mjs build/page-inline
```

[配对测量和逐帧记录](../reports/tes4-1.0.228-cb6aa2fb/dispatch-inline.json)使用 115e4b7 的 414,910 块配置。A 为原页分派，B 为内联加区间检查。两边均未启用 `--scene-loops`。除清单外，仅 `driver.cpp` 和 `dispatch.inc` 不同。Wasm 从 122,696,211 增至 122,700,217 B。通过 21 个边界用例、1,683 次逐段 CPU 和内存差分、103 个 post-window 夹具（含边界用例）、线程恢复、调试观察点和 RDTSC 回归。

Node 25.6.0 依次正向、反向运行两项微基准，重复 5 组。每次交错预热 3 轮、计时 11 轮。下表时间为各版本 10 个进程内中位数的中位数，最后一列先在进程内相除再取中位数。0042D4C0 每轮 1,048,576 个块，其他每轮 524,288 次循环。

| 入口 | A ms | B ms | B ÷ A |
|---|---:|---:|---:|
| 0042D4C0 | 7.659 | 6.570 | 0.859 |
| 00714C37 | 8.499 | 7.375 | 0.872 |
| 006D34B8 | 6.395 | 5.225 | 0.840 |
| 006D34F0 | 6.828 | 4.844 | 0.703 |
| 006D3480 | 5.904 | 5.159 | 0.901 |
| 006D4103 | 4.534 | 3.999 | 0.882 |

启动实验按 `tools/bench/startup.mjs` 的单次采样方法，临时副本将早期布局换为 `generated/post/initializers/initializers.json` 中的 1 GiB 布局。五组 ABBA 共 20 个新进程，均在 FindWindowA 停止并核对 818,569 次事件、50 个符号、1 次等待和 12,766 B 的配置文件。每组两次 B 的总时间除以两次 A 的总时间，中位比值 0.951。同期存在 Node 长路线、打包和构建负载，个别启动接近 1.9 秒，不把启动差异归因于单个改动。

Chrome 159 无头 WebGPU 640×480，每次用新浏览器配置执行 `tools.accept_winmain --packed --scene-timing 120`，未启用分项探针。角色创建场景每帧 531 次可编程绘制，120 帧合计 63,720 次。首尾回读检查 RGB，首帧回读后的首个间隔不计入统计。第 3 至第 120 次 Present 的 118 个间隔按时间顺序保留。提交速率不代表显示器刷新率，未逐帧验证独立画面。

| 版本 | 平均 ms | P50 ms | P95 ms | P99 ms | 最长 ms | 提交/秒 | ≤16.67 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| A（有并行回放） | 53.91 | 53.30 | 59.70 | 61.20 | 62.20 | 18.55 | 0/118 |
| B（有并行回放） | 54.86 | 53.90 | 62.00 | 64.50 | 85.90 | 18.23 | 0/118 |
| A | 53.37 | 52.80 | 58.60 | 61.20 | 62.20 | 18.74 | 0/118 |

第一次 B 在资源缓存审计失败，磁盘已用与丢弃字节之和超过本次唯一资源与索引大小 64,496 B。该次未纳入统计，没有放宽审计。表中 B 为完整通过审计的复测，末段与一次 Node 冷读档启动时间相邻，按有并行负载标记。三次有效样本在统计区间内各新增 65,536 B。B 的编码体积从 21,131,361 增至 21,136,030 B。

微基准中六个循环的中位耗时均下降，但本次场景样本未证明提交速率和长帧同步改善，保留为可选实验。B 的平均提交间隔仍是 60 Hz 预算的 3.29 倍。单场景结果不能代表全程表现。

## 在同一段 Wasm 代码内执行高频分支

早期 `--post-window` 把场景里反复执行的 252 个译块按 512 B 对齐地址分到 27 个函数。原来的页分派和所有入口仍在。只有当前 EIP 精确命中本区另一条已译后继边、指令块预算尚有剩余并且没有待处理故障时，才从函数内继续。每次继续都要扣掉一个块，并刷新上次执行的 PC。侧出口、导入、等待与线程调度沿用原路径。程序逻辑、音频和绘制没有删减。

筛选使用 `--profile-scene` 的 12 个模拟场景间隔，临时保留全部 5,311 个入口的频次。197,542 个样本中，在 [0x6D3000, 0x715000) 内选取至少出现 30 次的入口，保留至少含两个候选且合计达到 400 次的区间。它们合计命中 120,692 次，约占 61.1%。采样频次只用来选择布局，不能代表运行时间占比。固定入口表见 [regions.py](../tools/export/regions.py)。构建器从封存的分片和源映射重建整份 `regions.cpp`，逐字核对。每个函数复用原译块的指令，仅修改局部名称与内联属性。

复测时 A 用 `--no-scene-regions` 还原旧版。指定旧实验选项 `--baseline`、`--scene-loops` 或 `--inline-dispatch` 时也默认关闭区间直连。B 使用当时的默认值，现在以 `--no-expanded-regions` 复测。下列目录需为空或与导出内容完全相同。

```sh
.venv/bin/python -m tools.export.refine --post-window --no-scene-regions --source generated/arena1024 --output generated/plain
.venv/bin/python -m tools.export.refine --post-window --no-expanded-regions --source generated/arena1024 --output generated/regions
./build.sh wasm --source generated/plain --output build/plain --cache build/obj-cache
./build.sh wasm --source generated/regions --output build/regions --cache build/obj-cache
.venv/bin/python -m unittest tests.test_scene_regions tests.test_page_dispatch tests.test_build_client
node tools/perf/scene_loops.mjs build/plain build/regions
node tests/post_window.mjs build/regions
node tests/host/thread_context.mjs build/regions
```

在 414,914 块快照中，Wasm 从 122,698,989 增至 122,772,435 B。11 项 Python 回归和 104 个 post-window 夹具通过。1,683 次差分覆盖在各个块边界中断及恢复，逐字节比较 CPU 与写入区，并核对 PC、最后完成的块和停止原因。独立 C++ 夹具覆盖回边、跨区出口、故障和单步预算。线程恢复和调试观察点另行验证。

### Chrome 配对计时

[频次和逐帧记录](../reports/tes4-1.0.228-cb6aa2fb/scene-regions.json)来自 Apple M1 Pro、Chrome 159 无头 WebGPU、640×480 角色创建场景。两次独立启动均用 `--packed --scene-timing 120`。每次在同一 Wasm 实例中交替执行旧版 `run` 和临时导出名为 `alternate` 的新版 `run`，共用 CPU、内存、调度器和渲染器。首帧诊断结束后，在每次 Present 返回时选择下一帧的执行函数。ABBA 轮在已提交帧数除以 4 余 0 或 1 时选新版，其余选旧版。BAAB 轮相反。第 4 至 119 帧组成 29 个完整的四帧组，每组比较两端和中间的平均间隔。两轮都只在首尾读回像素，排除前两帧噪声。每轮有 63,720 次可编程绘制，6,291 次图形提交，新增下载 65,536 B。

| 次序 | 执行路径 | 帧数 | 平均间隔 ms | P95 ms | 最长 ms | Present/秒 |
|---|---|---:|---:|---:|---:|---:|
| ABBA | A | 58 | 55.19 | 59.8 | 61.1 | 18.12 |
| ABBA | B | 58 | 47.76 | 52.7 | 54.3 | 20.94 |
| BAAB | A | 58 | 52.44 | 60.1 | 66.5 | 19.07 |
| BAAB | B | 58 | 44.89 | 49.1 | 50.9 | 22.28 |

ABBA 中 29/29 组更快，中位节省 7.30 ms。BAAB 中 29/29 组更快，中位节省 6.90 ms。两次加载期间都有并行的 Node 回放。BAAB 轮回放结束时距验收退出约 9 秒，可能与计时部分重叠。这里测量的是提交间隔，未逐帧验证画面独立性。全部配对间隔仍超过 16.67 ms，距离全程 60 FPS 仍有明显差距。

### 默认构建的独立验收

在同一 414,914 块快照上重新导出默认版，并另以 `--no-scene-regions` 导出对照。独立构建所得的两个 Wasm 分别与上述 B 和 A 逐字节一致。以下命令使用正式默认版，关闭分项探针，不含 A/B 选择逻辑。若使用本地解码器，`REOBLIVION_ZSTD_DIR` 指向含校验过的 JS 和 Wasm 的目录。

```sh
.venv/bin/python -m tools.accept_winmain --build build/regions --image "$REOBLIVION_IMAGE" --chrome "$CHROME" --packed --scene-timing 120
```

118 个有效间隔，平均 46.28 ms，P50 45.8 ms，P95 51.4 ms，最长 64.2 ms。每秒提交 21.61 次，0/118 符合 60 Hz 预算。计时区间同步执行共 5451.6 ms，显式等待 8.4 ms。与两轮配对运行相比，绘制、常量写入、建组、图形提交及缓冲区上传统计完全相同。独立运行用于核对默认构建的行为，性能差值仍以同进程配对结果为准。

## 扩大直连覆盖并索引分散的代码区间

415,211 块版本再运行 12 个场景间隔的 `--profile-scene`，临时把 scene_blocks.mjs 的统计输出上限从 32 增至 10,000，采样周期仍为 128。5,270 个不同入口共采到 197,532 次。旧版 A 的 252 个入口只覆盖 120,360 次，未覆盖的高频地址包括 0057D444 的链表遍历、00933A40 的索引查询和 006C4571 的间接调用。新版 B 在整个代码段选取至少命中 10 次的入口，保留至少含两个候选且合计命中 100 次的 512 B 区间。共 150 个区间、1,238 个入口，含全部旧入口，覆盖 178,633 次，约 90.4%。该比例只描述执行频次。

两端的热点相距约 5.3 MiB。B 按 512 B 区间建立 11,167 B 的只读表，每项一字节。零或表外地址走普通分派，其余值选择区间，再匹配完整 PC。原有的译块、故障检查、边界让出和分支目标核对均保留。这里同时改动了覆盖范围和查表方式，无法将收益单独归因于其中一项。

B 是当时 `--post-window` 的默认值，现用 `--no-driver-regions` 复测，`--no-expanded-regions` 回到 27 个区间，`--no-scene-regions` 关闭全部区间直连。两侧独立重建均与各自对照 Wasm 逐字节相同。A 为 122,829,799 B，B 为 123,183,347 B，增加 353,548 B。输出目录需为空或内容完全一致。

```sh
.venv/bin/python -m tools.export.refine --post-window --no-expanded-regions --source generated/arena1024 --output generated/narrow
.venv/bin/python -m tools.export.refine --post-window --no-driver-regions --source generated/arena1024 --output generated/expanded
./build.sh wasm --source generated/narrow --output build/narrow --cache build/obj-cache
./build.sh wasm --source generated/expanded --output build/expanded --cache build/obj-cache
node tools/perf/scene_regions.mjs build/narrow build/expanded
node tools/perf/scene_loops.mjs build/narrow build/expanded
node tests/post_window.mjs build/expanded
node tests/host/thread_context.mjs build/expanded
.venv/bin/python -m unittest tests.test_scene_regions tests.test_page_dispatch tests.test_build_client
```

新增 780 次分段执行对照，覆盖查找成功、未命中、提前退出、跨区与动态导入。每次核对 CPU 全部字节、客体写入区、当前 PC、上一块地址和停止原因。原有 1,683 次差分、12 项 Python 测试和 105 个 Wasm 夹具通过。分片校验按清单的 `regionIndex` 字段重建生成代码，旧快照无需修改。

### 同进程交替验证

[频次、Wasm 摘要与逐帧记录](../reports/tes4-1.0.228-cb6aa2fb/scene-expanded.json)沿用前一节的 ABBA 和 BAAB 方法。每轮使用独立的无头 Chrome 159 配置，WebGPU 640×480，角色创建场景，`--packed --scene-timing 120`。在同一模块的两个入口之间切换，仅在 Present 返回后换入口。每轮第 4 至 119 帧分为 29 组。两轮均有并行 Node 回放，绝对耗时会受系统负载影响。每轮均有 63,720 次可编程绘制、6,291 次提交和 65,493,440 B 缓冲区上传，计时区间新增 65,536 B 下载。

| 次序 | 版本 | 帧数 | 平均间隔 ms | P95 ms | 最长 ms | Present/秒 |
|---|---|---:|---:|---:|---:|---:|
| ABBA | A | 58 | 54.04 | 57.6 | 72.0 | 18.51 |
| ABBA | B | 58 | 42.61 | 48.8 | 49.1 | 23.47 |
| BAAB | A | 58 | 51.82 | 57.8 | 60.7 | 19.30 |
| BAAB | B | 58 | 45.69 | 56.1 | 58.6 | 21.89 |

ABBA 中 29/29 组更快，组内中位节省 11.25 ms。BAAB 中 27/29 组更快，组内中位节省 5.95 ms。两轮均只在首尾检查像素，统计的是提交间隔。全部配对间隔仍超过 16.67 ms，无法据此推断全程帧率。

独立复测使用正式默认构建，运行上一节的 `tools.accept_winmain` 命令，改用 `--build build/expanded`。不切换执行入口，不启用分项探针。同期有其他回放任务，未控制整机负载。118 个有效间隔平均 39.90 ms，P50 为 39.5 ms，P95 为 43.5 ms，最长 48.3 ms。每秒提交 25.06 次，0/118 达到 60 Hz 预算。同步执行 4697.4 ms，显式等待 8.4 ms。绘制、常量写入、提交和上传统计与两轮交替运行一致。

## 新游戏加载中的线程局部存储

[跟踪工具](../tools/trace.mjs)在确认新游戏以及跟踪停止时各读取一次运行时累计调用数。两次快照的差值写入 `build.loadingCalls`，列出最常见的 12 项和其余调用数。该指标用于排序，不能直接推断耗时比例。

[重叠事件构建的模拟加载](../reports/tes4-1.0.228-cb6aa2fb/overlap-local-trace.json)记录 74,065,187 次宿主调用，其中 GetLastError、TlsGetValue 和 SetLastError 共 70,503,333 次，约占 95.2%。原版 00968038 先保存错误码，取出线程局部数据，再恢复错误码。运行时现在复用刚创建的返回事件，固定绑定的三项调用通过标量传参。保留原有签名、栈范围、返回地址、线程调度及逐次计数。动态拦截仍走通用路径。

在 Node v25.6.0 下，使用同一份 91efd74 对应的 Wasm，交替执行该版本与 efdc68b 的宿主。运行 `node tools/perf/tls.mjs build/post`，每个进程预热 3 轮，再取 11 轮的中位数，每轮执行 100,000 次原版 getter。每次检查返回值，结束时核对错误码及三项调用总数。对照时将 efdc68b 中的测试脚本也用于旧宿主。

| 宿主版本 | 进程一 (ms) | 进程二 (ms) | 进程三 (ms) | 中位数 (ms) |
|---|---:|---:|---:|---:|
| 91efd74 | 97.62 | 93.72 | 96.19 | 96.19 |
| efdc68b | 48.47 | 49.23 | 48.86 | 48.86 |

该微基准含寄存器复位和宿主调度，排除编译、线程局部存储分配和初始化。耗时减少约 49.2%。它不测 WebGPU、网络和场景帧耗时，不能据此判断 60 FPS 是否达标。

## 逐帧加载和分块接收

本地 Chrome WebGPU 通过 `--packed --loading-assets` 验证 16 次加载呈现。每次 Present 成功时记录自 New Game 开始的微秒数 `atUs` 和加载阶段已收到的累计字节数 `bytes`，同一次调用的异步重试不重复记账。`readbackUs` 从呈现成功开始，含复制、映射、像素比对和颜色统计。两次提交之间还可能执行其他线程，不能把扣除回读后的时间都算成网络等待。

| 构建 | 第 14 到 15 帧间隔 | 其间接收 | 第 15 到 16 帧间隔 | 其间接收 |
| --- | ---: | ---: | ---: | ---: |
| [矩阵](../reports/tes4-1.0.228-cb6aa2fb/matrix-pair-streamed.json) | 2,556.2 ms | 3,921,822 B | 2,456.6 ms | 4,802,560 B |
| [世界计时器](../reports/tes4-1.0.228-cb6aa2fb/world-timer-streamed.json) | 2,549.1 ms | 3,921,822 B | 2,476.1 ms | 4,802,560 B |

两次测试都使用 balanced 档，单次 Range 最大 128 KiB。100 ms 到达峰值 320 KiB，1 s 峰值 2,118,144 B。两段较长间隔收到的字节数占这 16 帧期间总量的约 78%。前一帧回读均小于 4 ms。应优先区分关键文件等待、解码与运行时执行时间，再用相同带宽上限验证提前读取能否缩短间隔。加载画面提交间隔不代表游戏交互帧率。

[插值器构建](../reports/tes4-1.0.228-cb6aa2fb/bool-pose-streamed.json)开始记录两个累计计时值。用相邻提交之差看单次间隔。runUs 统计 Worker 在 rt.run 内的墙钟时间，含 Wasm、宿主和图形命令提交。waitUs 只统计 Worker 在异步暂停处等待恢复的时间，可能含文件、定时器和 GPU 回读。readbackUs 可能与上述时间重叠，不能再次相加。其余差值包括调度和测量开销。

第 14 到 15 帧间隔 3,009.3 ms，执行 1,190.9 ms，等待 1,818.1 ms。第 15 到 16 帧间隔 2,034.3 ms，执行 679.1 ms，等待 1,354.1 ms。两段时间都有大量执行工作。报告无法单独归因给网络、GPU 或解压。

## 暂停时的文件读取

[时间回调构建](../reports/tes4-1.0.228-cb6aa2fb/scene-delta-streamed.json)在每次 Worker 等待恢复前，对尚未完成的虚拟文件读取按文件名去重。每段等待只计入一组。仅有一个归档时记录归档名，有多个文件时计入 multiple，没有挂起读取时计入 none。其他路径归入 other。统计从进入 New Game 到最后一次采样呈现，排除捕获完成后等待剩余读取结束的时间。

本地 HTTP、balanced 档、16 次呈现。累计执行 3,621.6 ms，等待 4,098.4 ms。分组结果为纹理归档 1,324.9 ms、网格归档 1,218.1 ms、多个文件 1,545.9 ms、无文件 9.5 ms。最后一次提交时已接收 11,386,719 B，全部读取结束时共 11,517,791 B。两者相差 128 KiB，不能把最后到达的这一段算入画面提交前的下载量。

挂起读取可能包括解压、缓存和本地文件操作，也可能与 GPU 回读、定时器等待重叠。这项统计适合挑选预取实验对象，不能用于直接推算网络耗时。

## 首个三角形列表前的开销

[scene-list 本机冷启动](../reports/tes4-1.0.228-cb6aa2fb/scene-list-streamed.json)使用 balanced 档和回环 HTTP，未连接 R2。引擎 20,552,113 B，资源 132,970,722 B，清单及索引 2,061,619 B，共 155,584,454 B。最大 Range 为 128 KiB。逐页核对物理范围，没有重叠下载。网络计数只涵盖打包传输层。

内存页缓存峰值受 64 MiB 预算限制，采样结束时使用 67,053,855 B。OPFS 保存了 134,944,790 B，超过原 128 MiB 上限 727,062 B。此次没有跳过写入。运行期间恢复 27 页和 16 个索引分片。随后单独回读启动资源，从磁盘恢复 6,578,599 B，网络接收 0 B。

从确认新游戏到列表绘制返回，含最后的读回和剩余请求收尾，共 70,883 ms。这个窗口接收 95,976,890 B，100 ms 峰值 327,680 B，1 s 峰值 2,139,136 B，30 s 峰值 56,492,544 B。106 次加载呈现中，按确认时刻作为起点，有 18 个间隔超过 1 s。第 69 至 70 帧间隔最长，耗时 3,395.2 ms，接收 6,640,128 B，其中执行 764.9 ms，等待 2,628.7 ms。

在全部 36,655.3 ms 的异步等待中，仅有纹理归档读取挂起的时间为 24,363.4 ms，仅有网格归档的时间为 8,110.2 ms。后续预取实验应在相同速率上限比较这两组等待、长间隔和多读字节。测量包含逐帧 GPU 拷贝和回读，尚无交互场景 60 FPS 数据。

[另一轮独立冷启动](../reports/tes4-1.0.228-cb6aa2fb/scene-strip-streamed.json)使用此前 385,895 个基本块的构建，在第一条可编程绘制返回时停止。加载窗口长达 309,071 ms。OPFS 跳过 23 次写入，合计 659,132 B，指定的热读仍未触发下载。两轮的加载时间差异大，运行时还存在其他本机负载，不能从单次结果推算版本提升。

## 527 条场景绘制的 WebGPU 提交开销

[Chrome 冷启动实测](../reports/tes4-1.0.228-cb6aa2fb/scene-527-streamed.json)使用 `--packed --scene-draws 527 --report`。640×480 离屏目标上共提交 387,254 个三角形。第 44 至 527 条合计改变 307,199 个像素，其中 104,858 个的 alpha 改变。第 451、452 条使用空立方体采样槽。27 组新增程序的摘要和三角形数与[本地调用记录](../reports/tes4-1.0.228-cb6aa2fb/scene-type-local-trace.json)一致。

两个常量缓冲区由所有管线共享。按实际打包后的长度和值逐字比较，跳过 371 次相同写入，实际写入 683 次、472,240 B，省去 74,064 B。每条管线只留最后一个绑定组，纹理视图或采样器变化时重建，累计创建 275 个。显式声明两个常量槽，保证没有读取常量的像素程序也可使用相同绑定规则。这里仍然每条绘制单独提交，尚未衡量连续帧的耗时。

本次 balanced 回环 HTTP 共接收 155,667,513 B，单次 Range 最大 131,072 B。确认新游戏后 70,095 ms 内接收 95,976,890 B，1 秒峰值 2,118,144 B。启动资源回读未再次下载。数据包含诊断和读回的时间开销，未在公网 R2 测试。

## 首次场景呈现的网络开销

[本地 balanced 记录](../reports/tes4-1.0.228-cb6aa2fb/scene-present-streamed.json)从冷启动至首次场景呈现累计传输 155,799,446 B，含压缩引擎 20,635,600 B、压缩资源页 133,101,794 B 以及清单和索引 2,062,052 B。Range 上限 128 KiB。热读选定启动资源时从磁盘恢复 6,578,599 B，新增网络传输 0 B。

确认新游戏后至场景呈现及在途请求收尾共 74,359 ms，接收 96,107,962 B。仅此窗口的 1 秒到达量 P95 为 2,052,608 B，峰值为 2,139,136 B。这些数字包含加载、转译与 GPU 读回时间，未测公网 R2 或连续游玩。

## 连续场景呈现基线

通过 `--packed --scene-immediate 12 --report` 在本地 Chrome 复测逐条提交，换成 `--packed --scene-frames 12 --report` 复测批处理。每次原版 Present 返回后立即继续来宾执行，把后台缓冲区与画布分别复制到读回缓冲区，最后统一映射。仅统计相邻 RGB 有变化的画面。每帧两份 640×480 BGRA 复制需要 2,457,600 B 的临时空间，短测试上限为 24 帧。计时为 Worker 的原版 Present 间隔，包含两份复制的提交开销，未测显示器刷新。

[逐条提交基线](../reports/tes4-1.0.228-cb6aa2fb/scene-frames-12-streamed.json)中，12 帧均与各自画布一致，11 次相邻比较均有 RGB 变化。11 个间隔共 1,199.7 ms，约 9.17 FPS，最长 130.4 ms。每帧 531 条可编程绘制，各单独提交。首尾采样间只新增 65,536 B 的传输。最后映射另耗时 17 ms。此短样本用于定位瓶颈，不能代替 1080p 连续游玩测试。

### 合并可编程绘制

[批量提交实测](../reports/tes4-1.0.228-cb6aa2fb/scene-batched-12-streamed.json)沿用同一个 Wasm 和 640×480 诊断配置。两轮每帧都执行了 531 条可编程绘制。批量提交的 11 个间隔共 854.4 ms，约 12.87 FPS，最长 90.3 ms，最后映射另耗时 5.4 ms。每帧均有 RGB 变化，画布与后台缓冲区逐像素一致。两轮的来宾时钟不同，不能根据这些结果断言不同轮次之间的画面完全相同。

12 帧共 6,372 条可编程绘制，累计 631 次渲染提交及 331 次常量上传。计数仅针对可编程通道。常量通过 1 MiB 环形缓冲区的动态偏移绑定，队列上传共 6,549,024 B，包含对齐空隙。有效载荷 5,676,912 B。切换附件、即将修改在用资源、清屏、固定管线绘制、读回或呈现时先提交。每条管线的绑定组可复用，偏移在编码绘制时确定。批量处理减少提交次数，也会增加对齐填充和 CPU 暂存空间。

## 场景基本块与宿主调用采样

用 [scene-blocks.json](../reports/tes4-1.0.228-cb6aa2fb/scene-blocks.json) 中的命令复测。Node 诊断从首个合成场景的 Present 开始，至第 13 个 Present，累计 12 个间隔。加 `--profile-scene` 后仅在该窗口按平均每 128 个基本块一次的几何分布采样。采样分段不提前把控制权交还调度器。记录最后完成的基本块地址。暂停于导入或错误时不记录未完成的块。前 32 项按样本数排序，含覆盖这些块的地址页统计。

本次有 198,379 个样本，覆盖 5,299 个不同入口。00714C37 和 00714C3B 是同一数组搜索循环的两个基本块，合计 26,036 次。006D34B8 是按步长搬运三个 32 位字段的循环，采样 7,894 次。宿主计数器同期记录 465,553 个处理完的调用。临界区进入和退出各 62,636 次，引用计数增减合计 123,386 次，取当前线程号 53,830 次。频次不能直接换算成耗时。此命令使用模拟显示，性能对照仍需 Chrome 实绘。

### 临界区和引用计数

`node tools/perf/scene_imports.mjs` 交替执行带参数数组和预绑定标量的两种宿主路径。每轮 100,000 次真实 Wasm 导入，均匀覆盖临界区进入和退出、当前线程号、引用计数增减。单独验证有竞争时的调用帧以及重试。预热三轮后各取十一轮的中位数。两次结果为 16.15 → 12.40 ms 和 11.36 → 10.35 ms，包含测试用的堆栈设置与结果校验。

[24 帧 Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/scene-batched-24-streamed.json)可通过 `--packed --scene-frames 24 --report` 复测。 23 个间隔均有 RGB 变化，共 1,608.4 ms，约 14.30 FPS，P95 为 76.0 ms，最长 96.6 ms。最后映射另耗时 11.1 ms。场景首尾之间新增下载 65,536 B。与此前 12 帧记录相比，预热比例及背景负载不同，不能把全部差值归因于宿主改动。

### 短循环分发实验

`--scene-loops` 是 1.0.228 的可选构建参数。先用 `--no-scene-regions` 导出旧基线并构建为 `build/post`，然后构建实验目录。回归和微基准使用相同的输入与编译选项。

```sh
.venv/bin/python -m tools.export.refine --post-window --scene-loops --source generated/arena1024 --output generated/linked
JOBS=4 ./build.sh wasm --source generated/linked --output build/linked --cache build/obj-cache
node tests/post_window.mjs build/linked
node tools/perf/scene_loops.mjs build/post build/linked
node tools/perf/dispatch.mjs build/post build/linked
```

导出时验证入口、分支、目标和所属翻译单元。只在对应的 4 KiB 代码页检查循环首地址。命中后直接调用同一个翻译单元里的原版基本块，按原有预算逐块计数。遇到侧出口、异常或预算用尽即停止直连，保留最后执行的 PC。普通分发仍能从循环中的任一已知基本块恢复。合成测试包括查找命中与未命中、重叠读写、非对齐地址、负步长、零步长和在任意块边界让出后恢复。两种 Wasm 的 573 次 CPU、内存及停止状态对照均一致。

本机 Node 每轮 524,288 次迭代，预热 3 轮，交替执行 11 轮后取中位数。00714C37 查找由 8.31 降至 2.23 ms，006D34B8 复制由 5.20 降至 2.30 ms。独立的 0042D4C0 扫描对照运行 1,048,576 个块，耗时由 7.28 增至 7.62 ms，反序复测由 7.25 增至 7.62 ms。长循环不能代表游戏内实际迭代次数。该选项默认关闭。

在 `tools.accept_winmain` 使用 `--build build/linked --packed --scene-frames 23 --report`，将输出的 scene-batched-23-streamed.json 单独存为[直连实验记录](../reports/tes4-1.0.228-cb6aa2fb/scene-loops-23-streamed.json)。Chrome 640×480 共执行 12,213 次可编程绘制。22 个帧间隔的 RGB 均有变化，总计 1,625.5 ms，约 13.53 FPS，P95 为 81.8 ms，最长 91.8 ms。首尾之间新增 65,536 B，缓存样本复读新增 0 B。此前 14.30 FPS 的样本来自较早构建，帧数与系统负载也不同。没有证据表明该开关能提高实际场景帧率。

### 指定本机解码器目录

如果默认路径 `../retro-gaming-site/remaple/client` 不存在，在 `tools.accept_winmain --packed` 命令前设置 `REOBLIVION_ZSTD_DIR`，指向含 `zstd.mjs` 和 `zstd.wasm` 的目录。服务器核对两个固定 SHA-256 后使用同一份内存副本，任一文件不符即停止测试。

### 七个场景循环的分派对照

在上面的 `--scene-loops` 实验中新增五个循环。0x006D3390 按索引搬运顶点，0x006D4103 逐字节复制，0x006D7620 查找链表，0x006D34F0 和 0x006D3480 分别按步长搬运两个和四个 32 位字段。0x006D3385 的顺序边要求源块结束地址和唯一后继都等于下一块入口。每条直连仍执行生成的原版块，逐块扣预算并检查故障与出口。将 `--scene-loops` 换为 `--no-scene-regions` 可复现本实验的旧页分派。

复用上面的导出、构建与测试命令，另运行 `.venv/bin/python -m unittest tests.test_page_dispatch`。414,910 块构建通过 4 项路由测试、102 项 post-window 测试和 1,683 次差分检查。差分逐一改变让出位置，比对整份 CPU、可写范围、返回值、上一块与下一块地址，包含链表中途命中、重叠复制以及带尾字节的非对齐搬运。

Node 25.6.0 连跑 5 组，每组预热 3 轮并交错测 11 轮，以下为各组中位数的中位数。前五项每轮 524,288 次迭代，最后一项为独立分派对照，每轮 1,048,576 个块。耗时单位为 ms。

| 入口 | 页分派 | 七个循环直连 |
|---|---:|---:|
| 00714C37 | 8.81 | 2.29 |
| 006D34B8 | 6.23 | 2.36 |
| 006D34F0 | 6.62 | 2.09 |
| 006D3480 | 5.71 | 2.66 |
| 006D4103 | 4.61 | 1.61 |
| 0042D4C0 | 7.78 | 8.20 |

[Chrome 逐间隔记录](../reports/tes4-1.0.228-cb6aa2fb/scene-loops-120-comparison.json)使用 `tools.accept_winmain --packed --scene-timing 120`，每次使用新的浏览器用户目录。宿主固定在 019d454，解码器改从本机另一份副本读取，沿用原有两个 SHA-256 校验。测试机接电，Apple M1 Pro，Chrome 159.0.8154.113，无头 WebGPU 640×480。首帧和末帧做像素校验，取第 2 至 120 帧的 118 个提交间隔，排除最后的读回等待。没有记录中间画面的像素变化和实际显示时刻。第一次基线与另一条 Node 回放重叠，因此在候选之后复测基线。

| 顺序 | 提交/秒 | P50 ms | P95 ms | P99 ms | 最长 ms | 同步执行合计 ms | 显式等待合计 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| 页分派（另有回放） | 17.80 | 55.7 | 62.1 | 65.9 | 68.9 | 6618.3 | 9.5 |
| 七个循环直连 | 19.13 | 51.4 | 58.5 | 60.0 | 62.0 | 6159.0 | 8.6 |
| 页分派复测 | 19.31 | 51.3 | 56.9 | 60.8 | 61.4 | 6101.1 | 8.8 |

三轮各有 63,720 条可编程绘制，采样期间各收到 65,536 B。页分派复测平均每个间隔 51.78 ms，直连版为 52.27 ms，比复测基线长约 0.9%，仍超过 16.67 ms 预算约 35.6 ms。三轮均没有一个间隔达到预算。直连后 Wasm 增加 4,841 B，编码后增加 5,007 B。目前没有证据表明这些直连提高了整帧提交速率。独立扫描的中位耗时增加约 5.3%，实绘只测到一个短场景，没有达到计划中多路线、每组五次且每次 120 秒的要求，因此本轮保持默认页分派。

### 实绘场景的 CPU 分项

在同一宿主、同一构建和同一画质下，运行以下命令，另去掉 `--scene-costs` 做完整无探针对照。两份报告分别写到 `scene-costs-120-streamed.json` 和 `scene-timing-120-streamed.json`。

```sh
.venv/bin/python -m tools.accept_winmain --image ../retro-gaming-site/game/oblivion.img --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --packed --scene-timing 120 --scene-costs --report
```

第一个场景帧含绘制诊断，第二帧紧随其后，两帧均不计入分项。从第 3 帧起，奇数帧计时，偶数帧恢复原函数作对照。按帧号从上一帧 Present 至本帧 Present 归集，超出末尾的单个奇数帧不计入配对汇总。

- `menuFrame.scene.sequence.rows[i].costs` 中的 `guestUs` 是同步调用 Wasm 入口的总时间，含 JS 入口开销。`drawUs` 是两种后端绘制方法同步执行时间，含命令编码、当场触发的提交和挂起前的工作。`fixedUs` 是其中的固定功能绘制时间。调用次数包括重试。
- `menuFrame.scene.costSummary` 将测量帧的 `runUs` 增量分为 Wasm、可编程绘制、固定功能绘制和宿主其余四项。宿主其余包含图形参数校验、调度、Present、计时扰动和可能的 GC。异步等待单列，未测 GPU 实际执行时间。浏览器时钟粒度有限，应比较跨帧合计。
- `measuredRunUs` 和 `controlRunUs` 可用于检查测量扰动。相邻帧的工作量也会变化，正式帧率仍用无探针运行。

运行 `node --test tests/perf/scene_costs.test.mjs` 和 `.venv/bin/python -m unittest tests.test_scene_costs` 可检查采样窗口、重入、挂起、恢复、嵌套扣除和总量。

[本机分项记录](../reports/tes4-1.0.228-cb6aa2fb/scene-costs-local.json)使用 Apple M1 Pro、无头 Chrome 159.0.8154.113、WebGPU 640×480，120 帧各 531 条可编程绘制，首尾像素均通过验证。59 个测量间隔平均调用 38,186 次 Wasm 入口。平均同步时间 63.77 ms，其中 Wasm 42.34 ms，可编程绘制 3.07 ms，固定功能绘制 0.83 ms，宿主其余 17.53 ms。相邻 59 个对照间隔平均同步时间 53.76 ms，说明高频读时钟带来明显干扰。不能将这 10.01 ms 差异全部归入某一项。

单独关闭探针的一轮与另一条 Node 回放重叠。第 2 帧至第 120 帧共 6,533.3 ms，每秒提交 18.06 次，P95 为 57.6 ms。奇偶间隔均值分别为 55.25 和 55.48 ms。两轮都没有一个间隔达到 16.67 ms。以上没有测量实际屏幕显示或 1080p 游戏帧率。

### 将帧间隔与请求、到达、文件读取对齐

在本地 Chrome 执行 1.0.228 打包场景测试。已有[60 帧记录](../reports/tes4-1.0.228-cb6aa2fb/scene-batched-60-streamed.json)时，只运行第二条命令即可离线生成[交互时间轴](../reports/tes4-1.0.228-cb6aa2fb/frame-network.html)和[分桶数据](../reports/tes4-1.0.228-cb6aa2fb/bandwidth.json)。原始记录来自 391,758 块构建，未启用角色确认路线的立方体纹理。复测时可更换帧数，在相邻文件中保存新记录。

```sh
.venv/bin/python -m tools.accept_winmain --image ../retro-gaming-site/game/oblivion.img --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --packed --scene-frames 60 --report
node tools/perf/frame_network.mjs reports/tes4-1.0.228-cb6aa2fb/scene-batched-60-streamed.json
```

从创建流式客户端起，用同一个 Worker 的时钟记录每 100 ms 的请求字节、到达字节、在途峰值、挂载层 readAt 调用次数和取消字节。分桶左闭右开，空闲桶继承未完成请求。加载起点偏移量与原版 Present 时间相加即可对齐。滑动峰值从原始传输事件计算，P95 从每 100 ms 采样的完整窗口计算。缓存复读位于统计区间之后。未启用推测预取，未单独测量网络阻塞时长。

| 本次冷启动与场景采样 | 实测 |
|---|---:|
| 到达总量 / 最大 Range | 156,002,997 B / 128 KiB |
| 1 秒请求峰值 / 5 秒请求峰值 | 2,118,144 B / 10,000,896 B |
| 1 秒到达 P95 / 在途峰值 | 2,029,984 B / 156,899 B |
| 挂载层读取 / 缓存样本新增传输 | 6,650 次 / 0 B |
| 59 个帧间隔 / 平均 Present 频率 | 5,018.7 ms / 11.76 Hz |
| P95 / P99 / 1% low | 105.9 ms / 140.1 ms / 7.14 FPS |

所有相邻画面都有像素变化，所有间隔都超过 50 ms。第 5 帧前收到场景内唯一新增的 64 KiB，当次间隔 88.7 ms。四个超过 100 ms 的间隔均没有新到达量。最慢的第 25 和 49 帧紧随 24 帧读回批次切换，分别用时 140.1 和 125.4 ms。首尾间累计执行 4,583.2 ms，包含 Wasm 与同步宿主调用。显式挂起 5.8 ms，包含定时器等多种等待。其余时间包括检查和批量读回。下一步应单独测量执行热点与去掉读回后的帧间隔。

此记录覆盖角色创建界面，没有测量显示器实际刷新、十秒低谷、连续游玩或公网 R2。当前平均帧率离 60 FPS 仍有较大差距。

### 首尾读回的 120 帧对照

在浏览器运行 `--packed --scene-timing 120 --report`。同一场景仅在第 1 和第 120 次 Present 复制后台缓冲与画布，在最后一次返回后统一映射。第 2 次调用作为计时起点，最后一个时间戳早于末帧复制。中间每次检查提交增量、原版返回值、返回地址和时间顺序。像素检查只覆盖首尾。工具对空白、完全相同或前后台不一致的首尾结果报错。用以下命令复测，第二行可离线重建[计时图](../reports/tes4-1.0.228-cb6aa2fb/timing-120-frame-network.html)及[带宽数据](../reports/tes4-1.0.228-cb6aa2fb/timing-120-bandwidth.json)。

```sh
.venv/bin/python -m tools.accept_winmain --image ../retro-gaming-site/game/oblivion.img --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --packed --scene-timing 120 --report
node tools/perf/frame_network.mjs reports/tes4-1.0.228-cb6aa2fb/scene-timing-120-streamed.json
```

[Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/scene-timing-120-streamed.json)使用 391,772 块构建。第 2 至 120 帧共 8,140.2 ms，118 个间隔平均每秒提交 14.50 次，P95 为 75.7 ms，P99 为 77.6 ms，最长 79.9 ms。首尾有 302,623 个 RGB 像素发生变化。中间帧未读回，无法求出实际画面变化次数或显示帧率。样本不足 10 秒。最终映射等待 24.5 ms，位于计时窗口外。

同一窗口同步执行 7,487.7 ms，显式等待 4.9 ms，下载 64 KiB。全部间隔超过 50 ms，即使不做中间帧读回，仍需降低游戏与宿主同步执行开销。完整冷启动累计 156,009,341 B，1 秒到达峰值 2,139,136 B。与上面的 60 帧记录所用的构建和时长不同，不能把两者的速度差全部归因于减少读回。

### 连续执行期间减少读时钟次数

逐个导入调用 `rt.step` 时，过去每步都在两侧查询 `performance.now()`。现在第一个场景帧检查完成后，在连续执行期间共用开始时间，遇到呈现、挂起、未处理事件或步数上限即结束计时。原版调用次数、每次的基本块预算和线程调度接口保持不变。场景复制前仍记录每一帧的时间戳。

[119 帧复测](../reports/tes4-1.0.228-cb6aa2fb/scene-timing-119-streamed.json)使用 391,805 块构建和 `--scene-timing 119`。[分桶时间轴](../reports/tes4-1.0.228-cb6aa2fb/timing-119-frame-network.html)从第 2 帧计至第 119 帧，6,601.4 ms 内完成 117 个间隔，每秒提交 17.72 次，P95 为 69.1 ms，P99 为 113.9 ms。第 30、31、32 帧连续超过 100 ms，均未接收新数据。第 5 帧新增 64 KiB。同步执行合计 6,593.3 ms。120 帧对照与本次记录来自不同构建，负载和预热状况也不同。平均提交频率较高，尾部耗时也较长，不能据此断定净加速。报告生成器按采样帧数区分两份计时图和 JSON，避免复测覆盖另一组结果。

### 牢房和皇帝对话期间的帧提交与带宽

复测方法见[Chrome 皇帝对话复测](renderer.md#chrome-皇帝对话复测)。[原始结果](../reports/tes4-1.0.228-cb6aa2fb/dialogue-streamed.json)中的 `timing.gameplay` 从取得控制到护卫进入牢房之后，`timing.conversation` 是其中说话人菜单出现至菜单注销的一段。帧时间取 Worker 完成 Present 提交时的时间戳，包含正常游戏执行、按需读取、离线音频验证和少量检查点读回。它无法测量显示器扫描输出。以下为单次本机回环实验。

| 窗口 | 秒 | 提交帧/秒 | 最差 10 秒帧/秒 | P95 ms | 最长间隔 ms | 到达 B | 任意 1 秒峰值 B |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 新游戏取得控制后 | 181.38 | 18.35 | 7.8 | 98.0 | 1,624.0 | 10,908,307 | 869,750 |
| 新游戏对话 | 64.40 | 22.13 | 21.1 | 52.3 | 728.3 | 1,691,555 | 334,612 |
| 读档取得控制后 | 173.38 | 21.36 | 9.8 | 96.2 | 480.4 | 1,780,323 | 196,608 |
| 读档对话 | 63.82 | 28.71 | 23.4 | 39.8 | 262.8 | 201,269 | 65,536 |

从启动到窗口结束，冷启动共接收 173,447,192 B，其中引擎 20,974,652 B。暖启动共接收 2,348,125 B，其中引擎 0 B。Range 上限 131,072 B，两次均使用平衡档。到达量按左闭右开区间统计，期间到达的早先请求也计入，不含测试控制消息。对话窗口是游玩窗口的一部分，流量不能相加。暖启动期间仍有超过 400 ms 的间隔，当前尚未达到 60 FPS。

### 本地模拟场景的菜单采样

`tools/trace.mjs` 取得玩家控制后，每 10 帧记录一次菜单。之前每次对堆区间 [0x09000000, 0x20000000) 扫描 368 MiB。现在使用 1.0.228 的 0x00ABEE6C 指针表和 0x00ABEE72 长度，仅对登记的 TileMenu 核对槽号、双向所有权、菜单类型与子控件链。场景开始前和最终停点仍用完整扫描，保留对未登记菜单的诊断。新旧采样可能对已关闭但尚未释放的对象给出不同结果。

本机 Node 25.6.0 的合成稀疏堆上，60 个槽、HUD 和对话各 13 个子控件。预热后取 9 组每次查询的中位数，完整扫描约 127.15 ms（每组 1 次），活动表约 0.0025 ms（每组 1,000 次）。两种查询对这两个对象返回相同结果。完整扫描的单次耗时已接近游戏跳过迟到对白开头的阈值。该实验只比较诊断成本，不能推断浏览器 FPS 或将所有语音延迟归因于扫描。运行 `node --test tests/host/hud.test.mjs` 检查表替换、错误归属及过期对象。

### 坑底路线的首次读取需求

[同构建记录](../reports/tes4-1.0.228-cb6aa2fb/passage-pit-local.json)复用 `pageReuse` 的 64 KiB 文件页计数。对最后一段场景呈现间隔做滑动窗口统计。文件页在同一进程第一次被读取时计一次。载入时已经读取的页不会因再次使用而计入该段。每一段开始前验证累计计数、采样跨度和退出时没有未结算的读取。

| 区间 | 间隔数 | 未触及新页的间隔 | 新页总数 | 单间隔峰值 | 连续 60 个间隔峰值 |
|---|---:|---:|---:|---:|---:|
| 首次 F5 到留在牢房等待结束 | 1,096 | 1,080 | 17 | 2 | 3 |
| Continue 后下楼至坑底任务提示 | 1,550 | 1,451 | 209 | 22 | 59 |

读档后新增逻辑页共 13.06 MiB。单间隔峰值出现在第 1,105 帧，22 页为 1.375 MiB。最集中的 60 个间隔从第 771 帧开始，共 3.69 MiB，覆盖伏击阶段 23 至 24。这两个时段适合分别复查预取队列和音频请求的优先级。实验使用 Node 模拟显示，含停留在提示框的时间。60 个间隔不能当作一秒。计数未含 Wasm、索引、重复下载、压缩或 HTTP 开销，不能当作 R2 实测带宽。

### 预绑定已完成的系统调用计数器

每个固定导入在绑定时取得同名符号共用的计数器，成功写回 CPU 返回现场后才递增。挂起与等待重试不计数，回调序列在运行时完成后再合并。动态桩边界在实例初始化时计算一次。调试器选择动态绑定时仍逐次解析。

在 Node 25.6.0 下用同一份 414,910 块 Wasm 运行 `node tools/perf/tls.mjs build/post`。基线取 d18e68d，按旧、新、新、旧交替启动三组，每个进程预热 3 轮、取 11 轮中位数。每轮 100,000 次原版 CRT 查询，核对 TLS 值、LastError 与三个函数的计数。旧版本 6 个中位数为 51.05、49.18、56.43、50.38、49.86、48.89 ms，新版本为 42.76、41.76、42.05、45.91、42.12、42.28 ms。组中位数 50.12 → 42.20 ms，下降约 15.8%。同时在跑长路线测试，结果仅衡量这一调用序列，游戏整帧仍需实测。

### 本机试玩时的实时读数

`node tools/play.mjs` 的页面显示最近一段时间内每秒成功提交的 Present 数、最近 120 个提交间隔的 P95 和同一采样期每秒成功收齐的资源页字节数。通常每秒更新一次，首帧单独更新。启动加载不算首帧间隔；跨采样期的停顿会在下一帧提交时计入。提交速率与显示器最终显示的帧率可能不同。

悬停在读数上可以查看累计资源量、当前缓存页数和音乐缓冲不足次数。本机日志约每 8 秒采样一次。缓存命中和合并中的读取不会重复累加字节数。部分尾页按实际长度计算，Wasm、脚本和 HTTP 头不计入。音乐计数只统计已经赶不上 Web Audio 排程的解码批次，无法覆盖操作系统、音频设备和其他音效引起的断音。

### 从共享 CPU 窗口读取 EIP

Wasm 的 `regs()` 指向固定 CPU 窗口。八个通用寄存器之后的第九个 32 位字是 EIP。线程切换把新现场写入同一窗口。运行时在 `run` 返回后直接取 EIP，调度器在宿主调用结束后再次从窗口读取，保存已经变更的续点。公开的 `registers` 仍只有八项，当时的宿主导入入口仍核对 `w.pc()` 与 CPU 窗口中的地址，新版在下节改用直接读取。

在保留 4d20bff 的 `web` 和对应的 `third_party` 依赖的基线目录下，用 Node 25.6.0 运行 `node tools/perf/tls.mjs build/post <基线目录>`。两端共用同一份编译好的 414,910 块模块，各自使用独立 CPU 和内存。每进程预热 3 轮后交错测 17 轮，每轮 100,000 次 CRT 查询，校验 TLS、LastError 和调用次数。以下为五个进程各自的配对耗时比中位数。反向用基线目录的脚本加载新宿主作为对照。

| 方向 | 五次配对中位数 | 组中位数 |
|---|---|---:|
| 新版 ÷ 旧版 | 0.841、0.833、0.838、0.832、0.811 | 0.833 |
| 旧版 ÷ 新版 | 1.215、1.220、1.234、1.191、1.189 | 1.215 |

这段查询在单线程条件下节约约 17% 时间。调度器的多线程路径另由 `node --test tests/host/scheduler.test.mjs` 检查。运行 `node tests/host/runtime.mjs build/refined` 与 `node tests/host/thread_context.mjs build/post` 核对启动、挂起、线程上下文、观察点提前停止和继续执行。该测试不推断整帧加速比例。

### 直接读取驱动停止状态

在 415,277 块基线上，临时用 Node Inspector 的 CPU Profiler 采样前 12 个模拟场景间隔。沿用 `--profile-scene` 的起止点，采样期间将原块级采样器换成透传 `driver.run`，目标周期 100 μs。区间处理了 465,399 次宿主调用。3,697 个 CPU 样本中，`stop_reason()` 位于栈顶 58 次，`pc()` 52 次，`last()` 39 次。另有 153 次位于 JS 至 Wasm 的调用包装，包含正常执行入口等调用，不能都归为状态读取。采样用来定位热点，耗时另行测量。

`--post-window` 驱动新增 `last_address()` 和 `stop_address()` 两个导出，各返回一个固定 32 位字段的地址。宿主初始化时创建视图，每次执行后读取最后完成的块，在处理导入及重试前核对当前停止原因，从原有 CPU 视图读取 EIP。线程切换在原址保存和恢复字段，不缓存上次读到的值。旧 Wasm 保留原查询路径。原版逻辑、调度边界、调用帧检查和各个调试导出均保留。除清单外，两个封存快照只有 `driver.cpp` 不同，Wasm 增加 82 B。

```sh
.venv/bin/python -m tools.export.refine --post-window --source generated/arena1024 --output generated/stop-views
./build.sh wasm --source generated/stop-views --output build/stop-views --cache build/obj-cache
node tests/post_window.mjs build/stop-views
node tests/host/thread_context.mjs build/stop-views
node tests/host/runtime.mjs build/refined
node --test tests/host/{modules,scheduler,critical,threads}.test.mjs
node tools/perf/scene_imports.mjs build/stop-views --stop-views
```

107 个 post-window 夹具和 15 项宿主模块测试通过。另核对旧版回退、线程切换、挂起重试、观察点、RDTSC 停止与恢复。导入微基准两边均使用标量绑定并检查真实 stdcall 调用帧，比较三个导出查询和直接读取。每轮 100,000 次导入，预热 3 轮后交替计时 11 轮。7 个新进程的中位数分别为 9.53 和 5.72 ms，进程内比值的中位数为 0.595。

[CPU 采样、微基准和逐帧记录](../reports/tes4-1.0.228-cb6aa2fb/scene-stop-views.json)包含两次 640×480 角色创建场景的 Chrome 159 无头 WebGPU 验收。每次 `--packed --scene-timing 120` 使用同一个带新导出的模块和同一份运行时，每次 Present 返回后交替选择 A（导出查询）和 B（内存视图）。第 4 至 119 帧组成 29 个四帧组。两轮均有其他 Node 路线并行，绝对值受负载影响。每轮有 63,720 次可编程绘制和 6,291 次提交，计时区间新增下载 65,536 B。

| 次序 | 读取方式 | 间隔数 | 平均 ms | P95 ms | 最长 ms | Present/秒 |
|---|---|---:|---:|---:|---:|---:|
| ABBA | A | 58 | 40.81 | 43.8 | 47.8 | 24.50 |
| ABBA | B | 58 | 39.94 | 45.2 | 49.4 | 25.04 |
| BAAB | A | 58 | 41.52 | 47.2 | 49.8 | 24.09 |
| BAAB | B | 58 | 40.26 | 44.1 | 50.8 | 24.84 |

ABBA 中 23/29 组更快，组内中位节省 1.20 ms。BAAB 中 26/29 组更快，组内中位节省 1.30 ms。两轮只在首尾检查像素，统计的是提交间隔。全部配对间隔仍超过 16.67 ms，未证明长帧稳定改善。

正式版另以 `--build build/stop-views --packed --scene-timing 120` 运行，不切换读取方式，不启用分项探针。118 个有效间隔平均 39.06 ms，P50 为 38.6 ms，P95 为 42.4 ms，最长 49.1 ms。每秒提交 25.60 次，0/118 达到 60 Hz 预算。同步执行 4599.4 ms，显式等待 7.4 ms。绘制、常量写入、提交和上传统计与两轮交替运行一致。加载期间另有两个 Node 进程运行地下路线，收益以同进程对照为准。

### 对不重叠的正向 REP MOVS 使用批量复制

[上节 CPU 采样](../reports/tes4-1.0.228-cb6aa2fb/scene-stop-views.json)中，`zone_006dba00` 函数位于栈顶 103 次。该区间包括 006DBB7B 和 006DBBB2 两处变长 `REP MOVSD`。原有 x86 辅助函数在至少 32 B 时尝试 `recomp_rep_bulk`，原驱动总是返回零并逐元素复制。现在普通 `--post-window` 导出时替换这一处空实现，`--no-bulk-movs` 可恢复原实现。如需复现前述旧版实验，两边都应添加 `--no-bulk-movs`。

[批量复制钩子](../runtime/rep_movs.inc)仅接收正向 MOVS。按 64 位计算总字节数，检查整个源和目标区间处于客体内存且避开低 64 KiB。启用写监视、脏区记录、帧监视或出现任意重叠时，均不改动状态并返回原逐元素路径。反向、STOS 和不支持的宽度同样回退。成功时执行一次 Wasm `memory.copy`，按字节推进 ESI 和 EDI，清零 ECX。尾部的另一条 REP 仍正常执行。

在 415,277 块快照上，A 为原驱动，B 为批量复制。除清单外只有 `driver.cpp` 不同。Wasm 增加 254 B。显式启用与默认构建的二进制和目标文件摘要均一致。对同一版本关闭批量复制后重建，也与原 A 逐字节相同。

```sh
.venv/bin/python -m tools.export.refine --post-window --no-bulk-movs --source generated/arena1024 --output generated/element
.venv/bin/python -m tools.export.refine --post-window --bulk-movs --source generated/arena1024 --output generated/bulk
./build.sh wasm --source generated/element --output build/element --cache build/obj-cache
./build.sh wasm --source generated/bulk --output build/bulk --cache build/obj-cache
.venv/bin/python -m unittest tests.test_rep_movs
node tools/perf/rep_movs.mjs build/element build/bulk
node tools/perf/scene_loops.mjs build/element build/bulk
node tests/post_window.mjs build/bulk
```

直接调用钩子验证边界、超大计数、方向、重叠、监视与回退不改状态。另在译块 006DBB70 从每个块边界中断并恢复，7,072 种测试组合逐字节核对 CPU、客体写入区和控制流。原 1,683 次循环差分和 beaaf23 的 107 项 post-window 夹具通过。并行开发时新增的 007DED50 测试需要更晚的 AOT 覆盖，A、B 在该入口均报告未映射。因此此处的 transform_range 测试使用 beaaf23 版本。

[微基准及 Chrome 逐帧测量](../reports/tes4-1.0.228-cb6aa2fb/scene-rep-movs.json)记录 6 个 Node 进程交替交换 A、B 命令行顺序。每进程预热 3 轮、计时 11 轮。每个行长按不超过 4 MiB 的最大整行数连续复制。各列为进程内中位数再取中位数，比值先在同一进程计算。

| 行长 B | A ms | B ms | B ÷ A |
|---:|---:|---:|---:|
| 32 | 2.375 | 1.900 | 0.792 |
| 36 | 2.303 | 1.891 | 0.806 |
| 52 | 2.100 | 1.355 | 0.648 |
| 64 | 2.219 | 0.913 | 0.426 |
| 128 | 1.888 | 0.485 | 0.257 |
| 256 | 1.850 | 0.295 | 0.163 |
| 1024 | 1.779 | 0.153 | 0.089 |
| 4096 | 1.791 | 0.140 | 0.077 |
| 65536 | 1.757 | 0.101 | 0.058 |

两次 Chrome 159 无头 WebGPU 640×480 角色创建测试各 120 帧。临时对照模块仅在第 2 帧统计实际钩子请求，此帧不计入对照。两轮在该帧均批量复制 14,342 次、3,204,328 B，STOS 回退 225 次。不统计不足 32 B 的逐元素复制。其中至少 16 KiB 的 24 次复制合计 2,064,312 B，占批量字节数的 64.4%。其余帧不更新这些计数器。A 和 B 在同一 Wasm 实例中按组交替，A 直接返回零，B 调用正式钩子。第 4 至 119 帧组成 29 个四帧组。每轮均有并行 Node 路线或构建负载。

| 次序 | 方式 | 间隔数 | 平均 ms | P95 ms | 最长 ms | Present/秒 |
|---|---|---:|---:|---:|---:|---:|
| ABBA | A | 58 | 45.17 | 50.5 | 51.8 | 22.14 |
| ABBA | B | 58 | 43.28 | 48.9 | 54.6 | 23.10 |
| BAAB | A | 58 | 44.46 | 50.0 | 50.3 | 22.49 |
| BAAB | B | 58 | 43.16 | 49.5 | 55.8 | 23.17 |

ABBA 中 24/29 组更快，组内中位节省 1.55 ms。BAAB 中 21/29 组更快，组内中位节省 2.50 ms。每轮有 63,720 次可编程绘制和 6,291 次提交。只在首尾检查像素，统计的是提交间隔。合并两轮共 45/58 组更快，平均提交间隔缩短 3.56%。两次最长间隔均增加，全部配对间隔仍超过 16.67 ms。

正式 B 另以 `--build build/fps-movs/f --packed --scene-timing 120` 运行，不切换执行方式，无临时计数器。118 个有效间隔平均 39.74 ms，P50 为 39.3 ms，P95 为 42.2 ms，最长 48.4 ms。每秒提交 25.16 次，0/118 达到 60 Hz 预算。同步执行 4677.1 ms，显式等待 9.2 ms。绘制、常量写入、提交和上传统计与两轮交替运行一致。另有 Node 路线回放并行，性能差值以同进程对照为准。

### 固定 COM 方法和单寄存器着色器常量

[场景采样](../reports/tes4-1.0.228-cb6aa2fb/scene-blocks.json)的 12 个间隔内，SetVertexShaderConstantF 和 SetPixelShaderConstantF 共调用 62,724 次。原先每次 COM 调用都根据名称查方法槽，先生成含接收者的参数数组，再切掉首项。现在固定绑定时查一次槽，校验 stdcall 栈后只生成方法实际收到的参数数组。每次调用及重试仍检查对象、类型和客体虚表。IUnknown、动态拦截以及无 bindFrame 的提供者沿用原路径。

单个浮点常量寄存器恰好 16 B。用常驻 DataView 按小端序复制四个原始字，省去临时子视图。保留寄存器边界、客体范围和参数帧检查，未对 NaN 或带符号零做浮点转换。其他传输沿用原路径。

[本轮测量](../reports/tes4-1.0.228-cb6aa2fb/scene-com-frames.json)中的实桩测试和 Chrome 使用含 415,372 块的同一份 Wasm（01c96ad2）。在 b250ca1 和 448c83c 分别运行 `node tools/perf/com_frames.mjs build/post`。每版 7 个新进程，每轮用真实 Wasm 动态桩交替写入顶点和像素常量，共 100,000 次，校验返回现场和原始字。两种绑定方式交替计时，预热 3 轮取随后 11 轮的中位数。下表为各进程中位数的中位数。

| 16 B 写入方式 | 常规 COM ms | 预绑定 COM ms |
|---|---:|---:|
| 临时子视图 | 17.76 | 14.35 |
| 四个原始字 | 10.94 | 8.30 |

单独对照着色器的 transfer 函数。每个进程加载新旧两版，相同未对齐源地址，交替写入顶点和像素寄存器，每轮 100,000 次，预热 4 轮后交错测 15 轮，最后逐字节核对常量区。7 个进程中位数的中位数由 7.47 降至 1.22 ms。

Chrome 159 无头 WebGPU 640×480 角色创建场景，每轮全新配置运行 `tools.accept_winmain --packed --scene-timing 120`。在临时测试路由内，于 Present 返回后切换下一帧的分支。第 4 至 119 帧按四帧一组，A 走原路径，B 启用 COM 预绑定。带 combined 的两轮仅在 B 同时启用单寄存器写入。两轮 combined 均只在第 2 帧统计次数，该帧分别有 9,295 和 9,298 次可预绑定 COM 调用，两轮均有浮点常量单寄存器写入 4,107 次，多寄存器写入 1,120 次。每行 58 个间隔，单位 ms。

| 次序 | 分支 | 平均间隔 | P95 | 最长 | 平均同步执行 |
|---|---|---:|---:|---:|---:|
| ABBA | A | 38.11 | 40.9 | 43.1 | 38.07 |
| ABBA | B | 37.78 | 42.8 | 45.7 | 37.66 |
| BAAB | A | 39.96 | 49.7 | 54.3 | 39.85 |
| BAAB | B | 39.03 | 45.4 | 49.3 | 38.99 |
| combined-ABBA | A | 42.43 | 51.0 | 59.0 | 42.28 |
| combined-ABBA | B | 42.15 | 50.5 | 80.6 | 42.07 |
| combined-BAAB | A | 38.42 | 40.9 | 45.4 | 38.30 |
| combined-BAAB | B | 37.55 | 40.5 | 45.7 | 37.51 |

仅预绑定时 42/58 组更快，平均间隔缩短 1.61%。组合时 45/58 组更快，ABBA 和 BAAB 的组内中位节省量分别为 0.75 和 0.80 ms，平均间隔从 40.43 降至 39.85 ms，缩短 1.43%。仅预绑定的 ABBA 中 P95 和最长间隔均增大，组合 ABBA 的 B 分支还出现 80.6 ms 的长帧。未观察到长帧稳定改善。每轮有不同程度的并行负载，包括 Node 路线、测试和其他临时 Chrome 的加载，不能将不同轮次之差归因于单寄存器写入。

不含切换或计数器的正式版另跑 120 帧，第 3 至 120 帧的平均间隔为 39.24 ms，P50 为 38.55 ms，P95 为 45.8 ms，最长 51.0 ms。每秒提交 25.48 次，0/118 达到 16.67 ms 预算。五轮可编程绘制、常量写入、上传和提交统计一致，均有 63,720 次绘制、6,291 次提交。只回读首尾 RGB，提交间隔不代表实际显示帧率。原镜像环境下 304 项宿主测试和 108 项 post-window Wasm 夹具通过。

### 可编程绘制复用同一管线的材质绑定

`--scene-timing 120` 的 63,720 条可编程绘制中，旧实现创建了 30,029 个绑定组。每条管线只保留最后一次绑定，切换 A → B → A 需要再次向 WebGPU 创建同样的对象。新实现在管线内依次按纹理视图和采样器对象查询，常量缓冲区和布局由管线固定，动态偏移仍逐次传入。视图包含 mip 范围，采样器包含寻址和过滤方式。缓存使用弱键，整个渲染器每新增 1,024 个组合便丢弃查找表，各管线原有的末次绑定仍可用。

[间隔、同步执行与逐帧建组数](../reports/tes4-1.0.228-cb6aa2fb/scene-material-cache.json)均来自同一 Wasm、640×480 和首尾像素检查。每轮的三个数组从第 3 帧开始，对应上一帧至当前帧的区间。单独运行旧版和缓存版时各与一条 Node 回放重叠。旧版平均间隔 55.37 ms，新版 56.04 ms。两者的绘制次数、6,291 次可编程提交和 65,493,440 B 上传完全相同，绑定组创建总量降到 163。单独两次计时看不出整帧加速。

为减少负载波动，另一次隔离测试在同一进程、同一条原版执行路径上交替启用两种绑定。原来的末次命中、缓冲区与管线均保留，只在材质改变时分流。第 1、2 帧预热，从第 3 帧起，帧号除以 4 余 3 或 0 时直接创建，否则查复用表。取第 4 至 119 帧组成 29 组 ABBA，每组两端旧版、中间新版，均不额外读时钟。按组比较两端与中间的平均间隔，26 组复用更快，差值中位数 0.90 ms。

| 同进程方案 | 帧数 | 每帧新增组 | 平均间隔 ms | P95 ms | 最长 ms |
|---|---:|---:|---:|---:|---:|
| 每管线仅记最后一组 | 58 | 250 | 55.21 | 61.2 | 70.0 |
| 按视图和采样器复用 | 58 | 0 | 54.14 | 56.6 | 61.5 |

`node --test tests/host/program_cache.test.mjs` 检查多采样器顺序、纹理替换、mip、过滤、动态常量偏移、缓存轮换与提交顺序。

结合 EIP 读取改动后，关闭分项探针，重复两次 `--packed --scene-timing 120`。两轮均使用默认页分派。复测时另一条 Node 回放与加载阶段有重叠。

| 整合运行 | 提交/秒 | 平均间隔 ms | P50 ms | P95 ms | P99 ms | 最长 ms |
|---|---:|---:|---:|---:|---:|---:|
| 首轮 | 17.34 | 57.68 | 53.5 | 82.0 | 129.3 | 134.3 |
| 复测 | 20.02 | 49.95 | 49.4 | 55.2 | 59.1 | 59.4 |

首轮第 19 帧耗时 134.3 ms，第 25 至 43 帧间多次超过 60 ms。这些长帧都在同步执行期间，没有收到资源数据或发生显式等待。复测未重现，原因未确定。两轮共 236 个间隔均超出 16.67 ms，较快一轮平均仍超约 33.28 ms。

同进程配对结果和重复创建数量的下降支持默认复用绑定组。以上短样本不足以确认跨进程的稳定帧率增益，也没有覆盖 1080p、完整战斗和室外路线。

### 地下通道至 Natural Caverns 的资源突发

[从西侧楼梯冷读档](../reports/tes4-1.0.228-cb6aa2fb/passage-cavern-local.json)后，4,500 个显示间隔共新增 557 个 64 KiB 逻辑页，其中 4,404 个间隔没有新页。单个间隔峰值为第 3,941 帧的 36 页，合 2.25 MiB。连续 60 个间隔的峰值从第 3,921 帧开始，465 页合 29.06 MiB。按空格到区域切换前用了 3 页，区域切换至 HUD 恢复用了 462 页，随后停留在洞穴入口没有新增逻辑页。

首次使用集中在加载门附近。下一轮 R2 测试可将阶段 76 的快捷键教学和最终转角作为两个预取起点，分别测量入门等待、误预取字节、音频排队与滚动一秒到达峰值。玩家返回或打开菜单时要检查预取的取消情况。上述首次使用统计不含启动、重复读取、压缩和网络开销，60 个显示间隔也不等于一秒。

### 治疗箱首次开箱

用[第六次 F5 取药回放](saves.md)定位开箱音效开始至第一路环境声暂停的 958.98 ms 间隔。沿用 `--save-chest`，省去报告和缓存写入。两端均为 415,372 块，Node 25.6.0 使用模拟显示和本地镜像。计时包括诊断开销，只观察首次开箱，未隔离冷编译或重复打开的差异。

[独立测量](../reports/tes4-1.0.228-cb6aa2fb/chest-regions.json)在开箱播放回调开始时启动 Node inspector CPU 采样，首次 stop 时结束，目标周期 150 µs。采样窗口 879.29 ms，59 次显式 I/O 等待共 12.60 ms。包含停止探针等开销的音效事件间隔为 931.79 ms。三个 TLS 相关导入 GetLastError、TlsGetValue 和 SetLastError 各完成 489,890 次，合计占 1,812,113 次宿主调用的 81.1%。

3,772 个栈顶样本中，Wasm 占 1,543 个，宿主 runtime.mjs 占 730 个，scheduler.mjs 占 325 个。单是 trace.mjs 的 observe 就有 500 个。Wasm 的 run、dispatch 和 region 共 554 个。开箱存在大量同步执行和诊断工作，文件等待只能解释该窗口的一小部分。后续应单独测量每次 TLS 返回时创建事件、更新调度状态和诊断分发的开销，保留等待重试、线程轮转与计数。

单独一轮使用 sceneBlocks 的几何采样，每 64 个退役块期望采一次，共 395,249 个样本。最高频的 009694F0 和 009694F4 属于逐字节字符串比较。该轮频繁切分 Wasm 执行，耗时不用于对照。

新增可选 `--container-regions`。在原有扩展区域之外，选择冷分片函数累计至少 4 个 CPU 样本的 18 个 512 B 地址区间，加入被采样入口与区间内直接前驱、后继，排除已有入口。新增 244 个入口在独立退役块样本的前 800 项中覆盖 144,584 个样本。只改动生成的 regions.cpp 和清单，Wasm 增加 66,005 B，默认参数不变。

```sh
.venv/bin/python -m tools.export.refine --post-window --container-regions --source generated/arena1024 --output generated/chest
./build.sh wasm --source generated/chest --output build/chest --cache build/obj-cache
node tools/perf/container_regions.mjs build/post build/chest
```

每个新进程交错测试 10,000 次原版比较函数，预热 3 轮、计时 11 轮。5 个进程中位数的中位数为 7.83 → 1.51 ms。1,377 次比较函数预算切分、780 次区域差分、1,683 次循环差分与 108 项 post-window 夹具通过。

未启用采样的完整回放有 control（第 1,272 帧按键，1128.59 ms）、base2（第 1,413 帧按键，960.23 ms）、candidate4（第 1,623 帧按键，778.50 ms）。control 和 base2 为原版，candidate 前缀为候选版。各轮按键至开箱均为一个客体帧，新增 6 页。另有 6 次未通过第七次快存检查，均从计时中排除。尝试精简 TLS 观察的诊断未取得有效对照，其中一次只走到节点 72。第一、三轮候选分别到第 2,031 和 2,025 帧才抵达节点 79，最后观测瞄准时已超过按键时限。第二轮只到节点 72。同期有其他 Node 回放和构建，帧号与进程负载波动较大，不能据此推断整段开箱稳定提速或满足 16.67 ms 预算。

### CRT 查询复用最近线程的 TEB 地址

开箱采样中 GetLastError、TlsGetValue 和 SetLastError 各调用 489,890 次。宿主已为三个接口预绑定标量调用。现在同一线程连续查询时复用 TEB 地址，切换线程时查一次映射，解绑时立即失效。槽分配状态、槽值和 LastError 仍逐次读取，未合并调用或调度边界。

在 Node 25.6.0 下用同一份 415,372 块 Wasm，基线目录保留 9a74de8 的 web、third_party/RecompCore/web 和 tools/perf/tls.mjs。运行 `node tools/perf/tls.mjs build/post <基线目录>`，再反向用基线脚本和当前仓库目录测试。共四组，每个新进程交错预热 3 轮、计时 17 轮，每轮 100,000 次原版 CRT 查询。8 个进程的中位数取中位数为 20.98 → 19.74 ms。按新版除以旧版统一方向后，配对比值为 0.944、0.949、0.974、0.960、0.944、0.936、0.936、0.918，中位数 0.944。同期有 Node 路线回放。本次只验证查询成本，未复测开箱耗时。310 项宿主测试通过，包括解绑后交换两个线程的 TEB、扩展槽释放重分配、客体直接写入和无效线程。

### 调度器处理同步完成的导入

[开箱 CPU 采样](../reports/tes4-1.0.228-cb6aa2fb/chest-regions.json)中，调度器 after 占 272/3,772 个栈顶样本。启用线程调度时，宿主在成功写回 stdcall 后直接创建带调用点和线程号的独立事件。保存 CPU 续点并扣除调度次数后，正常完成的事件只需查一次固定集合，决定是否立即让出 CPU。等待、回调、线程退出和预算耗尽仍按原规则处理。

用 e5581b5 的 web 和 third_party/RecompCore/web 作为基线，两端均放入本版测量脚本。执行 `node tools/perf/tls.mjs build/post <基线目录> --worker`，反向用基线目录的脚本加载当前宿主。每组正反各一次，共五组。每个 Node 25.6.0 进程用同一份 415,372 块 Wasm，两个独立实例交替预热 3 轮、计时 17 轮，每轮 100,000 次原版 CRT 查询。下表为各进程中位数的中位数，配对比按新版除以旧版统一方向。

| 模式 | 旧版 ms | 新版 ms | 配对比中位数 | 更快进程 |
|---|---:|---:|---:|---:|
| 单任务 | 19.83 | 19.40 | 0.981 | 9/10 |
| 另有挂起线程，保留最近 128 项事件 | 30.15 | 26.10 | 0.868 | 10/10 |

挂起线程使调度器维护多个任务，未在该线程执行额外游戏逻辑。另测 32 次调用轮转、四个提前让出符号、等待重试、有无调度器的事件字段和真实 Wasm 上下文。314 个宿主测试通过。同期有 Node 路线负载，未测整帧或开箱延迟。

### 绘制时复用视口深度

每帧 531 次可编程绘制和 57 次固定功能绘制此前都从两个 DWORD 重新构造浮点深度范围。现在 SetViewport 校验成功时保留已解码的上下界，切换渲染目标或重置时恢复为 0 和 1。每条绘制命令仍有独立的视口数组。GetViewport 和诊断快照继续返回原始字，覆盖未对齐输入、负零、分数深度、无效请求和重置的测试通过。

[原始间隔与分项](../reports/tes4-1.0.228-cb6aa2fb/scene-viewport.json)使用 Node 25.6.0 和 Chrome 159。对 31be38b 和新版宿主用同一份新版 `node tools/perf/draw_state.mjs`，加 `--programmable` 可改测无采样器的可编程路径。每种路径按 ABBA 启动四组进程，每进程 8 轮，每轮 10,000 次。后四轮的中位数再跨进程取中位数，固定功能每次 0.595 → 0.400 µs，可编程每次 0.675 → 0.310 µs。

无头 Chrome、WebGPU 640×480 角色创建场景、415,372 块，独立配置运行 `tools.accept_winmain --packed --scene-timing 120`。临时测试路由在每次 Present 返回后切换下一帧分支。两边都在设置视口时保留深度，A 每次绘制按旧方式从原始字重新转换，B 复制已解码数组。第 4 至 119 帧按四帧一组，每行 58 个间隔，单位 ms。

| 次序 | 分支 | 平均间隔 | P50 | P95 | 最长 | 平均同步执行 |
|---|---|---:|---:|---:|---:|---:|
| ABBA | A | 36.99 | 36.50 | 40.8 | 45.7 | 36.95 |
| ABBA | B | 36.07 | 35.85 | 41.7 | 44.7 | 35.92 |
| BAAB | A | 36.43 | 36.25 | 38.7 | 44.4 | 36.27 |
| BAAB | B | 35.60 | 35.30 | 37.6 | 47.7 | 35.56 |

ABBA 有 25/29 组更快，BAAB 有 24/29 组更快。组内中位节省量分别为 0.85 和 1.05 ms。合并平均间隔 36.71 → 35.84 ms，缩短 2.38%。ABBA 的 P95 和 BAAB 的最长间隔增加，无法确认长帧稳定改善。

另在正式代码上测得 118 个有效间隔，平均 34.78 ms，P50 为 34.40 ms，P95 为 36.3 ms，最长 44.2 ms，每秒提交 28.75 次，0/118 达到 16.67 ms。三次运行均有 63,720 次可编程绘制、6,291 次提交和 65,536 B 新到达数据。同期其他 Chrome 测试也在加载，未隔离后台负载，比较以各进程内交错结果为准。仅在首尾回读 RGB，提交速率与实际显示帧率有别。

单独加 `--scene-costs` 在 59 对间隔上测量。插桩帧平均同步 50.53 ms，其中 38,186 次 Wasm 入口合计 31.68 ms，可编程及固定绘制后端分别为 2.33 和 1.03 ms，宿主其余含绘制参数解码 15.48 ms。相邻无探针帧平均同步 39.12 ms，计时扰动 11.41 ms。Wasm 执行与高频宿主切换仍值得优先排查。以上未测 GPU 自身执行时间。

## 在 run 中内联区间查找

扩展区间覆盖的地址段很宽，大多数 512 B 段没有热点。旧版先调用 Wasm 的 `region()` 再查表。现在 `run()` 直接读取相同的字节索引，空段直接回到原页表。命中仍调用独立的区间函数核对完整 PC。未列出的 PC、跨区间退出、预算耗尽、故障及宿主调用都走原逻辑。构建时根据源映射和选择的 PC 独立重建并核验区间函数与索引。

`--post-window` 在开启扩展区间时默认采用新版（B）。`--no-driver-regions` 保留旧版查表位置（A），`--no-expanded-regions` 和 `--no-scene-regions` 均自动禁用此项。已构建的 Wasm 不受影响。以下路径应为空或与导出内容完全一致。

```sh
.venv/bin/python -m tools.export.refine --post-window --no-driver-regions --source generated/arena1024 --output generated/region-call
.venv/bin/python -m tools.export.refine --post-window --source generated/arena1024 --output generated/region-inline
for name in region-call region-inline; do
  ./build.sh wasm --source generated/$name --output build/$name --cache build/obj-cache
  .venv/bin/python -m tools.accept_winmain --build build/$name --image ../retro-gaming-site/game/oblivion.img \
    --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --packed --scene-timing 120
done
for test in dispatch scene_regions scene_loops container_regions; do
  node tools/perf/$test.mjs build/region-call build/region-inline
done
```

[本机原始间隔、执行时间与摘要](../reports/tes4-1.0.228-cb6aa2fb/scene-driver-regions.json)基于 415,372 块。Node 25.6.0 冷路径 0x42d4c0 每轮 1,048,576 块，四进程次序 AB、BA、BA、AB，各进程 11 轮中位数再取中位，12.58 → 8.87 ms。0x9694e0 字符串比较 10,000 次，4.46 → 3.72 ms。三套 CPU 差分共 3,840 项，另通过 108 项 post-window 用例和线程、调试入口测试。

无头 Chrome 159 WebGPU 640×480 角色创建场景。同模块交错实验在 B 的临时驱动中加入独立的旧查表函数（禁止内联），复制 `run()` 为 `run_old()`，仅替换查表函数调用。每次 Present 返回后按下一帧序号模 4 选择入口，取第 4 至 119 帧共 29 组。另用上面命令独立复测 A 与 B，取第 3 至 120 帧。单位 ms。

| 次序 | 分支 | 平均间隔 | P50 | P95 | 最长 | 平均同步执行 |
|---|---|---:|---:|---:|---:|---:|
| ABBA | A | 40.43 | 39.35 | 48.80 | 54.00 | 40.28 |
| ABBA | B | 39.02 | 37.95 | 48.60 | 66.60 | 38.95 |
| BAAB | A | 39.90 | 39.35 | 45.70 | 47.40 | 39.77 |
| BAAB | B | 39.04 | 38.45 | 45.90 | 50.10 | 38.98 |
| 独立 | A | 40.18 | 39.50 | 46.10 | 51.20 | 40.05 |
| 独立 | B | 36.03 | 35.50 | 40.60 | 47.70 | 35.92 |

两种次序分别有 20/29、17/29 组更快，组内中位节省量都是 0.95 ms。合并平均间隔 40.16 → 39.03 ms，缩短 2.82%。两轮最长间隔均增加，BAAB 的 P95 略增，长帧有回退风险。正式 B 每秒提交 27.75 次，0/118 达到 16.67 ms 预算。

四次均有 63,720 次可编程绘制、6,291 次提交和 65,536 B 新到达数据。场景运行时另有无头 Chrome 错峰加载，后台负载未隔离，独立测量只作参考，比较以进程内交错为主。帧间隔按 Present 计，未测显示器实际输出。A 和 B 重新独立构建均与各自测试模块逐字节相同，B 增加 4,222 B。

## 按连续地址查找 Win32 导入

[角色创建样本](../reports/tes4-1.0.228-cb6aa2fb/scene-blocks.json)中，进入及离开临界区、原子加减、查询线程号共占 302,488/465,553 次调用。[开箱样本](../reports/tes4-1.0.228-cb6aa2fb/chest-regions.json)的前三个 TLS 相关导入合计 1,469,670 次。它们都位于 227 个连续的静态导入槽内。

宿主从首个槽开始建立连续的引用数组，步长 16 字节，遇到地址空洞即停。仅在 EIP 对齐且索引在范围内时使用数组。其他地址仍按完整 PC 查 Map。两条路径使用同一绑定、计数器和逐次调用检查，保留动态拦截、锁等待及重试。只修改 JS 宿主，无需重建 Wasm。

[本机原始间隔和测量结果](../reports/tes4-1.0.228-cb6aa2fb/scene-stubs.json)使用 415,372 块、SHA-256 以 01c96ad2 开头的现役 Wasm，未叠加上一节的生成器优化。Node 25.6.0，基线目录取 6979e4f 的 web、third_party/RecompCore/web 和本版的两个脚本。在仓库根目录将环境变量 base 设为基线目录，分别执行下列命令，然后用基线目录的脚本、以当前目录为对照反向执行，重复三组。

```sh
node tools/perf/scene_imports.mjs build/post --baseline-host "$base"
node tools/perf/tls.mjs build/post "$base" --worker
```

每个进程交错预热三轮。五个场景导入每轮共 10 万次，计时 11 轮，进程中位数再跨六个进程取中位数为 4.87 → 3.54 ms。原版 CRT 查询带挂起线程与事件历史，每轮 10 万次查询，计时 17 轮，25.37 → 22.35 ms。测试涵盖真实 Wasm 入口、stdcall 返回和宿主调用，未重放完整开箱。335 项宿主测试及 CPU、线程上下文测试通过。

Chrome 159 无头 WebGPU 640×480，按上一节命令在同一 Wasm 上使用 `--packed --scene-timing 120`。临时路由在每次 Present 返回后按下一帧序号模 4 切换 Map（A）与连续索引（B），取第 4 至 119 帧共 29 组。另用不含切换逻辑的 B 独立测第 3 至 120 帧。三次顺序运行，后台有 Node 回放，按进程内交错结果比较。单位 ms。

| 次序 | 分支 | 平均间隔 | P50 | P95 | 最长 | 平均同步执行 |
|---|---|---:|---:|---:|---:|---:|
| ABBA | A | 36.38 | 35.55 | 43.60 | 57.20 | 36.32 |
| ABBA | B | 35.58 | 35.05 | 40.60 | 43.60 | 35.44 |
| BAAB | A | 35.34 | 34.80 | 41.70 | 42.90 | 35.23 |
| BAAB | B | 34.80 | 34.45 | 41.50 | 42.30 | 34.75 |
| 独立 | B | 35.80 | 35.50 | 40.70 | 48.50 | 35.67 |

两种次序分别有 19/29、18/29 组更快，组内中位节省量为 0.40 和 0.35 ms。合并平均间隔 35.86 → 35.19 ms，缩短 1.85%。两次 P95 都下降，反向测量只少 0.2 ms，仍需更多长场景验证。独立测量平均每秒提交 27.93 次，0/118 达到 16.67 ms 预算。三次均有 63,720 次可编程绘制、6,291 次提交和 65,536 B 新到达数据，未测实际显示帧率。

## D3D9 动态导入和 COM 参数

[角色创建调用样本](../reports/tes4-1.0.228-cb6aa2fb/scene-blocks.json)中，两种浮点着色器常量写入共有 62,724 次。上一节的连续导入索引现也用于第二段动态槽。地址不对齐仍拒绝，连续段以外的地址仍按完整 PC 查询。COM 绑定记录接口定义时已固定的虚表地址，每次调用仍核对对象是否存活、类型和客体内存中的虚表指针。常用的零至四个显式参数在通过栈校验后直接构造独立数组，更多参数保留循环读取。重试仍重新读取接收者和参数。

[本机测量](../reports/tes4-1.0.228-cb6aa2fb/scene-com-dispatch.json)使用与上一节相同的 Wasm。Node 25.6.0 在实际动态 stub 上交替写入顶点与像素着色器常量，每轮 10 万次。两侧共享同一客体地址空间，各有独立 COM 注册表、寄存器组及计数器。每轮读回两组四个原始字并核对，包括未对齐来源、负零和 NaN 位模式。

复测时将环境变量 base 指向包含 df8792c 的 web、third_party/RecompCore/web 和本版三个脚本的目录。在仓库根目录执行下列命令，再用基线目录的脚本反向对照当前目录，共三组。每进程交错预热三轮，COM 和静态导入测 11 轮，CRT 查询测 17 轮。取每进程中位数再跨六进程取中位数，COM 10.54 → 8.49 ms，五类静态导入 3.81 → 3.81 ms，CRT 查询 22.89 → 22.50 ms。

```sh
node tools/perf/com_frames.mjs build/post --baseline-host "$base"
node tools/perf/scene_imports.mjs build/post --baseline-host "$base"
node tools/perf/tls.mjs build/post "$base" --worker
```

顺序启动三个独立的 Chrome 159 无头 WebGPU 640×480 实例，角色创建场景，`--packed --scene-timing 120`。临时路由在每次 Present 返回后按下一帧序号模 4 切换三处路径。A 用 Map 查动态导入和虚表地址，循环追加参数。B 用新路径。取第 4 至 119 帧共 29 组。另测无切换的正式 B，第 3 至 120 帧。后台有 Node 回放，BAAB 在本地时间 04:38 左右与两条 Node 任务重叠，进程间负载不同，以进程内交错为主。单位 ms。

| 次序 | 分支 | 平均间隔 | P50 | P95 | 最长 | 平均同步执行 |
|---|---|---:|---:|---:|---:|---:|
| ABBA | A | 35.40 | 35.00 | 39.70 | 41.60 | 35.34 |
| ABBA | B | 34.64 | 34.50 | 38.20 | 40.90 | 34.54 |
| BAAB | A | 37.41 | 37.20 | 43.30 | 43.60 | 37.31 |
| BAAB | B | 37.01 | 36.75 | 41.90 | 43.40 | 36.97 |
| 独立 | B | 36.57 | 36.30 | 38.30 | 44.50 | 36.48 |

两种次序分别有 24/29、17/29 组更快，组内中位节省量为 0.70 和 0.40 ms。合并平均间隔 36.40 → 35.83 ms，缩短 1.58%。两次 P95 及最长间隔均下降，但反向测量最长间隔仅相差 0.2 ms。样本有限且同机负载未隔离，不能据此认定长帧稳定改善。正式版平均每秒提交 27.34 次，0/118 达到 16.67 ms 预算。三次均有 63,720 次可编程绘制、6,291 次提交和 65,536 B 新到达数据，未测实际显示帧率。

## 下一步先测返回和间接调用的实际去向

[分派成本记录](../reports/tes4-1.0.228-cb6aa2fb/scene-return-costs.json)使用 415,372 块现役 Wasm。以下分析把旧版角色创建的[退役块采样](../reports/tes4-1.0.228-cb6aa2fb/scene-expanded.json)与当前源映射按 PC 对齐。样本来自 12 个模拟间隔，采样周期 128 块。共 197,532 个样本，其中公布了命中至少 10 次的 1,519 个 PC、186,460 个样本。未公布的低频入口不参与下列计数。

* 已选热块占 178,633 个样本。保持这些入口不变，将 512 B 区间扩大到 4 KiB，只有 5,951 个样本的源 PC 可能新增至少一个可直连的已列出目标，约占全部样本 3%。这仍计入未走的分支和调用后的续点，实际少走的分派次数可能更少。扩大到 8 KiB 只有 6,477 个候选样本。
* 高频入口中，返回块有 19,565 个样本，间接调用有 11,494 个。按样本数乘 128 再除以 12，估计每间隔约有 208,693 个返回块、122,603 个间接调用块。只扩大静态区间无法解决动态去向。
* 对 0x714C37 双块扫描及四条复制循环另跑原有差分基准。按实测每块成本乘对应估算块数，五条循环合计约 1.45 ms，扫描约占 0.80 ms。基准是连续长循环，实际短循环的入口、尾部和访存成本可能不同。

为测试动态目标顺序的影响，选择四个仅执行同一条 RET 的热块。栈上每个去向出现 65,536 次，计时前写入。每轮一个 `run(262144)`，核对预算、末块、最终 EIP 和 ESP。轮换三种顺序，预热 3 轮、计时 15 轮，取每进程中位数再跨三个进程取中位数。Node 25.6.0 上按目标分组为 5.769 ns/块，固定循环 6.421 ns/块，固定种子打乱 13.969 ns/块。按高频返回块的估计数量折算，分组和打乱相差约 1.71 ms/间隔。此值仅表示对顺序的敏感度，不能当作游戏耗时或可节省的时间。真实游戏的返回块通常还执行其他指令，目标分布未知，后台有 Node 负载。

下一轮优先在退役采样命中返回或间接调用时配对记录 `last()` 与 `pc()`，统计每个源 PC 最常见去向的覆盖率。只有去向足够集中，才值得试验核对实时 EIP 后直连已译目标。需继续保留动态失配回退、预算、故障和导入边界。本轮没有更改运行时，未测 Chrome 帧率。

复测命令如下。循环基准两端使用同一份 Wasm，合并每进程的两个计时样本。

```sh
for i in 1 2 3; do
  node tools/perf/scene_returns.mjs build/post generated/post
  node tools/perf/scene_loops.mjs build/post build/post
done
```

## 采样实际返回地址与间接调用去向

[配对采样结果](../reports/tes4-1.0.228-cb6aa2fb/scene-targets.json)来自 416,078 块、cd36b33a 构建。Node 模拟显示的新游戏角色创建场景，12 个间隔、6,903 次绘制。原周期 128 块，只有 `run(n)` 用尽预算时才记录最后退役块的 `last()` 和刚写入的 `pc()`，未另执行指令。共 199,461 对。按时间先后用前 99,730 对统计每个源 PC 的目标频率，同频时选低地址。其余 99,731 对用于验证，分母包含训练时没见过的源。

| 退出类型 | 验证样本 | 首选命中率 | 前两项 | 前四项 | 首选且两端均为已选热块 | 筛选后命中数 |
|---|---:|---:|---:|---:|---:|---:|
| 返回 | 10,415 | 69.69% | 81.72% | 90.25% | 51.45% | 3,523 |
| 间接调用 | 6,225 | 95.71% | 98.30% | 98.43% | 65.25% | 3,996 |
| 间接跳转 | 144 | 63.19% | 74.31% | 81.94% | 34.03% | 49 |

只选两端都已在热区间且首选目标在前半至少命中 10 次、占该源至少 80% 的边。共 138 条，后半命中 7,568/16,784 次。间接调用 0x6D817D → 0x6E03F0 命中 584/584，返回 0x6E0446 → 0x6D8197 命中 606/629。数据支持优先试验间接调用。直连仍须核对实际 EIP、预算和故障。同一场景内的验证不能代表换地图后的命中率，也不能据此推算帧率。

以下命令用匹配的构建与导出目录采样。`--profile-targets` 只在开启块采样时生效。完整跟踪留在本机，仅保留统计结果。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img node tools/trace.mjs build/post \
  generated/post/initializers/initializers.json --trace-forms --unregistered-graph \
  --trace-new-game --no-world-fx --trace-scene --link-scene --profile-scene \
  --profile-targets > build/scene-targets-local.json
.venv/bin/python -m tools.perf.scene_targets build/scene-targets-local.json generated/post
```

## 动态目标直连试验

在上述 416,078 块源码的独立副本中增加 `run_edges` 入口。沿用原查表与已验证的区间函数。区间返回时，只有末块在 138 个预测源内、实际 EIP 等于预测地址、仍有预算且无故障时才直接进入目标区间。扣除一个块预算，若目标区间拒绝入口则退回该预算。只尝试一次，不递归串接。原 `run` 及生产生成器均未更改。以下命令需要与采样时源映射相同的目录，或用新的匹配报告重新选边。

```sh
.venv/bin/python -m tools.perf.edge_trial generated/post \
  reports/tes4-1.0.228-cb6aa2fb/scene-targets.json generated/edge-trial
./build.sh wasm --source generated/edge-trial --output build/edge-trial --cache build/obj-cache
node tests/perf/fixtures/edge_trial.mjs build/edge-trial
```

独立重建的 Wasm 与测试版逐字节一致。75 次 CPU 和栈差分覆盖预算切分、间接调用和返回预测命中、目标变化、动态导入与非法 PC。另将原有区间、短循环和容器差分的候选入口换为 `run_edges`，3,840 项通过。

[实绘间隔与同步执行](../reports/tes4-1.0.228-cb6aa2fb/scene-edge-trial.json)使用无头 Chrome 159、WebGPU 640×480 角色创建场景，两次独立配置顺序运行 `--packed --scene-timing 120`。临时测试路由在每次 Present 返回后按下一帧序号模 4 切换同一模块的 A（`run`）和 B（`run_edges`）。统计第 4 至 119 帧，每种次序 29 组。同期有其他任务在运行，后台负载未隔离。单位 ms。

| 次序 | 分支 | 平均间隔 | P50 | P95 | 最长 | 平均同步执行 |
|---|---|---:|---:|---:|---:|---:|
| ABBA | A | 35.49 | 35.00 | 40.90 | 42.80 | 35.45 |
| ABBA | B | 35.54 | 34.95 | 40.20 | 44.60 | 35.39 |
| BAAB | A | 37.32 | 37.05 | 41.50 | 45.20 | 37.21 |
| BAAB | B | 36.97 | 36.70 | 39.10 | 42.90 | 36.92 |

合并平均间隔 36.41 → 36.26 ms，差 0.15 ms。按次序分别有 15/29 和 19/29 组更快。ABBA 的均值和最长间隔反而增加，不能确认稳定改善。两次均有 63,720 次可编程绘制、6,291 次提交及 65,536 B 新到达数据，A、B 各 0/116 个间隔达到 16.67 ms。只测提交间隔。此实现仍在区间返回后检查末块并重新进入目标的区间分派，较高的目标命中率没有转化为明确的帧耗收益。仅保留独立性能试验，不纳入正式构建。

## 把调度决策前移到导入绑定的对照

[分项与帧间隔](../reports/tes4-1.0.228-cb6aa2fb/scene-turns.json)使用 418,666 块、a59f039a 构建。基线 A 在每个 stdcall 完成后进入调度器，按符号查找是否立刻让出 CPU。候选 B 在绑定时预先记录四个让出符号，成功写回后直接保存 PC、调用位置、ESP 并计入量子，运行时不再为这一事件调用通用的 after。回调、等待、CPU 查询和线程退出仍走通用路径。

新增 `scene_turns.mjs`，用真实 Wasm stub、完整 `runtime.step(65536)` 和一个额外挂起线程，在每个循环中依次执行进入临界区、获取线程号、原子加减与离开临界区。每次核对线程、返回地址、EAX 和栈清理，每轮检查锁、计数器、切换次数及五种导入统计。两侧共享编译结果，各用独立的 Wasm 实例。另测原版 CRT 查询路径。以下命令用环境变量 base、candidate 指向待比的两个宿主目录。省略两个目录可在单版本上做重复性测试。

```sh
node tools/perf/scene_turns.mjs build/post "$base" "$candidate"
node tools/perf/scene_turns.mjs build/post "$candidate" "$base"
node tests/host/thread_context.mjs build/post
```

Node 25.6.0 每进程交错预热 3 轮、计时 17 轮，正反向各四个进程，取各进程中位数再取中位数。每轮 10 万次场景导入为 5.50 → 4.91 ms。用 `tools/perf/tls.mjs` 另测 10 万次 CRT 查询，加 `--worker` 时 22.24 → 19.08 ms，单任务四个进程为 16.06 → 14.81 ms。独立的双线程测试在 Wasm 调用前装入真实导入帧，验证创建线程后让出、32 次调用后切换以及 Sleep(0) 后再次让出，两版均通过。

Chrome 159 无头 WebGPU 640×480 角色创建场景，`--packed --scene-timing 120`。临时路由按下一帧序号模 4 切换调度路径，统计第 4 到 119 帧共 29 组。首次 ABBA 计时与室外 Chrome 回放重叠，出现 152.5 ms 长帧，单列记录。低负载比较采用 BAAB 和随后补测的一次 ABBA。另以无切换的 B 测第 3 到 120 帧。单位 ms。

| 次序 | 分支 | 平均间隔 | P50 | P95 | 最长 | 平均同步执行 |
|---|---|---:|---:|---:|---:|---:|
| ABBA 并发 | A | 51.16 | 46.10 | 82.20 | 152.50 | 51.04 |
| ABBA 并发 | B | 47.44 | 44.80 | 78.30 | 92.00 | 47.35 |
| BAAB | A | 33.09 | 32.90 | 34.70 | 42.40 | 32.94 |
| BAAB | B | 33.25 | 33.20 | 34.80 | 41.00 | 33.20 |
| ABBA 补测 | A | 38.48 | 37.65 | 44.90 | 47.90 | 38.43 |
| ABBA 补测 | B | 37.55 | 36.65 | 43.20 | 45.40 | 37.38 |
| 独立 | B | 34.38 | 33.70 | 40.30 | 60.10 | 34.29 |

低负载两轮分别有 9/29、23/29 组更快，合并平均间隔为 35.79 → 35.40 ms。候选独立测量 0/118 个间隔达到 16.67 ms。四次均有 63,720 次可编程绘制、6,291 次提交和 65,536 B 新到达数据，未测显示器实际输出。BAAB 与补测 ABBA 的改善方向不一致，不能由此断言 Chrome 帧率稳定提高。保留 B 的依据是场景 Win32 导入及带工作线程的 CRT 查询在各自全部八个正反向进程中耗时均降低。单独的双线程测试和 350 项宿主测试通过。

## Chrome 室外步行的同步开销

`tools.perf.walk_costs` 在独立无头 Chrome 中复用室外验收。仍要通过实际 Continue、自动存档、移动、图像和音频检查。只对本次内存路由加计时，不修改源文件、试玩服务、正式报告和预览。诊断入口如下。保留闸门快存缓存，本机镜像与缓存要求见 [Chrome 从闸门快存到室外](saves.md#chrome-从闸门快存到室外)。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
.venv/bin/python -m tools.perf.walk_costs --from-wasm "$key" \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --stride 8 --output build/walk-costs.json
```

从按下 W 的 Present 起核对全部 44 个间隔。跳过头两个，之后奇数间隔计时，偶数间隔作邻近对照，共 21 对。间隔减去显式 I/O 等待、线程让出与图像读回等待得到 `runUs`。其中 `guestUs` 测驱动 run 调用，`drawUs` 测最外层绘制回调，含固定功能的 `fixedUs`，嵌套调用不重复计。其余 `otherUs` 包括 JS 宿主、输入和诊断、计时器及未单列的停顿。各项都是墙钟时间，未单独测 GPU 或操作系统 CPU 时间。

默认 `--stride 1` 逐次计时。`--stride 8` 仍执行并计数每次调用，在每组八次中以固定种子的伪随机偏移选一次，耗时乘八。最后不足八次的一组也使用相同的抽中概率。绘制始终逐次计时。估算只适合看多帧平均，单帧的余量可能为负，报告不截断。可加 `--restart` 分别返回 exit、reload 两次测量。下表只测首次从闸门到室外。

[逐间隔报告](../reports/tes4-1.0.228-cb6aa2fb/walk-costs.json)使用 418,666 块 a59f039a、Chrome 159、M1 Pro、640×480 WebGPU 及实时静音 Web Audio。两次成功运行均通过原验收。后台存在其他 Chrome 回放，控制帧仍有等待计时与原诊断，不能把跨进程差值归因于某项单独改动。单位 ms，表内均为各自 21 个间隔的平均值。

| 计时 | 探针同步余时 | Wasm 入口 | 绘制 | 其他 | 对照同步余时 | 对照 I/O | 探针与对照同步差 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 全量 | 74.22 | 47.51 | 4.26 | 22.45 | 57.09 | 2.58 | 17.13 |
| 每八次取一 | 61.91 | 49.79 | 4.69 | 7.43 | 59.61 | 0.76 | 2.30 |

全量运行每个探针间隔平均进入驱动 59,787 次、绘制 724 次。每八次取一时平均进入驱动 59,426 次，计时 7,428 次，绘制 719 次。抽样组有两个间隔估算的其他耗时为负，表中的 49.79 ms 含计时与 JS 入口开销，只表示量级。两轮均为 0/44 达到 16.67 ms 预算。即使全量测量有明显扰动，两轮的主要开销均集中在驱动执行，显式 I/O 和绘制提交只能解释一小部分。下一步宜先在同一段室外路线采集退役块分布，比较室内与室外热点。

第一次抽样尝试在场景第 396 帧遇到[未映射地址 0x701C70](../reports/tes4-1.0.228-cb6aa2fb/walk-costs-unmapped.json)。同一 Wasm 再跑一次通过，表中只列成功的完整步行间隔。重启模式在本轮只做模拟结果与路由测试，未纳入上述数据。

### 播放循环的同步导入返回

播放 Worker 改用 `runtime.poll`。有线程调度且同步导入成功提交时，只返回冻结的 `{handled:true}`。寄存器回写、调用次数、调度器记录的调用点和让出时机照旧。没有观察者的 `run` 也使用此路径。需要每次成功调用的独立对象时使用 `step` 或传入 `observe`。阻塞、错误、预算耗尽和其他停点仍带完整信息。

用改动前后的两个宿主目录正反交替测试，各三次。Node v25.6.0，Wasm SHA-256 前缀 `ec91a946266e`，每进程预热 3 轮后取 17 轮中位数。`--poll` 在旧版回退到 `step`，两侧均从寄存器检查 EAX、返回地址和栈清理。每 10 万次五类导入的六组中位数由 4.936 降至 4.518 ms，各组耗时比为 0.909、0.917、0.909、0.916、0.913、0.926。完整 `step` 对照为 4.913 → 4.947 ms。另测 10 万次 CRT TLS，正反两组无观察者时分别为 15.02 → 13.83 和 15.18 → 13.93 ms，带观察者时为 19.25 → 19.54 和 19.29 → 19.62 ms。观察路径有小幅变慢的风险。

```sh
node tests/perf/scene_poll.mjs build/post
node tools/perf/scene_turns.mjs build/post "$base" "$candidate" --poll
node tools/perf/scene_turns.mjs build/post "$candidate" "$base" --poll
```

上述测试只覆盖宿主边界。室外每间隔 59,426 次驱动入口包含其他类型的停点，不能直接折算为页面每帧节省时间。本轮未复测 Chrome。

### 简化同步导入返回时的分支

同步导入在 `turn` 调用 `host.handle` 成功后直接返回，省去一层函数调用和根据事件字段再次判断调度器是否已计次的步骤。CPU 查询、回调恢复和其他停点单独处理，保留原有调度、错误、预算和线程退出路径。用 `tests/perf/scene_poll.mjs` 在修改前后分别核对未绑定动态槽、RDTSC、回调往返、I/O 挂起重试及双线程让出。

基线为 15bed3a。沿用上一节的 Wasm、Node 和正反交错方法，各测六个进程。表内为每进程 17 轮中位数再取中位数，单位 ms。CRT 使用 `node tools/perf/tls.mjs build/post "$base"` 以及带 `--worker` 的版本，反向时用基线脚本加载候选宿主。

| 每轮工作 | 基线 | 本版 | 六组本版与基线耗时比范围 |
|---|---:|---:|---:|
| 五类导入 10 万次，poll | 4.408 | 4.191 | 0.926–0.990 |
| 五类导入 10 万次，step | 4.846 | 4.563 | 0.916–0.977 |
| 原版 CRT TLS 查询 10 万次 | 13.905 | 13.376 | 0.936–0.993 |
| 原版 CRT TLS 查询 10 万次，挂起线程和事件历史 | 19.938 | 18.751 | 0.932–0.970 |

各组均有下降，幅度受先后顺序影响。此改动只减少每次入口的宿主开销，不改变入口次数。没有测量 Chrome 帧时间，不能据此推断室外场景的实际收益。

### 复用未变化的像素采样器状态

[室外步行抽样](../reports/tes4-1.0.228-cb6aa2fb/walk-costs.json)平均每间隔 719 次绘制。[角色创建样本](../reports/tes4-1.0.228-cb6aa2fb/scene-blocks.json)的 6,903 次绘制伴随 10,526 次 SetSamplerState。原来每次可编程绘制均为每个采样器查表、校验和解码 LOD 偏移。现在每台设备保留 16 个槽的解码结果，写入改变原始值时只使对应槽失效。每条命令独立复制这些字段，仍逐次读取纹理，检查资源可用性、立方体类型和渲染反馈。固定管线沿用原逻辑。

Node v25.6.0 下用基线 f5c5d04 和当前宿主，按下列命令交换顺序运行三组。末两个参数为采样器数与每次绘制前改变的槽数，每个变化槽另有一次写入相同值。每进程交错预热 3 轮，计时 17 轮，表中为每轮 10,000 次绘制的六个进程中位数再取中位数，单位 ms。

```sh
node tools/perf/draw_samplers.mjs "$base" . 4 1
node tools/perf/draw_samplers.mjs . "$base" 4 1
```

| 槽数 | 改变槽数 | 基线 | 本版 | 更快进程 |
|---:|---:|---:|---:|---:|
| 4 | 0 | 3.871 | 1.943 | 6/6 |
| 4 | 1 | 4.443 | 3.039 | 6/6 |
| 4 | 4 | 5.600 | 5.436 | 6/6 |
| 1 | 0 | 2.123 | 1.602 | 6/6 |
| 1 | 1 | 2.661 | 2.533 | 5/6 |

测试覆盖 JS 状态写入和 indexedDraw 命令解码，纹理与提交目标为替身。室外各绘制的采样器数与实际变化比例未知。没有测量 Wasm、Chrome 或 GPU，无法据此推断整帧改进。

### 下水道出口外的退役块分布

[室外 44 个间隔的分帧样本](../reports/tes4-1.0.228-cb6aa2fb/walk-blocks.json)使用 418,706 块的 a559c930、Node 25.6.0 模拟显示和独立临时存档。从闸门检查点 Continue，正常点击出门，在室外 HUD 恢复后按 W 24 帧并松开 20 帧。沿用原路线的任务、护符、位置与输入轮询校验。命令只在该 Node 子进程内给诊断入口加探针。

```sh
export REOBLIVION_IMAGE="$PWD/../retro-gaming-site/game/oblivion.img"
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
.venv/bin/python -m tools.perf.walk_blocks --from-wasm "$key" --output build/walk-blocks.json
```

在按下 W 的 Present 后开始，在松开 20 帧后的 Present 结束。驱动入口按调用方的原预算计数。以均值 128 的几何间距拆分预算，内部采样边界不返回调度器。只在预算正常耗尽时读取最后退役的 PC 和实际后继。总计 2,960,030 次入口、32,214 次绘制、1,162,785 个样本、17,612 个不同块。原 1,238 个区域入口覆盖 39.05% 的样本。宿主完成 2,959,179 次调用，前五项仍为引用计数增减、线程号和临界区进出。

| 区间 | 原驱动入口 | 退役块样本 | 0x459310 与 0x459314 | 0x691E70 与 0x691E90 |
|---|---:|---:|---:|---:|
| 间隔 1 | 349,084 | 423,631 | 270,425 | 6,387 |
| 间隔 2 至 44 合计 | 2,610,946 | 739,154 | 0 | 62,569 |

首间隔的 DWORD 查找循环占该间隔样本的 63.84%，其余间隔未见。后 43 个间隔平均约 60,720 次入口，字节搬运循环占这部分样本的 8.46%，全程出现于 20 个间隔。另一条 0x714C37 与 0x714C3B 的查找循环每帧都有，已在原有直连区域内。首次独立预跑同样观察到前两对未直连循环，分别为 269,485 和 61,999 个块样本。

按样本顺序等分，使用源码映射的静态后继和实际目标交叉核对。只看前半，将缺失的桶内边按频次排序，最多补 64 个入口且不超过 255 个桶。前半可新增 372,471 条样本内直连边，后半仅 53,277 条，其中 43,519 条来自 0x691E70 与 0x691E90。前后半按样本量划分，首间隔会显著影响排序。选择少量高频循环比根据全程总数直接扩展全部候选更值得先测。边数表示代码布局允许的静态连接，真实执行仍检查预算、故障与 EIP。

同机有 Chrome 长测，Node 路线与 Chrome 的负载和时间推进不同，样本频次也不等于耗时。首间隔的突增不能直接归因给 Chrome 的某一帧。

### 可选的室外查找和搬运循环直连

`--walk-regions` 仅用于已启用大范围区域的 post-window 导出。按上节前半样本中排名最高的四条未直连桶内边，增加 0x459310、0x459314、0x691E70 和 0x691E90。保留每个块的原译文，在同一 512 字节区间内按实际 EIP 跳转。每个后继仍单独扣减预算并更新最后 PC，遇到故障或预算耗尽即退出。没有把逐字节读取改为批量复制，源和目标重叠时的读取次序不变。默认构建保持原样。

在上述检查点和镜像环境下，使用与 `generated/post` 相同的 `generated/arena1024` 输入。两版的源文件清单只有 driver.cpp 与 regions.cpp 的摘要不同。候选通过独立构建校验，增加 1,466 字节。以下命令从仓库根目录执行，基线为 a559c930。循环测试交换两个目录的先后顺序，各测三次。

```sh
.venv/bin/python -m tools.export.refine --source generated/arena1024 --output generated/walk --post-window --walk-regions
JOBS=1 .venv/bin/python -m tools.build_client --source generated/walk --output build/walk --cache build/obj-cache
node tools/perf/walk_loops.mjs build/post build/walk
node tools/perf/walk_loops.mjs build/walk build/post
.venv/bin/python -m tools.perf.walk_blocks --from-wasm "$key" --time-build build/post --output build/walk-base.json
.venv/bin/python -m tools.perf.walk_blocks --from-wasm "$key" --time-build build/walk --output build/walk-candidate.json
```

[循环差分和两次完整回放数据](../reports/tes4-1.0.228-cb6aa2fb/walk-loops.json)。在两个真实 Wasm 实例之间逐次比较短循环每个可能的预算拆分、提前命中、源耗尽、未对齐和重叠。1,284 项检查覆盖 CPU 的所有字节、可写测试区、状态和最后 PC。原场景区域另做 780 项差分，线程上下文与轮询停点回归通过。

| 循环 | 每次迭代数 | 基线 ms | 候选 64bdb87e ms |
|---|---:|---:|---:|
| DWORD 查找 | 8 | 0.2375 | 0.0608 |
| DWORD 查找 | 256 | 4.3494 | 1.3366 |
| 字节搬运 | 8 | 0.1723 | 0.0728 |
| 字节搬运 | 256 | 4.9250 | 1.8081 |

每轮 1,000 次完整循环，交错预热 3 轮，计时 17 轮后取中位数，表中再对六个进程取中位数。以下为另两次 Node 模拟显示的完整室外路线。只在 Present 读时钟，仍计入口次数，但不拆分预算采样。P95 使用最接近秩法。时间单位 ms。

| 构建 | 首间隔 | 后 43 间隔平均 | 全程 P50 | 全程 P95 | 入口次数 | 绘制次数 |
|---|---:|---:|---:|---:|---:|---:|
| 基线 | 931.937 | 68.792 | 67.744 | 88.534 | 2,958,197 | 32,233 |
| 候选 | 628.964 | 59.279 | 55.891 | 78.890 | 2,983,136 | 32,616 |

两版均通过实际出门、行走与松键检查。基线先跑、候选后跑，各一次，同时另有 Chrome 长测。移动距离分别为 179.205 和 162.436，实际工作量和同机负载有差异。首间隔缩短约 303 ms 仍需复测，不能把全部差异归给直连。两次均为 0/44 达到 16.67 ms。本次未用 Chrome 验证候选，不改变正式构建。

### 精确保留预算的循环批处理实验

`--walk-prefix` 与 `--walk-regions` 合用。除上节的 0x459310 和 0x691E70 循环，还覆盖每个间隔都出现的 0x714C37。导出和独立构建均检查六个原始译块和辅助代码的 SHA-256。指令译文改变时拒绝沿用专用逻辑。与直连基线 64bdb87e 相比，候选 f3aeae95 的 384 个对象中只有 regions.cpp.o 改变，Wasm 增加 1,029 字节。

只批量执行会回到同一个循环头的完整迭代，每次迭代扣两块。最后的头部比较仍由原译文执行，覆盖算术标志、最后 PC 与精确退出位置。查找在命中前停下，并预先检查下一次原始比较的读范围。字节搬运限制在源未耗尽、目标计数未满的范围内，保留当前栈上的游标。越界、重叠、涉及游标或栈参数、存储监视与脏页跟踪时保留逐块执行。单步预算始终执行原译文。

```sh
.venv/bin/python -m tools.export.refine --source generated/arena1024 --output generated/prefix --post-window --walk-regions --walk-prefix
JOBS=1 .venv/bin/python -m tools.build_client --source generated/prefix --output build/prefix --cache build/obj-cache
node tools/perf/walk_loops.mjs build/walk build/prefix --prefix
node tools/perf/walk_loops.mjs build/prefix build/walk --prefix
.venv/bin/python -m unittest tests.test_walk_prefix tests.test_scene_regions tests.test_build_client tests.test_walk_blocks
```

[逐轮对照和室外计时](../reports/tes4-1.0.228-cb6aa2fb/walk-prefix.json)。沿用上一节的 1,000 次调用、17 轮、六进程交错顺序，单位 ms。2,568 项差分包含每个短循环的所有预算拆分、提前退出、双向重叠和数据源别名到栈游标的情况。原场景循环和区域另通过 1,683 和 780 项差分。原生辅助函数测试覆盖监视、脏页、地址溢出和末次比较越界。

| 循环 | 迭代数 | 直连 | 批处理 |
|---|---:|---:|---:|
| 0x459310 查找 | 8 | 0.0616 | 0.0320 |
| 0x459310 查找 | 256 | 1.3675 | 0.1397 |
| 0x714C37 查找 | 8 | 0.0694 | 0.0417 |
| 0x714C37 查找 | 256 | 1.5701 | 0.1475 |
| 0x691E70 搬运 | 8 | 0.0750 | 0.0371 |
| 0x691E70 搬运 | 256 | 1.9507 | 0.0386 |

完整路线使用上一节的 `--time-build`，依次为 build/prefix、build/walk、build/walk、build/prefix。下面只列四次完整通过移动校验的运行。第三次的首次尝试虽收到路线结束事件，未取得经校验的室外 movement，原参数重跑。候选的早期版本 dc870c56 尚未收紧末次读取的保护，其调试计时未纳入。测量用 Node 模拟显示，未对 Chrome 帧率做推断。

| 顺序 | 首间隔 | 其余 43 间隔平均 | 全程 P50 | 全程 P95 | 绘制 | 前进距离 |
|---|---:|---:|---:|---:|---:|---:|
| 批处理 | 674.071 | 67.321 | 64.087 | 88.501 | 32,256 | 185.500 |
| 直连 | 744.583 | 75.965 | 74.352 | 99.315 | 32,081 | 211.930 |
| 直连 | 693.693 | 75.598 | 67.725 | 191.353 | 32,211 | 178.801 |
| 批处理 | 627.575 | 71.916 | 69.599 | 91.674 | 32,297 | 191.855 |

两组首间隔平均 719.138 → 650.823 ms。分别合并剩余 86 个间隔，平均 75.782 → 69.618 ms，P50 为 70.144 → 68.579 ms，P95 为 98.337 → 86.307 ms。第二对全程 P50 上升，且同期另有 Chrome 长测、宿主开发与其他任务，路线距离和负载不完全一致。两版均 0/88 达到 16.67 ms，不能把均值差当作稳定增益。批处理仍为显式可选。

### 单独采样室外持续步行

[采样及所选入口](../reports/tes4-1.0.228-cb6aa2fb/walk-steady.json)使用上节 f3aeae95。等第一个室外间隔结束才开始采样，避免首帧的长查找主导排序。其余 43 个间隔共 30,763 次绘制，2,611,064 次 Wasm 入口，716,788 次退役块抽样，15,765 个不同源地址。按抽样顺序均分两段。前半段用于选址，后半段只评估覆盖量。

| 按源映射声明和 512 字节区间分类 | 前半段 | 后半段 |
|---|---:|---:|
| 区间内已有直连 | 164,774 | 171,126 |
| 区间内尚未直连 | 82,865 | 74,750 |
| 跨区间的静态目标 | 34,339 | 32,586 |
| 未列入静态后继的地址，含导入 | 76,416 | 79,932 |

选前半段出现至少 20 次的区间内未直连边，按各区间的累计命中补满现有单字节索引。增加 846 个译块入口，共 2,088 个，覆盖 255 个区间。后半段多覆盖 46,971 条样本边，占全部后半段样本的 13.11%。门槛降至 5 次需增加 1,561 个入口，后半段只再多覆盖 4,723 条。该比例估计相邻块之间可避开的分派机会，不能按比例折算执行耗时。

仅在独立的源快照上生成新分派。沿用上节生成的 prefix 和室外路线的 key，复采样与采用已记录的选址可分别运行。静态后继仍由原始 source-map 决定，采样数据只选择地址，不提供任何替代译文。构建继续检查每个入口、辅助代码及分派文件。两次独立构建的 Wasm 和 objects.json 逐字节一致。对照 f3aeae95，e2852120 仅 driver.cpp.o 和 regions.cpp.o 改变，Wasm 增加 341,741 字节。

```sh
.venv/bin/python -m tools.perf.steady_regions --from-wasm "$key" --build build/prefix \
  --source generated/prefix --output build/steady-selection.json
.venv/bin/python -m tools.perf.steady_regions --source generated/prefix \
  --expand reports/tes4-1.0.228-cb6aa2fb/walk-steady.json --output generated/steady
JOBS=1 .venv/bin/python -m tools.build_client --source generated/steady --output build/steady --cache build/obj-cache
node tools/perf/steady_paths.mjs build/prefix build/steady
node tools/perf/steady_paths.mjs build/steady build/prefix
```

[路径对照和逐间隔记录](../reports/tes4-1.0.228-cb6aa2fb/walk-steady-times.json)采用合成来宾输入调用实际译块。每种停点前后逐个拆分预算，对照 CPU、PC、最后块、停止原因和局部内存，含提前返回、虚调用、空指针与非空子节点和复制分支，共 460 项。另通过 2,568 项步行循环、780 项区域和 1,683 项场景循环差分。下表为六个进程交替交换加载次序，每个进程先预热三轮，再测 17 轮，报告各进程中位数的中位数，单位 ms。

| 起点和路径 | 每轮调用 | prefix | steady |
|---|---:|---:|---:|
| 0x4D8220 虚调用 | 40,000 | 4.392 | 1.141 |
| 0x41D137 返回 | 40,000 | 1.051 | 0.802 |
| 0x700B80 遍历 32 个空节点 | 2,000 | 1.035 | 0.542 |
| 0x700B80 遍历 32 个浮点值相等的节点 | 2,000 | 1.782 | 0.880 |

室外计时沿用 `--time-build`，关闭块采样。依次测试 prefix、steady、steady、prefix。第三次的初次尝试未取得合格的室外移动记录，原参数重跑，表中只计四次完整回放。单位 ms。

| 顺序 | 首间隔 | 后 43 间隔平均 | 后 43 间隔 P50 | 后 43 间隔 P95 | 绘制 | 前进距离 |
|---|---:|---:|---:|---:|---:|---:|
| prefix | 825.967 | 83.911 | 79.213 | 123.598 | 31,627 | 250.360 |
| steady | 697.095 | 93.988 | 90.503 | 137.163 | 31,841 | 274.899 |
| steady | 479.374 | 61.110 | 58.148 | 75.660 | 32,783 | 166.029 |
| prefix | 653.436 | 65.678 | 65.739 | 79.923 | 32,208 | 179.420 |

两版本各 88 个间隔均未达到 16.67 ms。首间隔平均 739.702 → 588.235 ms。分别合并后 86 个间隔，P50 为 72.474 → 68.505 ms，平均 74.795 → 77.549 ms，P95 为 110.404 → 121.187 ms。各轮启动时 host、trace 和 gate_input 脚本的组合摘要一致，但机器上同时有 Chrome、其他 Node 任务以及独立构建，前后两对的负载和前进距离有明显差异。分路径加速可以复现，整段时延收益未稳定复现。保留为独立可选构建。

### 同一条室外路线内交替分派

上节各进程的背景负载和移动距离相差较大。新工具把 prefix（A）和 steady（B）的入口放进一个仅用于对照的模块。两个源快照除区域函数与路由外必须完全相同。两条路径共用同一份 CPU、来宾内存和宿主状态，每次 Present 后只改下一间隔将调用的函数。脚本逐间隔核对选定函数的调用次数与原驱动入口计数，遇到观测缺口就报错。两个入口与各自单独构建分别通过 460 项路径差分。

```sh
.venv/bin/python -m tools.perf.paired_walk build --prefix generated/prefix --steady generated/steady \
  --output build/paired --cache build/obj-cache
for order in ABBA BAAB; do
  .venv/bin/python -m tools.perf.paired_walk run --build build/paired --order "$order" \
    --from-wasm "$key" --output "build/paired-$order.json"
done
```

[室外交错计时](../reports/tes4-1.0.228-cb6aa2fb/walk-paired.json)记录了完整 44 个间隔。两分支模块 f0028be4 的前四个间隔用 B 预热，之后每四个相邻间隔成组，比较每组 A 的两次平均耗时与 B 的两次平均耗时。计时涵盖整个模拟显示间隔，单位 ms。

| 顺序 | A 平均 | B 平均 | A P50 | B P50 | A P95 | B P95 | A / B 绘制 |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBA | 65.523 | 58.064 | 62.796 | 57.339 | 78.553 | 67.161 | 14,271 / 14,265 |
| BAAB | 64.471 | 56.819 | 61.750 | 55.231 | 72.937 | 67.030 | 14,375 / 14,377 |

反序 BAAB 的初次尝试未取得合格的室外移动记录，表中使用原参数重跑结果。两次合计 B 在 20/20 组耗时更短。各 40 个间隔的平均值从 64.997 降至 57.441 ms，节省约 11.6%。P50 从 61.750 降至 56.090 ms，P95 从 78.553 降至 67.161 ms，最长间隔从 100.691 降至 68.918 ms。两侧绘制总数分别为 28,646 和 28,642。

另一次三分支对照使用模块 b8ad69d3。临时 C 路径在 B 未命中时查找 16,384 个槽位中的 5,728 个高频地址，完整地址匹配才调用原译块，否则回退页表。取上节前半段至少两次访问的区外 PC，槽冲突时按次数降序、地址升序选择。覆盖后半段区外的 47,578 / 58,814 次采样。预热前两个间隔后，三次独立步行分别采用 ABCCBA、CBAABC、BACCAB，每种顺序七组，每个分支共 42 个间隔。

| 分支 | 平均 | P50 | P95 | 最长 | 绘制 |
|---|---:|---:|---:|---:|---:|
| A | 65.537 | 63.143 | 98.921 | 117.588 | 30,407 |
| B | 57.108 | 54.868 | 73.142 | 84.759 | 30,411 |
| C | 58.254 | 56.298 | 76.153 | 99.084 | 30,405 |

B 在 21/21 组优于 A，组内平均节省的中位数为 7.374 ms。C 在 11/21 组优于 B，中位差仅 0.009 ms，平均和 P95 均上升，已撤掉 C。第三次三分支测试启动时回放相关脚本摘要发生变化。各次测试中存在并发负载，测试组内也会因画面和路线进度变化而执行不同的工作。两组测试均为 Node 模拟显示，所有计入统计的间隔均超过 16.67 ms。实际 Chrome 数据见[独立实绘对照](walk-chrome.md)。

### 将静态直连扩大到 723 个区间

[独立采样与地址选择](../reports/tes4-1.0.228-cb6aa2fb/walk-wide.json)使用 e2852120。首个间隔过后记录 43 个间隔，2,628,972 个 Wasm 入口，31,302 次绘制，745,287 个退役块样本，15,584 个不同 PC。保留原有 2,088 个热区入口，前半样本中同区间内尚未直连、出现至少 5 次的静态边按区间累计命中数排序。按上轮估出的 723 区上限增加 2,964 个译块入口，共 5,052 个。后半样本可多直连 18,700 / 372,644 条边（5.02%）。再纳入余下十个区间只增加 34 次命中。

超过 255 个区间的实验版用 16 位无符号索引，区间仍为 512 字节，索引 0 和完整地址不匹配均回退页表。路由按元素数量检查上界。构建工具按清单中的 `u16-driver` 重建并检查路由，保留原始的逐块预算、故障及停点。默认导出参数不变。独立版 6b26739e 相对 e2852120 增加 1,355,058 字节，与 e2852120 和现役 a559c930 分别比对，384 个对象中只改动 driver.cpp.o 与 regions.cpp.o。

在 [418,710 块构建](aot-gaps.md#418710-块快照复核)上复用选址时，逐项比对原有 418,706 个入口的地址、终点、退出方式和目标，仅忽略分片文件名与行号。四个新增块均不属于选址。两份选址文件的 `selection.verifiedRegionSources` 分别记录新源映射摘要和原版选址生成的 `regions.cpp` 摘要。只有新映射匹配且重新生成的热区代码逐字节一致才接受。原采样数字与 Wasm 摘要保持原值。新 steady 和 wide 的 Wasm 分别为 `14ff89ed` 和 `ea3ae675`，通过 2,396 次单步和 481 次双步差分。插件变体 `4982b76d` 另通过 42 个排序用例。这些检查不沿用旧版帧率结论。

另在 [418,733 块构建](aot-gaps.md#418733-块快照复核)复核旧映射的 418,710 个入口，23 个新增块均在选址之外，两个选址文件均增加一组已核验的映射和热区源码摘要。该版本的 steady、wide 和插件变体分别为 `529952d4`、`be6dc3f5`、`b36301c6`。

沿用上节的 steady 源快照和闸门 key。首条命令可独立复采样，其余使用记录的选址。配对构建中 `--prefix` 表示对照入口，此处取 e2852120。

```sh
.venv/bin/python -m tools.perf.steady_regions --wide --from-wasm "$key" --build build/steady \
  --source generated/steady --output build/wide-training.json
.venv/bin/python -m tools.perf.steady_regions --source generated/steady \
  --expand reports/tes4-1.0.228-cb6aa2fb/walk-wide.json --output generated/wide
JOBS=1 .venv/bin/python -m tools.build_client --source generated/wide --output build/wide --cache build/obj-cache
node tools/perf/steady_wide.mjs build/steady build/wide generated/wide reports/tes4-1.0.228-cb6aa2fb/walk-wide.json
.venv/bin/python -m tools.perf.paired_walk build --prefix generated/steady --steady generated/wide \
  --output build/wide-pair --cache build/obj-cache
i=0
for order in ABBA BAAB BAAB ABBA; do
  i=$((i+1))
  .venv/bin/python -m tools.perf.paired_walk run --from-wasm "$key" --build build/wide-pair \
    --order "$order" --output "build/wide-pair-$i.json"
done
```

从新入口中筛出 599 个只用寄存器及分支的块。对四组寄存器初值比较 2,396 项单步，其中 1,260 项的区间索引超过 255。按基线实际后继追加 481 项区间内双步差分。各项核对 CPU 全字节、PC、最后执行块、预算停点。另通过 5,491 项既有循环、区域和路径差分。

#### 单侧预热的影响

[同模块四轮计时](../reports/tes4-1.0.228-cb6aa2fb/walk-wide-times.json)使用 db8c594c，A 为 e2852120，B 为 6b26739e 的分派逻辑。四个预热间隔只跑 B，A 第一次执行分别出现 130.204、129.375、133.446、145.666 ms 的长间隔。仅跳过前四个间隔会得到 60.251 → 54.141 ms，混入首次执行代价。为比较持续步行，以下剔除首次进入 A 所在的整个四间隔组，即各次均只用最后 36 个间隔。所有原始间隔均在报告内。单位 ms。

| 顺序 | A 平均 | B 平均 | A P50 | B P50 | A P95 | B P95 | B 较快的组 |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBA | 53.538 | 50.523 | 53.975 | 48.060 | 72.102 | 62.702 | 7/9 |
| BAAB | 56.394 | 53.913 | 56.487 | 50.989 | 64.848 | 65.311 | 8/9 |
| BAAB | 55.538 | 53.379 | 54.420 | 52.928 | 72.330 | 67.096 | 6/9 |
| ABBA | 56.851 | 55.159 | 56.197 | 52.338 | 67.955 | 68.900 | 8/9 |

每侧 72 个间隔，平均 55.580 → 53.243 ms（约 4.2%），P50 为 54.526 → 51.791 ms，P95 为 67.244 → 65.311 ms，组内平均差的中位数为 2.518 ms。分别有 4,325,769 / 4,327,848 次入口和 51,738 / 51,760 次绘制。若额外剔除第二个交错组，平均仍为 54.518 → 52.351 ms，P95 却从 62.149 升到 62.702 ms。四轮中有两轮 P95 上升，不能据此认定尾部稳定改善。全部间隔超过 16.67 ms。测试期间有并发 Node、编译与宿主修改，四轮启动时取得三种 host、trace 和 gate_input 的组合摘要，比较限制在每个进程内。

按相同方法复核上一节的双分支计时，剔除首次激活组后 prefix → steady 的平均间隔为 62.419 → 56.422 ms，18/18 组方向一致。相同处理下，三分支记录中的 A → B 平均间隔为 61.604 → 55.229 ms，18/18 组方向一致。

### 按静态跨区转移合并分派函数

[在 6b26739e 上重新采样](../reports/tes4-1.0.228-cb6aa2fb/walk-cluster.json)。持续步行 43 个间隔有 719,211 个退役块样本，3,440 种跨区静态边。后半段中 33,502 次跨区静态转移有 20,273 次直接调用。只用前半段选址，先按单条边至少命中 5 次筛选，再按两个区间间的双向总次数从高到低尝试合并。每次合并，原有入口总数不得超过 48。分组结束后补入符合条件的跨区边端点。由此增加 435 个入口，5,487 个译块所在的 866 个区间由 394 个分派函数处理。后半段中有 24,341 次跨区转移可以直连。

索引表让多个 512 字节区间指向同一个函数。目标必须在原始静态后继列表中，且运行时 EIP 匹配，才允许在函数内继续。预算、停点、异常及冷路径继续由原逻辑处理。构建拒绝不存在的区间、重复归属和链式归属，重新验证索引及每个函数。此模式仅在显式应用分组报告时启用。

```sh
.venv/bin/python -m tools.perf.cluster_walk --from-wasm "$key" --source generated/wide \
  --build build/wide --output build/cluster-training.json
.venv/bin/python -m tools.perf.steady_regions --source generated/wide \
  --expand reports/tes4-1.0.228-cb6aa2fb/walk-cluster.json --output generated/cluster
.venv/bin/python -m tools.perf.paired_walk build --prefix generated/wide --steady generated/cluster \
  --output build/cluster-pair --cache build/obj-cache
node tools/perf/cluster_paths.mjs build/wide build/cluster-pair
for order in ABBA BAAB; do
  .venv/bin/python -m tools.perf.paired_walk run --from-wasm "$key" --build build/cluster-pair \
    --order "$order" --output "build/cluster-$order.json"
done
```

复采样和应用已记录选址可分别执行。配对模块 11a326bf 经独立重建，Wasm 和对象清单逐字节一致。六条高频路径的 380 项差分覆盖预算切分、跨区调用与跳转、比较提前退出、x87、栈、完整 CPU 和局部内存。

[两轮同进程 Node 计时](../reports/tes4-1.0.228-cb6aa2fb/walk-cluster-times.json)各跳过八个间隔，包含 B 的四次预热及首个完整交错组。A 为 723 区，B 为分组版。首次采样和首次 ABBA 因缺合格的移动记录而重跑。并发有其他 Node 回放与编译，两个通过的进程启动时 host、trace 与 gate_input 的组合摘要相同。单位 ms。

| 顺序 | A 平均 | B 平均 | A P50 | B P50 | A P95 | B P95 | B 较快的组 |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBA | 56.058 | 54.662 | 52.664 | 53.704 | 80.519 | 76.587 | 6/9 |
| BAAB | 55.493 | 52.081 | 54.285 | 51.011 | 70.457 | 64.504 | 9/9 |

每侧 36 个间隔，平均 55.775 → 53.371 ms（约 4.3%），P50 为 53.331 → 52.799 ms，P95 为 72.060 → 65.209 ms。绘制 25,595 → 25,597，入口 2,157,705 → 2,157,922。首轮 P50 上升，若各多舍弃一组，平均仍下降但 P95 从 63.486 升到 65.209 ms。未验证 Chrome，所有间隔均超出 16.67 ms。此项保留为实验选项。

### 未采用区间内按字节查表

另以未合并的 723 区版本为基线，对其中至少 6 个入口的 332 个区间分别增加 512 字节索引。先检查地址所属区间，再用低 9 位查入口号，索引为零时回退。配对模块 759be2e5 通过上节的 380 项路径差分。

[Node ABBA 记录](../reports/tes4-1.0.228-cb6aa2fb/walk-byte-index-trial.json)排除前八个间隔后，每侧 18 个间隔。平均 57.706 → 57.989 ms，P50 为 54.396 → 57.156 ms，P95 为 75.956 → 73.497 ms，绘制 12,944 → 12,946。候选仅 5/9 组较快。同期有编译和其他回放。BAAB 虽收到路线结束事件，未取得合格的室外移动记录，未计入。现有数据无法确认收益，未保留字节索引实现。

### 可选的四字节字符串比较

[室外退役块采样](../reports/tes4-1.0.228-cb6aa2fb/walk-blocks.json)中，0x9683b0 的相等分支集中在首个长间隔。开箱时 0x9694f4 也频繁执行。这两条回边对四个相等且非零的字节均需八块。实验构建只批量前进完整组，每组原样扣除八块预算，保留已经计费的下一次原始比较以恢复 EAX 或 AX 及算术标志。预算不足、已发生故障、范围不足以读取这一组及下一次比较、遇到零或不等即回退。大小写折叠仍由游戏完成。构建校验十段译文和辅助代码的摘要。

使用上文生成的 723 区 build/wide 和对应的 generated/wide。计数版单独构建，不能用作计时样本。

```sh
.venv/bin/python -m tools.perf.string_prefix --source generated/wide --output generated/strings
.venv/bin/python -m tools.perf.string_prefix --source generated/wide --output generated/count --count
for name in strings count; do
  JOBS=1 .venv/bin/python -m tools.build_client --source "generated/$name" \
    --output "build/$name" --cache build/obj-cache
done
node tools/perf/string_prefix.mjs build/wide build/strings
node tools/perf/string_prefix.mjs build/strings build/wide
NODE_OPTIONS=--import=./tools/perf/string_hist.mjs .venv/bin/python -m tools.perf.walk_blocks \
  --from-wasm "$key" --time-build build/count --output build/count.json
for name in wide strings; do
  .venv/bin/python -m tools.perf.walk_blocks --from-wasm "$key" \
    --time-build "build/$name" --output "build/$name.json"
done
```

[Node 计数和差分](../reports/tes4-1.0.228-cb6aa2fb/walk-strings.json)以 6b26739e 为 A，b06c4000 为 B，仅 regions.cpp.o 改变。计数版 C 为 6023ab9e。B 和 C 均独立复建并逐字节核对对象清单。C 通过 24 次 W 轮询、松键和停步校验。sample.prefixHist 的三行分别至按键、首个间隔末和随后 43 个间隔末，每行两个 18 项计数器组，各自记录每次进入处理了 0 至 15 组、16 组以上（含 16）的次数以及实际组数。

| 阶段 | 循环头 | 进入次数 | 批量处理次数 | 合并的原始块数 |
|---|---|---:|---:|---:|
| 首间隔 | 0x9683b0 | 514,577 | 514,573 | 4,439,736 |
| 首间隔 | 0x9694f4 | 6,806 | 478 | 4,416 |
| 后 43 间隔 | 0x9683b0 | 7,645 | 7,644 | 63,696 |
| 后 43 间隔 | 0x9694f4 | 9,174 | 1,401 | 15,320 |

两入口共 20,151 项分段状态差分通过。六进程交替正反序，每进程取 13 轮中位数再跨进程取中位数。相等的 4 字节串每五万次 3.00 → 1.86、2.90 → 1.68 ms，12 字节串 5.45 → 1.95、6.62 → 1.75 ms。空串反而从 1.94 → 2.11、1.51 → 1.61 ms。首间隔合并量约占全程的 98%，微基准的加速倍数不能套用到帧率。

给上述 Node 差分命令末尾追加 `build/count.json` 可复测加权模型。它按 C 首间隔 0x9683b0 各桶的频数，用 4 × 桶号字节的相等串从完整函数入口 0x9683a0 重放 514,577 次，独立六进程均加速，中位数 31.58 → 21.11 ms。模型包含每次 Wasm 调用，未重建实际字符串、缓存或分支分布，不能据此断言首间隔节省了 10.47 ms。

最后一对独立 Node 模拟显示进程均通过移动校验，首间隔 498.705 → 448.784 ms，入口 351,791 → 351,139，绘制 1,460 → 1,465。后 43 间隔平均 62.820 → 63.599 ms，P50 为 61.549 → 61.598 ms，P95 为 72.721 → 83.274 ms，无一达到 16.67 ms。此前有四次缺少完整移动记录而排除，其中两次在松键后出现菜单 1011。通过的两个进程启动时 host、trace 与 gate_input 的组合摘要相同，但移动距离 167.990 → 157.707，整段绘制 32,232 → 32,447，且同机并行负载有变化。单次首间隔下降不足以归因，尾部变慢，未做 Chrome 验证，仅保留可选实验。

### 稳定段的相等查表路径

[室外逐间隔采样](../reports/tes4-1.0.228-cb6aa2fb/walk-blocks.json)中，0x6dff70 在首帧之后 43 个间隔全部出现，各有 164 至 220 个样本，合计 8,260 个。按平均每 128 块抽一个样本，估算每间隔进入约 24,588 次。[另一次稳定段采样](../reports/tes4-1.0.228-cb6aa2fb/walk-wide.json)中，入口、后续比较块 0x6dff83 和写回块 0x6dffbf 各有 8,460、6,686 和 6,884 个样本。这些独立频数只能指导合成输入的选择，无法精确还原分支比例。

仅在 723 区的独立配对 Wasm 里试验。保留原始首块及其索引越界分支。后续值相等且栈上标志低字节为零时合并 0x6dff83、0x6dffb2、0x6dffbf、0x6dffc3。保留两次压栈、同值写回、寄存器和标志、返回地址、最后块和四块预算。预算不足、故障、监视写入、范围检查失败、目标与保存寄存器的栈区重叠或其他出口仍走原译文。快照的译文及访存辅助代码均按摘要核对。

```sh
.venv/bin/python -m tools.perf.lookup_hit generated/wide build/lookup-pair --cache build/obj-cache
.venv/bin/python -m unittest tests.test_lookup_hit tests.test_walk_prefix tests.test_string_prefix tests.test_zone_state tests.test_paired_walk
node tools/perf/zone_state.mjs build/lookup-pair generated/wide
for order in AB BA AB BA AB BA; do
  node tools/perf/lookup_hit.mjs build/lookup-pair "$order"
done
```

[配对数据](../reports/tes4-1.0.228-cb6aa2fb/walk-lookup.json)中 A 为原有 run，B 为新增 run_prefix。复用的 zone_state 脚本恰好反向标记。专属 3,293 项与复用的 4,922 项差分通过。每轮用一笔预算串联 65,536 次真实译块返回，六进程交替先测 A 或 B，各进程预热 6 轮、取 21 轮中位数，表中为六个中位数的中位数，单位 ms。

| 输入 | 原版 | 候选 8a921562 | 候选较快 |
|---|---:|---:|---:|
| 全部相等 | 1.135 | 0.783 | 6/6 |
| 每五次一次索引越界，其余相等 | 1.019 | 0.738 | 6/6 |
| 全部索引越界 | 0.566 | 0.564 | 4/6 |

另外两版从首块开始推测，纯索引越界分别变慢 27.4% 和 6.2%，未保留。混合输入按估算频数折算仅约 0.11 ms/间隔。连续返回的合成调用没有复现游戏的缓存、出口与宿主负载，不能当作实测帧收益。本轮未运行全流程或 Chrome，未修改默认构建。

### 723 区按值传递预算与热区间判断

[先前的局部预算实验](zone-state.md)仍通过引用传入预算，再从热区写回。本轮对 723 个区间和共同分派器同时改签名，保留同模块的原版 run 作为对照。仅生成双入口测量构建。

* `budget` 沿用 CPU 和最后站点的不别名约束，直接传入并返回剩余预算，不再传预算地址。外层已经减去一块，区内最大剩余量为 0xfffffffe，可用 0xffffffff 单独表示未命中。冷区回退、每块更新最后 PC、故障停点保持原样。
* `guards` 在 [0x401000, 0x975000) 之外才执行原先的返回哨兵、导入、映像范围检查。编译期断言该区间在映像内并与哨兵、静态导入不交，生成时核对动态导入范围和原始停点代码。区间内仍精确检查入口。
* `combined` 同时使用两项改动。

```sh
.venv/bin/python -m unittest tests.test_value_budget tests.test_zone_state tests.test_paired_walk tests.test_page_dispatch tests.test_lookup_hit
for mode in guards budget combined; do
  .venv/bin/python -m tools.perf.value_budget generated/wide "build/v-$mode" --mode "$mode" --cache build/obj-cache
  for order in AB BA AB BA AB BA; do
    node tools/perf/value_budget.mjs "build/v-$mode" generated/wide "$order"
    node tools/perf/zone_state.mjs "build/v-$mode" generated/wide
  done
done
```

[Node 独立微基准](../reports/tes4-1.0.228-cb6aa2fb/walk-value-budget.json)每版通过 5,886 项差分，覆盖零和最大预算、返回哨兵、宿主入口、未映射及非法 PC、寄存器和访存路径。每套测试六进程，每进程预热 6 轮再交替 21 轮，取进程中位数的中位数。每格为原版 → 候选 ms，统一了两个脚本中相反的 A/B 命名。除 24 块循环重复 16,384 次，其他路径各重复 65,536 次。RET 使用人工排列的真实单块返回译文。

| 路径 | guards | budget | combined |
|---|---:|---:|---:|
| 0x6dff70，5 块 | 1.124 → 1.102 | 1.136 → 1.059 | 1.129 → 1.033 |
| 0x6e0080，2 块 | 0.569 → 0.542 | 0.568 → 0.563 | 0.569 → 0.522 |
| 0x6d8100，24 块 | 1.658 → 1.649 | 1.397 → 1.341 | 1.411 → 1.347 |
| 15 个热区的 RET | 0.330 → 0.333 | 0.330 → 0.359 | 0.329 → 0.360 |
| 热区、区内空洞和冷区交错 RET | 0.549 → 0.555 | 0.558 → 0.583 | 0.552 → 0.577 |

组合版 e93b0f8d 三条多块路径均为 6/6 次更快，但跨区单块与混合 RET 分别慢 9.5% 和 4.4%。其他进程共享此机，微基准不能单独证明整帧改善。未改变默认构建。

#### 组合版室外步行复核

[独立进程的逐间隔记录](../reports/tes4-1.0.228-cb6aa2fb/walk-value-times.json)为 Node 模拟显示。使用上节的组合版，A 为候选 run_prefix，B 为原版 run。两个进程均通过室外到达、24 次前进轮询、松键及停步校验。分别先用 B 运行四个间隔，再按指定顺序轮换十组。舍弃前四个间隔及首次交错组，保留各九组。下表按原版 → 候选列出 ms，P95 取升序第 ceil(0.95 × n) 项，单轮每侧 18 项时即最大值。

```sh
for order in ABBA BAAB; do
  .venv/bin/python -m tools.perf.paired_walk run --from-wasm "$key" --build build/v-combined \
    --order "$order" --output "build/value-$order.json"
done
```

| 顺序 | 平均 | P50 | P95 | 候选组均值较低 |
|---|---:|---:|---:|---:|
| ABBA | 75.73 → 71.21 | 77.22 → 68.69 | 108.64 → 128.53 | 6/9 |
| BAAB | 56.17 → 57.85 | 54.45 → 55.94 | 67.49 → 69.10 | 2/9 |
| 合计 | 65.95 → 64.53 | 60.21 → 61.86 | 92.08 → 91.66 | 8/18 |

两进程启动时的 host、trace、gate_input 组合摘要一致，机器有并行负载且两轮耗时差别明显。合计绘制 25,783 → 25,782，入口 2,151,107 → 2,154,892。候选每组均值相对原版的差值中位数为 +0.823 ms。再各去掉一组仍为 +0.329 ms。72 个计时间隔均超过 16.67 ms，反序未重现改善。未启用，未进行 Chrome 实绘测试。
