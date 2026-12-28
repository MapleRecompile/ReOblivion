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
