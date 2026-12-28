# 整数标志的 Wasm 指令选择

[生成器](../tools/perf/zone_flags.py)只试改栈合并版当前分派到的 C++ 热译块。对低字节做 popcount 后取反最低位得到 x86 PF。对已有的两个无符号 32 位临时量做小于比较得到 SUB 或 CMP 的 CF，保留算术结果和其余所有标志。减借位 SBB、非 32 位借位和已有的辅助函数不改。内存读取次数、寄存器提交次序、跳转、异常和预算控制流保持原样。

- em++ -O2 编译独立奇偶函数时，原表达式含三次右移和四次异或，候选含一次低字节掩码、一次 i32.popcnt、一次异或和一次取低位。独立的旧借位样例有两次 i64.extend_i32_u、i64.sub、i64.shr_u 和 i32.wrap_i64。编译完整区时可能继续折叠。
- 活跃区内匹配 7,899 条奇偶标志赋值、1,830 条减法借位赋值，分布在 5,689 个块和 1,237 个区。链接后按 Wasm 名称段定位试验函数，LLVM 反汇编在其中 1,200 区找到共 5,543 条 i32.popcnt。静态指令数量不能用来估算帧耗。
- [专项测试](../tests/test_zone_flags.py)核对 1,048,576 组输入，两个操作数各自枚举 256 种低字节和四组高位。逐项核对覆盖源寄存器后的结果、CF 和 PF，并检查不支持的形态继续保留原式。

## 对照与地址布局

初版 `2f39eb54b741` 复制了全部 1,439 个区。客体起点向后移动 496 字节。逐字节对照发现额外的常量包含 `7ff000` 及 `974c00` 区的入口和跳板地址。18 次差异涉及 `8277f6`、`828b70`、`843440`、`843526`、`843660`，合成的近零寄存器可使访问落入客体起点之前。该版已清理，没有进入整帧测试。

新版 `f154e4b499b5` 配对版共 132,204,625 字节，未修改的区继续调用原函数。客体、寄存器和线性内存大小与栈合并版均一致，分别为 7,252,800、1,080,994,712 和 1,081,016,320。独立实例对照 8,993 个入口的 71,944 项检查全部通过，包含 71,646 个预算耗尽、270 个相同陷阱和 28 个其他相同退出。另有 49 个无界重复入口未测。

```sh
.venv/bin/python -m tools.perf.zone_flags --paired --output build/fps-flags/pair
.venv/bin/python -m unittest tests.test_zone_flags
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-flags/pair
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-flags/pair --resolution 1920x1080 --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io
```

## 整帧结果

[1080p 室外实绘](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-f154e4b499b5-wakes-pages-paired-poll-local.json)采用 Chrome 159、1.0.228、静音 Web Audio，出门和读档后转镜 60.062 秒。A 为标志优化，B 为栈合并版。每 8 帧按 ABBABAAB 交替，每个 30 秒窗口排除开头 32 帧及末尾不满组。前期加载阶段还有编译和差分任务。表中均为毫秒，组差为 A−B。

| 窗口 | 组数 | A 均值 | B 均值 | 组差中位数 | P95 A / B | P99 A / B |
|---|---:|---:|---:|---:|---:|---:|
| 首窗 | 90 | 39.512 | 39.051 | +0.125 | 46.1 / 45.0 | 78.4 / 62.4 |
| 次窗 | 94 | 38.007 | 38.192 | −0.150 | 40.3 / 40.2 | 53.1 / 51.7 |
| 合计 | 184 | 38.743 | 38.612 | +0.025 | 44.0 / 42.9 | 64.3 / 55.4 |

两边各 736 帧，间隔中位数都为 37.7 ms。所有 1,543 个原始间隔超过 16.67 ms，其中 43 帧超过 50 ms，5 帧超过 100 ms。两次启动的音乐欠载为零。A 在两个窗口的均值变化方向不一致，P95 和 P99 均较长。保留原有标志计算，不提升到单入口构建。临时测试构建已清理。
