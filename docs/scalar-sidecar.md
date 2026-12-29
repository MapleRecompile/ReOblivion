# 用独立 Wasm 模块合并连续标量调用

[试验工具](../tools/perf/scalar_sidecar.py)在私有副本中加载约 1.1 KiB 的辅助 Wasm。它直接导入原模块的 memory 和 run，保留原引擎、固定布局和每次客体执行的块预算。无需重编译或覆盖游戏引擎。现役客户端仍使用原 JS 调度和宿主。

## 适用边界

- 只在固定绑定、签名正确、具备调度器和实时停点与调用点、八种标量均已绑定且不要求让出的情况下启用。普通 poll、step 和带观察器的调用保持逐次处理。
- [辅助循环](../tools/perf/scalar_sidecar.c)完成引用加减、当前线程号、GetLastError 和 SetLastError。栈和参数允许重叠，先读取返回地址和参数再写回。遇到错误地址、失去线程或非目标停点，保留未消费的客体状态，由原路径决定异常或恢复。
- 临界区和 TlsGetValue 依旧调用 JS，保留锁所有者及 TLS 分配表。每批先限制到剩余调度量子和下次玩家输入或音乐服务检查；普通导入、中断和阻塞立即结束批次。临界区争用直接传回等待事件。
- 每实例的计数与末次提交位置保存在独立 Wasm 全局变量里。正常退出一次提交调度记录，异常时只发布已完成的部分。局限于本项目的固定单线程 Wasm ABI，运行状态使用低 16 位，4099 标记整批完成。该试验不适合动态替换驱动、逐次观察或多 CPU 并发访问一份内存。

## 同一引擎上的短测

需要 Emscripten 自带的 clang、Node 及已有的栈合并版本。以下命令在仓库根目录执行。

```sh
.venv/bin/python -B -m unittest discover -s tests -p 'test_scalar_sidecar.py'
.venv/bin/python -B -m tools.perf.scalar_sidecar --pairs 3
```

复用[真实导入桩和合成调用序列](scalar-batch.md)，两端都使用 2,048 次窗口和七窗口冷却。独立实例，同一 d8300c31d256 引擎，六进程正反各三次，每进程预热八轮、计时十一轮，先取进程内配对中位数，再取进程间中位数。CPU 来自 process.threadCpuUsage。已通过栈、计数器、线程量子、等待、异常和恢复的[现有差分](../tests/perf/scalar_batch.mjs)。

| 负载 | 调用数 | 相对当前 JS 批处理的 CPU 用时 | 更快进程 |
|---|---:|---:|---:|
| 按稳定段比例混合 | 62,444 | −10.11% | 6/6 |
| 全部支持 | 48,000 | −27.81% | 6/6 |
| 全部未命中 | 48,000 | +2.06% | 0/6 |

仅将计数与寄存器逐个读回 JS 的初版在混合序列中只减少约 1.8%。改为每个已提交批次一次性回调调度器，减少跨边界读取。保留异常时的逐字段查询。以上短测不包含实际两次导入之间的游戏计算和画面提交。

## 同一实例的 Chrome 室外对照

先按[室外快速试跑](quick-soak.md)生成专用缓存。以下命令从游戏原菜单 Continue，打开原版自动档，验证角色状态、任务提示、步行输入和图像，再转镜 30 秒。独立临时配置不改已有试玩页。无需生成第二份游戏 Wasm。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
.venv/bin/python -B -m tools.perf.scalar_sidecar_soak --from-wasm "$key" \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --soak 30 --output build/scalar-sidecar-forward.json
```

[计时入口](../tools/perf/scalar_sidecar_soak.py)保留同一个玩家端批处理控制器，低命中窗口的冷却状态跨帧保存。A 使用原 JS 批处理，B 直接向辅助模块传入游戏的原始 run。每次成功 Present 后在下一轮切换，按八帧分组。每窗舍弃开头 32 个间隔和末尾不满八帧的组。客体入口数等于轮询次数减去没有运行客体代码的空转。试验核对 Present 始终为批内最后一轮，并核对各帧入口数合计、辅助模块提交数和实际绘制数。加 `--reverse-pair` 可交换两臂位置，需指定新的输出文件。

| 1080p 转镜 | B 更快组数 | 每组 A−B 中位 ms | 扣显式等待后 ms | A → B 平均 ms | p95 ms | p99 ms |
|---|---:|---:|---:|---:|---:|---:|
| [ABBABAAB](../reports/tes4-1.0.228-cb6aa2fb/scalar-sidecar-1920x1080-d8300c31d256-local.json) | 74 / 102 | 0.5125 | 0.525 | 35.554 → 34.769 | 39.0 → 38.5 | 59.5 → 44.3 |
| [BAABABBA](../reports/tes4-1.0.228-cb6aa2fb/scalar-sidecar-reverse-1920x1080-d8300c31d256-local.json) | 80 / 103 | 0.775 | 0.725 | 35.281 → 34.440 | 39.9 → 38.2 | 49.5 → 45.7 |

首轮对照两臂各计入 408 个间隔。A 与 B 分别进入客体 27,534,327 与 27,554,499 次，提交可编程绘制 340,316 与 340,337 次。候选全窗（含预热及尾组）共 28,837,607 次入口，其中 12,312,768 次标量由辅助 Wasm 本地提交。原音频验收通过，记录音乐欠载 0 次。整个混合窗口 853 个间隔，平均 28.39 FPS，全部超过 16.67 ms。扣显式等待仍计入抢占和 GPU 等影响。

反序使用新的临时 Chrome 配置，各计入 412 个间隔。A 与 B 分别进入客体 27,473,689 与 27,457,265 次，绘制 344,022 与 344,021 次。候选全窗 28,593,569 次入口中本地提交 11,720,958 次标量。859 个混合间隔平均 28.59 FPS，全部超过 16.67 ms。音频验收通过，音乐欠载仍为 0。两个 30 秒窗口都显示本地短时收益，离每帧 16.67 ms 仍有显著差距。未覆盖长时间战斗、换区或持续慢速网络。

## 本地 compact 可选入口

已有 stack-single、原始镜像和 Emscripten 环境时，可在仓库根目录启动。测试命令不启动浏览器。

```sh
.venv/bin/python -B -m unittest tests.test_compact_sidecar tests.test_play_compact tests.test_scalar_sidecar
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img \
  .venv/bin/python -B -m tools.perf.play_compact --sidecar
```

在浏览器打开 [本机压缩引擎与三页读取](http://127.0.0.1:8937/#balanced-engine-io3)。如需其他端口可追加 `--port`。无需改变存档和 Mod 配置。

[启动器](../tools/perf/play_compact.py)先检查所选单入口构建和调度对象，再核对辅助 Wasm 摘要。独立临时目录中的代码副本只用于生成三份宿主脚本。启动服务前[一次性校验并读取](../tools/perf/compact_scripts.mjs)会话包，只接受开启批处理的会话，完整摘要必须匹配 9064ff8f6455 开头的紧凑版、a7ac99989bec 开头的[虚调用版](dynamic-edges.md#独立虚调用试玩版)、e498f94dc7f1 开头的[整段查表版](lookup-batch.md)或 3bf9e7ce5856 开头的[连续虚调用版](setter-loops.md)。Web 目录及本体 Wasm 均保持原样，压缩索引、资源路由与存档命名空间不变。

- 辅助模块缺少编译工具、脚本版本不匹配或编译结果不符合已测摘要时，启动器提示并保留原 JS 批处理。脚本包在准备后被篡改、被重定向或引擎与配置不符时，服务拒绝启动。
- 用 Ctrl+C 退出，会话包和自建构建随临时目录删除。使用 `--build` 指定的现有构建仍然保留。重启时去掉 `--sidecar`、`--continuous`、`--constants` 和 `--math` 这些批处理选项可使用同一引擎的 JS 批处理。去掉所选的 `--virtual`、`--lookup` 或 `--setters` 即可恢复紧凑版引擎。

### 实际启动与退出检查

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img \
  .venv/bin/python -B -m tools.perf.check_compact_sidecar
```

[本地服务检查](../tools/perf/check_compact_sidecar.py)从空会话构建 compact 并使用系统分配的临时端口。实测耗时 52.85 秒，核对了完整下载的 9064ff8f6455 引擎、批量开关、三个服务端脚本，以及保持原样的试玩 Worker。把实际收到的脚本与新构建一起运行两项 Node 差分，涵盖异常前缀、TEB 与栈重叠、计数回绕和调度状态。全部通过，退出后连接被拒绝，会话目录已删除。该检查不打开浏览器。

## compact 与辅助模块的同实例对照

使用上文的室外缓存和 1080p 转镜路线。启动前校验辅助模块的固定 SHA-256 和本地 compact 实际引擎的 SHA-256。任一摘要不符均终止实验。启动器和计时器共用 `player_env()` 构建流程，结束或中断后清理临时目录。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
.venv/bin/python -B -m tools.perf.scalar_sidecar_soak --from-wasm "$key" \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --compact --soak 60 --output build/scalar-sidecar-compact.json
```

`--compact` 与 60 或 120 秒组合时，每满 30 秒交换下一窗的 A/B 顺序。带 `--reverse-pair` 则首先使用 BAABABBA。A 使用 compact 和 JS 自适应批处理，B 在同一份 compact 上启用辅助 Wasm。计时脚本使用本地缓存的测试存档，内存路由保留逐帧采样，未测玩家页面加载速度或 R2 网络。

[60 秒原始报告](../reports/tes4-1.0.228-cb6aa2fb/scalar-sidecar-compact-1920x1080-9064ff8f6455-local.json)使用 9064ff8f6455 引擎与 e3b3d82ec38f 辅助模块。每个窗口独立舍弃前 32 个间隔和末尾不完整的组。正值表示辅助模块节省时间。

| 窗口 | B 更快组数 | 每组 A−B 中位 ms | 扣显式等待后 ms | A → B 平均 ms | p95 ms | p99 ms |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 79 / 104 | 0.6875 | 0.600 | 35.119 → 34.169 | 38.6 → 37.9 | 48.7 → 43.6 |
| BAABABBA | 72 / 102 | 0.5875 | 0.625 | 35.358 → 34.861 | 38.2 → 37.8 | 46.3 → 46.1 |

两窗合计，A、B 各取 824 个间隔。客体入口分别为 55,747,232、55,782,092 次，绘制 690,137、690,097 次，平均耗时 35.238、34.512 ms。分别按平均耗时折算约 28.38、28.98 FPS。两侧都由交错的短片段构成，没有各自独立的连续一分钟测量。反序中 B 最慢的 1% 帧折算为 15.63 FPS，低于 A 的 17.11 FPS，最长耗时也从 74.9 增至 77.4 ms。两窗均降低平均耗时，对尾部卡顿的影响仍有波动。

包含预热、读回与尾组的完整混合窗口有 1,720 个间隔，平均 28.64 FPS。全部超过 16.67 ms，13 次超过 50 ms，2 次超过 100 ms。音乐记录欠载 0 次，最少预留 2,669 ms，单次最长读取 49 ms。临时构建在退出后已清理。

## 连续批处理与七窗口冷却

[本地对照脚本](../tools/perf/cooldown_soak.py)和[1080p 报告](../reports/tes4-1.0.228-cb6aa2fb/cooldown-1920x1080-e498f94dc7f1-local.json)固定整段查表版 e498f94dc7f1、同一个辅助模块和直接 Wasm run。A 在 2,048 步内超过 1,024 次外层轮询时，接下来七个窗口逐次轮询。B 在冷却期间也允许批处理。两边在同一批窗口边界递减冷却计数，B 在冷却期内的批数不参与下一次触发判定。每帧末尾分别取 JS 已提交和辅助模块已完成的引用加减计数。两者均保留线程量子、停点、Present、I/O、输入及音乐检查。辅助模块和引擎的字节没有变化。

每个 30 秒窗口移除前 32 个间隔和不足八帧的末组。下表的轮询次数是每帧返回外层的次数，引用次数仅计 InterlockedIncrement 和 InterlockedDecrement。

| 顺序 | A、B 各自帧数 | 轮询 A / B | JS 引用 A / B | Wasm 引用 A / B | B 更快组数 | 组均值 A−B 中位 ms |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 432 | 29,164 / 18,075 | 7,676 / 0 | 24,175 / 31,872 | 82 / 108 | 0.788 |
| BAABABBA | 412 | 29,504 / 18,164 | 7,861 / 0 | 24,024 / 31,890 | 90 / 103 | 0.975 |

A 在转向后第 3 帧平均仍有 9,144 / 9,522 次引用操作在 JS 完成，第 11 帧为 6,705 / 8,228 次。B 的入选帧均由辅助模块完成全部引用加减。每窗每种策略和偏移量仅有 8–11 个样本。调用仍须逐一执行，节省来自减少轮询与跨语言切换。不同帧的工作量有差异。

| 顺序 | 均值 A / B ms | P95 A / B ms | P99 A / B ms | 最慢 1% A / B FPS | 扣等待及让出后组差中位 ms |
|---|---:|---:|---:|---:|---:|
| ABBABAAB | 33.81 / 33.08 | 37.7 / 38.0 | 41.4 / 44.3 | 21.51 / 17.64 | 0.913 |
| BAABABBA | 35.00 / 33.88 | 41.3 / 40.0 | 54.3 / 52.8 | 15.29 / 15.49 | 0.925 |

混合全程 1,756 个间隔为 29.25 FPS，均超过 16.67 ms，22 个超过 50 ms。最长的第 914 帧处于次窗开头 B 的预热阶段，208.6 ms 中没有显式等待，仅有 1.2 ms 主动让出。保留在全程统计中。音乐欠载 0 次。首窗慢帧变差，且低命中时每次未合并的尝试也有成本，保持显式选择。

[试玩启动器](../tools/perf/play_compact.py)的 `--continuous` 自动请求 `--sidecar`。只有该会话中通过校验且成功激活的辅助模块才能关闭冷却。若启动器无法生成经校验的脚本则回退为自适应 JS，运行时不支持辅助模块时也保留原冷却。去掉 `--continuous` 并加 `--sidecar` 可恢复 A。独立版无需运行每帧的交叉对照与计数采集。

```sh
# 先按 docs/lookup-batch.md 构建 e498f94dc7f1 并准备独立测试存档
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.cooldown_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --output build/lookup-cooldown.json --build build/fps-vlook/candidate
.venv/bin/python -m tools.perf.check_compact_sidecar --lookup --build build/fps-vlook/candidate --continuous
.venv/bin/python -m tools.perf.player_cpu --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --output build/continuous-time.json --lookup --continuous --timing --build build/fps-vlook/candidate
```

### 连续批处理独立计时

[原始记录](../reports/tes4-1.0.228-cb6aa2fb/player-time-continuous-1920x1080-e498f94dc7f1-local.json)使用 e498f94dc7f1 和 `--continuous`，HeadlessChrome 159、1080p、本地 1.0.228、Continue 后室外转镜 60 秒。关闭 A/B 计数与 CPU 采样，保留验收检查点。每帧约 6.75 万步与 1.81 万次外层轮询，和对照实验 B 一致。

| 区间 | 间隔 | FPS | P95 / P99 ms | 最慢 1% FPS | 最差 10 秒 FPS | 轮询次数/帧 |
|---|---:|---:|---:|---:|---:|---:|
| 前 30 秒 | 911 | 30.30 | 36.0 / 41.8 | 18.98 | 29.6 | 18,077 |
| 后 30 秒 | 912 | 30.43 | 35.1 / 42.2 | 18.57 | 30.1 | 18,126 |

**全程 30.37 FPS，平均 32.93 ms，未达到 60 FPS。** 1,823 个间隔均超过 25 ms，6 个超过 50 ms。最长的第 595 帧为 88.7 ms，其中 54.8 ms 是主动让出。扣掉显式等待和主动让出后超过 50 ms 的两个间隔都紧跟检查点，分别位于第 1 和 912 帧。均摊显式等待 0.121 ms、主动让出 0.212 ms，余 32.60 ms，超出预算 15.93 ms。此值仍包含抢占和验收开销。

音乐到达 61 包，欠载 0 次。收到本地页数据 8,126,464 字节，少于[保留冷却的独立启动](lookup-batch.md#独立版-1080p-计时)。这两次启动相差 4.21 ms/帧，受读取量、启动次序和长帧影响。更适合判断策略本身收益的是上面的同实例组差。网络与其他场景尚未复测。
