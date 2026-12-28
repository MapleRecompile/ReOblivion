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

## 1080p 两种次序的对照

Chrome 159 WebGPU，1.0.228，默认画质。本地出门、自动存档、完全重启浏览器、继续读档并完成移动。两次都在转镜阶段用同一个实例按 8 帧一组换入口。A 是尾调用，B 是栈合并版。两个 30 秒窗口各去掉开头 32 帧及末尾不完整组。对比每组四帧的平均时间，A−B 负值表示 A 更快。使用[同步导入调整](import-frames.md)后的同份脚本。加载时另有构建或测试，转镜计时前均已结束。

| 次序与原始报告 | 每侧间隔 | A 快 / B 快 / 相等 | A−B 中位 ms | A / B 均值 ms | A / B P95 ms | A / B P99 ms |
|---|---:|---:|---:|---:|---:|---:|
| [ABBABAAB](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-2365713f4963-wakes-pages-paired-poll-local.json) | 724 | 126 / 55 / 0 | −0.575 | 39.264 / 39.756 | 43.0 / 44.6 | 56.2 / 52.0 |
| [BAABABBA](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-60-1920x1080-2365713f4963-wakes-pages-reverse-paired-poll-local.json) | 748 | 113 / 72 / 2 | −0.325 | 38.068 / 38.465 | 41.4 / 41.6 | 52.4 / 52.5 |

各窗口组内差值中位数依次是 −0.800、−0.425、−0.175、−0.400 ms。两侧正序绘制数为 602,696 / 602,708，反序 623,832 / 623,831。两次正反序都改善普通帧，但最慢的 1% 没有稳定改善。混合吞吐分别为 25.26 和 26.09 FPS，均不能作为独立版帧率。四次浏览器启动音乐欠载计数都是零。配对模块已清理。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-tail/pair --resolution 1920x1080 --restart --soak-seconds 60 --poll-soak --frame-io --paired-soak
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-tail/pair --resolution 1920x1080 --restart --soak-seconds 60 --poll-soak --frame-io --paired-soak --reverse-pair
```

## 单入口静态与传输核对

独立版 `425713036f17` 也有 24 个目标区和 32 条 return_call。与栈合并版的 71,944 次独立入口、512 次逐边以及 380 次跨区路径预算切分差分全部通过。原始模块增加 1,731 字节。按[本地压缩引擎](play-engine.md#跨版本复用已下载的引擎块)固定分块方式冷启动多 407 字节。虽然改动很小，字节偏移却使所有固定的引擎块失去缓存命中。本次另行验证了跨版本重定位复用。

## 独立版转镜

[单入口实绘报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-30-1920x1080-425713036f17-wakes-pages-poll-local.json)用原生 1080p 默认画质。两次启动各五个检查点，每次核对 2,073,600 个像素。重新读档后转镜 30.066 秒，753 个间隔，25.04 FPS，平均 39.93 ms，P99 为 71.6 ms，最慢十秒 23.8 FPS。29 帧超过 50 ms，1 帧超过 100 ms，最长 167.7 ms。两次启动的音乐欠载都是零。加载期运行了独立的小型 WebGPU 时间戳排查，早于转镜计时结束。

[较早的栈合并版记录](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-30-1920x1080-d8300c31d256-wakes-pages-poll-local.json)为 27.24 FPS、P99 64.2 ms，录制时尚未改动同步导入。两次录制进程和宿主版本不同，不能用其差异判断尾调用开销。配对测试证明有局部收益，但目前没有证据说明单入口版能稳定改善整帧。暂保留原默认构建，单入口试验模块已清理。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --dispatch build/fps-tail-single/candidate --resolution 1920x1080 --restart --soak-seconds 30 --poll-soak --frame-io
```

### 同一宿主复测

同样启用[同步导入优化](import-frames.md)和帧传输计数，在改动固定功能后端前单独运行[栈合并版对照](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-30-1920x1080-d8300c31d256-wakes-pages-poll-import-frames-local.json)。以上命令替换为 `--dispatch build/fps-stack-single/candidate`。两次启动各五个全分辨率检查点通过，音乐欠载为零。对照 30.079 秒，759 个间隔，平均 39.63 ms，25.23 FPS，P99 为 62.5 ms，最慢十秒 24.2 FPS，32 帧超过 50 ms，1 帧超过 100 ms，最长 115.7 ms。对照和尾调用版各自独立运行一次，转镜轨迹随计时变化。没有观察到尾调用版的平均帧率或 P99 收益。两版都未达 60 FPS。
