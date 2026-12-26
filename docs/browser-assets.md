# Chrome 合成包验证

运行 `node tools/pack/browser_assets.mjs`，需要 Python 3.14、现代 Node 和本机 Chrome（可用 CHROME 指定程序路径）。脚本用 Python N0 打包器创建并核验临时样例，在 127.0.0.1 随机端口仅提供测试模块和样例。独立浏览器配置和临时包在结束时清理。

`await browserDecoder(loadWasm)` 返回可传给 openAssets 的 decodeZstd。优先尝试 DecompressionStream('zstd')，按声明长度分配最多 65536 字节，发现超长分块立即取消。此限制针对收集的输出，浏览器内部缓冲由浏览器管理。无原生支持时调用 loadWasm 返回专用 Emscripten 模块。Wasm 解压直接限定目标容量，每个实例复用 128 KiB 输入输出区。

本机 HeadlessChrome 159 不接受原生 zstd。验证脚本沿用 Battlefield2_Recompile 的方案，按锁定 SHA-256 从同级 retro-gaming-site/remaple/client 读取 zstd.mjs 与 zstd.wasm。未随本仓库分发。部署时需要提供该模块并保留其 BSD 许可 ZSTD-LICENSE，或注入兼容实现。

本次回环实测跨页读 2 字节，冷读目录 375 B、索引 246 B、单次 206 的 bytes=0-39 共 40 B，合计请求和收到均 661 B。重复读新增 0 B。8 字节解压上限拦截成功，异常 200 被拒绝且没有重试。解码器另计 JS 6110 B 和 Wasm 54790 B。脚本打印每个测试资源的响应体大小，未统计 HTTP 头。此结果仅覆盖合成包与内存缓存。

## Chrome Worker 实测启动到 WinMain

候选版本先按[补译步骤](bulk.md)构建。Node 的宿主验证不需要 npm 包。带压缩的浏览器验证需要 npm 锁定的 @noble/hashes 做流式 SHA-256 校验，并沿用上文的本机解压器。安装依赖时禁用脚本。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
npm ci --prefix tools/pack/worker --ignore-scripts --no-audit --no-fund
.venv/bin/python -m tools.accept_winmain --image "$REOBLIVION_IMAGE" \
  --chrome "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" --packed
```

验收从临时目录提供引擎包和单文件模板包。压缩模式关闭原始 Wasm 与原始模板路由，整包请求或超过 128 KiB 的 Range 返回 416。Worker 按块核对编码及解码摘要，用增量哈希核对完整 Wasm，流式编译完成后再实例化。引擎与模板使用同一档位的限速器。模板内容在客体首次 CopyFileA 时读取，完整性与恢复点由 Node 和 Chrome 共用的测试检查。

[实测报告](../reports/tes4-1.0.228-cb6aa2fb/winmain-streamed.json)记录此次 balanced 冷启动的响应体。307 个引擎块，每个原始块最多 256 KiB。引擎压缩后 15,770,584 B，模板压缩后 5,256 B，目录和索引 44,915 B。总计 15,820,755 B，324 个 206 请求。最大单次 131,072 B，滚动 100 ms 峰值 304,006 B，滚动 1 s 峰值 1,798,879 B，内存缓存复读模板新增 0 B。

这些数字只计入限速器传输的引擎、资源目录、索引与模板，不包括 HTTP 头、JS、解码器及测试配置。实际测试在本机回环，单次冷启动约 9.89 秒完成引擎及目录加载，再用约 1 秒进入首个窗口查询。包含测试调度开销。没有模拟跨区延迟、R2 缓存、整套资源或正式网络。还需单独验证高 RTT 下的并发和请求合并，内存命中不等于浏览器重启后的持久命中。
