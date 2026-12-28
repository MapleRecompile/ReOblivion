# 32 条跨区静态边的 Wasm 尾调用试验

[离线生成器](../tools/perf/zone_tail.py)从栈合并版 d8300c31 的[普通帧计数](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)选址。只取训练窗有样本、起点和目标都在 9,042 个热入口中的直接调用、无条件跳转和顺序转移。目标必须落在另一个 512 字节区。CALL 只使用被调地址，保留原先的客体压栈和返回地址。

按 5–20 秒源 PC 命中数降序选 32 条，同数取较小 PC。来自 24 个源区，共 28 条 CALL、3 条 JMP、1 条顺序转移，前窗样本合计 39,450。35–50 秒留出窗有 39,045 个样本，占 975 条训练窗非零候选的 44.46%（39,045 / 87,817），占留出窗全部样本的 2.53%。这些是源块独立采样数，未计入预算截断、实际目标或后继执行代价，不能用来估算帧耗改善。

## 控制流与验证

[前一版单次跨区调用](zone-hop.md)改写了 726 个源区。这里仅在选定源函数返回前，确认还有预算、无故障且 EIP 正好等于目标，否则继续原出口。校验源和目标在实际路由中都有对应 case，目标处于映像热页且避开导入和返回哨兵。命中时预扣一块、将 previous 更新为目标地址，与外层驱动一致，再尾调同签名的目标区。预算和 previous 引用均来自外层调用者。若目标区本身也已入选，仍可继续尾跳，次数受预算限制。其余目标沿用各自的原区、栈、点积或成对写回实现。

emsdk 7.0.5 下，仅设置函数属性 target("tail-call") 的小样会警告忽略 musttail 并产生普通 call。因此构建器还需为试验翻译单元添加 -mtail-call，源码用 __has_cpp_attribute 拒绝忽略 musttail 的情况。配对版仅给 prefix.cpp 加选项，保持 run 及原区不变，run_prefix 进入新路由。单入口版给 driver.cpp 加选项，编译器可能改变同一文件的其他调用。其他分片不加选项。链接后按 Wasm 名称节和代码段定位试验区，调用 llvm-objdump 逐区确认至少一条 return_call，并打印总数。运行环境须支持 Wasm 尾调用。

```sh
.venv/bin/python -m unittest tests.test_zone_tail
.venv/bin/python -m tools.perf.zone_tail --output build/fps-tail/pair
.venv/bin/python -m tools.perf.zone_tail --single --output build/fps-tail-single/candidate
```

单测用临时双区小样核验两条链接后的 return_call，在 Node 中执行 1,000,001 次循环转移，并检查预算耗尽、故障和 EIP 偏离时的回退。单测没有覆盖游戏中的所有访存与异常。单入口和配对入口仍需分别做实际差分及独立实绘验证。本工具不更换试玩构建。

实际配对构建 `2365713f4963cfe6429162c71071e04162e58a15dfe897d17db9959438e5014d` 的链接检查通过。24 个试验区均有直接尾调用，合计 32 条 return_call。此结果验证编译产物，尚不能说明游戏运行时各边的命中率或耗时。

## 真实模块的逐边差分

```sh
set -eo pipefail
.venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate build/fps-tail/pair
.venv/bin/python -m tools.perf.tail_entries | node tools/perf/tail_entries.mjs build/fps-stack-single/candidate build/fps-tail/pair
```

配对版通过 71,944 项[独立热区入口检查](stack-arena.md)，71,646 项预算耗尽、270 项相同陷阱、28 项其他相同退出。这个单步检查只会走到判断尾调用之前，另做[逐边验证](../tools/perf/tail_entries.mjs)。在同样八种内存和寄存器组合下，每条边先用一块预算核对精确出口，再用两块预算核对目标确实退役。执行前按[选址与函数摘要](../tools/perf/tail_entries.py)单独核对三处重复指令 532438、716f30、717040，均在块内将 ECX 设为 9 后执行一次 REP MOVSD。其余块来自已排除可变重复指令的清单。

32 条边共 512 组输入，256 次两块执行均走到各自目标，零陷阱。核对停止状态、当前和上个 PC、完整 CPU、12 KiB 测试区和零页与前置 64 字节改动。未核对整个客体地址空间。
