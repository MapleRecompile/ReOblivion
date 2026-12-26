# 引擎分块传输实测

完整候选 Wasm 的 SHA-256 以[打包报告](../reports/tes4-1.0.228-cb6aa2fb/engine-packs.json)为准。工具从已链接的 Wasm 独立构建引擎包，不会读取其他游戏资源。以工作目录下已构建的全量 Wasm 为例，使用带 compression.zstd 的 Python 3.14 和带 Zstd 的 Node。

```sh
python3 -m tools.pack.engine --wasm build/web/oblivion.wasm
node tools/pack/stream_engine.mjs build/web/oblivion.wasm
```

第一条对每种大小分别打包两次并完整还原。第二条使用临时目录，在本机回环地址只提供所选的索引与内容寻址的引擎对象。两个实验均随结束清理。若要保留一份本地候选，可用 `--kib 1024 --output build/engine-local` 指向不存在的目录。

## 同一个 80,169,350 字节模块

| 项目 | 256 KiB 原始块 | 1 MiB 原始块 |
|---|---:|---:|
| 独立压缩块数 | 306 | 77 |
| 压缩数据字节 | 15,761,654 | 15,223,993 |
| 索引字节 | 44,302 | 11,378 |
| Range 请求数 | 323 | 166 |
| 单个请求上限 | 128 KiB | 128 KiB |
| 实测接收峰值，滑动 1 秒 | 2,094,014 B | 2,141,530 B |
| 实测接收峰值，滑动 5 秒 | 9,674,654 B | 10,082,333 B |
| 从索引请求到完成编译 | 8.269 秒 | 7.730 秒 |

[本机测量记录](../reports/tes4-1.0.228-cb6aa2fb/engine-stream.json)使用平衡档 2 MiB/s，包括索引、实际响应正文、解压、校验与 Node 流式编译，未计 HTTP 头、解码器下载及后续实例化。原始块越大，重试、输出缓冲和首块等待成本可能越高。本机 1 MiB 方案节省约一半请求，适合作为下一轮高延迟测试的候选。两次运行均执行到了 GetVersionExA。此数据未覆盖 R2 的跨区延迟、缓存、浏览器解码耗时或游戏画面帧率。

## 接线方法

`createSession({pacing,onTransfer})` 创建统一调度器，向 `openAssets` 与 `compileEngine` 传入同一个 session。可信的发布信息提供索引和 Wasm 的大小与 SHA-256。索引中每个对象带键、长度和有序行，每行给出编码长度、编码类型、编码摘要与原始摘要。顺序累计恢复偏移和尾块长度。只允许单段 206，编码块和解压数据逐一校验，按顺序送入带背压的 `WebAssembly.compileStreaming`。结尾验证整个模块，再交给调用方实例化。首次仍需下载完整引擎。

当前测试传入 Node 的增量 SHA-256 和限制输出的 Zstd。浏览器端普通 Wasm 流与 64 KiB 资源解码已分别验证，压缩引擎仍需接入大块解码和增量哈希，持久缓存、断点续传也尚待实现。不能把此命令当作线上验收。
