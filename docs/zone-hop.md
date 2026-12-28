# 热区出口直接跳转一次

[持续采样](walk-cpu.md#1439-区点积版持续转镜的-chrome-样本)显示分派约占游戏 Worker 的 13%。这轮从 `d9d2d7b2943e` 出发，单独评估在已知目标的块出口省掉一次分派。保留位图查找的原译文。

## 执行和退回

[配对生成器](../tools/perf/zone_hop.py)从 9,042 个 PC 选出 726 个源区、1,746 个源块和 1,806 条跨区边。仅处理直接调用、直接跳转、条件和顺序后继。调用只用真实目标，不选返回续点。目标必须位于主映像的已翻译热区且不能是宿主桩、动态入口或返回哨兵。点积和写回的特化源区不重写，目标仍可进入已有特化版。`0x41cc00` 同时排除为源和目标。

每次都在源块执行之后检查剩余预算、故障和实际 EIP。成功时扣减一次预算并更新上个 PC。目标进入旧版区函数，因而不会在区之间递归。若区入口拒绝该地址，恢复预算和上个 PC，回到原分派。B 为原入口，A 为试验入口。

[单入口生成器](../tools/perf/zone_hop_single.py)去掉双入口包装，保留指向 B 目标的直接调用。726 个源区中 460 个仍需原来的区函数作为终止目标。生成器将新热块改为私有名字，构建时只允许 driver.cpp 的对象摘要发生变化。

## 独立验证

```sh
.venv/bin/python -m tools.perf.zone_hop --output build/fps-hop/pair
node tools/perf/zone_hop.mjs build/fps-hop/pair
.venv/bin/python -m tools.perf.zone_hop_single --output build/fps-hop-single/candidate
node tools/perf/cluster_paths.mjs build/fps-pair-store-single/candidate build/fps-hop-single/candidate
for trial in build/fps-hop/pair build/fps-hop-single/candidate; do
  .venv/bin/python -m tools.perf.zone_hop_edges | node tools/perf/zone_hop_edges.mjs build/fps-pair-store-single/candidate "$trial"
done
```

配对版 `303dda056d96` 和独立版 `b22ddb726c75` 均通过六条路径的 380 个预算拆分检查。另用[分支选择器](../tools/perf/zone_hop_edges.py)筛出不涉及可变次数串操作的 1,716 个源块，包含 1,776 条候选边。对每个源块用八种寄存器、内存和标志位组合进行[独立双实例对照](../tools/perf/zone_hop_edges.mjs)，一次只执行两块，核对停止原因、最后执行的块、PC、完整 CPU 和 12 KiB 测试区。没有比较全部 1 GiB 客体内存。

两种构建各比较 13,728 组，均与原版一致。11,660 组实际完成目标转移，覆盖 1,598 条不同的候选边。271 组因合成输入产生两侧一致的 Wasm 陷阱，1,797 组走其他路径或停点，均未算入覆盖。不能据此推断所有分支已执行或所有内存都等价。

## 本机分块冷启动

通过本机 `playBuild` 和 `playEngine` 读取实际 release 和 catalog，汇总全部压缩对象长度和两份索引长度。未向 R2 或网站传输。下表不含 JS、解码器与资源页。

| 单入口 | 原始 Wasm 字节 | Zstd 包字节 | 索引字节 | 冷启动合计字节 |
|---|---:|---:|---:|---:|
| 原组合版 | 128,066,903 | 22,283,515 | 18,631 | 22,302,146 |
| 跨区直跳 | 130,425,299 | 22,761,634 | 18,922 | 22,780,556 |

独立构建额外增加 2,358,396 原始字节，分块压缩后冷启动增加 478,410 字节，约 2.15%。
