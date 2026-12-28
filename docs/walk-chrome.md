# Chrome 室外行走构建对照

同一份私有闸门快存、640×480 WebGPU、原版 1.0.228、静音实时音频。分别为两版 Wasm 新建临时站点。每版冷启动一次，然后在同一浏览器配置下重启并复用缓存。出门后发出相同的 24 次前进轮询，记录 44 个连续 Present 间隔及每帧可编程绘制数，核对读档、场景、画布、声音调度与自动档轮换。比较前要求两版对象清单仅 driver.cpp 和 regions.cpp 的对象摘要发生变化，并在首次启动前固定各次测试使用的 JavaScript 模块内容。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_gate_cache \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --compare-walk path/to/candidate --report
```

## 有界循环前缀

[完整数据](../reports/tes4-1.0.228-cb6aa2fb/walk-chrome-f3aeae9577b1-local.json)的模块组合摘要前缀为 c371919d。同机并行运行其他构建、Node 路线与测试，负载随时间变化。

| Wasm | 缓存 | 平均间隔 ms | FPS | 可编程绘制总数 | 前进距离 |
| --- | --- | ---: | ---: | ---: | ---: |
| a559c930 | 冷 | 60.120 | 16.63 | 30,057 | 159.34 |
| a559c930 | 暖 | 57.780 | 17.31 | 30,141 | 139.96 |
| f3aeae95 | 冷 | 59.970 | 16.67 | 29,954 | 135.97 |
| f3aeae95 | 暖 | 59.175 | 16.90 | 30,070 | 153.01 |

四次测试均无音乐调度欠载，176 个间隔中没有一个达到 16.67 ms 预算。候选冷启动后的行走均值快 0.15 ms，暖启动后慢 1.395 ms。实际移动距离随物理时间变化，不能归因于一个循环的修改。保留现役构建，候选仍是显式构建选项。
