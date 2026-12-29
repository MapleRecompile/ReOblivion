# 固定锁的独立第五槽

[实验程序](../tools/perf/pinned_lock.py)使用原版 1.0.228 的精简 cold 引擎、短视距、合并绘制、异步音乐和 60 秒双序对照。两组共用同一个带计数器的临时辅助模块。A 使用原四槽 FIFO。B 额外为 0xad7f00 提供一个专用槽，其他四槽仍按原顺序淘汰。不会更改试玩设置或重建主引擎。

切换时只把固定锁的最新所有者和递归深度同步回 JS，移除它的旧槽。下一次操作按新策略重新填槽。其他槽和 FIFO 游标不动。两个方向都可能产生首次冷启动，结果包含切换开销。A、B 都使用扩展后的辅助代码，比较不能量出额外分支相对旧构建的成本。

按[锁缓存说明](lock-cache.md)准备镜像和存档，设置 CHROME 及准备存档的 SEED_SHA，使用新的输出路径。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
export REOBLIVION_SCALAR_BUILD=build/fps-locks/cold
.venv/bin/python -B -m unittest tests.test_pinned_lock
.venv/bin/python -B -m tools.perf.pinned_lock \
  --chrome "$CHROME" --from-wasm "$SEED_SHA" --build "$REOBLIVION_SCALAR_BUILD" \
  --output build/pin-pair.json
```

`summary.orders` 保留两种顺序的配对帧耗统计。`summary.pinCoverage` 分别给出有效帧数、固定锁进入的 Wasm 命中次数 cached、JS 成功完成次数 js 及占比 jsShare，另有全部锁的缓存进入与释放合计 lockHits。不计 TryEnter 或尚未成功的竞争等待。回放可调用 `pinned_lock.verify(data['reload']['soak'])`。短测仅验证计数、导入桩状态、竞争与回退，不能证明帧率改善。60 秒转镜不覆盖约第 102 秒的峰值。

## 同线程 CPU 计时

[浏览器记录](../reports/tes4-1.0.228-cb6aa2fb/pinned-lock-distance-pair-1920x1080-76eefdad55d6-local.json)采用两个 30 秒窗口，去掉各窗前 32 帧及末尾不满八帧的组。每组各四帧，取 A 减 B 的均值之差，再求所有组差的中位数。正值代表开启专用槽更快。线程时钟与页面计时的最大偏差为 174 µs。首次试跑漏记初始快照，已在共用采样函数补齐，以下仅使用通过逐帧核对的重跑结果。

| 顺序 | 每侧帧数 | 固定锁 JS 进入 A → B | JS 占比 A → B | CPU 更快组数 | CPU 组差 | 帧间隔组差 | P99 A → B |
|---|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 704 | 57,495 → 528 | 10.33% → 0.095% | 89 / 176 | 0.038 ms | 0.125 ms | 39.8 → 33.2 ms |
| BAABABBA | 728 | 60,173 → 546 | 10.40% → 0.094% | 94 / 182 | 0.062 ms | 0.100 ms | 34.2 → 34.8 ms |

两轮平均线程 CPU 分别由 20.076 降至 19.962 ms、19.549 降至 19.513 ms。JS 次数大幅减少，CPU 更快组数只略多于一半，且第二窗 P99 增加 0.6 ms。总共 1,432 个 B 帧仍有 1,430 帧 CPU 超出 60 Hz 预算。两组交替时整段平均 48.86 FPS，音乐最低余量 2,699 ms，欠载为零。默认沿用原配置，后续优先定位普通帧重复计算。

```sh
.venv/bin/python -B -m tools.perf.paired_clock --mode pinned \
  --chrome "$CHROME" --from-wasm "$SEED_SHA" --build "$REOBLIVION_SCALAR_BUILD" \
  --output build/pin-clock.json
.venv/bin/python -B -m unittest tests.test_paired_clock tests.test_pinned_lock
```
