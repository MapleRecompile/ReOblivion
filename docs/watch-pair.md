# 合并相邻的写监视检查

## 读取条件

[短视距采样](distance-tier.md)中，主热区约占游戏 Worker 非空闲样本的 46.6%。本实验检查原热区和冷区共用的客体写入路径，保留每次写入前的检查。不会跨写入或跨译块缓存监视状态。

[链接后转换工具](../tools/perf/watch_pair.mjs)只接受 1.0.228 已核对摘要的冷入口模块。模块有一个本地非共享 wasm32 内存、无导入。客体结束于线性内存偏移 1,080,994,624。写监视长度在其后 4 字节处，脏区数量在其后 8 字节处。原逻辑把两个 i32 读数按位或后判零。检查同一段连续内存的一个 i64 是否全零给出相同结果。新读取仍声明四字节对齐。控制字均位于初始内存范围内，加载间没有其他指令写入。共享内存不满足这里的条件。

- 逐段和逐指令解码，只在完整指令边界替换两个固定地址的加载、或运算、判零和紧随的条件分支，保留原分支深度。未识别指令中止转换。重新计算函数体及代码段长度，输入与输出均需通过 Wasm 验证。
- 240,460 个函数中共改写 606,063 处。静态数量包括冷区，不能用它推算每帧执行次数。函数索引不变，保留 name 节。代码偏移改变，移除 6 个不再有效的 DWARF 节，共 32,858 B。完整构建由 128,351,011 B 降到 122,251,407 B。两者均进一步剥离名称等非必要节后，分别是 119,390,936 B 和 113,324,190 B。
- [本机验证记录](../reports/tes4-1.0.228-cb6aa2fb/watch-pair-checks-local.json)包含精简版与原扫描版之间的 100,360 项热区、18,681 项跨区和冷入口检查。两组最后的 1 GiB 客体内存一致。另核对 214 条低频边和 128 项陷阱测试。以冷入口版为基线，对两个位图调用点做了 1,840 项检查，含监视与脏区测试。通用热区测试排除 49 个可能无界的重复指令入口。

## 本地分块加载

本机平衡档，调度速率 2 MiB/s，单段上限 128 KiB。比较双方都使用原栈合并构建作为分块参考。表中单位为字节，含引擎索引，不含游戏资源或脚本。

| 精简版 | 首次加载 | 从冷入口版升级 | 完整缓存后 | 复用块 |
| --- | ---: | ---: | ---: | ---: |
| 原冷入口 | 16,239,939 | — | 18,458 | — |
| 合并读取 | 16,126,483 | 16,126,483 | 16,522 | 0 / 109 |

大量函数体发生变化。原始体积节省 6,066,746 B，压缩后首次下载仅少 113,456 B，约 0.70%。升级没有数据块可复用。新版本首次运行的请求峰值为 331,323 B / 100 ms 和 2,167,247 B / 1 s。本次只在本机测试，没有连接 R2 或 VPS。

## 独立室外转镜

[合并读取版](../reports/tes4-1.0.228-cb6aa2fb/watch-pair-distance-120s-1920x1080-94a192e9c511-local.json)与[此前的冷入口版](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)均用 1920×1080 短视距、相同进场定时、合并提交、异步音乐和锁缓存。两条路线起点相同，五个采样点的最大平面偏差为 1.258。两次测试在不同时间运行，宿主绘制等实现也有变化，不能把结果差异完全归因于内存读取方式。

| 版本 | 平均 FPS | 最差 10 秒 FPS | 1% Low FPS | P99 ms | 最长帧 ms | 超过 100 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 原冷入口 | 53.74 | 51.8 | 24.57 | 27.2 | 239.601 | 1 |
| 合并读取 | 51.16 | 47.2 | 15.58 | 34.5 | 265.101 | 7 |

合并读取版共有 6,140 个间隔，6,104 个超过 16.67 ms。7 个超过 100 ms 的帧均无页面送达和前台等待。转镜期间新增资源 15,597,568 B，其中音效 12,713,984 B、音乐 2,883,584 B。音乐欠载 0 次，最低提前 2,677 ms。无头浏览器静音运行，未试听。保留为可选实验。

## 复测

按[冷入口版](cold-spike.md)准备本地输入，输出目录应为空闲路径。试玩时使用 `--watch-pair` 会从冷入口构建生成临时副本，退出后自动清理。使用 `--build` 时传入原始冷入口目录。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --watch-pair --lean-engine --short-distance --budget balanced
```

```sh
set -eo pipefail
.venv/bin/python -B -m tools.perf.reference_engine --output build/fps-refscan-late/candidate --late
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-cold-spike/candidate --output build/fps-rescan-lean/candidate
node tools/perf/watch_pair.mjs build/fps-cold-spike/candidate build/fps-watch-pair/candidate
.venv/bin/python -B -m tools.perf.lean_engine --build build/fps-watch-pair/candidate --output build/fps-watch-lean/candidate
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs build/fps-refscan-late/candidate build/fps-watch-lean/candidate
node tools/perf/optimized_entries.mjs build/fps-refscan-late/candidate build/fps-watch-lean/candidate
.venv/bin/python -B -m tools.perf.spike_entries reports/tes4-1.0.228-cb6aa2fb/spike-blocks-d9d2d7b2943e-128.json --scan --minimum 8 --two | node tools/perf/spike_entries.mjs build/fps-refscan-late/candidate build/fps-watch-lean/candidate --branches
node tools/perf/cold_traps.mjs build/fps-refscan-late/candidate build/fps-watch-lean/candidate
node tools/perf/bitmap_wrappers.mjs build/fps-cold-spike/candidate build/fps-watch-lean/candidate
node tools/perf/engine_reuse.mjs build/fps-rescan-lean/candidate build/fps-watch-lean/candidate --stream --anchor build/fps-stack-single/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.check_compact_sidecar --lock-cache --merge-passes --async-music --build build/fps-cold-spike/candidate --watch-pair --lean-engine --short-distance
.venv/bin/python -B -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-watch-lean/candidate --output build/watch-distance.json --sha256 94a192e9c511c2139fdfeaf47571a40af97da519c71db7e13f61183268a04a80 --seconds 120 --preset distance
node --test tests/perf/watch_pair.test.mjs tests/perf/reference_build.test.mjs
.venv/bin/python -B -m unittest tests.test_watch_pair
```
