# ReOblivion

经典版 TES IV 的 x86 静态翻译与浏览器运行实验。[实施计划](docs/plan/ReOblivion-static-recompilation-plan.md)描述目标，以下命令用于当前已实现的步骤。完整游戏尚不可运行。

## 下载桌面播放器

1. 安装 Node.js 24 或更新版本，准备支持 WebGPU 的 Chrome 或 Edge。
2. 下载 [ReOblivion-wasm.zip](https://github.com/MapleRecompile/ReOblivion/releases/latest/download/ReOblivion-wasm.zip) 并完整解压。[Releases](https://github.com/MapleRecompile/ReOblivion/releases/latest) 同时提供 SHA-256 校验文件。
3. 将英文经典版 **1.0.228** 的原始 `Data/` 和 `Oblivion_default.ini` 放入解压目录中的 `oblivion/`。也可设置 `REOBLIVION_GAME_DIR` 指向包含这两项的安装目录。游戏资源由玩家自备。
4. Windows 运行 `start.bat`，macOS 或 Linux 运行 `sh start.sh`。等待文件校验完成，用浏览器打开终端显示的地址。按 Ctrl+C 停止服务。

存档保存在当前浏览器和端口下，清除浏览器数据前请通过 Saves 导出。此版本跳过 Bink 视频，完整流程尚未验证。参见[玩家指南](docs/player.md)和[从 C++ 源码构建与发布](docs/ci-release.md)。

## 本机交互试玩

原版在 1024×768 HDR 下自动启用[开场角色创建绘制优化](docs/character-draws.md)，文档列出了测量条件、帧率和帧间隔。

有下文所列栈合并构建与 emsdk 后，可以用一条命令启动[紧凑版试玩](tools/perf/play_compact.py)。它在临时目录生成 70 处直接调用的独立 Wasm，启用批处理，并沿用栈合并版的压缩分块边界。不会覆盖默认构建。

```sh
.venv/bin/python -m tools.perf.play_compact
```

目前优先试用查表版和数学批处理。命令在仓库根目录执行。

```sh
.venv/bin/python -m tools.perf.play_compact --lookup --math
```

[本机 1080p 室外转镜 60 秒](docs/gpu-hot-path.md#独立运行与四项联合对照)新版两次独立实测为 **25.78 和 29.84 FPS**，旧版同期对照为 30.96 FPS。同实例交替测试中，新版每帧节省约 0.09–0.14 ms，尚未达到稳定 60 FPS。测试使用原版 1.0.228 和专用场景存档。完整游戏流程与远端分块传输仍需验证。

新增可选的[引用计数合并版](docs/reference-scan.md)，已包含查表引擎和数学批处理。单独 1080p 室外转镜平均 **32.66 FPS**，最差 10 秒 31.8 FPS。同实例交替开关每帧约省 0.33–0.35 ms，但两窗 P99 都变差，暂不默认启用。

```sh
.venv/bin/python -m tools.perf.play_compact --scan
```

在扫描版上继续合并[五种 D3D9 状态调用](docs/state-batch.md)可以使用以下命令。两组配对试验分别节省 0.15 / 0.20 ms。1080p 室外独立运行 60 秒平均 **33.24 FPS**，音乐欠载 0，仍未达到稳定 60 FPS。与 `--scan` 共用主 Wasm，已完整缓存时只需更新辅助脚本。

```sh
.venv/bin/python -m tools.perf.play_compact --states
```

要试用 [Wasm 矩阵和向量运算](docs/inline-math.md)，在下方命令中单独选择 `--inline-math`。它包含 `--states`。同实例交替试验的两组帧耗时差中位数分别改善 0.825 / 0.750 ms，但反序的 P99 退步。独立 1080p 转镜为 **32.96 FPS**，32 帧超过 50 ms。当前不建议仅凭这个结果切换常用版本。

```sh
.venv/bin/python -m tools.perf.play_compact --inline-math
```

要减少 WebGPU 提交次数，可以叠加 [`--merge-passes`](docs/merge-passes.md)。本机原画质 1080p 室外转镜 60 秒平均 **36.30 FPS**，同实例双序对照每帧约省 1 ms。首窗最慢 1% 有回退，默认关闭。此开关不需要更换 Wasm。

```sh
.venv/bin/python -m tools.perf.play_compact --inline-math --merge-passes
```

若换曲时画面卡住，可再加 [`--async-music`](docs/audio-starvation.md#可选的异步首包)。原版音乐等待首包时游戏可以继续执行，替换音乐的 Mod 保留原处理方式。两个选项可独立使用，均默认关闭。

要试用 [Wasm 临界区缓存](docs/lock-cache.md)，把 `--inline-math` 换成 `--lock-cache`。同实例对照每帧约省 0.36–0.43 ms，反序最慢 1% 有回退，默认关闭。下列组合在本机原画质 1080p 室外转镜 60 秒平均 **35.34 FPS**，音乐缓冲欠载为零。

```sh
.venv/bin/python -m tools.perf.play_compact --lock-cache --merge-passes --async-music
```

要节省下载量，在上面命令末尾加 [`--lean-engine`](docs/opt-driver.md)。本地主 Wasm 冷加载从 17.61 MB 降至 16.21 MB。已有完整扫描版缓存时，按相同边界升级只需 295 KB。保留原始构建，运行期间的副本移除了调试信息和函数名，排查问题时可去掉该选项。以上流量不含游戏资源。

在这个室外存档里，转镜约 101 秒时有一次明显卡顿。可试用 [`--cold-spike`](docs/cold-spike.md) 加速平时较少走到的译块。该选项需配合 `--scan`、`--states`、`--inline-math` 或 `--lock-cache`，可与精简版同时使用。移除 `--cold-spike` 即可回退。

```sh
.venv/bin/python -m tools.perf.play_compact --lock-cache --merge-passes --async-music --cold-spike --lean-engine
```

试玩器默认开启草地阴影和 HDR，阴影过滤设为 High。使用旧版引擎时，先[更新本地补充模块](docs/play-settings.md#构建与性能版兼容)。试玩器保留个人视距和光照设置，忽略旧命令中的简化画质参数。要启用 **4× MSAA**，在 Options → Video 底部的 Anti-aliasing 选择 4x，点 Return 保存并重新载入页面。原版菜单会提示 HDR 与抗锯齿的冲突。详见[个人设置](docs/play-settings.md)。

可加 [`--background-pathing`](docs/path-burst.md#本机试玩) 让游戏在后台处理寻路。短视距对照中，原本集中在一帧的搜索分散到 79 帧，最慢帧从 250.4 降至 130.5 ms。此实验选项可能改变 NPC 的响应时机，只在本次试玩生效。

下面的命令同时试用后台寻路和[音乐页恢复优先级](docs/scan-worker.md#短视距下的音乐页和让出时间)。此前使用[简化画质的性能记录](docs/reduced-graphics.md)仅供历史对照。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --music-resume --cold-spike --background-pathing --lean-engine
```

要试用[七项组合版与链表优化](docs/list-miss.md#本机试玩)，将上面命令中的 `--cold-spike` 换成 `--combined-transform --store-pair --list-miss`，再将 `--music-resume` 换成 `--music-timer`。保留 `--lean-engine`。去掉 `--list-miss` 可恢复[合并写监视检查的精简版](docs/store-pair.md)。从这个精简版升级，实测复用 112 / 115 个引擎块，另需 303,302 B，不含游戏资源。默认配置保持不变。

上面的命令可将 `--cold-spike` 换成 `--combined`，试用六项组合版。[固定浏览器脚本复测](docs/combined.md#固定浏览器脚本的两次户外复测)中，开启短视距、简化光照、后台寻路和音乐恢复，组合版与冷入口版分别为 57.57 和 55.25 FPS，最慢十秒分别为 53.5 和 50.4 FPS。这一组未开网络限速，尚未反转顺序复测。从精简冷入口版升级引擎约需 0.88 MB。默认配置保持不变。

[位图查询合并](docs/bitmap-wrappers.md)可用 `--bitmap-wrappers` 替换 `--cold-spike`。同实例两窗的典型帧分别节省 0.15 和 0.20 ms，独立 120 秒短视距转镜平均 50.07 FPS，暂不默认启用。

[相邻监视状态读取](docs/watch-pair.md)可用 `--watch-pair` 替换 `--cold-spike`。精简版首次加载省约 111 KiB，升级不能复用旧引擎数据块，实测帧率也未提高。

[候选链表扫描](docs/frontier.md)可用 `--frontier` 替换 `--cold-spike` 复测。短视距室外转镜平均 52.55 FPS，低于此前的 53.74 FPS，保留为可选实验。

[实验性整段清零](docs/zero-stos.md)用 `--zero-stos` 替换 `--cold-spike`。微测更快，完整室外转镜没有观察到帧率提升，建议暂时沿用原配置。

若音乐补页时画面偶尔停顿，可把上面命令中的 `--music-resume` 换成 [`--music-timer`](docs/scan-worker.md#只在音乐缓冲充足时提前恢复)。该选项只在所有活跃曲目都至少缓冲了三秒时尝试提前恢复游戏。[三页限速的两次户外测试](docs/audio-window.md#1080p-三页限速与户外长帧)分别为 50.54 / 52.46 FPS，音乐让出超过 20 毫秒的次数为 13 / 4，实验轮最长帧仍有 342.1 毫秒。此选项默认关闭。

[`--music-resume` 单独验证](docs/scan-worker.md#音乐补页后恢复优先级)在音乐数据送出后恢复优先级。两轮各 9 次补页，数据送出到游戏继续执行的最长间隔从 43.65 ms 降至 0.047 ms。整轮超过 50 ms 的帧数未减少，默认关闭。

还可以试用[视锥裁剪合并](docs/plane-scan.md#完整引擎验证)，已包含 `--inline-math`。在同实例双序对照中每帧约省 0.025 / 0.225 ms。独立 1080p 转镜为 **30.59 FPS**，保留为实验选项。从完整的数学版缓存升级，按试玩器分块实测需补充约 1.37 MB 引擎数据。

```sh
.venv/bin/python -m tools.perf.play_compact --planes
```

引擎选项互斥。默认紧凑版之外，`--virtual` 使用 [59 处受保护的间接调用](docs/dynamic-edges.md#独立虚调用试玩版)。`--lookup` 在该基础上增加[两段查表](docs/lookup-batch.md)，匹配失败就逐项执行。`--setters` 再尝试[两段虚调用循环](docs/setter-loops.md#修复版与数学模块组合)，配合 `--math` 单独实测 31.52 FPS。各引擎均支持分块加载和 Mod 管理器。

下表每一行都包含前面的批处理功能，只需选一项。省略全部选项或辅助模块编译、摘要验证失败时使用原有 JS 批处理。帧率为查表引擎不同启动的单次结果，不能直接相减估计收益。

| 批处理选项 | 新增行为 | 室外 60 秒 |
|---|---|---:|
| [`--sidecar`](docs/scalar-sidecar.md) | 由辅助 Wasm 合并标量调用 | 26.93 FPS |
| [`--continuous`](docs/scalar-sidecar.md#连续批处理与七窗口冷却) | 低命中窗口后继续尝试合并 | 30.37 FPS |
| [`--constants`](docs/batch-coverage.md#d3d9-常量批处理实测) | VS/PS 浮点常量写入后可在批内继续 | 30.61 FPS |
| [`--math`](docs/batch-coverage.md#在常量批处理上组合-d3dx-数学调用) | 支持八种 D3DX 矩阵和向量调用 | 31.75 FPS（历史） |

等终端显示服务地址后，用 Chrome 打开[本机分块试玩](http://127.0.0.1:8937/#unlimited-engine-io3)或[分块 Mod 管理器](http://127.0.0.1:8937/?mods=1#unlimited-engine-io3)。按 Ctrl+C 停止服务并清理本次 Wasm。已有匹配的独立构建时，可以加 `--build 目录` 省去重新编译，该目录会保留。另可加 `--port 8938` 变更端口，对应使用终端里的新地址。启动器仅监听本机回环地址。

在本机已有 1.0.228 的 `build/post`、`generated/post`、Python 环境与相邻的 `../v86` 着色器转译器时，运行 `node tools/play.mjs`，用支持 WebGPU 的 Chrome 打开 [本机试玩页](http://127.0.0.1:8937/)。镜像默认取自 `../retro-gaming-site/game/oblivion.img`，可通过 `REOBLIVION_IMAGE` 指定。只监听回环地址。可在命令末尾指定其他端口，换端口会使用独立的浏览器存档。

**保存与继续游戏**　在普通试玩页点击画面，按 **F5** 快存（Mac 可试 **Fn + F5**）。下次在主菜单选 **Continue**。按 Esc 释放鼠标，点页面顶部的 **Saves**，即可按时间从新到旧查看当前浏览器保留的所有存档。鼠标移到一行后可选 **Load** 读取该档、**Delete** 删除该档或 **Export** 导出单文件备份。点击 **Close** 左侧的 **Import**，选择自己导出的 `.reoblivion` 文件，即可将它添加为独立存档。读档会重启游戏，请先保存当前进度。

使用[本地 Mod 管理器](http://127.0.0.1:8937/?mods=1)可以选择已解压的目录、排列资源和插件顺序、导入导出 `Plugins.txt`、检查存档依赖，并将存档按配置隔离。首次使用前请在 `tools/pack/worker` 运行 `npm ci` 安装文件校验依赖。参见[管理器操作](docs/mod-preview.md#试玩时选择本地-mod)和[浏览器启动验收](docs/mod-play.md)。已在 1.0.228 上分别验证[菜单 XML 和音频](reports/tes4-1.0.228-cb6aa2fb/mod-rules.json)、[DDS 纹理](reports/tes4-1.0.228-cb6aa2fb/mod-textures.json)和[两个测试 ESP 的顺序、ID 映射与回退](reports/tes4-1.0.228-cb6aa2fb/mod-plugins.json)。

试玩页会[按配置保存个人设置](docs/play-settings.md)，支持从 Mod 管理器[备份当前和上一代存档、恢复到空槽](docs/save-backups.md)。

下载版和网页版都不限制下载速率。旧的 `#economy`、`#balanced`、`#fast` 等地址仍能打开，使用相同的不限速策略。旧启动参数 `--budget` 不再限速。只有做[带宽实验](docs/play-pacing.md)时才需要显式指定 `--simulate-budget`。

试用[分块压缩 Wasm](http://127.0.0.1:8937/#unlimited-engine)或[独立编译与三页并行](http://127.0.0.1:8937/#unlimited-engine-io3)，使用 [Zstd 8 级压缩](docs/play-engine.md#引擎压缩等级)，基础版首次引擎传输量从约 124 MB 降到 16.9 MB，723 区构建从约 126 MB 降到 17.2 MB，1,439 区和 1,486 区构建从约 128 MB 降到 17.6 MB。浏览器重启后若缓存完整，只需重取约 18 KB 的引擎索引。启动时还要按需读取游戏数据。三页模式支持[跨重启复用资源页](docs/player-page-cache.md#城外-webgpu-冷暖复测)，本机城外重启回放的 239.68 MB 需求中仅下载了 18.02 MB。详见[本机配置和冷暖启动验证](docs/play-engine.md)。更换构建时可指定 `REOBLIVION_PREVIOUS_DISPATCH` [复用上一版的引擎分块](docs/play-engine.md#跨版本复用已下载的引擎块)。

若已按[本机压缩资源包说明](docs/play-packs.md)生成 N0 包，直接打开首页会自动[分块读取压缩引擎及资源](http://127.0.0.1:8937/#unlimited-engine-io3-packed)。测试中从启动到首帧合计下载 25.66 MB，重启后 52.5 KB，均不含脚本和解码器。

[可选音效差分包和启动命令](docs/play-packs.md#选择音效差分包)支持旧包与新版逐页解码。配置 `REOBLIVION_PACKS` 时，`tools.perf.play_compact` 会打印包含 `-packed` 的地址。[1080p 限速实测](docs/audio-window.md#音效差分和压缩引擎共用带宽)中，启动至转镜前请求 195.21 MB，随后 120 秒请求 10.34 MB，平均 51.51 FPS，音乐欠载为零。

也可试用[独立资源读取 Worker](http://127.0.0.1:8937/#io)或[三页并行读取](http://127.0.0.1:8937/#unlimited-io3)。更改地址后刷新生效。参见[流量与帧率对照](docs/page-worker.md)和[带宽实验记录](docs/audio-window.md)。

本机试玩优先使用[1,439 区栈合并版](docs/stack-groups.md#独立版-webgpu-验证)，包含点积和成对存储优化。本机已有对应基础构建与 emsdk 7.0.5 时，先用 `.venv/bin/python -m tools.perf.zone_dot_single --output build/fps-dot-single/candidate` 生成点积版，再用 `.venv/bin/python -m tools.perf.zone_pair_store_single --output build/fps-pair-store-single/candidate` 生成组合版，最后用 `.venv/bin/python -m tools.perf.zone_stack_single --mode both --output build/fps-stack-single/candidate` 生成栈合并版。已生成的步骤可以跳过。缺失或校验失败会依次尝试[组合版](docs/x87-pair-store.md#单入口构建与独立差分)、[点积版](docs/x87-shapes.md#独立构建)、[原 1,439 区版本](docs/visit-regions.md)、[723 区版本](docs/walk-chrome.md#更新译块后的双向实绘对照)和 `build/post`。可用 `REOBLIVION_PLAY_DISPATCH='' node tools/play.mjs` 强制选择基线，或[启动独立试玩端口](docs/walk-chrome.md#本机并排试玩)指定试验构建。

点击画面启用声音并锁定鼠标，Esc 释放鼠标。WASD 移动、空格交互、Tab 打开背包。游戏存档留在当前浏览器的 IndexedDB，与自动测试库分开。避免同时打开多份写入同一存档。窗口关闭后用 Ctrl+C 停止本地服务。

将鼠标悬停在右下角的读数上，可以查看最近 120 个画面提交间隔中超过 16.67 ms 预算的次数、P99、1% Low 和最慢一次的耗时。1% Low 用最慢 1% 的间隔均值换算，样本数不足 100 时不显示。满 10 秒后另列最近 10 秒和首次提交以来最差滑动 10 秒的帧率，包含后续加载和切到后台的停顿。最慢间隔另列 Worker 等待异步操作、主动让出线程的时间和收到的资源字节数。等待可能包括定时器等操作。资源到达与停顿恰好重叠时，仍需进一步检查原因。这里统计游戏提交，无法判断显示器实际呈现了多少不同的画面。

此入口用原版引擎和空的 Check.esp 依赖测试插件，跳过 Bink 视频。Wasm 默认从本机整包流式编译，资源按需读取 64 KiB 页，内存最多缓存 2,048 页。服务在终端显示帧率、运行地址和异常。这里的吞吐量不能代表 R2 压缩部署。尚有未覆盖的路径，遇到未映射地址时会[自动记录供批量分析的停点](docs/aot-gaps.md#试玩页面的未映射地址)。

**1080p 室外性能**　用原版 1.0.228 和栈合并版在本机 Chrome 159 自动读档转镜 30 秒，[本次对照](docs/zone-tail.md#同一宿主复测)为 25.23 FPS，P99 帧耗时 62.5 ms，距全程 60 FPS 仍有差距。参见 [GPU 绘制时间](docs/gpu-timestamps.md)、[固定功能批处理](docs/fixed-batch.md)和 [Worker 并行分析](docs/guest-workers.md)。这些帧率按相邻 Present 计算，实际表现还取决于场景、机器和浏览器。

## 批量查未映射地址

在已有本机构建的情况下，运行 `.venv/bin/python -m tools.analyze.aot_gaps --history-only` 快速核对历史停点。运行 `.venv/bin/python -m tools.analyze.aot_gaps --batch` 还会列出静态候选、假设补译后可能遇到的下一批地址和带调用点的未绑定导入。两种命令都支持 `--trace 目录` 合并本机记录。详见[批量扫描和结果判读](docs/aot-gaps.md)。

## 室外性能与连续路线

可用 `REOBLIVION_PLAY_BATCH=1 node tools/play.mjs` 试用[同步调用批处理](docs/scalar-batch.md)。默认仍逐次轮询。参见[游戏 Worker 的 60 FPS 预算](docs/worker-soak.md)和[跨区调用的帧耗与分块复用](docs/zone-calls.md)。

- 723 区试验构建已从新游戏连续走到[治疗箱](docs/saves.md#从新游戏连续取走治疗箱药水)，共 26,789 次场景提交，包含绊线、滚木、三瓶药水和关箱后环境音恢复。使用 Node 模拟显示。
- [Chrome 实绘与内存页命中](docs/page-worker.md#完整内存命中与室外回放)验证了出门、自动存档、重启和 60 秒室外转向。平均 23.63 FPS，最差滑动 10 秒 21.9 FPS。另见[迟到音乐页的恢复](docs/audio-starvation.md)和[重复绘制状态检查](docs/draw-states.md)。
- Node 脚本已在同一实例从新游戏连续走到[装备钢短剑](docs/saves.md#从新游戏连续走到装备钢短剑)、[穿过破墙并使用钥匙进入下一处地下区域](docs/saves.md#从装备界面继续过第一扇加载门)，并在 723 区构建上[通过施法、僵尸战和下层大厅的西侧楼梯](docs/saves.md#连续到达地下大厅)。后续[同一实例连续走到天然洞穴绊线之后](docs/saves.md#从新游戏连续走过天然洞穴绊线)共 24,187 次场景提交，验证了第二扇门、潜行教学、自动存档轮换和三只摆锤。浏览器出口回放使用独立的闸门快存，整段教学关至室外的无读档路线尚未验收。
- [Chrome 三次冷暖对照](docs/browser-assets.md)、[十次进出与半小时室外转向](docs/saves.md#b4-室外持续运行)已有本机回放记录。半小时复测为 17.33 FPS，音乐调度未欠载，实际输出为静音。另有[资源页限速与 HTTP 缓存测试](docs/play-pacing.md)和[服务端共享预算](docs/play-wasm-stream.md)。
- [按线程计时的 Chrome 记录](docs/guest-workers.md#chrome-按线程交接计时)覆盖出门、重启和室外转向。60 秒转向中 Main 平均占用 39.02 ms/帧。额外两个游戏线程合计占用 13.4 ms，直接迁移它们对这段路线帮助有限。已启用的 [BC 纹理解码优化](docs/bc-decode.md)主要针对加载阶段。
- [723 区分派实验](docs/walk-chrome.md#723-个静态热区)中，Chrome 室外移动冷、暖两组分别测得 21.55、21.97 FPS，每组 44 个间隔。另有[资源 Worker](docs/page-worker.md)、[客体线程分析](docs/guest-workers.md)、[WebGPU 批处理](docs/host-performance.md)和[宿主边界开销](docs/host-boundary.md)分别记录测量范围与限制。所有室外浏览器数据来自 640×480，距离目标配置的稳定 60 FPS 仍有差距。

## 当前可重复的启动检查点

[Chrome 室外回放](docs/saves.md#chrome-从闸门快存到室外)已从独立的第 13 次快存通过主菜单 Continue 走出下水道，在 WebGPU 上核对室外画面、行走、自动档轮换和静音实时音频调度。640×480 行走段的 44 个提交间隔平均为 53.823 ms，约 18.58 FPS，仍未达到 60 FPS。

Chrome Worker 已通过原版[连续 120 个主菜单帧](docs/renderer.md#连续-120-帧)、[Options 与 Gameplay 设置交互](docs/renderer.md#options-和-gameplay-交互)、[重启恢复与新游戏确认](docs/renderer.md#重启恢复与新游戏确认)。这些测试用原版代码绘制菜单，并向输入接口发送鼠标事件。在 1.0.228 的诊断配置中，Chrome 已从确认新游戏走到[确认角色姓名和点击完成](docs/renderer.md#确认角色创建)，在第 53 次场景呈现时核对了确认框消失和游戏写入的关闭标志。[启用立方体贴图的 Chrome 测试](docs/renderer.md#浏览器验证角色菜单退出)在第 54 次呈现时验证了角色菜单注销。该路径加载测试插件 Check.esp，世界音效按不可用处理。[独立的 24 帧实绘测试](docs/performance.md#临界区和引用计数)在 640×480 下约为 14.30 FPS。现已在 Chrome 诊断模式验证[选中任务、转向、行走、F5 存档和重启恢复](docs/renderer.md#选择任务后的-f5-存档与恢复)。[物品栏开关与返回牢房](docs/renderer.md#从牢房打开物品栏并返回)和[键盘及滚轮切换视角](docs/renderer.md#牢房内切换视角)已在新游戏和读档两条路线通过。[牢房内一处障碍的接触和退离](docs/renderer.md#浏览器中的牢房碰撞)也已通过 Chrome 新游戏与读档测试。[瞄准并拾取牢房杯子](docs/renderer.md#浏览器拾取与读档复测)已验证场景模型消失且背包增加一个物品。对话、完整碰撞、真实用户手势、音频和 60 FPS 尚未验收。

[牢门对白与音效](docs/devices.md#牢门对白与音效)提供 `--gate --listen` 试听命令。该路线在新游戏和读档后启用游戏自己的 WAV 读取回调与 MP3 解码器，将 PCM 交给 Web Audio。自动检查使用离线渲染。另有[护卫队到达牢门的 Node 长路线](docs/renderer.md#牢门前的护卫队)，同时采集任务阶段、角色位置、背景音乐和对白。

[同一构建走完伏击路线](docs/saves.md#同一构建走完伏击路线)已在 1.0.228 的 Node 模拟显示环境通过。从新游戏 F5 存档后另起进程读档，完成 10 个路点和 1,100 帧，推进至第 28 阶段。退出后再次打开存档库，自动档、备份和快速档摘要均一致。此次检测覆盖音频提交，浏览器实绘与实际听感仍待复测。

后续[坑底战斗输入](docs/saves.md#坑底的战斗输入)已在同一构建走过 14 个路点，推进到教学任务 29、主线 28。核对 Baurus 的语音与口型资源读取，关闭任务提示、转向并发出攻击输入。[后续同构建回放](docs/saves.md#同一-wasm-从新游戏到装备)核对了两只老鼠死亡、玩家击杀数增加两次、从 Renault 取物、装备钢短剑和返回 HUD。已验证拾取与装备音效的提交及释放。[装备后第二次 F5 与重启恢复](docs/saves.md#装备后第二次-f5-与重启恢复)也已在 Node 复测，尚未在浏览器走完整条路线。新进程已从装备档[穿过破墙并打开骷髅的物品栏](docs/saves.md#穿过坑底破墙并搜索骷髅)，仍在首个地下区域。已记录[首次使用的资源页峰值](docs/performance.md#坑底路线的首次读取需求)。

### 早期构建记录

经典版 1.0.228 的补译候选有 277,625 个入口。两次独立编译得到[同一个 Wasm](reports/tes4-1.0.228-cb6aa2fb/refined-wasm-abi.json)。Node 与 Chrome Worker 都已从 PE 入口通过 C/C++ 初始化、进入 WinMain、从原版模板创建临时配置并执行到首次窗口查询。该早期构建的个人配置仅存放在内存。

[1 GiB 试验版本](docs/host.md#h1-首次设备调用)已从原版入口读取六个 BSA 的目录数据，创建虚拟窗口，并完成七次原版窗口回调。三次独立 Node 冷启动、一次无插件列表对照和 Chrome Worker 均到达 [DirectInput8Create](reports/tes4-1.0.228-cb6aa2fb/first-device.json)。到这里本机回环[传输了约 17.42 MiB](reports/tes4-1.0.228-cb6aa2fb/window-streamed.json)，其中压缩资源页约 2.15 MiB。

在此基础上，[设备初始化](docs/devices.md)已通过键鼠配置、主声缓冲与监听器初始化、显卡枚举。Chrome Worker 已在 WebGPU 上为原版程序创建 640×480 的 D3D9 设备，并返回首个渲染目标的描述。[分块测试](reports/tes4-1.0.228-cb6aa2fb/display-streamed.json)冷读 17.42 MiB，热读同一批资源新增 0 B。清屏、呈现和尺寸切换目前使用独立测试画面。

[渲染初始化](docs/renderer.md)已在 Chrome 逐字节核对三张原版纹理。客体选择了第 2 号着色器包，跳读 FaceGen 文件后到达[第一次 CreateThread 请求](reports/tes4-1.0.228-cb6aa2fb/thread-streamed.json)。本机回环冷启动传输 18.01 MiB。跳读只新增 6 个资源页，跳过中间 98 页，复读新增 0 B。

在此基础上，[协作调度](docs/threads.md)已运行 Main、FaceGen、IOManager 三个客体线程。原版按需读取了第 2 号着色器包和一张归档内的环境贴图。Chrome 已核对[纹理的全部 9 层](reports/tes4-1.0.228-cb6aa2fb/environment-streamed.json)。该快照共 285,612 个入口，本机冷启动累计传输 18.19 MiB。

[特效贴图检查点](reports/tes4-1.0.228-cb6aa2fb/effects-streamed.json)已在 Chrome 读回 13 张纹理、39 个上传层，覆盖 DXT1、DXT3、DXT5。6 个贴图成员触及 5 个 64 KiB 数据页，18 次客体读取没有引起重复传输。该快照在本机回环累计传输 18.49 MiB。[v86 转译器对照](docs/shaders.md)覆盖 970 个模块。后续补译已进入顶点声明与 ShadowLightShader 初始化。

[来宾着色器创建](reports/tes4-1.0.228-cb6aa2fb/programs-streamed.json)覆盖 328,323 个入口的构建。原版在初始化过程中提交了 533 次创建请求，Chrome 通过本地 v86 D9WG 转译器创建了 470 个 WebGPU 模块。后续 [328,413 个入口的构建](docs/renderer.md#离屏纹理)通过三张离屏纹理的独立读回检查。这一阶段尚无游戏帧率数据。

[片头线程诊断](docs/threads.md#片头线程与媒体缺失诊断)在解码器不可用时验证原版对四个片头的失败处理。此选项默认关闭，未实现 Bink 解码和影片声音输出。

在上述诊断模式下，[加载界面检查点](docs/renderer.md#加载界面资源)已验证原版创建 LoadingMenu、登记编号 1007，在 Chrome 读回累计 94 层纹理，并成功绑定首个渲染目标。后续已验证[深度清屏与光照状态](docs/renderer.md#首次深度清屏与光照)，以及[前两次原版索引绘制](docs/renderer.md#首次索引绘制)。[加载界面首帧](docs/renderer.md#加载界面首帧)已在 Chrome Worker 内执行 10 次原版绘制并调用 Present，画布与后缓冲的 307,200 个像素一致。随后已运行到[第二次呈现与天空模型加载](docs/renderer.md#第二帧与天空模型)，并核对了[云层模型和两张云纹理](docs/renderer.md#云层模型与纹理)。Chrome Worker 已验证 [Havok 初始化](docs/renderer.md#havok-初始化)中的 246 个注册表键值对和主线程内存区。随后已通过[物理世界交接和网格初始化](docs/renderer.md#物理世界与网格)以及[原版 ESP 枚举与读取](docs/mod-preview.md#原版插件扫描)。[刚体运动对象](docs/renderer.md#刚体运动对象)的两个速度向量已通过逐字节核对。已从主文件读取并核对[全部 66 条全局变量](docs/mod-preview.md#主文件全局变量)。[单个测试 ESP](docs/mod-preview.md#esp-记录覆盖)已在 Chrome 内覆盖一条记录并新增一条。后续主菜单检查见上方链接。

在已经生成下文的 A4 基线、完成环境配置后运行以下命令。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.export.refine
./build.sh wasm --source generated/refined --output build/refined --cache build/obj-cache
node tests/host/runtime.mjs
node tests/host/image.mjs
```

[分块启动与流量验证](docs/browser-assets.md)包括浏览器命令。各阶段测试在本机按需提供压缩引擎、模板及归档页，未上传到 R2。更远的启动试验和较大地址空间的构建步骤见[宿主进度](docs/host.md)。默认 512 MiB 候选在窗口查询之后无法满足全部指定地址预留。

## 早期探针的本地 C++ 快照构建

当前本机默认快照 `generated/client` 包含 277,171 个入口。完整扫描范围已从源码构建并在 Node 和 Chrome 实例化。默认探针运行至首个 Win32 请求 `GetVersionExA`。较早的入口测试保留了动态查询 `FlsAlloc` 等中间检查点。尚未到达菜单。详见[分片导出](docs/bulk.md)、[构建验收](docs/source-acceptance.md)和[引擎流量实测](docs/engine-stream.md)。

```sh
source ../emsdk/emsdk_env.sh
./build.sh wasm --source generated/client --output build/web
node tests/source_boot.mjs build/web
node tests/host/entry.mjs build/web
```

新克隆需要先按下文运行 S0、S1、A1，再执行以下命令以生成本机专用的快照。已有快照可跳过分析和导出。

```sh
python3 -m tools.analyze.cfg
python3 -m tools.export.bulk --output generated/client
python3 -m tools.accept_probe --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
```

`tools.accept_probe` 进行两次独立的源码构建与验收，省略 `--chrome` 可只测 Node。发布版使用 `./build.sh wasm` 从已提交的 `generated/release/` 构建。其余开发快照、游戏资源和编译后的游戏 Wasm 留在本机。

## S0 · 维护环境

从本项目根目录执行。使用 Python 3.11+、Node 22+、emsdk 7.0.5 和同级的 RecompCore 完整 Git 仓库。Core 安装器离线读取 `tools/recompcore.rev`。默认从同级 Core 的 `vendor/recomp-kit` 查找干净的上游版本 `4a7da07447e59f02491484c17e4b35543f50f3dd`。其他位置可显式设置 `RECOMP_KIT_ROOT`。仅本地联调可用 `RECOMP_CORE_ROOT` 覆盖 Core 版本锁。

```sh
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install -r requirements.txt
source ../emsdk/emsdk_env.sh
python3 ../RecompCore/tools/install.py .
python3 tools/doctor.py maintainer
python3 tools/smoke.py --browser
python3 -m unittest discover -s tests
```

`smoke.py` 在临时目录用 Core 的合成 PE 生成 C++ 并编译 Wasm。Node 与 Chrome 均应得到 42。可用 `CHROME` 指定浏览器，省略 `--browser` 只测 Node。该样例不调用游戏。用 `doctor.py build` 单独检查编译器，`doctor.py play` 检查本地启动环境。WebGPU 需在实际浏览器场景另测。

[RecompCore](https://github.com/MapleRecompile/RecompCore) 和 [recomp-kit](https://github.com/veritr1x/recomp-kit) 为外部工具，按各自许可使用。游戏文件、临时分析和派生源码保留在本地，不随仓库提供。

## S1 · 输入锁与只读验证

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
python3 -m tools.image.inventory --image "$REOBLIVION_IMAGE" --report
python3 -m unittest discover -s tests
```

默认配置 `tes4-1.0.228-cb6aa2fb` 核对 69 个允许的文件，只把主程序暂存到 `build/input/<profile>/`。玩家数据为 64 个 Data 文件和默认 INI。已有纯资源目录可用 `--game-dir PATH --players-only` 只验这 65 个文件。正常执行不会重建锁或替换不同的 EXE。新版本仅在取得完整安装后用新 `--profile` 和 `--init-lock` 建档，名称以主程序 SHA-256 前八位结尾。已下载的 1.2.0416 UK 文件是更新器，仍未执行。

可选 `python3 -m tools.image.compare --image "$REOBLIVION_IMAGE" --temporary-copy` 会短暂占用约 4.7 GB，逐文件比较哈希并抽查跨簇、跨物理 4 GiB 和文件边界。已有目录可用 `--game-dir PATH` 代替 `--temporary-copy`。

## A1 · 验证映像

S1 后执行 `python3 -m tools.analyze.pe`，以 pefile 和 Core 的映射逐字节交叉验证，再对照五份 [PE 配置](profiles/tes4-1.0.228-cb6aa2fb/) 与[摘要](reports/tes4-1.0.228-cb6aa2fb/pe.json)。仅维护者更新配置时用 `--write`。IAT 中 227 个槽含一个按序号导入。签名命中只是候选，所有调用行为仍待验证。暂选 512 MiB 客体区和单个宿主堆分配者，保留 32 个线程槽。实际内存与帧率尚待测量。

## 并行验证

- [AOT 批量缺口扫描和递归预检](docs/aot-gaps.md)
- [B2 任务提示、转向与行走](docs/renderer.md#任务提示与牢房操作)和 [B3 自动存档与读档](docs/saves.md)

- [G0 着色器](docs/shaders.md)
- [P0 性能采样](docs/performance.md)和 [Chrome 60 帧交互时间轴](reports/tes4-1.0.228-cb6aa2fb/frame-network.html)
- [N1 限速](docs/pacing.md) 与 [Range 校验](docs/transport.md)
- [N0 本地资源打包与还原](docs/packing.md)

## A2–A4 · 控制流与执行验证

[无重定位表的扫描方法](docs/control-flow.md)包含重跑命令和两处已核实的虚表槽调用。另见[小样本差分](docs/differential.md)、[初始映像验证](docs/initializers.md)和[浏览器分块读取](docs/browser-assets.md)。

参见[合成差分](docs/synthetic.md)和[三档编译规模实测](docs/scale.md)。

资源覆盖和依赖排序见[Mod 预检](docs/mod-preview.md)。
