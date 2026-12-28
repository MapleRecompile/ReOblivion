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
