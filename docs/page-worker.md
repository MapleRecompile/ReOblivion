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

第二条命令为两种模式各做冷暖两轮。改用 `--io-first` 可先试独立读取。使用同一 Wasm 和固定的模块内容，两个临时浏览器配置分别独立缓存。采集室外 44 个 Present 间隔和逐帧可编程绘制数。除现有的存档、音频和画面验证外，还核对传输字节与资源读取统计、错误计数和未完成请求。

## Chrome 对照结果

[同一构建实测](../reports/tes4-1.0.228-cb6aa2fb/exterior-io-worker-local.json)使用 a559c930 和摘要前缀 30d8e125eb 的同一组浏览器模块。两种模式均未开启限速。每种条件各一次，同机另有回放和构建。行走等待含其他异步操作，无法完全归因于网络。

这一组旧版总耗时在关闭浏览器后记录，暖启动还含测试服务关闭。新版计时在服务收到完整结果时结束，报告带有 wallClock 字段。两版行走耗时都取自浏览器内相邻的 Present。独立读取的两轮都没有遗留请求。当前验收还要求取消数为零，所有请求全部成功返回。

| 模式 | 缓存 | 启动至进程退出等收尾 s | 行走 FPS | 平均间隔 ms | 最长 ms | 行走等待合计 ms | 绘制总数 |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 默认 | 冷 | 130.22 | 16.68 | 59.961 | 82.1 | 52 | 29,894 |
| 独立读取 | 冷 | 110.34 | 15.55 | 64.305 | 104.1 | 93 | 30,073 |
| 默认 | 暖 | 97.89 | 20.11 | 49.725 | 121.3 | 26 | 29,910 |
| 独立读取 | 暖 | 92.31 | 19.02 | 52.573 | 78.5 | 39 | 29,956 |

独立读取的两次测试经过消息通道交接 3,872 页和 3,957 页。无待处理请求或错误，四次音乐调度均无欠载。冷、暖启动至完成路线的用时均缩短，但行走的平均间隔均增大，最长间隔变化方向不一致。两组实际行走距离和读取量有差异。当前数据不足以证明独立读取带来稳定的帧率提升，维持默认单游戏 Worker。

[室外分项样本](../reports/tes4-1.0.228-cb6aa2fb/walk-costs.json)中，walk8 的 21 个计时样本均值为客体 49.79 ms、绘制 4.69 ms、I/O 2.68 ms。该组来自较早构建，只用于选择测量方向。另见[客体线程切换与并行上限](guest-workers.md)。
