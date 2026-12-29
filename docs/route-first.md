# 先查热区再判断停点的成本

保留现有分派。单独启动的实验版跑到 **35.21 FPS**，但在同一 Wasm 实例里交替启用时，两种顺序下平均帧耗都略升。每帧约 5.4 万次进入快速版本，不能把它当成命中热区或省下停点检查的次数。

## 改动和前置条件

从 [O2 延后链接版本](driver-trial.md)出发，固定持续批处理、引用扫描、状态与数学路径。仅改 [run 的入口判断](../tools/perf/route_engine.py)。以 512 字节为一块，用无符号减法直接判断地址是否落在 `[0x401000,0x974e00)`，与 11,167 项区域索引一致。这个区间在镜像内，排除了返回哨兵、PE 导入和动态桩。其余地址照旧判断停点。保留以下约束。

- 空槽、区内找不到精确入口都回到原 dispatch。预算只扣一次，故障、越界和未映射返回值不变。
- NeedsHost 保留原 previous，引用扫描仍能识别调用者。进入实际客体块之前才发布新地址。
- A/B 版在同一实例内切换，两边都计数。独立版用 `--fixed` 去掉计数器、选择器和旧分支。1,477 个驱动函数中两版各只有 run 变化，原版 51,713 B，对照版 103,416 B，独立版 51,894 B。dispatch 保持 22,853 B。
- 两版各通过 [88 个停点边界和 100,360 个有界执行对照](../tools/perf/driver_entries.mjs)。622 次陷阱与原版一致，1 GiB 客体内存最终逐页一致。49 个可能执行无界 REP 的入口仍排除。

## 同进程交替

[原始记录](../reports/tes4-1.0.228-cb6aa2fb/route-pair-1920x1080-5f7eea4a815b-local.json)使用同一个 1.0.228 室外存档，1080p 转镜。每个 30 秒窗口略过前 32 帧和末尾不足 8 帧的部分。每组分别取 A 原版和 B 实验版的四帧均值，相减后对所有组取中位数。正值表示 B 节省时间。剩余时间仅扣显式等待和主动让出。

| 顺序 | 每边帧数 | B 每帧进入 run | B 更快组数 | A−B 中位 ms | 扣等待让出后 ms | 平均 A / B ms | P99 A / B ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 476 | 54,303 | 62 / 119 | 0.0500 | 0.0250 | 30.278 / 30.292 | 41.8 / 48.2 |
| BAABABBA | 480 | 54,387 | 61 / 120 | 0.0375 | 0.0125 | 29.912 / 30.065 | 43.9 / 41.6 |

## 独立运行与网络

[无计数器的 60 秒记录](../reports/tes4-1.0.228-cb6aa2fb/route-time-1920x1080-38f052e5ff5e-local.json)共 2,114 个间隔，均值 28.40 ms，两窗 P95 为 33.0 / 31.2 ms，P99 为 41.2 / 40.1 ms。最差 10 秒为 32.9 FPS。全部间隔超过 16.67 ms，10 个超过 50 ms，最长 93.8 ms。仅扣等待和让出后均值 28.08 ms，仍差 11.41 ms。音乐收到 61 包，最小提前量 2,689 ms，欠载零次。未检查扬声器听感。

[本地限速复测](../tools/perf/engine_reuse.mjs)共用 stack-single 锚点，独立版主模块 128,216,253 B，冷取 17,606,537 B，复用旧 O2 的 119 / 126 块时需 1,204,845 B，热取仅 20,051 B 元数据。冷取最大单段 128 KiB，一秒到达峰值 2,152,830 B。不含游戏资源和引导脚本，未部署到 R2。

## 复测

先准备[缓存、生成文件和独立存档](reference-scan.md#复测步骤)。使用尚不存在的构建及报告路径。

```sh
set -eo pipefail
base=build/fps-refscan-late/candidate
.venv/bin/python -B -m tools.perf.reference_engine --output "$base" --late
.venv/bin/python -B -m tools.perf.route_engine --output build/fps-route-first/candidate
.venv/bin/python -B -m tools.perf.route_engine --fixed --output build/fps-route-fixed/candidate
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs --route "$base" build/fps-route-first/candidate
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs --fixed "$base" build/fps-route-fixed/candidate
node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate build/fps-route-fixed/candidate --stream --anchor build/fps-stack-single/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.plane_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-route-first/candidate --output build/route-pair.json --sha256 5f7eea4a815b64d4122eab85f6ef371f0f9ed0e5801ca95c9f746560354b7992 --route
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-route-fixed/candidate --output build/route-fixed.json --sha256 38f052e5ff5e981e90671ef678f933ebf4ac32897d7056fd226494aada700e7e --inline-math --timing
```
