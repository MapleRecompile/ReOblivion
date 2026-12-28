# 固定功能绘制的提交次数

原有可编程着色器路径可以批量提交，固定功能路径为每条绘制单独提交。现在可以向 [display](../web/gpu/display.mjs) 传入 `{batch:true,fixedBatch:true}`，在固定功能路径上复用同一个渲染通道。默认关闭这一选项。已有试玩服务与部署配置保持原样。

## 顺序和资源

- [固定管线](../web/gpu/fixed.mjs)最多连续记录 64 条绘制。每条有 400 字节独立常量，按设备要求对齐。对齐 256 字节时，暂存区和 GPU 缓冲区各 32 KiB。每条管线按槽延迟创建绑定组。每批上传一次，提交后才重用对应的偏移。
- 每批追踪所有顶点、索引、采样纹理和渲染目标，缓冲或纹理的改写与销毁沿用显示端的资源回调。更换颜色或深度附件、清屏、读回、切换到可编程绘制或 Present 时先提交。遮挡查询独占一次提交。取消裁剪时恢复整个附件的范围。
- [队列测试](../tests/perf/fixed_batch.test.mjs)在提交时检查缓冲内容，覆盖旧绑定被覆盖、对齐、查询、裁剪和跨批重用。[真实设备](../reports/tes4-1.0.228-cb6aa2fb/graphics-readback.json)逐像素核对 67×8 的 BGRA8 目标。连续 65 次绘制后改写索引，下一列几何退化，应保持清屏颜色，恢复后最后一列须有正确颜色。536 个像素均通过。

## 复测

```sh
.venv/bin/python -m tools.accept_graphics --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.gpu_passes --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --resolution 1920x1080 --fixed-batch --output reports/tes4-1.0.228-cb6aa2fb/gpu-fixed-batch-1920x1080-d8300c31d256.json
.venv/bin/python -m tools.perf.fixed_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output reports/tes4-1.0.228-cb6aa2fb/fixed-pair-1920x1080-d8300c31d256.json
```

后两条命令的输出必须是新路径。它们沿用原生 1080p、原版 1.0.228、栈合并构建、自动档重启和转镜输入，运行在本机临时服务。静音启动可观察音乐缓冲计数，不能验证听感。

## 单独开启批处理

[时间戳报告](../reports/tes4-1.0.228-cb6aa2fb/gpu-fixed-batch-1920x1080-d8300c31d256.json)测得 809 个间隔，30.045 秒，26.93 FPS，P99 为 47.6 ms。7 帧超过 50 ms，最长 74 ms。两次启动的音乐缓冲欠载均为零。110 个有效样本，6 次槽满，零溢出和无效结果。与[单条提交](gpu-timestamps.md)相比，采样帧的绘制通道数量中位数从 74 降至 63，约减少 15%。这个数量包含固定和可编程两条路径，不包含纯清屏。绘制覆盖中位数从 5.83 降至 5.64 ms，P99 从 7.73 升至 9.63 ms。全程帧率从 27.12 变为 26.93。两次有时间戳的独立启动只能说明实现确实减少了通道，不能证明整帧有稳定收益。

## 同进程逐帧配对

[配对工具](../tools/perf/fixed_pair.py)只修改临时验收服务返回的模块。两个固定功能渲染器各有独立常量、绑定和管线缓存，共用同一游戏世界、设备、资源和可编程渲染器。每次 Present 完成后为下一帧选择 A 批处理或 B 单条提交。未启用 GPU 查询。每 30 秒交换顺序，舍去各窗口开头的 32 帧和不完整尾组。每八帧两边各四次，按组内各自的平均值计算 A−B。首轮加载时运行了单元测试，早于重启后的计时。

[原始记录](../reports/tes4-1.0.228-cb6aa2fb/fixed-pair-1920x1080-d8300c31d256.json)共 1,617 个间隔，60.052 秒，音乐欠载两次均为零。保留 193 组，两端各 772 帧，均为每帧 44 次固定绘制，实际固定管线提交从每帧 44 次降至 33 次。可编程绘制合计为 642,314 和 642,322 次。

| 顺序 | 组数 | A 均值 ms | B 均值 ms | 组差中位数 ms | A / B 的 P99 ms |
|---|---:|---:|---:|---:|---:|
| ABBABAAB | 95 | 37.668 | 37.598 | 0.000 | 60.2 / 66.7 |
| BAABABBA | 98 | 36.503 | 36.599 | −0.038 | 47.0 / 48.7 |
| 全部 | 193 | 37.076 | 37.091 | −0.025 | 55.5 / 54.9 |

A 快 97 组，B 快 93 组，3 组相同。两端都有 12 帧超过 50 ms，超过 100 ms 的两帧均落在 A。两个窗口的均值差方向不一致，混合顺序也可能使一帧的 GPU 工作影响后一帧。固定功能提交次数减少 25%，整帧平均只相差约 0.014 ms。保留选项用于复测，不默认开启。下一步优先查每帧约 832 次可编程绘制之前的客体计算和宿主调用。
