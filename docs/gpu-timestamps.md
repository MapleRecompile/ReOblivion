# 1080p 室外绘制时间戳

[临时服务](../tools/perf/gpu_passes.py)仅在验收进程请求设备已公开的 `timestamp-query` 功能。缺失时仍完成场景，记录 supported=false 和空汇总。无需改动试玩模块或浏览器开关。出门、重启、读自动档、处理任务提示和移动全部通过后，在转镜阶段每 7 帧采一次。使用[原生 1080p 分辨率](exterior-resolution.md)，其余画质为默认设置。

## 排查无效时间戳

[第一轮](../reports/tes4-1.0.228-cb6aa2fb/gpu-passes-1920x1080-d8300c31d256.json)包含清屏、固定和可编程绘制。Chrome 159 报告支持查询，但四槽中有 37 次全忙，82 次读回没有完整有效的起止时间。这次没有可用的 GPU 时间。

使用相同浏览器创建 1920×1080 的 BGRA8 渲染附件，分四个通道使用 loadOp=clear，只在第一、三、四个通道提交全屏三角形。分别用 8 和 2,048 个查询槽，并比较共用、分开提交编码器。四种情况下，第二个纯清屏通道的结束时间都为零。去掉全部三角形后，四个通道均只有起始时间。还观察到下一通道开始时间早于上一通道结束时间。改进版保留清屏命令，单独计数，排除其时间戳。使用两帧同样的绘制序列复测，各三次绘制、一次清屏，两次读回均有效。

## 采样与口径

[异步队列](../tools/perf/gpu_passes.mjs)固定八槽。每槽可记录 1,024 个绘制通道，使用 16 KiB 解析缓冲与 16 KiB 映射缓冲，八槽共 256 KiB，另有查询对象。超量、忙、无效分别计数。帧末仅在已提交全部指令后安排查询解析和缓冲复制。映射完成才复用该槽，不等待上一帧。只在结束计时后收集未完成结果，验证读回数量和帧号。

每行依次为帧号、相邻 Present 的微秒数、绘制通道数、起止相同的通道数、时长总和、最早至最晚跨度、最长单通道、有效区间并集、排除的清屏通道数。四项 GPU 时间均为纳秒。先以整数作差，再换算单位。起止相同受量化影响，不能据此断定绘制无成本。时间反向、任一端缺失或整帧没有正时长，则丢弃该帧的时间戳。

- `coveredMs` 为至少一个已测绘制通道覆盖的时长，不重复计算重叠片段。
- `spanMs` 包含这些绘制之间的空档。`gapsMs` 可能包括上传、清屏、其他工作或等待提交，不能全部归为 GPU 空闲。
- `sumPassMs` 直接相加，可以超过跨度。以上均未直接测量纹理复制、浏览器合成或上屏时间。采样可能影响流水线，比较正式帧率要使用无探针运行。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.gpu_passes --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --resolution 1920x1080 --output reports/tes4-1.0.228-cb6aa2fb/gpu-draw-passes-1920x1080-d8300c31d256.json
```
