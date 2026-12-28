# 室外走动时的纹理转换开销

**本轮保留同步纹理路径。** [本地记录](../reports/tes4-1.0.228-cb6aa2fb/texture-workers.json)来自 1.0.228 的闸门存档和 Wasm `6b26739e`。走出下水道后连续观察 44 个 Present 间隔，前进 200.277 个游戏单位。期间没有调用 BC3 编码、BC 解码或 mip 生成。第一个间隔内的 19 次上传把 77,824 字节 L8 转为 RGBA，耗时 1.696 ms，占该间隔 893.303 ms 的 0.19%。其余 43 个间隔没有上传或转换。即使这些操作能免费移出游戏线程，整段 4,034.940 ms 最多也只能减少约 0.04%。这条路径上的纹理转换无法解释持续偏低的帧率。

## 加载阶段的分布

从启动、读取存档、出门到步行开始时的 Present，宿主共提交 8,868 次纹理上传，计 311,074,380 字节。一次上传可能只涉及一层 mip 或一个矩形。表中只列格式转换和补齐 mip 的时间。

| 操作 | 次数 | 字节数 | 合计 ms | 单次 p95 ms | 单次最长 ms |
|---|---:|---:|---:|---:|---:|
| BC1、BC2、BC3 展开为 BGRA | 443 | 31,149,024 | 390.229 | 3.841 | 40.155 |
| 补齐 mip | 443 | 7,127,164 | 20.889 | 0.291 | 1.046 |
| BGRA 编码成 BC3 | 8 | 290,816 | 6.902 | 5.013 | 5.013 |
| DDS 内的 L8 展开为 BGRA | 2 | 92,842 | 2.226 | 1.201 | 1.201 |
| 上传前补全 X8 透明度或展开 L16 | 9 | 80,392 | 0.744 | 0.384 | 0.384 |

字节数按输入统计，补齐 mip 按新增输出统计。另有 526 次完整 BC 链复制和 8,859 次直接上传。每个阶段都可能处理同一张纹理，不能把各阶段的字节相加，也不能据此计算下载带宽。

加载优化可优先测 [BC 解码](../web/host/d3dx.mjs)和缺失层级生成。原有 `loadTexture` 回调直接写入托管纹理，返回前就会提交上传。若分配给 Worker，需要先保护源数据与目标纹理的生命周期，保证同一调用只发布一次结果，并在提交给队列后才能让客体复用内存。没有可重叠的独立工作时，发消息再等待结果仍会阻塞原调用。应先在切换区域、转向及无原生 BC 支持的设备上重测，比较更快的本地解码与异步准备方案的净收益。

## 测量边界

- [诊断工具](../tools/perf/texture_events.mjs)仅在指定的 Node 进程中修改模块加载结果。原有模拟显示仍照常工作。每个上传矩形还会在同一份只读数据上运行 [gpuTexture.upload](../web/gpu/texture.mjs)，以空队列接收结果，根据是否沿用输入数组区分直传与转换。没有计入模拟显示自己的复制耗时、GPU 命令冲刷、真实 writeTexture 或绘制执行时间。
- 采集器在连续 45 个 Present 边界划分 44 个完整间隔，第一个间隔编号为 1。起点和终点分别核对宿主累计上传次数、上传字节及 D3DXLoadSurfaceFromSurface 次数。直接复制、直接上传均不计入转换时间。记录中没有像素、文件内容或存档。
- 这次 Node v25.6.0 回放启用了 BC，机器同时有其他负载。单次计时包含线程被抢占的时间，p95 使用向上取整的样本排名。计时用于描述本次回放，不可直接当作 Chrome 实际帧率，也未覆盖整张地图。

## 复现

需要与闸门检查点兼容的本机构建和用户本地镜像。采集和汇总应使用同一轮输出。

```sh
tmp=$(mktemp -d)
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
NODE_OPTIONS=--import=./tools/perf/texture_events.mjs \
  REOBLIVION_TEXTURE_EVENTS="$tmp/textures.json" \
  .venv/bin/python -m tools.perf.walk_blocks --time-build build/fps-wide/candidate \
    --from-wasm "$key" --output "$tmp/walk.json"
node tools/perf/texture_events.mjs "$tmp/textures.json" "$tmp/walk.json"
node --test --test-concurrency=1 tests/perf/{texture_events,walk_blocks}.test.mjs tests/host/{d3dx,d3d9}.test.mjs
```
