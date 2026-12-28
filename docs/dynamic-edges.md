# 室外间接调用与返回目标

[原始计数](../reports/tes4-1.0.228-cb6aa2fb/dynamic-edges-1920x1080-d8300c31d256-local.json) 采自 stack-single d8300c31d256，1080p 转镜 60 秒，使用玩家批处理。两个窗口各跳过 1 个超过 80,000 次入口的尖峰帧，分别留下 380、375 帧和 1,532,906、1,562,957 个块样本，音乐欠载 0。插桩改变运行时成本，不能用这些帧计数推算正常 FPS。

在约每 512 块一次的随机预算结束后，用最后执行块和当前 PC 记录边。只保留 9,042 个热地址内的目标。0 汇总其余目的地，仍计入分母。每个来源按 5–20 秒窗口挑一个命中至少 32 次且占比不低于 80% 的热目标，平票时取较小地址。35–50 秒的窗口仅用于验证。表中占比的分母包含未选择的来源。

| 类型 | 来源数入选 | 训练命中 / 同类样本 | 留出命中 / 同类样本 | 留出覆盖 |
| --- | ---: | ---: | ---: | ---: |
| 间接 CALL | 216 | 95,020 / 116,087 | 93,708 / 115,809 | 80.92% |
| 间接 JMP | 12 | 2,067 / 5,380 | 2,042 / 5,477 | 37.28% |
| RET | 213 | 67,658 / 190,260 | 66,837 / 189,074 | 35.35% |

先试间接 CALL。返回点用调用指令的真实后继和运行中的返回地址双重核对，避免把同一 RET 固定到一个调用方。以下命令要求工作区已有原始游戏镜像、关卡测试缓存和 stack-single 构建。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.dynamic_edges --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output build/dynamic-edges.json
```
