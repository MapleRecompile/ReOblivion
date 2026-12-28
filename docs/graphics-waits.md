# 1080p 转镜期间的图形等待和验收读回

先保留游戏 Worker 对设备的所有权。把验收截图交给另一个 Worker 对实际试玩没有帮助。绘制则值得先单独跟踪首次链接与缓冲重建的长尾。

## 哪种等待实际阻塞了客体

[离线汇总](../tools/perf/graphics_waits.py)选取 22 份带完整分页和唤醒记录的 1080p 报告，包括不同构建和对照顺序。42 个转镜窗口共 32,551 个间隔。此处仅统计 [scheduler](../web/host/scheduler.mjs) 在没有可运行任务时等待的胜出来源，不能计算与客体重叠的异步工作或同步 JS 耗时。

| 胜出来源 | 唤醒次数 | 累计等待 ms |
|---|---:|---:|
| DrawIndexedPrimitive，0x6cbf07 | 26 | 600.3 |
| DrawIndexedPrimitive，0x6cc1d3 | 2 | 25.8 |
| 创建顶点、索引缓冲及纹理 | 20 | 12.0 |
| GetRenderTargetData | 0 | 0 |

合计每帧 0.0196 ms。[一次试验](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-f1f124dc498a-wakes-pages-paired-poll-local.json)的 0x6cbf07 就占 471.7 ms。[新自动档快速试跑](../reports/tes4-1.0.228-cb6aa2fb/quick-fpu-constant-30-1920x1080-739b67c41f44-batch-local.json)单列，834 帧、7 次图形唤醒、合计 12.7 ms。

下一次若追查 0x6cbf07，可在测试路由上给 [buffer.ensure](../web/host/d3d_buffer.mjs)、[固定管线](../web/gpu/fixed.mjs) 和 [可编程管线](../web/gpu/programmable.mjs) 的待完成对象分别打标签，按设备、资源代次与准备阶段计数。查明是否重复构建后，再决定预热哪些管线。[实际读回](../web/host/d3d_texture.mjs)必须在原调用重试且对象仍有效时写入客体。存档和切场景需要另测。

## 单独移走验收读回能省多少

有 10 个后续窗口记录了上一个检查点的读回。首个窗口之前没有截图，末尾的读回在计时外。这 10 窗共 7,823 帧，读回中位数 25.8 ms，合计 269.7 ms。假定这一段全部免费且其他时间不变，平均帧率从 26.082 升至 26.106。各列独立从原始首间隔扣减，避免把已包含在 setup 内的两项再重复扣掉。

| 首间隔 | 原始 | 仅扣读回 | 仅扣进度回报 | 扣整个 setup |
|---|---:|---:|---:|---:|
| 中位数 ms | 96.05 | 69.50 | 68.65 | 38.65 |
| 超过 50 ms 的次数 | 10 | 10 | 10 | 0 |

## 命令打包的量级

[两段 1080p CPU 样本](../reports/tes4-1.0.228-cb6aa2fb/soak-cpu-173-1920x1080-d8300c31d256.json)合计 133,160 次。按 `9787e9b` 时的源码行号，`programmable.mjs` 占 4,873 次（3.66%），其中 `pack` 占 1,305 次（全部样本的 0.98%）。连同 `d3d_draw`、`d3d_device` 和 `d3d_state`，四个文件合计 6.91%。这是采样栈顶比例，无法等同比例换算成节省的毫秒数。后续已有常量和材质优化。即使分出命令编码，生产端仍要保留可变常量、几何更新和资源生命周期的顺序。[既有双缓冲实验](host-performance.md#是否把-gpu-命令移到另一个-worker)只传不可变几何的编号，遗漏了这些成本。

```sh
.venv/bin/python -m unittest tests.test_graphics_waits tests.test_long_frames
git ls-tree -r --name-only 5f4a6ad reports | \
  grep -E '/(exterior-chrome-soak-[0-9]+-1920x1080-.+-wakes-pages.*poll-local|scalar-soak.*1920x1080.*)\.json$' | \
  xargs .venv/bin/python -m tools.perf.graphics_waits
```
