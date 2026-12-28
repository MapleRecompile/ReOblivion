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

## 59 处调用的配对构建

将训练命中门槛提高到 256，保留跨区、有同区热后继并能沿热分支走到 RET 的调用。遇到嵌套调用停止遍历。允许被调函数的第一块直接分支到另一个区，要求所有候选后继均在该区。这覆盖 0x6d817d → 0x6e03f0 → {0x6e0403, 0x6e0446}，真实返回点为 0x6d8197。59 个位置共预测命中 72,283 / 71,614 次（训练 / 留出）。这只统计去程，回程和整体耗时需另测。

生成器保留真实查表、压栈和目标校验。若观察开启、预算不足、出现故障或目标不符，交还原分派。实际进入每个新区域前都扣预算并发布最后入口，只有从已知 RET 到达原后继才局部续跑。

```sh
set -o pipefail
.venv/bin/python -m unittest tests.test_dynamic_edges tests.test_virtual_calls tests.test_zone_calls
.venv/bin/python -m tools.perf.virtual_calls --output build/fps-virtual/pair
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-virtual/pair
node tools/perf/virtual_entries.mjs build/fps-stack-single/candidate build/fps-virtual/pair
```

配对构建 1765d91a0f19 对照独立基线。8,993 个有界热入口各 8 种输入，71,646 次预算耗尽、270 次相同陷阱、28 次其他相同停点。排除 49 个不定长入口。另在 0x6d8117 和 0x6d817d 处构造虚表，逐步增加预算，对照分支、目标未命中、监视、脏区和越界。30 次一致，含 3 次相同陷阱。该定向检查只覆盖两个调用点，核对 CPU、测试内存、脏区、停点与异常，未比较全部客体内存。
