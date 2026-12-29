# 寻路尖峰中的分配器调用来源

[原锁来源记录](../reports/tes4-1.0.228-cb6aa2fb/path-lock-sources-io3-120s-1920x1080-76eefdad55d6-local.json)第 4,376 帧耗时 160.3 ms，等待 0 ms，让出 0.1 ms。两处高频返回点均属于内存管理器的同一把锁。分配侧成功进入 8,972 次，释放侧 6,943 次，共占非额外数据锁成功进入的 15,915 / 22,318。只有 170 次由 JS 处理。这些次数不能说明分配器的耗时，也无法确定当帧的上层调用者。

## 独立采样

[采样器](../tools/perf/path_allocator.py)沿用 [120 秒锁来源实验](path-lock-sources.md)，在缓存和 JS 两路成功进入、锁镜像尚未写回时读栈。基础报告的分组、来源统计与校验保持原样。新增的 heapRows 仅含类别与计数，不输出运行时地址、对象内容或单次事件。每帧统计四项，依次为分配缓存、分配 JS、释放缓存、释放 JS。四项合计至少 512 次才从私有 Wasm 全局变量取出明细。缓存路径无逐次 JS 回调。

[辅助模块](../tools/perf/path_allocator.inc)检查锁、内存管理器、栈范围与参数。返回点 0x401a67 对应分配，0x401d11 对应释放。栈偏移 20 为直接调用返回点，若为已知包装函数的返回点，进一步核对上层返回点与原始参数。包装分配使用偏移 32、36，包装释放使用偏移 28、32。仅对照 1.0.228 的下列静态位置，保留了[历史提交间隔](path-phases.md)中观察到的七组来源。

| 类别 | 上层返回点 | 原版操作 |
|---|---|---|
| temporaryList | 0x5db967 | 请求 8 字节 |
| typedPayload | 0x674b15 | 请求 12 字节 |
| listCopy | 0x6744b4 | 请求 8 字节 |
| appendNode | 0x50ee3c | 请求 8 字节 |
| dropTemporaryList | 0x5dba14 | 清理后释放 |
| dropTypedPayload | 0x674bfe | 释放对象首字段指向的内存 |
| dropListCopy | 0x6734bf | 调用对象清理函数后释放 |

- 分配尺寸取与 EBX 一致的栈参数，代表按最小 8 字节和管理器对齐要求调整后的尺寸。包装路径还重算对齐结果，并校验已知来源的原始请求值。超过 512 字节合并为 above512。
- 释放参数须与 EDI 一致。只在原算法检查小块池的分支，按指针高字节定位池，并检查起点、跨度和页内步长对齐。尺寸取池的块步长。大块、未识别池或布局检查失败时尺寸为 null。释放时不能推断原请求值。
- otherWrapper 表示其余包装来源，direct 表示未走这两条包装路径，invalid 表示现场或参数校验失败。每帧最多 32 个来源与尺寸组合，按首次出现顺序占槽，每槽两路各 24 位计数。槽满或计数溢出时余量归入 omitted，分别保留四项计数。ranked 仅排序已记录的组合。
- 逐帧与原来源表核对，若原表裁掉该项，则用小项和遗漏数约束余量。allocator.peaks 复用基础报告的峰值帧并单列 mostAllocator。普通帧不开启明细导出，但仍需分类，计时包含探针开销。

## 复核与运行

```sh
export REOBLIVION_SCALAR_BUILD=build/fps-locks/cold
.venv/bin/python -B -m unittest tests.test_path_allocator
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_allocator \
  --chrome "$CHROME" --from-wasm "$SEED_SHA" --build "$REOBLIVION_SCALAR_BUILD" \
  --io3 --music-timer --output build/path-allocator.json
.venv/bin/python -B -m tools.perf.path_allocator --replay build/path-allocator.json
```

[测试](../tests/test_path_allocator.py)使用现有 cold 模块，在临时目录生成辅助 Wasm 并运行[导入桩对照](../tests/perf/path_allocator.mjs)，覆盖首次 JS 进入、缓存命中、门槛、来源与尺寸、回退、跨帧清空和槽溢出。另用旧报告的实际总量和合成的未归因明细验证回放，不能据此认定第 4,376 帧的真实来源或尺寸。尚未用新增探针运行 Chrome。
