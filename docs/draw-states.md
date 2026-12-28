# 室外行走的渲染状态重复率

[诊断脚本](../tools/perf/draw_states.py)只给临时 Chrome 验收服务的响应插桩。在 Wasm `6b26739e`、Headless Chrome 159、WebGPU 640×480 上从闸门存档走到室外。沿用原路线的存档、输入、音频、像素和移动检查。统计按下前进键至松开后的 44 个完整 Present 间隔，每个间隔另核对可编程绘制总数。

## 优化前

| 可编程状态 | 原调用数 | 潜在重复 | 判断范围 |
|---|---:|---:|---|
| 绑定组 | 29,964 | 1,716 | 同一 pass、管线、绑定组和两个动态偏移 |
| 模板引用 | 352 | 308 | 同一 pass、已设相同引用值 |
| 裁剪矩形 | 0 | 0 | 同一 pass、连续相同矩形 |

每个间隔均有 39 次完全重复绑定、7 次重复模板引用。未观察到新的 D9WG 翻译或可编程渲染管线链接，新增 6 个绑定组。此段不支持为编译或裁剪状态增加常驻线程。

顶点和像素阶段共检查 59,928 份常量。其中 28,314 份因内容相等已跳过写入，占 47.25%，避开 7,213,520 字节。有效常量写入 27,174,128 字节，分 1,174 次上传共 31,661,648 字节，含对齐间隙 4,487,520 字节。可编程 pass 提交 1,220 次。另有 2,205 次顶点或索引缓冲区写入，共 1,385,748 字节。这些是 CPU 端队列调用量，不能解释 GPU 执行时间或远程资源带宽。

## 复现

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.draw_states \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --dispatch build/fps-wide/candidate --output build/draw-states.json
node --test tests/host/{draw_states,program_cache}.test.mjs
```

[逐帧计数器](../tools/perf/draw_states.mjs)独立统计请求和实际调用。绑定组请求数等于绘制数。模板与裁剪的请求字段以 `Requests` 结尾，撤销裁剪时恢复全屏也计请求。`Repeats` 统计满足重复条件的请求，`Calls` 为实际调用。每个间隔的调用数应介于去重后的下限和请求总数之间。未记录任何纹理、常量内容、角色信息或存档数据。
