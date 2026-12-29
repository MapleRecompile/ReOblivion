# 主热区未命中后的次级分派

## 选择与执行

沿用 [1.0.228 普通帧的前窗](walk-cpu.md#普通帧中主热区以外的分派)，训练阈值为 4。排除已有 9,042 个热块，得到 2,556 个候选、856 个 512 字节区、417 个 4 KiB 页。后窗未参与选址。旧版 640×480 抽样估计每帧约 26,790 个候选块。下文在新版查表引擎上直接计数，使用 1920×1080、连续标量批处理、常量和八种 D3DX 数学调用。

[生成器](../tools/perf/tier_build.py)先复现查表版。保留一个 `run` 入口，按原顺序检查停点、宿主调用和主区。仅在主区未命中时尝试次级路由，仍未命中则交回原页分派。次级区逐项核对完整 PC。执行静态同区后继还需当前 EIP 与目标相同、有剩余预算且没有未决故障。跳转前扣一次预算并更新上一条 PC，以便陷阱时读回。对照组关闭查找但仍经过开关，试验组包含计数开销。两组共享 GPU 资源、客体状态、游戏进度和 Wasm 实例。

两种实现均将新增代码放在 libc 后链接的独立对象中，保留原有译块。第一种使用稀疏 switch。第二种先用 1,388 项的 16 位页表剔除空页，页序号与页内 3 位区号一起选区。页表放在零初始化区，首次启用时填充，避免只读数组改变客体起始地址。两个版本及原查表版的客体起点均为 7,252,800，寄存器起点 1,080,994,712，上一条 PC 地址 1,080,995,136，线性内存 1,081,016,320 字节。

## 正确性

最早的内联构建 `ea1e7356fc57` 在 0x71b6a6、0x75703e、0x82f995 触发越界陷阱时有 16 组 CPU 状态差异。该版已淘汰。修订版从生成的控制流调用原有 `fn_*` 函数，避免同一段指令经不同内联优化后在陷阱处留下不同的标志位。

[差分程序](../tools/perf/ordinary_tier.mjs)在同一实例分别关闭和打开次级分派。每个输入比对 CPU、退出原因、陷阱、PC、前一条 PC、临时区及零地址附近的字节。两轮之间恢复初始页，轮末核对整个 1 GiB 客体区。对 21 个 REP 入口核对译块摘要并限制次数，保留触发陷阱的输入，另加 4 个缩放寻址的正常输入。只对可以证明所有直接后继均在测试范围内的路径扩展预算。

[稀疏版](../reports/tes4-1.0.228-cb6aa2fb/tier4-entries-4ecda710898f.json)和[页表版](../reports/tes4-1.0.228-cb6aa2fb/tier4-entries-229351e3c95a.json)均通过 22,313 组，其中 20,452 组单块、1,856 组多块、5 组预算或边界退出，包含 60 次同陷阱。2,556 个入口均有非陷阱覆盖。合成输入无法穷举每个游戏状态、存档或 Mod。

## 分块下载

用 [engine_reuse](../tools/perf/engine_reuse.mjs) 的 `--stream` 在本机核对请求、解压、编译和实例化。以下字节数包含索引，按旧版边界定位可复用的压缩块。旧版已完整缓存时才有表中的升级节省。未请求远端 R2。

| 构建 | Wasm 原始字节 | 冷启动 | 从查表版升级 | 升级复用块 | 暖启动 |
|---|---:|---:|---:|---:|---:|
| 查表版 | 128,214,516 | 17,608,406 | — | — | 18,628 |
| [稀疏版](../reports/tes4-1.0.228-cb6aa2fb/tier4-engine-4ecda710898f.json) | 128,466,079 | 17,664,843 | 686,932 | 119/125 | 19,908 |
| [页表版](../reports/tes4-1.0.228-cb6aa2fb/tier4-engine-229351e3c95a.json) | 128,456,950 | 17,662,936 | 685,025 | 119/125 | 19,908 |

如果重新按固定长度切块，两种改动都无法复用旧版的压缩块。保留旧版边界后，两者复用 16,977,911 字节。这里只统计引擎传输，游戏资源另计。

## 1080p 转镜对照

[测试程序](../tools/perf/tier_soak.py)在每次 Present 所属的批处理结束后切换。A 关闭，B 开启。每个 30 秒窗口舍弃最初 32 帧和末尾不满 8 帧的组。计数校验包括被舍弃的帧，要求 A 无增量且 B 逐帧命中。表中差值为每组两侧平均帧时间相减后取中位数，负数表示 B 更慢。P95 与 P99 的两列均为 A / B，单位毫秒。

| 版本 | 顺序 | B 更快组数 | A−B ms | P95 | P99 | B 命中率 | B 执行块/帧 |
|---|---|---:|---:|---:|---:|---:|---:|
| [稀疏](../reports/tes4-1.0.228-cb6aa2fb/tier4-1920x1080-4ecda710898f-local.json) | ABBABAAB | 49/116 | −0.2000 | 34.1 / 33.6 | 38.7 / 42.3 | 50.21% | 21,877 |
| 稀疏 | BAABABBA | 51/118 | −0.1250 | 33.3 / 33.8 | 47.8 / 42.3 | 50.14% | 21,488 |
| [页表](../reports/tes4-1.0.228-cb6aa2fb/tier4-1920x1080-229351e3c95a-local.json) | ABBABAAB | 46/117 | −0.2000 | 34.3 / 33.7 | 47.4 / 41.3 | 50.22% | 21,760 |
| 页表 | BAABABBA | 52/118 | −0.0875 | 33.6 / 33.3 | 51.4 / 39.6 | 51.40% | 21,302 |

约半数查询需要再走冷分派。一次命中平均只执行 1.38–1.40 个块。四窗组差均为负，扣除显式等待和让出后仍为负。页表两窗的 P95、P99 和平均帧时间均有改善，但无法证明典型帧提速。两轮混合运行分别为 32.30 和 32.45 FPS，均无音乐欠载，均未达到 60 FPS。不能将混合结果当作独立试玩速度，也不能排除计数开销和帧间波动。

两个版本都保留为独立实验。下一步优先在原页路由已选中分片后检查译块入口，避免每次查找失败多做一次全局分派。复测仍需保留同一地址的异常状态检查，并单独测量无计数器版本。

## 复测

需要本地栈合并构建、原版镜像、专用室外存档缓存和 emsdk。输出路径需为空闲路径。用同一份 `build/fps-vlook/candidate` 做两轮升级对照。

```sh
set -eo pipefail
.venv/bin/python -m unittest tests.test_tier_build tests.test_ordinary_tier tests.test_tier_soak
node --test tests/perf/ordinary_tier.test.mjs
.venv/bin/python -m tools.perf.virtual_lookup --output build/fps-vlook/candidate
.venv/bin/python -m tools.perf.tier_build --output build/fps-tier4/candidate
.venv/bin/python -m tools.perf.tier_build --output build/fps-tier4-pages/candidate --pages
for out in build/fps-tier4/candidate build/fps-tier4-pages/candidate; do
  node tools/perf/ordinary_tier.mjs "$out"
  node tools/perf/engine_reuse.mjs build/fps-vlook/candidate "$out" --stream
done
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.tier_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-tier4/candidate --output build/tier-switch.json --sha256 4ecda710898fc6cecd6d1e26e5d08994547f64eeaba7aa913732e6a65ccfe8d2
.venv/bin/python -m tools.perf.tier_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-tier4-pages/candidate --output build/tier-page-switch.json --sha256 229351e3c95a8c1ea6030a3ab70245ceaf728cc045345474c563215158dbba6e
```

## 复用原有页查询

[第三次实验](../tools/perf/tier_fused.py)将次级区和冷分片的选择放入同一个页分派函数。试验组只检查一次 4 KiB 页号。页内命中可直接调用原始译块并跨越原 512 字节区边界。否则按原分片起点查找，保留完整入口检查。一个页可能有多个未对齐的分片起点，已由[原生测试](../tests/test_tier_fused.py)逐地址对照。

[真实模块差分](../reports/tes4-1.0.228-cb6aa2fb/tier4-entries-9c779cff3629.json)共 42,012 组，包含原 2,556 个候选的全部检查。新增主热区优先、同区和同页未命中、相邻未映射地址、分片交界等验证。扩展部分有 82 个未核实循环上限的入口未执行。该版本[沿用查表版分块](../reports/tes4-1.0.228-cb6aa2fb/tier4-engine-9c779cff3629.json)时复用 119/125 块，升级 683,910 字节。

[1080p 实测](../reports/tes4-1.0.228-cb6aa2fb/tier4-1920x1080-9c779cff3629-local.json)两窗每帧执行 21,201 和 20,670 个候选块。每次命中约 1.44 和 1.43 块。两种顺序各有 116 组，B 更快 52 和 51 组。A−B 中位数为 −0.0625 和 −0.125 ms，P99 从 42.5 到 41.2 ms、40.5 到 44.8 ms。音乐欠载为零。减少一次页查询仍未抵消多出的入口判断和计数成本，维持原页分派。下一步转向[在主热区合并引用计数](reference-scan.md)。

```sh
.venv/bin/python -m tools.perf.tier_build --fused --output build/fps-tier4-fused/candidate
node tools/perf/ordinary_tier.mjs build/fps-tier4-fused/candidate
node tools/perf/engine_reuse.mjs build/fps-vlook/candidate build/fps-tier4-fused/candidate --stream
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.tier_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-tier4-fused/candidate --output build/fused-switch.json --sha256 9c779cff36293dd24aea16797d7328c96a8a06eaf48ce543c80e3e05d02f4819
```
