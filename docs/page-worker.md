# 资源读取 Worker 对照

普通试玩已有一个专用 Worker 运行 Wasm、客体线程调度、Direct3D 和 WebGPU，窗口线程负责输入和 Web Audio。音乐解码使用浏览器 AudioDecoder。新模式增设一个 Worker 处理游戏资源缓存未命中时的 fetch、HTTP 缓存探测、可选限速和响应体读取。

- [独立读取](http://127.0.0.1:8937/#io)使用原来的不限速读取。
- [限速并独立读取](http://127.0.0.1:8937/#balanced-io)按 2 MiB/s 发起资源页请求。可改用 economy-io 或 fast-io。
- [Mod 管理器与独立读取](http://127.0.0.1:8937/?mods=1#balanced-io)在启动游戏时启用第二个 Worker。目录预检仍在窗口线程。
- 档位和 Worker 模式只在加载页面时读取。关闭原实例再启动另一种模式，可以避免两个实例写入同一浏览器存档。

游戏 Worker 持有唯一的 2,048 页 LRU，同一页的并发请求只发一次。读取 Worker 回传可转移的 ArrayBuffer，单页最多 65,536 字节。传输后缓冲区归游戏 Worker 所有。无需跨源隔离或共享 Wasm 内存。未改变客体寄存器、任务调度、绘制顺序和音频播放时钟。用户的 Mod 文件、个人存档及 Wasm 二进制不经过这个通道。

鼠标停留在右下角状态可查看传输页数、传递字节、待处理请求和错误计数。传递字节包含浏览器缓存命中的内容。失败页从 LRU 删除，后续读取可重试。子 Worker 无法启动或消息通道异常时，拒绝待处理请求并报错。重新打开无片段标识的根地址即可使用原路径。

[限速与 Mod 联合测试](../reports/tes4-1.0.228-cb6aa2fb/mod-manager-balanced-io-local.json)核对了首次呈现、隔离存档和两个统计栏。复现命令如下。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
chrome='/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
.venv/bin/python -m tools.accept_mod_play --chrome "$chrome" --pace balanced --io-worker --report
.venv/bin/python -m tools.accept_gate_cache --chrome "$chrome" --compare-io --report \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
```

第二条命令为两种模式各做冷暖两轮。使用同一 Wasm 和固定的模块内容，两个临时浏览器配置分别独立缓存。采集室外 44 个 Present 间隔和逐帧可编程绘制数。除现有的存档、音频和画面验证外，还核对传输字节与资源读取统计、错误计数和未完成请求。
