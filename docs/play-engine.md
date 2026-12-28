# 试玩页按预算加载压缩 Wasm

使用新版 [tools/play.mjs](../tools/play.mjs) 启动本地服务后，可直接打开[平衡档](http://127.0.0.1:8937/#balanced-engine)、[省流档](http://127.0.0.1:8937/#economy-engine)或[高速档](http://127.0.0.1:8937/#fast-engine)。默认端口为 8937。已在运行的旧 Node 进程需要重启才能提供新路由。片段只在页面载入时解析，切换后请刷新。Mod 管理器保留当前片段，例如 [Mod 管理与平衡档](http://127.0.0.1:8937/?mods=1#balanced-engine)。

三个档位分别按 2、0.5、4 MiB/s 调度。加载时显示已接收的压缩体积，进入画面后把鼠标放在状态栏可看 Wasm 原始大小、实际请求量、本地复用量和引擎与游戏页合计的滚动一秒请求峰值。首次运行仍需完整主模块才能进入游戏。游戏数据继续只读客体需要的 64 KiB 页。无片段、`#balanced-io3` 和 `#balanced-recovery-io3` 等原有入口保持各自行为，继续使用 `/game.wasm` 和 HTTP ETag。

## 环境与边界

- 服务端需要含 `zstdCompress` 的 Node，实测 v25.6.0。首次请求 `/stream/release.json` 时才从已核对构建的文件句柄打包，无需手动建包。全程仅保留当前版本的压缩快照和打包过程中的有限缓冲。每次新会话重新核对当前构建。构建切换后旧摘要的未完成请求可能收到 409，刷新即可按新版本继续。
- 浏览器优先使用原生 Zstd，缺少时按[已有解码器约定](browser-assets.md)读取两个锁定 SHA-256 的本地文件。可设置 `REOBLIVION_ZSTD_DIR`。未设置时依次在同级 `retro-gaming-site/remaple/client`、`Battlefield2_Recompile/build/m1/site/client` 查找。缺失或摘要不同会停止加载。增量 SHA-256 沿用本机 Mod 管理器的 `tools/pack/worker/node_modules/@noble/hashes`。
- [客户端](../web/play-engine.mjs)给同一局的 512 B 发布描述、引擎索引、压缩 Range 和基础游戏页共用一个调度器。完整 200 回包、错误长度、错误范围及摘要不符都会终止，不会自动切到整文件。文件系统的用户 Mod、本地存档、启动页、JS、解码器、`/profile`、日志和 Mod 管理器启动前的预检不计入这份浏览器预算。该模式在游戏 Worker 里读取，不叠加独立 I/O Worker。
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

[临时站点实测](../reports/tes4-1.0.228-cb6aa2fb/play-engine-balanced-local.json)在两轮之间重启 Chrome，复用同一浏览器存储。两次都关闭资源页 HTTP 缓存，单独核对 OPFS 引擎复用。每轮另取 13,201,746 B 游戏资源页。统计未含解码器和静态脚本等引导依赖。

| 平衡档 | 首帧 s | 引擎含索引 B | Range 数 | 引擎与资源合计 B | 滚动一秒合计请求峰值 B |
|---|---:|---:|---:|---:|---:|
| 冷 | 21.319 | 21,396,841 | 236 | 34,598,587 | 2,084,772 |
| 暖 | 12.117 | 18,052 | 0 | 13,219,798 | 1,900,544 |

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m tools.accept_play_engine --pace balanced --report --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```
