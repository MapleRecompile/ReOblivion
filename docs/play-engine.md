# 试玩页按预算加载压缩 Wasm

使用新版 [tools/play.mjs](../tools/play.mjs) 启动本地服务后，可直接打开[平衡档](http://127.0.0.1:8937/#balanced-engine)、[省流档](http://127.0.0.1:8937/#economy-engine)或[高速档](http://127.0.0.1:8937/#fast-engine)。默认端口为 8937。已在运行的旧 Node 进程需要重启才能提供新路由。片段只在页面载入时解析，切换后请刷新。Mod 管理器保留当前片段，例如 [Mod 管理与平衡档](http://127.0.0.1:8937/?mods=1#balanced-engine)。

三个档位分别按 2、0.5、4 MiB/s 调度。加载时显示已接收的压缩体积，进入画面后把鼠标放在状态栏可看 Wasm 原始大小、实际请求量、本地复用量和引擎与游戏页合计的滚动一秒请求峰值。首次运行仍需完整主模块才能进入游戏。游戏数据继续只读客体需要的 64 KiB 页。无片段、`#balanced-io3` 和 `#balanced-recovery-io3` 等原有入口保持各自行为，继续使用 `/game.wasm` 和 HTTP ETag。

## 环境与边界

- 服务端需要含 `zstdCompress` 的 Node，实测 v25.6.0。首次请求 `/stream/release.json` 时才从已核对构建的文件句柄打包，无需手动建包。全程仅保留当前版本的压缩快照和打包过程中的有限缓冲。每次新会话重新核对当前构建。构建切换后旧摘要的未完成请求可能收到 409，刷新即可按新版本继续。
- 浏览器优先使用原生 Zstd，缺少时按[已有解码器约定](browser-assets.md)读取两个锁定 SHA-256 的本地文件。可设置 `REOBLIVION_ZSTD_DIR`。未设置时依次在同级 `retro-gaming-site/remaple/client`、`Battlefield2_Recompile/build/m1/site/client` 查找。缺失或摘要不同会停止加载。增量 SHA-256 沿用本机 Mod 管理器的 `tools/pack/worker/node_modules/@noble/hashes`。
- [客户端](../web/play-engine.mjs)给同一局的 512 B 发布描述、引擎索引、压缩 Range 和基础游戏页共用一个调度器。完整 200 回包、错误长度、错误范围及摘要不符都会终止，不会自动切到整文件。文件系统的用户 Mod、本地存档、启动页、JS、解码器、`/profile`、日志和 Mod 管理器启动前的预检不计入这份浏览器预算。以 `-engine` 结尾时在游戏 Worker 内读取。加上 `-io3` 可选用独立读取 Worker。
- 开多个标签会有多个浏览器预算。可用 `node tools/play.mjs 8937 balanced` 另开[同一进程共享的响应限速](play-wasm-stream.md)，涵盖压缩引擎、解码器、整文件 Wasm 和资源页。请求预算只保证发起节奏，实际到达量还受 RTT 与网络缓冲影响。
- [本地打包器](../tools/play_engine.mjs)使用 [N2 引擎格式](engine-stream.md)，每 1 MiB 原始数据独立压缩，按不超过 16 MiB 组对象。平衡和高速每次 Range 最多 128 KiB，省流最多 64 KiB。编译前逐块核对传输及原始摘要，实例化前核对整模块。OPFS 在专用目录缓存已验证的编码块，重新启动时只取缺失或损坏块。存储不可用或配额不足时仍能启动。这里是本机试玩接入，尚未部署到 R2。

## 无端口验证

```sh
node --test --test-concurrency=1 tests/host/play_{engine,wasm_stream,assets,pacing,build}.test.mjs tests/r2/{engine,pacing,transport,zstd}.mjs
node tools/perf/play_engine.mjs balanced
```

[完整模块短测](../tools/perf/play_engine.mjs)用真实 `build/post` 的 a559c930 和已锁定的 Zstd Wasm。内存中接通路由、Response、调度器与编译器，OPFS 使用内存模拟。耗时含本机首次压缩、流式编译和实例化，未运行浏览器或客体主循环。解码器引导共 60,900 B 另计。

| 平衡档 | 请求 B | Range 数 | 单次最大 B | 滚动一秒请求峰值 B | 耗时 ms |
|---|---:|---:|---:|---:|---:|
| 冷 | 21,396,841 | 236 | 131,072 | 2,169,323 | 11,617 |
| 暖 | 18,052 | 0 | 0 | 18,052 | 578 |

原始模块 124,405,793 B，压缩后 119 块共 21,378,789 B。两次都重新读取两级索引。冷启动相对未压缩的整文件传输少约 82.8%。原有整文件 ETag 命中时可走 304，热启动没有相同的节省比例。

## Chrome 启动至首帧

[临时站点实测](../reports/tes4-1.0.228-cb6aa2fb/play-engine-balanced-local.json)在两轮之间重启 Chrome，复用同一浏览器存储。两次都关闭资源页 HTTP 缓存，单独核对 OPFS 引擎复用。冷启动另取 13,201,746 B 游戏资源页，暖启动因[个人设置](play-settings.md)已就绪，少读 12,766 B 模板。统计未含解码器和静态脚本等引导依赖。

| 平衡档 | 首帧 s | 引擎含索引 B | Range 数 | 引擎与资源合计 B | 滚动一秒合计请求峰值 B |
|---|---:|---:|---:|---:|---:|
| 冷 | 21.590 | 21,396,841 | 236 | 34,598,587 | 2,036,265 |
| 暖 | 12.735 | 18,052 | 0 | 13,207,032 | 1,835,008 |

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m tools.accept_play_engine --pace balanced --report --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

## 独立读取与三页窗口

[平衡档与独立读取](http://127.0.0.1:8937/#balanced-engine-io3)也可改成 `#economy-engine-io3` 和 `#fast-engine-io3`。这条路径沿用同一份引擎包。已有 `#balanced-io3` 和 `#balanced-recovery-io3` 仍可单独用于资源页。

[读取 Worker](../web/page-worker.mjs)从第一份发布描述到后续游戏资源页均复用同一调度器。它读取 OPFS、校验、解压并流式编译，整模块摘要一致后通过结构化克隆传递一次 WebAssembly.Module 和引擎统计。游戏 Worker 负责实例化，继续持有唯一的资源页 LRU。两边都不拼装第二份完整 Wasm 文件。编译进度约每接收 1 MiB 汇报一次。

每次读取仅对已请求的缺页同时排队，最多三页。可转移缓冲只传给游戏 Worker 一次。资源请求数不含编译和进度消息，综合限速统计包含引擎和资源。关闭挂载、Worker 故障或编译失败时会同时拒绝尚未完成的编译交接和页请求。单页读取错误仍可重试。跨 Worker 传递已编译模块失败时直接报告错误，避免重复下载和编译。

三个 `-engine-io3` 档会先检查游戏 Worker 的内存页。单次 `ReadFile` 最多 128 KiB，只有覆盖读区间的页全部就绪才直接复制并返回。未命中、部分到达和超出范围的读取按原流程异步等待，已发出的读取仍由原线程按原参数重试。Mod 覆盖文件只会查当前提供方。状态栏的内存直接读取量不计入网络吞吐。

[独立读取 Chrome 结果](../reports/tes4-1.0.228-cb6aa2fb/play-engine-balanced-io3-local.json)同样关闭 HTTP 页缓存，并启用[持久资源页](player-page-cache.md)。仅在实际缺页时下载。冷启动响应最后一页时，已提交 202 页，后台排队 64 KiB。重启后实际需要的 202 页全部通过校验。两次均为 95 批跨页读取，其中 90 批有多个内存缺页，最多同时等待 3 页。

| 平衡档三页 | 首帧 s | 资源页下载 B | 持久页复用 B | 引擎与资源下载合计 B | 滚动一秒合计请求峰值 B |
|---|---:|---:|---:|---:|---:|
| 冷 | 21.663 | 13,201,746 | 0 | 34,598,587 | 2,036,172 |
| 暖 | 5.600 | 0 | 13,188,980 | 18,052 | 18,052 |

限速档状态栏的资源下载速率按调度器收到的资源页字节计算，剔除引擎、HTTP 缓存及持久页。悬停可查看累计资源量和各来源。无调度器时仅显示读取速率。上述结果不含 HTTP 头部、解码器、脚本等引导依赖。

Wasm 冷启动 236 个 Range，暖启动为零。两次均有 37 次文件读取直接使用内存中的 78,196 字节，省去 37 次客体调用重试。首帧时间受系统负载影响，无法据此判断长时间游戏帧率。

```sh
node --test tests/host/engine_worker.test.mjs tests/host/worker_assets.test.mjs
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m tools.accept_play_engine --pace balanced --io-window --report --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

## 引擎压缩等级

本机 [playEngine](../tools/play_engine.mjs) 和[离线引擎打包](../tools/pack/engine.py)使用 Zstd 8 级。仅压缩引擎，游戏资源包仍用 1 级。以前的测量基于旧编码。新旧压缩块的编码摘要可能不同，升级当天不能假定已有缓存命中。相同版本仍按块复查并复用。

```sh
node tools/perf/engine_levels.mjs build/fps-stack-spike-single/candidate
node tools/perf/engine_levels.mjs build/fps-stack-spike-single/candidate --reverse
.venv/bin/python -m tools.pack.engine --wasm build/fps-stack-spike-single/candidate/oblivion.wasm
```

[分级测试](../tools/perf/engine_levels.mjs)用 `af3623da9399`，128,325,248 字节，123 个原始块，每块至多 1 MiB。Node 25.6.0，Zstd 1.5.7。逐块异步编码，用浏览器备用 Wasm 解码器复原并比较全部字节。正反序输出摘要一致。Range 次数按每块独立拆至最多 128 KiB 计算，不含目录和发布信息。请求字节含两个索引。编解码时间仅含对应调用，不包含网络、摘要、编译和磁盘。

| 级别 | 请求字节 | Range 次数 | 串行编码 ms 正 / 反 | Wasm 解码 ms 正 / 反 |
|---|---:|---:|---:|---:|
| 1 | 22,282,108 | 244 | 246 / 235 | 121 / 116 |
| 3 | 20,661,041 | 244 | 265 / 280 | 114 / 118 |
| 5 | 19,524,445 | 223 | 556 / 580 | 111 / 117 |
| 8 | 17,626,671 | 189 | 1,251 / 1,328 | 104 / 109 |
| 12 | 17,354,070 | 186 | 3,004 / 3,068 | 109 / 120 |

8 级节约 4,655,437 字节，约 20.89%。12 级再少 272,601 字节，编码用时增加约 1.7 秒。本地服务在首次请求时即时打包，每批最多两个异步压缩任务，按文件顺序读、核对、输出。实测首次打包和读取两份索引约 810 ms，目录摘要与串行相同。服务保留同版本快照，后续请求无需重打。独立 Python 预打包两次结果相同，两个对象合计 17,484,986 字节，目录 18,113 字节。两种打包器独立产出各自的完整目录及编码块，不能混用。

| 本机版本 | 8 级压缩块字节 | 两份索引字节 | 合计字节 |
|---|---:|---:|---:|
| 基础版 | 16,879,374 | 18,047 | 16,897,421 |
| 723 区 | 17,216,758 | 18,337 | 17,235,095 |
| 1,439 区 visits | 17,561,399 | 18,629 | 17,580,028 |
| 1,439 区栈合并 | 17,579,185 | 18,630 | 17,597,815 |
| 1,486 区栈合并及扩区 | 17,608,044 | 18,627 | 17,626,671 |

### 8 级浏览器验证

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_play_engine --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --io-window --dispatch build/fps-stack-spike-single/candidate --report
```

[本机冷暖启动报告](../reports/tes4-1.0.228-cb6aa2fb/play-engine-balanced-io3-af3623da9399-local.json)在临时站点预先生成引擎包，启动计时不含打包时间。平衡档 2 MiB/s，独立读取 Worker，最多三页并发。两次 Chrome 进程共享同一临时站点存储，禁用资源页 HTTP 缓存。统计到第一帧 Present，仅计受预算控制的引擎和游戏页，不含脚本和解码器。

| 首帧 | 用时 | 引擎请求字节 | 游戏页网络字节 | 合计字节 | 引擎 Range 数 |
|---|---:|---:|---:|---:|---:|
| 冷启动 | 19.28 s | 17,626,671 | 13,201,746 | 30,828,417 | 189 |
| 重启 | 5.63 s | 18,627 | 0 | 18,627 | 0 |

冷启动单次 Range 不超过 131,072 字节。滚动 1 秒请求峰值 2,035,428 字节，到达峰值 2,083,347 字节。100 ms 到达峰值为 359,706 字节，短窗口仍有突发。重启复用了 17,608,044 字节压缩引擎和首帧需要的游戏资源页。这里仅覆盖本机首次显示，未在公网验证时延或缓存命中。

### 当前默认版和缓存写入完成检查

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_play_engine --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --io-window --dispatch build/fps-stack-single/candidate --report
```

首次重测 `d8300c31d256` 时，测试收到首帧即终止 Worker。重启仅命中 200 / 202 页，重新写入两页，严格复用检查失败。[首帧探针](../tests/host/engine_launch.mjs)现先记录首帧时间，再通过[临时测试路由](../tools/accept_play_engine.py)等待已有的 `flushPages()` 完成，收到确认才终止 Worker。额外耗时计入 `flushMs`，若期间还有网络到达则测试失败。试玩主循环没有增加同步等待。立即强制关闭实际页面仍可能中断写入，下一次加载会按需补页。

[默认版复测](../reports/tes4-1.0.228-cb6aa2fb/play-engine-balanced-io3-d8300c31d256-local.json)冷启动 18.939 秒，压缩引擎含索引 17,597,815 字节，比该版本旧编码 22,243,621 字节减少 20.89%。引擎共 190 次 Range，最大 131,072 字节。加上 13,201,746 字节游戏页，共 30,799,561 字节。滚动 1 秒接收峰值 2,091,593 字节，100 ms 峰值 370,881 字节。重启 5.330 秒，202 / 202 页命中，重取 18,630 字节索引。冷暖两轮首帧后等待分别为 0 ms 和 1 ms（取整），写入队列均清空。

## 跨版本复用已下载的引擎块

在本机启动分块试玩服务时，可将 `REOBLIVION_PREVIOUS_DISPATCH` 指向用户曾经加载过的固定分块构建目录。当前引擎保持正常选择逻辑。启动后打开 `#balanced-engine` 或 `#balanced-engine-io3`。旧目录须可通过同一份构建和布局校验，未设置时仍按固定 1 MiB、schema 1 打包。设为空字符串时使用本机 build/post 作参考。客户端不需要原始 Wasm 文件。

```sh
REOBLIVION_PREVIOUS_DISPATCH=build/fps-stack-single/candidate REOBLIVION_PLAY_DISPATCH=build/fps-tail-single/candidate node tools/play.mjs 8937
```

[旧块定位](../tools/engine_anchors.mjs)按顺序取上版完整 1 MiB 块，优先检查原位置、上次位移，再在新文件原位置前后各 256 KiB 内搜索完整字节匹配。当新旧长度相差超过 256 KiB 时，只将长度变化方向一侧的范围扩大到 512 KiB。两个搜索缓冲合计 2.5 至 2.75 MiB，定位在服务器端完成。旧版尾块参与完整摘要校验。匹配之间的内容切成不超过 1 MiB 的块。若无位移收益或结果超过 400 行，回退固定分块。明确指定的旧版缺失、损坏或变更会报错。若上版采用了非固定分块，当前仅按其原始文件的固定边界尝试匹配，不能保证连续多代更新都有同样收益。

[本地打包器](../tools/play_engine.mjs)只在有非末尾短块时生成 schema 2，第五列是每块准确的解码长度。仍然单独提供完整可加载的新版。缓存按压缩字节的 SHA-256 和长度复用，浏览器只请求缺失或损坏的块。每块先验证压缩摘要，再检查解压长度和原始摘要，编译流关闭前再次校验整个模块。读取器兼容 schema 1，验证失败不会尝试执行。现阶段仅本机可选，未修改线上发布流程。

### 本机升级复测

按[尾调用实验](zone-tail.md)重建单入口候选，基线为栈合并版。在仓库根目录运行以下命令，不需要游戏镜像和网络。用内存模拟的 OPFS、原传输限速器、真实 Zstd Wasm 解码器和 WebAssembly 流式编译器。每次核对实例、最终摘要、请求与到达量和单个 Range 上限。

```sh
REOBLIVION_PREVIOUS_DISPATCH=build/fps-stack-single/candidate REOBLIVION_PLAY_DISPATCH=build/fps-tail-single/candidate node tools/perf/play_engine.mjs balanced
```

[本次数据](../reports/tes4-1.0.228-cb6aa2fb/engine-upgrade-d8300c31d256-425713036f17-local.json)的两个构建来自 1.0.228。原始模块从 128,196,436 增至 128,198,167 字节。两端都按固定边界时没有相同编码块，新版冷读含索引为 17,598,222 字节。重新定位后沿用 117 个完整块，另外 7 块覆盖差异区。新版冷读仅增加 1,636 字节。

| 加载 | 含两份索引请求 B | 缓存命中 B | Range 数 | 最大单次 B | 峰值 100 ms B | 峰值 1 s B |
|---|---:|---:|---:|---:|---:|---:|
| 旧版首次 | 17,597,815 | 0 | 190 | 131,072 | 331,281 | 2,172,914 |
| 带旧缓存升级 | 1,078,945 | 16,520,913 | 12 | 131,072 | 272,347 | 1,078,433 |
| 新版首次，无缓存 | 17,599,858 | 0 | 191 | 131,072 | 331,974 | 2,172,914 |
| 新版再次加载 | 19,760 | 17,580,098 | 0 | 0 | 19,760 | 19,760 |

升级比无缓存首次加载少请求 93.87%。统计不含解码器初始化资源 60,900 字节、网络协议及游戏资源。结果适用于这对构建和已保留完整旧缓存的条件。不同改动、压缩器和缓存淘汰均会影响收益。

### 大幅移动代码后的升级

[连续写入版](zone-writes.md)的单入口试验会新增 83 个热区。若将这些函数直接放入驱动中，后续调用的函数索引随之改变。即使移动整个块的边界，也无法复用内部字节已经变化的块。下面的表使用相同的旧缓存 `d8300c31d256`。

| 链接方式 | 构建 | 搜索范围 | 可复用编码块 | 含索引升级请求 B |
|---|---|---|---:|---:|
| 新增函数放入 driver.cpp | bc6d388007af | ±256 KiB | 0 | 17,666,365 |
| 新增对象放在所有游戏分片之后、libc 之前 | cf9dbf4b29d0 | ±256 KiB | 6 | 17,287,191 |
| 新增对象放在 libc 之后 | a3a46f40137a | ±256 KiB | 102 | 5,301,992 |
| 同上 | a3a46f40137a | −256 至 +512 KiB | 116 | 1,305,938 |

前三行取自扩大范围前的打包器。第二行中 nextafterf 的 Wasm 函数索引从 420991 变为 421075。第三行保留原索引，减少大批原有分片的调用指令变化。后部多个块移动了 515,952 字节。第四行的扩展搜索只影响指定了旧版文件的服务端打包。仍按整块字节比对，编码、摘要校验、浏览器节流和最大 Range 均不变。使用固定 1 MiB 边界时第四行候选可复用 0 块，冷读为 17,688,662 字节。

```sh
.venv/bin/python -m tools.perf.zone_writes --late-zones --output build/fps-writes-late/candidate
node tools/perf/engine_reuse.mjs build/fps-stack-single/candidate build/fps-writes-late/candidate --stream
node --test tests/host/engine_anchors.test.mjs
```

[独立工具](../tools/perf/engine_reuse.mjs)默认只对比打包结果。`--stream` 用于受信任的本机产物，调用[平衡档加载检查](../tools/perf/play_engine.mjs)，对旧版、新版分别验证解码、整包摘要和实例化。未启动游戏、监听端口或改变试玩服务对对象清单的限制。

[实际加载记录](../reports/tes4-1.0.228-cb6aa2fb/engine-upgrade-d8300c31d256-a3a46f40137a-local.json)使用模拟 OPFS、真实压缩数据和内存中的请求响应。计入两份索引，不含解码器引导、游戏资源、HTTP 头和重试。单位为字节。

| 加载 | 请求 | 复用 | Range 数 | 单次最大 | 100 ms 峰值 | 1 s 峰值 |
|---|---:|---:|---:|---:|---:|---:|
| 旧版首次 | 17,597,815 | 0 | 190 | 131,072 | 331,281 | 2,166,834 |
| 旧缓存升级 | 1,305,938 | 16,392,110 | 14 | 131,072 | 262,594 | 1,305,426 |
| 新版首次 | 17,698,048 | 0 | 192 | 131,072 | 327,081 | 2,177,545 |
| 新版再次加载 | 19,915 | 17,678,133 | 0 | 0 | 19,915 | 19,915 |

在该构建对上，升级比新版首次加载少请求 92.62%。相对无锚点的同一新版，首次加载多 9,386 字节。该收益依赖旧缓存完整和编译布局，不能外推到游戏资源或任意两版引擎。
