# 六项组合的本机试玩与帧耗验证

## 启动

按[本机交互试玩](../README.md#本机交互试玩)准备 1.0.228 个人镜像、构建与工具链。仓库根目录执行如下命令。启动器在临时目录内生成组合版、检查完整构建和驱动、裁剪后核对精简版，再提供本机服务。退出时清理该目录。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --combined --lean-engine --short-distance --budget balanced
```

- `--short-distance` 关闭高草、水面反射、远景建筑和树木，并限制物体淡出距离。去掉它可恢复原画质。下文结果仅对应短视距。
- 将 `--combined` 换成 `--cold-spike` 恢复对照引擎。不要叠加位图单项或其他实验引擎。使用 `--build` 复用时传入完整构建目录，保留 `--lean-engine` 由启动器校验并裁剪。
- 这是本地可选项。未修改游戏文件，也未向 R2 或 VPS 发布任何资源。

## 先验证语义，再计时

[组合生成器](../tools/perf/combined.py)先生成带冷入口和类型未命中优化的驱动，再加逐行类型扫描、固定位图查询、父状态查询、LOD 距离计算和匹配查询。首轮无法证明类型必定未命中时，原循环内仍可用逐行优化。六条路径分别检查自身适用条件，保留原译块回退。

[距离计算](../tools/perf/lod_math.inc)从 0x4990b4 的默认类型路径进入。检查内存界限、栈别名、观察状态、浮点栈、NaN 和余下块数。夹到下限需要多执行一块，预算不足时恢复状态并回退。保持中间单精度落栈、x87 物理槽和比较标志。[独立 Wasm 验证](../reports/tes4-1.0.228-cb6aa2fb/lod-math-checks-local.json)含 5,441 次检查。单线程微测两种分支分别从 73.9 降至 37.7 ns、87.0 降至 35.3 ns。不能按这个比例推算整帧收益。

[可切换版本](../reports/tes4-1.0.228-cb6aa2fb/combined-control-checks-local.json)与[无探针版本](../reports/tes4-1.0.228-cb6aa2fb/combined-release-checks-local.json)各通过 100,360 次热入口、18,681 次冷入口检查，覆盖 214 个分支和 128 次故障检查。每版另跑 63,159 次专项检查，比较寄存器、内存、预算和故障结果。前者允许按项开关，后者不依赖探针导出。

## 同一实例开关对照

[两窗各 30 秒](../reports/tes4-1.0.228-cb6aa2fb/combined-distance-60s-1920x1080-094375ba062c-local.json)，每窗丢弃开头 32 帧和末尾不完整组。A 全关，B 全开。组差为每组 A 平均帧耗减 B 平均帧耗。正值表示组合较快。

| 顺序 | B 更快的组 | 组差中位数 | 平均帧耗 A → B | P99 A → B |
| --- | ---: | ---: | ---: | ---: |
| ABBABAAB | 111 / 166 | 0.275 ms | 22.126 → 21.801 ms | 47.1 → 46.8 ms |
| BAABABBA | 93 / 158 | 0.2875 ms | 23.112 → 23.079 ms | 40.1 → 48.1 ms |

两个窗口每个 B 帧平均命中位图查询约 5,114 次，距离计算约 829 次，父状态约 454 次，逐行类型扫描约 150 次，匹配查询约 94 次，类型未命中约 1 至 3 次。第二窗 P99 增加了 8 ms，尚无稳定改善慢帧的证据。

## 120 秒独立运行

[无探针精简版](../reports/tes4-1.0.228-cb6aa2fb/combined-distance-120s-1920x1080-637deb5e334e-local.json)通过[历史对照](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)的进场与镜头可比性检查。两次独立运行的机器负载可能不同，不能据此把差额完全归给某个优化。

| 1080p 短视距 | 平均 FPS | P95 | P99 | 最慢帧 |
| --- | ---: | ---: | ---: | ---: |
| 历史冷入口 | 53.74 | 20.2 ms | 27.2 ms | 239.6 ms |
| 六项组合 | 50.27 | 23.2 ms | 36.4 ms | 246.4 ms |

- 四个窗口平均为 49.59、49.77、51.25、50.47 FPS，最差连续十秒 44.9 FPS。6,034 帧里 6,027 帧超过 16.67 ms。平均文件等待 0.098 ms、让出 0.155 ms。即使直接扣除两者，平均仍有 19.64 ms，距 60 FPS 差约 2.97 ms。
- 五帧超过 100 ms。第 2,691 帧收到 64 KiB 音乐页，主动让出 96.7 ms，不能把整段延迟都归因于下载。最慢的第 5,129 帧绘制 371 次，锁缓存命中 259,658 次，前台等待为零，主动让出 0.3 ms，没收到资源页。接下来应分别检查普通帧的 CPU 热点和这一类锁操作突增。
- 运行窗口内有 76 帧收到资源页，音效 11,730,944 B、音乐 2,906,907 B，单帧最多 1 MiB。这里按 Worker 收到页面的帧归组，无法直接得出公网带宽峰值。音乐最低缓冲 2,700 ms，欠载 0 次，未做听感验收。

## 引擎分块

[平衡档加载记录](../reports/tes4-1.0.228-cb6aa2fb/combined-stream-local.json)使用同一份栈合并版作为分块参考。完整精简 Wasm 为 119,398,444 B，首次加载含索引 16,249,250 B，缓存完整时仅请求 18,307 B。每段至多 128 KiB，首次加载请求峰值为 330,727 B / 100 ms 和 2,152,114 B / 1 s。从精简冷入口升级只复用 7 / 115 块，请求 13,275,754 B。引擎与游戏资源分开统计。

## 复现顺序

以下命令假定从空输出目录开始。已有同一版本的冷入口构建可以直接复用。先执行代码校验，再依次单独运行各次计时，避免并行构建影响帧耗。

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.lod_math --control --output build/fps-lod-math/candidate
node tools/perf/lod_math.mjs build/fps-cold-spike/candidate build/fps-lod-math/candidate --bench
.venv/bin/python -B -m tools.perf.combined --control --output build/fps-combined-control/candidate
.venv/bin/python -B -m tools.perf.combined --output build/fps-combined-release/candidate
for probe in lod_math state_parent type_scan type_miss bitmap_wrappers lookup_match; do
  node "tools/perf/$probe.mjs" build/fps-cold-spike/candidate build/fps-combined-control/candidate
  case "$probe" in
    bitmap_wrappers|lookup_match) mode=() ;;
    *) mode=(--release) ;;
  esac
  node "tools/perf/$probe.mjs" "${mode[@]}" build/fps-cold-spike/candidate build/fps-combined-release/candidate
done
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-combined-release/candidate --output build/fps-combined-lean/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --lock-cache --merge-passes --async-music --combined --lean-engine --short-distance --build build/fps-combined-release/candidate
.venv/bin/python -B -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-combined-control/candidate --output build/comapp-local.json --sha256 094375ba062cb8b5bfa12d5c67072ad7f6c4b75f49a8a0915da8f49bb2ba4b90 --mode combined --short-distance
.venv/bin/python -B -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-combined-lean/candidate --output build/lean6app-local.json --sha256 637deb5e334edc0b1854c7fcb7857a7525c4dfb54d0a9d9a7f899d7dbb6f0c7e --seconds 120 --preset distance
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-cold-spike/candidate --output build/fps-compare-lean/candidate
node tools/perf/engine_reuse.mjs build/fps-compare-lean/candidate build/fps-combined-lean/candidate --stream --anchor build/fps-stack-single/candidate
.venv/bin/python -B -m unittest tests.test_engine_combination tests.test_lod_math tests.test_locked_pair
node --test tests/perf/reference_build.test.mjs
```
