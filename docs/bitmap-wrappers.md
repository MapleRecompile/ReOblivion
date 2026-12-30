# 位图查询的两个高频调用点

## 本地试玩

按[本机交互试玩](development.md#本机交互试玩)准备 1.0.228 构建、原版镜像和工具链，执行下面的命令。去掉 `--short-distance` 可用原画质。把 `--bitmap-wrappers` 换回 `--cold-spike` 即恢复原冷入口路径。不同实验引擎不能叠加。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --bitmap-wrappers --lean-engine --short-distance --budget balanced
```

## 哪条路径可以合并

[短视距采样](distance-tier.md)两次排名第一的热区是 0x41cc00。此前[区内优化](bitmap-lookup.md)在两种顺序下结果不一致。这次从调用方进入，选取[旧普通帧直方图](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)里前窗分别命中 1,946 和 2,017 次的两个固定键调用。它们的键分别是 0x15 和 0x12，都查询对象偏移 10 的一个字节。

[生成器](../tools/perf/bitmap_wrappers.py)校验冷入口驱动、原始热区和 x86 头文件后，在对应栈优化区的入口插入检查。以进入包装函数前的 ESP 为基准。以下各行对应一个译块，地址均为十六进制。

| 块 | 键 0x15 | 键 0x12 | 原路径 |
| ---: | --- | --- | --- |
| 1 | 41d130 | 41d410 | 压入常量和内部返回地址 |
| 2 | 41cd10 | 41cd10 | 压入 EBX、EDI，读取键，计算字节索引 2 |
| 3 | 41cd23 | 41cd23 | 计算位号 5 或 2 |
| 4 | 41cd32 | 41cd32 | 检查掩码 0x20 或 0x04 |
| 5 | 41cd41 | 41cd41 | 缺位时还原 EDI、EBX，返回零并弹出参数 |
| 6 | 41d137 | 41d417 | 检查 EAX，零值进入最后一块 |
| 7 | 41d13f | 41d41f | 清零 EAX，从原栈顶返回 |

- 入口已扣一块，还需六块。确认客体基址、四个栈写入和最终返回字、位图字节范围，无待处理故障且写监视、脏区跟踪、栈观察都关闭。若位图字节与 ESP−16 到 ESP−1 有交叠，原本的压栈可能改变测试值，直接走原逻辑。检查位为一时也保留全部原逻辑，包括线程缓存、临界区与链表遍历。
- 缺位时仍写入全部 16 字节，使用两次允许未对齐的 memcpy。恢复 ECX 中的位号、EDX 中的掩码、EAX 零值和 ESP+4。AF 取自比较 2 与 12，其余算术标志取自最后的 XOR。保留方向标志、原返回地址和最后一条 PC。下一块仍由原分派器决定。
- [专项差分](../tools/perf/bitmap_wrappers.mjs)覆盖两种键、分段预算、位图置位、不同返回点、栈别名、边界、脏区、观察器和异常。[记录](../reports/tes4-1.0.228-cb6aa2fb/bitmap-wrapper-checks-local.json)中配对版和独立版各有 932 个用例、1,840 次检查，含 140 次相同陷阱。两版还分别通过 100,360 项有界热区和 18,681 项跨区及冷入口检查，完整客体内存最终相同。另对独立版核对 214 条低频边与 128 项陷阱测试。通用热区检查继续排除 49 个无界重复入口。
- 独立版 Node 局部计时每轮 32,768 次，预热 6 轮后测 12 轮。两组各 12 轮更快。键 0x15 从 46.54 降至 20.55 ns，键 0x12 从 34.79 降至 16.77 ns。包括从 JS 重设寄存器的开销。

## 交替测量

[配对实测](../reports/tes4-1.0.228-cb6aa2fb/bitmap-wrappers-distance-1920x1080-bab676e77716-local.json)使用本地短视距、1920×1080、合并提交、异步音乐、锁缓存及进场定时。两个窗口先后反转顺序，每窗舍弃开头 32 帧及尾部不足八帧的组。每组四帧 A 走原入口，四帧 B 尝试合并。A−B 为组内平均帧耗之差，正值表示 B 更快。保留所有组的长帧。

| 顺序 | 每侧帧数 | 成功 / 回退 | B 较快组 | A−B 中位 ms | 扣等待及让出后 ms | A / B 平均 ms | A / B P99 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 740 | 3,784,377 / 13,331 | 102 / 185 | 0.150 | 0.150 | 19.932 / 19.531 | 33.2 / 27.2 |
| BAABABBA | 744 | 3,804,825 / 13,394 | 109 / 186 | 0.200 | 0.175 | 19.610 / 19.668 | 28.7 / 34.4 |

每帧约 5,114 次成功合并，两窗命中率均在 99.64% 以上。典型帧两窗均改善，后窗的均值和 P99 反而较差。完整混合时间线为 3,045 个间隔、60.037 秒、50.72 FPS，音乐欠载为零，最小提前量 2,642 ms。混合时间线不能代替独立运行，也没有覆盖第 102 秒左右的峰值。

## 去掉计数器的 120 秒转镜

[独立精简版](../reports/tes4-1.0.228-cb6aa2fb/bitmap-wrappers-distance-120s-1920x1080-1212b34e95f5-local.json)与[此前冷入口版](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)的起点相同，五个采样点最大水平偏差为 1.724，满足轨迹对比要求。表内 FPS 使用逐帧微秒向上取整后的总时长。两次独立启动的机器负载和宿主代码可能不同。交替试验的对照更适合估计单项收益。

| 构建 | 平均 FPS | 最差连续 10 秒 FPS | 1% Low FPS | P99 ms | 最长帧 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| 原冷入口 | 53.74 | 51.8 | 24.57 | 27.2 | 239.601 |
| 位图合并 | 50.07 | 47.4–47.5 | 19.90 | 33.301 | 262.2 |

四窗依次为 49.44、50.69、50.05、50.12 FPS。6,011 个间隔中 6,001 个超过 16.67 ms。第 5,120 帧在约 102.584 秒结束，耗时 262.2 ms，绘制 370 次，锁缓存计数增加 236,351 次，前台等待为零、主动让出 0.3 ms，未收到资源页。这是唯一超过 100 ms 的帧。锁计数包含所有命中缓存的进入和离开，不能直接当作位图调用数。缺位路径的节省没有解决长帧。全程扣除等待与让出后平均仍有 19.74 ms。

转镜期间新增 16,056,320 B 资源，81 帧收到页面，单帧最多 786,432 B。音乐欠载 0 次，最低提前量 2,697 ms，静音运行未试听。独立版尚未稳定提升整段帧率，维持可选开关。后续优先分析覆盖更多热区的共同开销，并分开核算第 102 秒那一帧的邻接扩展。

## 分块加载

[本机平衡档](../reports/tes4-1.0.228-cb6aa2fb/bitmap-wrappers-stream-local.json)用同一份栈合并版作为分块参考，核对原冷入口与独立位图版的精简构建。精简 Wasm 从 119,390,936 B 增至 119,391,573 B。含索引的首次加载从 16,239,939 B 增至 16,240,177 B。升级时复用 110 / 116 个数据块，实际请求 880,263 B。完整缓存后只请求 18,458 B 索引。最大数据段 128 KiB，首次加载的请求峰值为 326,746 B / 100 ms 及 2,167,842 B / 1 s。这里只计引擎，未连接 R2 或 VPS。

## 本地复测

在仓库根目录使用已有输入和新的输出目录。下面分别测试带开关的构建和独立构建。两个浏览器实验依次执行。

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.bitmap_wrappers --control --output build/fps-bitmap-wrap/candidate
.venv/bin/python -B -m tools.perf.bitmap_wrappers --output build/fps-bitmap-release/candidate
node tools/perf/bitmap_wrappers.mjs build/fps-cold-spike/candidate build/fps-bitmap-wrap/candidate --bench
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs build/fps-refscan-late/candidate build/fps-bitmap-wrap/candidate
node tools/perf/optimized_entries.mjs build/fps-refscan-late/candidate build/fps-bitmap-wrap/candidate
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs build/fps-refscan-late/candidate build/fps-bitmap-release/candidate
node tools/perf/optimized_entries.mjs build/fps-refscan-late/candidate build/fps-bitmap-release/candidate
.venv/bin/python -B -m tools.perf.spike_entries reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --scan --minimum 8 --two | node tools/perf/spike_entries.mjs build/fps-refscan-late/candidate build/fps-bitmap-release/candidate --branches
node tools/perf/cold_traps.mjs build/fps-refscan-late/candidate build/fps-bitmap-release/candidate
node tools/perf/bitmap_wrappers.mjs build/fps-cold-spike/candidate build/fps-bitmap-release/candidate --bench
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-cold-spike/candidate --output build/fps-rescan-lean/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-bitmap-release/candidate --output build/fps-bitmap-lean/candidate
node tools/perf/engine_reuse.mjs build/fps-rescan-lean/candidate build/fps-bitmap-lean/candidate --stream --anchor build/fps-stack-single/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --lock-cache --merge-passes --async-music --build build/fps-bitmap-release/candidate --bitmap-wrappers --lean-engine --short-distance
.venv/bin/python -B -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-bitmap-wrap/candidate --output build/bitmap-pair.json --sha256 bab676e777163ee96f8d5ca78cf93889bc37c2b09a869f1ad965288aa27c1d73 --mode bitmap --short-distance
.venv/bin/python -B -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-bitmap-lean/candidate --output build/bitmap-distance.json --sha256 1212b34e95f52d1735c205be1c9b003f3b7bad95fe962da85b5a4e3e1471a96a --seconds 120 --preset distance
.venv/bin/python -B -m unittest tests.test_bitmap_wrappers tests.test_locked_pair
node --test tests/perf/reference_build.test.mjs
```
