# 两处 CRT 类型名比较

在游戏的 `0x96162c` 和 `0x9616c6` 循环中，描述符指针不同会触发一次类型名比较。此前只加速了连续四字节相同的前缀。这次[生成器](../tools/perf/type_scan.py)直接处理整个不等分支，连同返回、测试和两次弹栈。实际压栈和循环尾仍执行原指令，保证被覆盖的输入、退出条件及下一项索引可见。未更改类型匹配规则或寻路次数。

两个字符串都必须位于普通客体内存，第一串需要四字节对齐。按小端顺序找首个差异字节，并先排除其前面出现共享结束符的情况。若前缀有 n 个相等的非零字节，整轮需 7 + 2n 个块。预算不足、相等、未对齐、边界、监视及方向反转均退回原比较。控制构建导出开关和两项累计计数。

## 差分和计时

[检查记录](../reports/tes4-1.0.228-cb6aa2fb/type-scan-checks-local.json)包含 4,370 个专门用例、8,482 次检查和 14 次陷阱。[差分脚本](../tools/perf/type_scan.mjs)检查分段执行、NUL 位置、字节顺序、命中和回退计数、栈重叠与多轮扫描。另与扫描版核对 100,360 次热入口和 18,681 次冷热边界、214 条尖峰分支和 128 次陷阱相关检查。

| 循环 | 首个差异偏移 | 每次调用行数 | 原版 ns/行 | 合并 ns/行 |
| --- | ---: | ---: | ---: | ---: |
| 0x96162c | 0 | 1 | 44.36 | 35.03 |
| 0x96162c | 3 | 8 | 50.66 | 21.27 |
| 0x96162c | 12 | 8 | 97.85 | 21.27 |
| 0x9616c6 | 0 | 1 | 41.14 | 29.51 |
| 0x9616c6 | 3 | 8 | 48.32 | 20.52 |
| 0x9616c6 | 12 | 8 | 100.11 | 21.58 |

表中是 12 轮 Node 线程 CPU 时间的中位数。偏移零仅运行一行，含完整的 JS 调用成本。不同偏移的结果不能直接相减推算每个字节的成本。

## 120 秒浏览器覆盖

[逐帧报告](../reports/tes4-1.0.228-cb6aa2fb/type-scan-distance-120s-1920x1080-ac4b6a2e3713-local.json)为开启计数器的控制构建，使用原始 1.0.228、室外存档、固定步行节奏和 1080p 短视距。与[历史对照](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)的起点相同，检查点 XY 最大偏差 2.19，通过镜头校验。报告仅记录每帧命中数和回退数，不采集字符串内容。

| 计时窗口 | 命中总数 | 每帧中位数 | 单帧最多 |
| --- | ---: | ---: | ---: |
| 0–30 s | 400,721 | 291 | 356 |
| 30–60 s | 253,701 | 167 | 220 |
| 60–90 s | 245,298 | 167 | 180 |
| 90–120 s | 549,817 | 167 | 302,785 |

共 1,449,537 次命中，两个 CALL 位置的回退计数为零。直接通过指针相等判断的对象不会进入计数。第 5,075 帧在 102.62 秒结束，371 次绘制，188,341 次锁缓存命中，主动让出 0.3 ms，显式等待为零。这一帧占整段类型比较的 20.9%。普通帧中位数只有数百次，即使每次节省 80 ns，一般也只节省约 0.01–0.02 ms。

5,939 帧的平均为 49.48 FPS，P95 为 23.7 ms，P99 为 33.2 ms，最长 249.801 ms。扣除已测等待和让出后，平均每帧仍超过 60 FPS 预算 3.30 ms。四次超过 100 ms 的长帧均无资源页送达。本地收到资源共 13,625,804 字节，有数据的 80 帧里单帧最多 576 KiB。音乐最低提前量 2,678 ms，欠载为零，未试听。独立运行未超过历史对照，不能从这组计数推断优化前后的因果差值。保留为实验，不更改播放器默认值。

```sh
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.type_scan --control --output build/fps-type-scan/candidate
node tools/perf/type_scan.mjs --bench
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.type_scan_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-type-scan/candidate --output build/type-scan-local.json --sha256 ac4b6a2e37134d05148dcb5fcab6ec29d74d8a0d3c6ef3d6474f016270243659
```
