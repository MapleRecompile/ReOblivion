# 栈合并与长帧热区扩展

## 构建依赖

使用 1.0.228 的 `generated/post` 和 [1,439 区栈合并版](stack-groups.md#独立版-webgpu-验证) `d8300c31d256` 作为对照。沿用[长帧实验](spike-cpu.md)在 `d9d2d7b2943e` 采集的原始直方图，固定训练阈值为 8。测试回放不参与选址。

[生成器](../tools/perf/zone_stack_spike.py)核对直方图、训练构建、源码映射及栈合并版摘要。先恢复点积、成对存储及栈合并，再增加 559 个入口。总计 9,601 个入口和 1,486 个区，其中 47 个新区，30 个原区扩展。扩区重新生成区内跳转，原有 182 个入口中 157 个已在栈合并区内，逐字复用这些入口的原函数体。其余栈区维持原路由。新入口只用已翻译指令，不对其追加栈特化。

```sh
.venv/bin/python -m tools.perf.zone_stack_spike --output build/fps-stack-spike/pair --paired
.venv/bin/python -m tools.perf.zone_stack_spike --output build/fps-stack-spike-single/candidate
for candidate in build/fps-stack-spike/pair build/fps-stack-spike-single/candidate; do
  .venv/bin/python -m tools.perf.spike_entries reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --stack --minimum 8 | node tools/perf/spike_entries.mjs build/fps-stack-single/candidate "$candidate"
  .venv/bin/python -m tools.perf.stack_entries | node tools/perf/stack_entries.mjs build/fps-pair-store-single/candidate "$candidate"
done
candidate=build/fps-stack-spike-single/candidate
node tools/perf/zone_stack.mjs build/fps-stack-single/candidate "$candidate"
node tools/perf/zone_pair_store.mjs build/fps-dot-single/candidate "$candidate"
node tools/perf/zone_dot.mjs build/fps-visits/candidate "$candidate"
```

生成目录需要预先不存在。构建完成即清理临时源码。配对版 `9721e827e4df` 增加一个独立编译单元，`run` 继续使用原栈合并版，`run_prefix` 使用扩区版。单入口版 `af3623da9399` 只有 `driver.cpp` 对象相对栈合并版发生变化，保留 `run`。两个版本都不改基础快照。

## 正确性和带宽

- 两版各执行 5,928 组独立内存差分。559 个新增入口和 182 个原入口均通过八组单步测试，包含 `0x72f872` 的双向复制和四种对齐。比较退出原因、当前与上个 PC、CPU 和测试内存。
- 各对照成对存储版复核 1,628 个栈入口。13,024 组中 12,914 组正常耗尽预算，102 组触发相同异常，8 组其他退出。另 8 组 `0x723e00` 末次读取异常的 ESP 和现场一致。未将所有异常算作正常覆盖。
- 单入口版额外通过 720 组栈边界、13,602 组成对存储和 20,013 组点积差分。未启用写监视钩子。
- 使用 [playEngine](../tools/play_engine.mjs) 计算单入口版首次传输量。原始 Wasm 为 128,325,248 字节，压缩分块 22,263,476 字节，两份索引 18,632 字节，合计 22,282,108 字节。相对栈合并版增加 38,487 字节，约 0.17%。未改变游戏资源分块、缓存和限速。
