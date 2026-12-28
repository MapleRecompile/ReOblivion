# 临界区与 TLS 回调专项对照

[43 个连续间隔](../reports/tes4-1.0.228-cb6aa2fb/walk-import-runs.json)中，进入临界区 257,805 次、离开 258,412 次、查询动态 TLS 槽 32,903 次，平均每个间隔约 12,005 次锁操作和 765 次槽查询。它们在[原辅助模块](scalar-sidecar.md)里仍需返回 JS 查找标量合约，读取返回地址和参数，提交三个寄存器并再次由 Wasm 读回。

[独立试验](../tools/perf/scalar_callbacks.py)加载原辅助模块 e3b3d82ec38f 作为 A，另在临时副本应用[实验补丁](../tools/perf/scalar_callbacks.patch)，编译出 1,259 字节的 B 模块 cade881bc5b9。B 在 Wasm 内完成同样的栈和返回地址检查，读取实参后调用预先绑定的三个 JS 操作，直接提交寄存器和末次快照。每次锁或 TLS 操作仍各有一次 JS 回调。锁记录、竞争所有者、TLS 位图与访存均沿用原服务。争用直接传回等待事件，不重试也不计完成。普通导入、观察与无效地址仍交原分派器处理。两模块都只能在真实单 CPU 客体的固定标量合约下启用。

另一个未保留的原型在一批内暂存首个锁的递归深度，提交时回写原记录。同址锁合成测试的 CPU 时间下降约 39%，但混合组只比直接回调再多节约约 0.2 个百分点，纯引用组还多耗约 3%。它额外引入锁状态同步与异常处理，不用于整帧测试。

## 复现

准备 stack-single 和[本地室外缓存](quick-soak.md)，从仓库根目录执行。计时结果文件必须是新路径。

```sh
.venv/bin/python -B -m unittest tests.test_scalar_callbacks
.venv/bin/python -B -m tools.perf.scalar_callbacks --pairs 3
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img \
  .venv/bin/python -B -m tools.perf.scalar_callbacks --from-wasm "$key" \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --output build/scalar-callbacks.json
```

两项覆盖率和摘要检查通过。三组真实 Wasm 差分分别覆盖常规调度、等待与陷阱；异常前缀与 TEB 别名；[嵌套锁跨两种模块切换](../tests/perf/scalar_callbacks.mjs)、非所有者释放、对齐和返回地址错误、锁重建、TLS 63/64 边界、已释放槽以及无符号大返回值。短测使用相同的自适应策略、真实导入桩和合成序列。Chrome 使用同一引擎实例，保持 2,048 次原轮询检查边界以及共享的冷却状态，前后各 30 秒按两种顺序交错 A/B。每个窗口独立舍弃前 32 个间隔和末尾不完整的组。

## 结果与限制

最终提交的版本相对原辅助模块，在 Node 短测中按进程内与进程间配对比值分别取中位数。六个独立进程按正反载入顺序各三次，均使用低命中冷却。每进程预热 8 轮，测 11 轮。CPU 用时按 process.threadCpuUsage 统计。

| 输入 | 原入口次数 | B 相对 A 的 CPU 变化 | 更快进程 |
|---|---:|---:|---:|
| 稳定段比例混合 | 62,444 | −3.38% | 6/6 |
| 全标量 | 48,000 | −13.62% | 6/6 |
| 全未命中 | 48,000 | −0.40% | 3/6 |

[Chrome 实测](../reports/tes4-1.0.228-cb6aa2fb/scalar-callbacks-1920x1080-d8300c31d256-local.json)使用 d8300c31d256 栈合并引擎，1080p 室外转镜共 60 秒。按每组八个间隔内 A 与 B 各四帧的平均耗时相减，正数表示 B 更快。

| 顺序 | B 更快组数 | A−B 中位 ms | 扣显式等待后 ms | 平均 ms | p95 ms | p99 ms |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 60 / 102 | 0.3125 | 0.225 | 35.459 → 34.994 | 43.2 → 40.7 | 55.4 → 53.5 |
| BAABABBA | 57 / 97 | 0.3750 | 0.325 | 37.194 → 36.405 | 44.1 → 43.1 | 69.5 → 57.6 |

A、B 各计入 796 个间隔。客体入口分别为 53,223,479 和 53,208,960 次，绘制分别为 667,025 和 667,008 次。平均耗时从 36.304 降到 35.681 ms。包含预热和尾组的 B 全部 55,694,096 个入口中，直接回调成功进入锁 4,127,074 次，离开锁 4,129,979 次，TLS 查询 51,176 次。实际覆盖以临界区为主。计数只包括 B 没有进入冷却、真正经过专用操作的调用。

全窗混合 1,665 个间隔，平均 27.72 FPS，全部超过 16.67 ms，31 个超过 50 ms，3 个超过 100 ms。音乐记录 0 次欠载。两种顺序下均有小幅改善，仍有明显抖动。未在 compact 上验收这些回调，未更改默认客户端或本地可选模块。不同批次的绝对帧率受系统负载影响，应在各自的配对窗口内比较。

## 虚调用版叠加验证

新增 `--virtual` 选择[固定虚调用引擎](dynamic-edges.md#独立虚调用试玩版)，复用本机已有的 `build/fps-virtual-player/candidate`。如需复用另一目录，可传 `--build`。不传 `--virtual` 仍选择 stack-single。两种模式都先核对构建对象清单、Wasm 文件与所选引擎的完整 SHA-256，测试结束时再次核对，保留传入的构建。回调实现、辅助模块摘要和 1080p 转镜操作均与上文一致。

```sh
build=build/fps-virtual-player/candidate
.venv/bin/python -B -m tools.perf.scalar_callbacks --virtual --build "$build" --pairs 3
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img \
  .venv/bin/python -B -m tools.perf.scalar_callbacks --virtual --build "$build" \
  --from-wasm "$key" --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --output build/virtual-callbacks.json
```

四项单元测试和三组真实 Wasm 差分通过。虚调用版 a7ac99989bec 在六进程短测中，B 相对 A 的配对 CPU 时间变化分别为混合组 −5.47%（6/6 更快）、纯标量 −13.37%（6/6 更快）、全未命中 +0.66%（2/6 更快）。

[虚调用版 1080p 双序报告](../reports/tes4-1.0.228-cb6aa2fb/scalar-callbacks-virtual-1920x1080-a7ac99989bec-local.json)两侧均使用 a7ac99989bec，只有回调路径不同。

| 顺序 | B 更快组数 | A−B 中位 ms | 扣显式等待后 ms | 平均 ms | p95 ms | p99 ms |
|---|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 58 / 96 | 0.4000 | 0.3500 | 37.516 → 36.794 | 47.6 → 46.3 | 61.0 → 52.3 |
| BAABABBA | 53 / 100 | 0.1125 | 0.1875 | 35.989 → 36.022 | 42.4 → 42.2 | 59.2 → 55.3 |

各取 784 个配对间隔，A、B 平均耗时分别为 36.737 和 36.400 ms，进入客体 52,599,921 和 52,578,448 次，绘制 656,722 和 656,692 次。B 全窗完成 4,110,727 次进入锁、4,113,737 次离开锁和 53,421 次 TLS 查询。1,637 个混合间隔平均 27.25 FPS，均超过 16.67 ms，42 次超过 50 ms，4 次超过 100 ms。音乐欠载 0 次，最少预留 2,671 ms。

反序窗口的 B 虽有微小的组中位收益，但平均耗时增加 0.033 ms，最慢 1% 帧折算从 14.32 降到 12.78 FPS。配对间隔中 B 显式等待共 90 ms，A 仅 7 ms。该窗口五笔至少 8 ms 的 ReadFile 等待都在 B，合计 63.1 ms。第 1,166 帧耗时 114.1 ms，只有 0.3 ms 主动让出，没有记录到等待或页接收。现有数据不足以将这些长帧归因于某个回调。保留独立实验，不据此替换已验证的玩家辅助模块。
