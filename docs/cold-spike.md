# 主扫描未命中时补充低频路径

## 选址与分派

[两轮 120 秒室外转镜](lock-spikes.md)在约 101 秒处都出现一次游戏逻辑工作量突增。[旧扩区试验](stack-spike.md)重新生成主索引，长帧有改善，独立运行的平均帧率变低。本次保持扫描版的 9,042 个热入口、1,439 个区、原有查找与内联调用处理，单独编译 559 个低频入口。

[生成器](../tools/perf/cold_spike.py)以固定的 [1.0.228 旧直方图](../reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json)选址，第一窗训练样本至少 8 次。入选地址在留出数据中命中 21,938 / 25,354 个低频样本。此比例描述旧数据的采样分布，未直接计量新版本的运行时命中率。

1. 原有主区域函数继续先执行。未命中时按 512 字节区号检查新增函数。包括 47 个新区域以及 30 个与原有区域同号的补充入口集合。即便区号相同，两个集合之间也必须回到已有分派流程。开启监视、脏区或栈观察时跳过补充查询。
2. 只在补充集合内部使用原生成器识别的 495 个直接连接点。核对 EIP、故障和预算后再扣下一块，进入前将 previous 设为已扣费的地址。越界陷阱会保留正确的出错位置。其余跳转沿用原执行流程，补充查询失败仍调用 `dispatch`。
3. 继续将新函数放到最后一个编译单元。核对 385 个目标文件，只有 `driver.cpp` 与 `prefix.cpp` 两个对应目标有变化。保留原来的间接调用、虚表、存档、音频处理和画质。

## 复核

[原始校验记录](../reports/tes4-1.0.228-cb6aa2fb/cold-spike-checks-local.json)以 `ec00c32b8cf3` 为基线，`da2c52a25e88` 为候选。

- 559 个新入口与 182 个相同区号的旧入口，各 8 组单步。筛选出的直接跳转有 130 个来源，1,040 组常规对照和 31 组补充输入合计覆盖 214 / 214 条边。该分母只包含满足两块测试前提的边。
- [异常专项](../tools/perf/cold_traps.mjs)在分支后安排无效指针和越界栈，比较预算为一时的正常停止，以及预算为二时在对象读取、压入返回地址或返回读取时出现的异常。128 项对照中含 64 项相同陷阱，逐项检查 CPU、PC、previous、停止状态和测试内存。
- 通用热入口 100,360 项，额外冷入口 18,681 项，均无差异。两实例的布局和最终 1 GiB 客体内存一致。通用检查仍排除 49 个无界重复指令入口。
- 本地平衡档、相同分块边界下，主 Wasm 冷加载 17,633,366 B，比完整扫描版增加 26,953 B。升级复用 116 / 126 块，补充 1,400,321 B，完整命中后仅 20,054 B 元数据。若使用全新固定边界，升级估算需 17,631,225 B。这里未叠加精简开关。

## 独立 120 秒转镜

```sh
.venv/bin/python -m tools.perf.play_compact --lock-cache --merge-passes --async-music --cold-spike --lean-engine --budget balanced
```

`--cold-spike` 只与原扫描系列开关组合。移除后恢复原分派。移除 `--lean-engine` 则保留调试节和函数名。组合版以原扫描和新增路径为输入重新校验，使用独立的完整、精简、驱动和末尾目标文件摘要。临时构建、脚本和服务在退出后清理。

[精简冷入口版加载记录](../reports/tes4-1.0.228-cb6aa2fb/cold-spike-lean-stream-local.json)使用同一分块边界。冷加载 16,239,939 B，比原精简版多 26,497 B。从原精简版升级复用 108 / 116 块，下载 1,036,250 B，再次加载下载 18,458 B。完整与精简冷入口版均通过差分和本机 HTTP 试玩脚本检查。

| 构建 | 间隔数 | FPS | P95 ms | P99 ms | 最慢 1% FPS | 超 50 ms | 超 100 ms | 最长 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| [精简版](../reports/tes4-1.0.228-cb6aa2fb/opt-lean-120s-1920x1080-6c0132724c77-local.json) | 4,130 | 34.40 | 31.70 | 40.40 | 16.78 | 15 | 1 | 334.50 |
| [冷入口版](../reports/tes4-1.0.228-cb6aa2fb/cold-spike-120s-1920x1080-da2c52a25e88-local.json) | 4,227 | 35.21 | 31.70 | 38.80 | 17.81 | 17 | 1 | 255.30 |
| [精简冷入口版](../reports/tes4-1.0.228-cb6aa2fb/cold-spike-lean-120s-1920x1080-76eefdad55d6-local.json) | 4,167 | 34.72 | 31.60 | 38.60 | 17.74 | 17 | 1 | 239.90 |

对每份完整报告取锁命中计数最大的单帧。时间为从第一个转镜检查点开始，按向上取整到微秒的逐帧记录累计。末列仅隔离这个尖峰的影响，上表保留全部长帧。

| 构建 | 帧号 | 约第几秒 | 锁命中 | 帧耗 ms | 绘制 | 等待 ms | 让出 ms | 其余帧平均 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 精简版 | 3,463 | 101.05 | 263,222 | 334.50 | 856 | 0.0 | 0.1 | 28.996 |
| 冷入口版 | 3,559 | 101.07 | 265,646 | 255.30 | 857 | 0.0 | 0.0 | 28.347 |
| 精简冷入口版 | 3,508 | 101.11 | 215,312 | 239.90 | 857 | 0.0 | 0.1 | 28.755 |

三轮均为同一室外存档、原版 1.0.228、1080p 原画质、同一辅助模块和 HeadlessChrome 159 的独立进程。每轮约第 101 秒，锁计数峰值与最长间隔在同一帧，该帧没有等待和资源页送达。冷入口版和精简冷入口版的峰值分别较原精简版短 79.2 和 94.6 ms。精简冷入口版的锁计数也少了 47,910 次，工作量不同。无法将进程间差值全部归因于这项优化。两版超过 50 ms 的间隔都多了两次，暂时保持可选。

音乐缓存最低提前量分别为 2,678 / 2,677 / 2,697 ms，三轮均有非零解码且欠载 0。未验证听感。三轮仍有明显停顿，尚未达到稳定 60 FPS。当前只有每种构建的一轮对照，不满足正式的五轮、多路线和 Mod 验收。后续优先复核普通帧线程 CPU 预算，并继续定位高频逻辑为何在第 101 秒集中执行。

## 本机复现

已有 1.0.228 本地镜像、生成代码、stack-single 和专用室外存档后，在项目根目录运行。使用新构建和输出路径。

```sh
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-cold-spike/candidate --output build/fps-cold-lean/candidate
set -o pipefail
.venv/bin/python -B -m tools.perf.spike_entries reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --scan --minimum 8 --two | node tools/perf/spike_entries.mjs build/fps-refscan-late/candidate build/fps-cold-spike/candidate --branches
node tools/perf/cold_traps.mjs build/fps-refscan-late/candidate build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs build/fps-refscan-late/candidate build/fps-cold-spike/candidate && node tools/perf/optimized_entries.mjs build/fps-refscan-late/candidate build/fps-cold-spike/candidate
node tools/perf/engine_reuse.mjs build/fps-refscan-late/candidate build/fps-cold-spike/candidate --stream --anchor build/fps-stack-single/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-refscan-late/candidate --output build/fps-opt-lean/candidate
node tools/perf/engine_reuse.mjs build/fps-opt-lean/candidate build/fps-cold-lean/candidate --stream --anchor build/fps-stack-single/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.opt_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-cold-spike/candidate --output build/cold-spike-local.json --sha256 da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9 --seconds 120
.venv/bin/python -m tools.perf.opt_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-cold-lean/candidate --output build/cold-spike-lean-local.json --sha256 76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822 --seconds 120
.venv/bin/python -B -m tools.perf.opt_residual build/cold-spike-local.json build/cold-spike-lean-local.json
```
