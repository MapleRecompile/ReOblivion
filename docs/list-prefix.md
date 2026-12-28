# 0x86cc50 链表遍历

[普通帧采样](walk-cpu.md#栈合并版日常转镜的完整译块样本)中，第二窗口的四个节点处理块共有 63,301 次采样。[生成器](../tools/perf/zone_list.py)以当前栈合并版本为基础，核对四个原始译块的完整函数体。配对版 `2cd91394826f` 的 `run` 使用原入口，`run_prefix` 只切换 0x86cc00 区。单入口版 `f4f51e7232cd` 只改该区中的循环头，其他 383 个对象与栈合并版一致。

每次未命中依次执行 TEST EDX、取对象并比较键、取下一节点、TEST EAX。仅当 EDX 为零、没有挂起故障、完整剩余预算至少为四块、节点和对象都可安全读取时试探。键相等、末项、无效范围等交回原译文。循环中每次成功推进扣四块，循环链也受预算约束。最后一轮比较产生的 AF 保留，其他算术标志由原始循环头 TEST 重算。ECX 记录最后访问的对象，EAX 记录下一节点。保留最后一次循环头的执行，以保持下一块故障前的 PC 和状态。

## 复现

```sh
.venv/bin/python -m tools.perf.zone_list --output build/fps-list/pair --paired
.venv/bin/python -m tools.perf.zone_list --output build/fps-list-single/candidate
set -eo pipefail
for candidate in build/fps-list/pair build/fps-list-single/candidate; do
  node tools/perf/zone_list.mjs build/fps-stack-single/candidate "$candidate"
  .venv/bin/python -m tools.perf.arena_entries | node tools/perf/arena_entries.mjs build/fps-stack-single/candidate "$candidate"
done
node tools/perf/zone_list.mjs build/fps-stack-single/candidate build/fps-list-single/candidate --bench
```

[专项差分](../tools/perf/zone_list.mjs)覆盖匹配、未匹配、非零 EDX、环、无效首节点、无效后继和无效对象，四种对齐、五种键和逐块预算。两套候选各通过 9,920 项，其中 720 项匹配原有陷阱。[全热区差分](stack-arena.md)各通过 71,944 项，71,646 项耗尽预算，270 项匹配原有陷阱，28 项其他相同退出。另有 [C++ 边界测试](../tests/test_zone_list.py)直接检查首末地址和辅助进位。单入口版原始 Wasm 128,196,744 字节，多 308 字节，8 级引擎分块和索引合计 17,597,135 字节，少 680 字节。与现版本仅一块可跨版本复用。

## 单入口合成测试

每行每侧访问 262,144 个节点，命中设在最后一项，预算为每轮链长乘四再加一，确保最后一项也会尝试快速路径。预热 4 次、交替 15 次取线程 CPU 毫秒中位数，再取三个 Node 进程的中位数。测试时另有 Chrome 加载任务。

| 链长 | 末项命中 原版 → 试验 | 全未命中 原版 → 试验 |
|---|---:|---:|
| 1 | 6.024 → 6.469 | 9.089 → 9.578 |
| 4 | 3.493 → 1.838 | 4.166 → 2.596 |
| 16 | 2.978 → 0.722 | 3.074 → 0.890 |
| 128 | 2.705 → 0.487 | 2.724 → 0.508 |

仅一项时会多付试探成本，长链则可以跳过多轮。采样频数没有给出链长分布，不能用合成时间推算整帧收益。

## 双向实绘对照

1.0.228，Chrome 159，640×480，本地按需读取，使用隔离配置。每次出门后完全重启 Chrome，从自动档继续，完成移动后转镜 120 秒。每个 30 秒窗口去掉前 32 帧，按 8 帧一组交错执行，任一帧驱动进入超过 80,000 次就排除整组。每组比较 A（链表）与 B（栈合并）各四帧的平均耗时，负值表示 A 较快。

| 报告 | 普通组 | A 快 / B 快 / 相等 | A−B 中位 ms | A−B 均值 ms | 混合 FPS |
|---|---:|---:|---:|---:|---:|
| [ABBABAAB](../reports/tes4-1.0.228-cb6aa2fb/spike-trial-2cd91394826f-list.json) | 389 | 285 / 99 / 5 | −0.650 | −0.620 | 27.20 |
| [BAABABBA](../reports/tes4-1.0.228-cb6aa2fb/spike-trial-2cd91394826f-list-reverse.json) | 388 | 274 / 109 / 5 | −0.650 | −0.731 | 27.07 |

同轮取驱动进入次数最多的帧，从第 80,001 次之后按每 512 次进入换一次入口。第 2,821 帧共 333,091 次，61 组的 A−B 中位数 +0.025 ms，均值 +0.030 ms。反序第 2,781 帧共 298,542 次，53 组分别为 0 和 +0.068 ms。普通帧的收益可复现，长帧后段没有显示收益。两次重启后的音乐欠载计数均为零，未做听感验证。配对模块已清理。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
for order in forward reverse; do
  set --
  if [ "$order" = reverse ]; then set -- --reverse; fi
  .venv/bin/python -m tools.perf.spike_trial --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-list/pair --output "build/list-$order.json" "$@"
done
```

## 单入口实绘

使用相同游戏版本和尺寸，各自完成出门、自动档重启、移动和 120 秒转镜。[栈合并对照](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d8300c31d256-wakes-pages-links-poll-samplers-local.json)与[链表单入口](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-f4f51e7232cd-wakes-pages-links-poll-local.json)都启用同一绘制等待统计。独立进程每 30 秒一段。

| 时段（秒） | 栈合并 FPS | 链表 FPS | 栈合并 P99 ms | 链表 P99 ms |
|---|---:|---:|---:|---:|
| 0–30 | 29.28 | 27.87 | 45.3 | 57.7 |
| 30–60 | 27.77 | 27.69 | 62.5 | 72.4 |
| 60–90 | 28.19 | 28.25 | 52.2 | 56.3 |
| 90–120 | 28.60 | 28.00 | 46.5 | 52.4 |

链表版共 3,356 个间隔、120.051 秒，27.95 FPS，平均 35.772 ms。超过 50 ms 的帧从 40 增至 62，超过 100 ms 的从 6 降至 2，最长从 323.6 增至 375.7 ms。四段 P99 均变长。两版首次和重启后的音乐欠载计数都为零。链表版启动期间并行运行了回归测试，计时前已结束。

**保留原栈合并版。** 正反序局部节省没有在单入口测试中体现为更好的整段体验。独立进程可能受编译层级、机器负载和游戏轨迹差异影响，仅凭一次各自测试无法归因。两份试验构建已清理。按上方步骤重建后可复测。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.draw_waits --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-list-single/candidate --output build/list-soak.json
```
