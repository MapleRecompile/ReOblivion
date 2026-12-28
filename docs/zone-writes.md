# 连续 MOV 写入与监视点

[生成器](../tools/perf/zone_writes.py)在 1.0.228 栈合并版的 83 个热区识别 94 个入口内的 105 组，共 555 条 32 位 MOV 写入。每组至少三次写入，地址为绝对地址或同一基址加非负偏移，数据来自寄存器或立即数。允许穿插绝对地址读取，按原次序逐条读写，基址寄存器不能在组内改变。

- 仅当 `g_mem` 等于当前 arena，未启用写入监视和脏区追踪，且所有地址均在客体范围内时，才合并重复的检查。用 memcpy 处理错位访问，先前写入仍对后面的读取可见。
- [轻量单测](../tests/test_zone_writes.py)覆盖存储别名、改写基址、未对齐、回绕、异常和启用观察器时的行为。独立 C++ 小样逐项比较 112 个输入。
- 初版配对模块 `c11dec049661` 通过全热区单块差分，但在 `0x87eacd` 监视 `0xb522a8` 时，陷阱后的 EBP 与原模块不同。仅保留一份相同的 C++ 回退语句不能保证停点寄存器现场相同。该模块已清理，没有跑浏览器计时。
- 修正版 `f1f124dc498a` 在入口发现观察器或基址不匹配时直接调用原 `run`，另外保留组内范围和状态校验。原始 Wasm 128,718,711 字节。客体、寄存器起点和整个线性内存大小分别为 7,252,800、1,080,994,712 和 1,081,016,320，与默认构建相同。

## 执行差分

[通用差分](../tools/perf/arena_entries.mjs)使用独立 Wasm 实例，测试 8,993 个入口各 8 组输入，排除 49 个未限制重复次数的入口。修正版 71,944 项全部通过，含 71,646 个预算耗尽、270 个同样陷阱和 28 个其他同样退出。通用差分仅覆盖选定内存区，不足以检查全部绝对写入。

[专项复核](../tools/perf/zone_writes.mjs)只在已核验散列的两个模块上运行，按 LLVM 反汇编确认的监视和脏区偏移设置观察器。首条绝对写入位于 `0xb522a8`，检查范围覆盖 `0xb52138` 至 `0xb5241f`。测试覆盖该块中 72 个写入地址的每个字节、四种栈位置（含与源和目标重叠）及脏区开关。在每个对齐组重新实例化，避免大量主动触发的 Wasm 陷阱耗尽未正常展开的栈。对照 CPU、停止状态、保存寄存器的栈、源、目标和脏区范围。共 2,336 项一致，其中 2,304 项捕获监视点陷阱。

## 局部计时

[计时脚本](../tools/perf/zone_writes_bench.mjs)只测 `0x87eacd`，每轮分别运行 131,072 次，包含复位 ESP 和 EIP 以及返回检查。预热 4 轮、测量 17 轮。8 个独立进程各自交替先后顺序，初始顺序正反各 4 个。先取进程内线程 CPU 中位数，再跨进程取中位数。原版 34.584 ns，试验版 33.115 ns，逐轮配对耗时比的中位数为 0.9604，8 个进程的比值均小于 1。当时另有 Chrome 加载。该短测不含其他 93 个入口，不能直接反映游戏帧率。

```sh
.venv/bin/python -m tools.perf.zone_writes --output build/fps-writes/pair
.venv/bin/python -m unittest tests.test_zone_writes
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-writes/pair
node tools/perf/zone_writes.mjs build/fps-stack-single/candidate build/fps-writes/pair
for i in 1 2 3 4; do
  node tools/perf/zone_writes_bench.mjs build/fps-writes/pair
  node tools/perf/zone_writes_bench.mjs build/fps-writes/pair --reverse
done
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-writes/pair --resolution 1920x1080 --restart --soak-seconds 60 --paired-soak --poll-soak --frame-io
```
