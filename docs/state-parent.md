# 合并渲染状态更新的共同调用点

[此前的批量状态查询](lookup-batch.md)分别加速 8 槽和 5 槽的循环。[本次试验](../tools/perf/state_parent.inc)从更上层的 `0x6d7230` 一直处理到 `0x6d7058`，包括两个状态循环、查询键 11 和最后一次虚调用的短路返回。后续纹理回调仍由原始代码执行。

检查两个对象的虚表、槽位范围、活动标记、索引、期望值、键 11 的映射，以及所有读取与栈写入区域的重叠。8 槽允许主列活动或两列全无，5 槽要求主列全部活动。只接受目标值已一致的更新。若需要真实的状态更改、遇到备用列、监视、地址异常或预算不足，则完整走原始路径。成功时恢复 80 字节栈残留和原寄存器状态，实际消耗 85 + 6 × 活动主槽数个块。

## 检查

初版控制计数器把寄存器区移动了 8 字节，布局检查阻止了计时。改用 Wasm 独立全局变量，恢复原 CPU 与客体偏移。对宽槽位回退，原始指令只加载 AX，测试检查 EAX 的高 16 位仍来自槽号。

[专项测试](../tools/perf/state_parent.mjs)检查全部 256 种活动掩码，对 5 种典型掩码逐个切分预算，同时覆盖非对齐、观察器、方向标志、数据覆盖、失配、虚表变更和越界。[实测记录](../reports/tes4-1.0.228-cb6aa2fb/state-parent-checks-local.json)包括 2,982 个用例、5,390 次检查和 9 次陷阱。通用 100,360 次热入口、18,681 次冷热边界、214 条尖峰分支和 128 次陷阱相关检查均通过。

| 8 槽活动数 | 块数 | 原版 ns | 合并 ns |
| ---: | ---: | ---: | ---: |
| 0 | 85 | 225.2 | 38.0 |
| 5 | 115 | 157.3 | 42.5 |
| 8 | 133 | 161.2 | 45.0 |

每轮 16,384 次调用，交换顺序，记录 12 轮线程 CPU 时间中位数。合成测试包含 JS 调用成本。

## 浏览器交替计时

[60 秒记录](../reports/tes4-1.0.228-cb6aa2fb/state-parent-distance-60s-1920x1080-1c65b3c7f71b-local.json)在同一实例中切换控制开关，A 关闭合并，B 开启。使用 1.0.228、1080p 短视距、固定步行节奏、合并提交、锁缓存和异步音乐。每个 30 秒窗口跳过前 32 帧和末尾不完整组。每组 8 帧，各取 4 帧平均，正差表示 B 较快。

| 顺序 | 每侧帧数 | 每帧命中 | 命中率 | B 更快的组 | 组差中位数 ms | 扣等待和让出后 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 716 | 452.76 | 75.99% | 90/179 | 0.025 | 0.100 |
| BAABABBA | 728 | 454.78 | 76.07% | 101/182 | 0.1375 | 0.1125 |

| 顺序 | A → B 均值 ms | A → B P95 ms | A → B P99 ms | A → B 绘制总数 |
| --- | ---: | ---: | ---: | ---: |
| ABBABAAB | 20.402 → 20.385 | 24.6 → 24.2 | 33.8 → 33.5 | 255,659 → 255,661 |
| BAABABBA | 20.036 → 20.116 | 23.1 → 23.3 | 33.6 → 36.0 | 261,589 → 261,601 |

B 共命中 655,254 次，回退 206,544 次。最长 127.6 ms 的一帧含主动让出 104.7 ms。两窗合计含预热共 2,963 帧，交替运行平均 49.36 FPS。音乐最低提前量 2,678 ms，欠载为零，未试听。该测试没有运行到第 102 秒，不能用于评价寻路长帧。中位数略有收益，第二窗均值和慢帧却变差，未启用为默认版本。

```sh
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.state_parent --control --output build/fps-state-parent/candidate
node tools/perf/state_parent.mjs --bench
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-state-parent/candidate --output build/state-parent-local.json --sha256 1c65b3c7f71b11355d6c486ba0c78f376e35b777b2a7dc1f2604fd0ab110833f --mode state-parent --short-distance
```
