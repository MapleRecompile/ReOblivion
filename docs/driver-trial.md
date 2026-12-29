# 单独调整热区和分派的编译选项

这轮用[延后链接的扫描引擎](reference-scan.md)作为 `-O2` 基线。保持引用扫描、常量、状态和 [Wasm 数学](inline-math.md)的实现、静态重编译源码、链接顺序和 emsdk 7.0.5 不变。只对 `driver.cpp` 试用 `-O3` 或 `-Os`。三个版本各有 385 个对象，另外 384 个对象的 SHA-256 都相同。开发缓存键和默认构建命令不变。新选项仅由[实验构建器](../tools/perf/driver_trial.py)传入。

## 正确性

[有界执行差分](../tools/perf/driver_entries.mjs)在同一 Node 进程内分别实例化两份主 Wasm。先检查引擎和入口清单摘要、内存布局和导出地址，再用八种寄存器、内存与标志输入检查每个入口。客体起点为 7,252,800，寄存器为 1,080,994,712，线性内存为 1,081,016,320 B。

| 步数 | 入口数 | 各版本检查数 | 与基线一致的陷阱 |
|---|---:|---:|---:|
| 1 | 8,993 | 71,944 | 270 |
| 2 | 3,035 | 24,280 | 234 |
| 4 | 488 | 3,904 | 110 |
| 8 | 29 | 232 | 8 |

两个候选版各通过 100,360 项。比较停止原因、最后一个块、EIP、CPU 原始字节、测试内存、零页及客体起点之前的 64 字节。全部执行完毕后逐页对照整个 1 GiB 客体内存，均无差异。最终内存检查不能发现中途写入后又被覆盖的差异。每版另通过栈边界 720 项和场景路径分段 460 项。

单步排除 49 个无法证明重复次数有界的入口。多步只接受顺序执行、静态跳转和条件分支，要求所有可能后继都能在剩余步数内安全测试，排除依赖特殊初值的 0x72f872。未覆盖任意间接调用链。

## 代码量及缓存复用

[代码量工具](../tools/perf/driver_sizes.py)读取链接后的函数名和代码段。函数体长度包含局部变量声明和末尾 end。驱动范围包括 1,439 个区、run、dispatch 和按链接顺序定位的辅助函数。统计范围以外的函数不计入驱动字节数。[分块工具](../tools/perf/engine_reuse.mjs)复用本机引擎发布逻辑，以下传输量含版本及目录，未计地图、音频和脚本。

| 选项 | 摘要前缀 | 主 Wasm 原始 B | 驱动函数体 B | 固定分块冷启动 B | 沿基线重定位冷启动 B | 复用块数 | 升级 B |
|---|---|---:|---:|---:|---:|---:|---:|
| -O2 | ec00c32b8cf3 | 128,216,072 | 4,132,210 | 17,609,308 | — | — | — |
| -O3 | 995f6d5a5060 | 128,220,868 | 4,137,006 | 17,609,069 | 17,612,395 | 118 / 124 | 1,045,893 |
| -Os | aa591c4a1653 | 128,230,111 | 4,146,244 | 17,616,922 | 17,620,127 | 6 / 124 | 14,921,255 |

固定分块两个版本都无法复用原有块。`-O3` 下 run 和 dispatch 逐字节一致，1,477 个驱动函数有 1,320 个未变。`-Os` 改变了辅助函数集合，全模块函数数从 421,000 降至 420,999。函数索引也会影响其他调用点的编码。即使绝大多数目标文件没动，缓存升级成本仍可能接近冷启动。以上是编码目录统计，未模拟网络。

## 哪些区实际发生变化

[按地址交叉检查](../tools/perf/driver_coverage.py)使用[先前两个采样频率下的 1080p 报告](zone-ceiling.md#连续常量与数学批处理的跨频率复验)。四窗均以全部非空闲 CPU 样本为分母，统计链接后函数体有变化的区。斜杠后进一步要求字节长度发生变化。重定位也可能造成变化，不能直接换算为节省的 CPU 时间。

| 采样间隔和窗口 | 非空闲样本 | -O3 变化 / 长度变化 | -Os 变化 / 长度变化 |
|---|---:|---:|---:|
| 173 µs 前 | 9,108 | 866 / 864 | 3,810 / 3,209 |
| 173 µs 后 | 26,033 | 2,562 / 2,557 | 11,441 / 9,482 |
| 733 µs 前 | 10,789 | 1,021 / 1,015 | 4,819 / 3,974 |
| 733 µs 后 | 8,352 | 796 / 794 | 3,721 / 3,095 |

`-O3` 改动 156 个区，占上述四窗非空闲样本的 9.46%–9.84%。`-Os` 改动 1,152 个区，其中 600 个区改变长度。考虑到 `-Os` 的冷启动和升级成本均增加，本轮只对 `-O3` 进行浏览器计时。

## 复测

按[扫描版步骤](reference-scan.md#复测步骤)准备生成文件、缓存和独立室外存档。构建目录和计时报告需要新路径。以下命令从仓库根目录执行。

```sh
set -eo pipefail
.venv/bin/python -B -m unittest tests.test_build_client tests.test_driver_sizes tests.test_driver_coverage
node --test tests/perf/driver_entries.test.mjs
base=build/fps-refscan-late/candidate
.venv/bin/python -B -m tools.perf.reference_engine --output "$base" --late
for level in O3 Os
do
  dst="build/fps-driver-$level/candidate"
  .venv/bin/python -B -m tools.perf.driver_trial --level "$level" --output "$dst"
  .venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs "$base" "$dst"
  node tools/perf/zone_stack.mjs "$base" "$dst"
  node tools/perf/steady_paths.mjs "$base" "$dst"
  node tools/perf/engine_reuse.mjs "$base" "$dst"
done
.venv/bin/python -B -m tools.perf.driver_sizes "$base" build/fps-driver-O3/candidate build/fps-driver-Os/candidate
.venv/bin/python -B -m tools.perf.driver_coverage build/fps-refscan-late/candidate build/fps-driver-O3/candidate build/fps-driver-Os/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-driver-O3/candidate --output build/driver-o3-time.json --sha256 995f6d5a5060fadcdf0ca433af6e4e6cf1ba662ed2235983db107a813c987d5f --inline-math --timing
.venv/bin/python -m tools.perf.reference_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-refscan-late/candidate --output build/driver-o2-time.json --sha256 ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d --inline-math --timing
.venv/bin/python -B -m tools.perf.frame_budget build/driver-o3-time.json build/driver-o2-time.json
```
