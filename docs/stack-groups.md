# 栈读写合并实验

[生成器](../tools/perf/zone_stack.py)只在原版 1.0.228 实测的 1,439 区组合版上匹配连续 PUSH 或 POP。末尾直接 CALL 的返回地址和 RET 也可并入同一组。按原有 x86 次序生成结果，相邻两个栈字用一次 64 位小端读写，允许非对齐。PUSH ESP 按压入前的栈深度计算。POP ESP、内存操作数、栈区间越界和正在观测的写入保留原译文。没有跨越块边界。

## 差分发现的边界情况

第一次构建 `1630857fe35e` 在三个入口的 720 组专门检查中通过，但[批量入口对照](../tools/perf/stack_entries.mjs)找到四个不一致。`0x723e00` 先把两个值压栈，然后从间接调用表读取目标。合成输入造成后续读取越界时，原版与新版本都抛出相同陷阱，ESP 却不同。现让整个 `0x723e00` 区走原版路由，并保留四个输入及八个独立构造的越界检查。

修正后保留 778 区、1,642 个译块、1,163 组压栈、739 组弹栈，合计 4,943 个栈字。配对版 `dbddf903a0b8` 为 130,924,630 字节。[单入口版](../tools/perf/zone_stack_single.py) `d8300c31d256` 为 128,196,436 字节，较原组合版多 129,533 字节。

```sh
.venv/bin/python -m tools.perf.zone_stack --mode both --output build/fps-stack/pair
.venv/bin/python -m tools.perf.zone_stack_single --mode both --output build/fps-stack-single/candidate
set -eo pipefail
node tools/perf/zone_stack.mjs build/fps-stack/pair
node tools/perf/zone_stack.mjs build/fps-pair-store-single/candidate build/fps-stack-single/candidate
set -o pipefail;.venv/bin/python -m tools.perf.stack_entries | node tools/perf/stack_entries.mjs build/fps-pair-store-single/candidate build/fps-stack/pair
set -o pipefail;.venv/bin/python -m tools.perf.stack_entries | node tools/perf/stack_entries.mjs build/fps-pair-store-single/candidate build/fps-stack-single/candidate
```

[测试入口清单](../tools/perf/stack_entries.py)包含回退区，排除含可变次数串操作的 15 个块。每个构建测试 1,628 个入口，各使用八种栈对齐及初始值。共 13,024 组，其中 12,914 组按预算执行完毕，102 组为两侧相同的 Wasm 陷阱，8 组为其他停点。检查完整 CPU、PC、最后执行块、停点和 12 KiB 测试区。另有 8 组独立越界检查和 720 组针对压栈、弹栈、返回及边界地址的检查。两份构建均与对照一致。覆盖不含全部内存，也没有穷举每条路径。

## 写入观测和压缩传输

用 llvm-objdump 在 `dbddf903a0b8` 的 `recomp_store_hooks` 核对监视基址、长度和脏区字段，限定此摘要运行 36 组额外检查。三个不同栈对齐、六个观测地址、两种脏区设置均通过。第一次 PUSH 被监视时，EBX 数据已经写入，返回地址还没写入，两个入口暴露的 ESP 都仍是块入口值。第二次写入被监视时，两字均已写入，ESP 已减 8。这里验证的是与现有编译结果的兼容性，不能把调试陷阱时的 ESP 当成原生 x86 单步验证。

用 `playBuild` 和 `playEngine` 在内存中生成实际发布清单，汇总目录内全部压缩对象与两个索引的字节数。原组合版为 22,283,515 + 18,631 = 22,302,146 字节，栈合并版为 22,224,988 + 18,633 = 22,243,621 字节。后者少 58,525 字节。未计入资源、脚本或解码器，未上传。

## Chrome 正序配对

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --poll-soak --frame-io --paired-soak --soak-seconds 120 --dispatch build/fps-stack/pair --report
```

[原始数据](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-dbddf903a0b8-wakes-pages-paired-poll-local.json)使用 Chrome 159 WebGPU、640×480、未压缩 Wasm 和本机分页。两侧都使用新的 COM 地址索引。自动存档、重启、继续游戏、室外步行均通过。转镜 120.046 秒，3,340 个间隔，合计 27.82 FPS，30 帧超过 50 ms，3 帧超过 100 ms。两次启动音乐欠载均为零。此次 Chrome 静音，未验证听感。

ABBABAAB 顺序，A 栈合并，B 原组合版。四个 30 秒窗口各去掉 32 个预热帧及不满八个的尾部，剩余 400 组，B 更快 153 组。每组 A−B 平均帧耗时差中位数为 −0.338 ms。各段依次为 −0.225、−0.425、−0.275、−0.488 ms。

| 入口 | 帧间隔数 | 均值 ms | P95 ms | P99 ms | 1% low FPS | 最长 ms |
|---|---:|---:|---:|---:|---:|---:|
| A | 1,600 | 35.575 | 38.5 | 46.7 | 16.78 | 101.4 |
| B | 1,600 | 36.107 | 39.5 | 49.9 | 13.22 | 324.6 |

第 1 帧 129.7 ms 属于预热，整体统计保留。第 1,536 帧在 A 侧，含调度等待 59.8 ms。第 2,872 帧在 B 侧，驱动进入 320,879 次，绘制 681 次，调度器等待零，主动让出 0.7 ms。单次分配到某一侧的长帧可能影响均值和 1% low。

## 反序复测

[反序报告](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-dbddf903a0b8-wakes-pages-reverse-paired-poll-local.json)将正序命令的 `--paired-soak` 换成 `--reverse-pair`。转镜 120.050 秒，3,476 个间隔，整体 28.95 FPS。24 帧超过 50 ms，2 帧超过 100 ms。两侧都用同一个 COM 地址索引。BAABABBA 顺序共保留 417 组，B 更快 170 组。A−B 中位数为 −0.175 ms，四段分别为 −0.075、−0.075、−0.175、−0.350 ms。

| 入口 | 帧间隔数 | 均值 ms | P95 ms | P99 ms | 1% low FPS | 最长 ms |
|---|---:|---:|---:|---:|---:|---:|
| A | 1,668 | 34.284 | 37.1 | 46.9 | 13.54 | 353.6 |
| B | 1,668 | 34.685 | 37.3 | 44.4 | 10.23 | 858.7 |

第 2,420 帧落在 B 侧，耗时 858.7 ms，59,290 次驱动进入，704 次绘制，零资源页传输。调度器累计等待 813.9 ms，`0x6cbf07` 的 DrawIndexedPrimitive 有四次分别为 433.4、124.6、125.6、125.9 ms 的等待。尚未验证是哪个具体 GPU 资源或管线变体。第 2,996 帧落在 A 侧，耗时 353.6 ms，333,675 次驱动进入，791 次绘制，异步等待为零。两组异常来源不同，不能用平均值差断言栈合并消除了卡顿。两轮共八段的组差中位数一致倾向 A，反序 P99 仍比 B 多 2.5 ms。

## 独立版 WebGPU 验证

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.draw_waits --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --output build/stack-links.json
```

[独立实测](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d8300c31d256-wakes-pages-links-poll-local.json)使用 1.0.228、Chrome 159 WebGPU、640×480、原始 Wasm、未模拟限速的本机分页。出门、自动存档、重启读档和 24 次移动轮询通过。转镜持续 120.068 秒，共 3,596 个间隔，平均 33.389 ms，合 29.95 FPS。14 帧超过 50 ms，1 帧超过 100 ms，全部间隔超过 16.67 ms。两次启动音乐缓冲欠载均为零，静音未试听。

| 秒 | FPS | 段内最差 10 秒 FPS | P99 ms | 1% low FPS |
|---|---:|---:|---:|---:|
| 0–30 | 29.85 | 29.6 | 46.3 | 19.55 |
| 30–60 | 30.06 | 29.9 | 45.3 | 18.12 |
| 60–90 | 30.15 | 29.9 | 44.5 | 19.99 |
| 90–120 | 29.74 | 28.9 | 43.5 | 12.37 |

[临时管线探针](../tools/perf/draw_waits.py)只在转镜阶段记录未就绪的固定和可编程管线 Promise，同一 Promise 重试不重复计时。测量开始于首次发现尚未就绪，结束于 Promise 完成，包含 JS 调度延迟。该次仅第 45 帧有一条可编程管线记录，耗时 6.8 ms，无记录溢出或遗留。未复现反序测试中的长绘制等待，仍不能回推当时原因。第 3,109 帧用时 318.2 ms，主动让出 0.2 ms，没有异步等待或页传输。

正反序八个窗口的组差中位数均改善，独立版通过同一路线，分块压缩传输量也略有降低。作为本机交互首选，保留旧版回退。反序 P99 有回退，尚未通过 1080p 或全程 60 FPS 验收。该版本未包含[长帧扩区试验](spike-cpu.md)。
