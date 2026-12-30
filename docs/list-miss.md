# 合并链表查找中连续未命中的节点

[室外分派计数](unit-counts.md)在单帧记录了 71,666 次 0x467c50 和同样次数的 0x467c54。查看 1.0.228 本地生成的 `src/blocks_00065fdf.cpp`，前一块比较节点首字和 EDI，相等就离开循环。后一块保存当前节点到 EDX，从节点偏移 4 读取下一地址到 EAX，若为零则结束。两块都没有写入游戏内存。

## 适用条件

[生成器](../tools/perf/list_miss.py)以七项组合版为起点，核对驱动和原译块文件摘要。只修改最后链接的 prefix.cpp。沿用原有热区、外层预算检查和停止条件，在冷分派里原有的监视、脏区和帧观察保护之后才进入[循环](../tools/perf/list_miss.inc)。

- 每次要求节点的八个字节均位于有效客体范围内。允许非对齐读取。地址无效、比较命中或预算不足时，将未执行的指令留给原有分派。只有确认未命中才读取下一地址。
- 首次比较由主循环计费，再扣一个块即可完成该节点。后续每个完整节点各扣两个块。下个节点仍存在但只剩一个块时，回到原入口单独执行比较。环形链表也受同一个预算约束。
- 最后一次比较产生的辅助进位 AF 需要保留。其余算术标志依照原版 TEST 更新。将上一块地址设为 0x467c54，EIP 按下一地址是否为零分别返回 0x467c5d 或 0x467c50。没有跨调度点保存节点，也没有重排角色更新。
- 只在 `--combined-transform --lean-engine --store-pair` 后追加 `--list-miss` 时启用。精简构建仍需通过 12,185 个写监视合并位置检查。去掉链表选项可回到上一版。使用 `--build` 时，两版须分别提供对应的完整父构建。

## 验证

[专项检查器](../tools/perf/list_miss_check.mjs)在同一组输入上分别运行七项完整构建与新完整构建，以及原写监视精简版与新精简版。每一对均通过 28,701 组检查，包括 204 次陷阱和 13,821 次恢复，完整客体内存相同。测试包括不同对齐、边界读取、头中尾匹配、空指针、无效指针、循环链表和奇偶预算。

[精简版微测](../reports/tes4-1.0.228-cb6aa2fb/list-miss-loop-7059923b76d0-local.json)用 257 个节点组成环形链表，预算恰好允许 71,666 次未命中。交替先后预热 6 对，再计时 20 对。墙钟耗时中位数 1.514 → 0.145 ms，配对节省中位数 1.367 ms，20 对均更快。实际角色的链长、节点局部性、调度和其他工作不同，不能用此数值扣减浏览器帧耗。

[精简版通用检查](../reports/tes4-1.0.228-cb6aa2fb/list-miss-lean-entries-7059923b76d0-local.json)另以未改写的七项完整版本为参照，完成 100,360 组入口、88 组路由和 2,968 组写入对照，包含 2,636 组成对陷阱。与[原检查](store-pair.md)一样，通用测试排除 49 个无界重复入口。

## 本机试玩

在仓库根目录运行，使用终端输出的地址。命令不要求保留本轮临时构建。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --list-miss --budget balanced-audio
```

## 升级时的缓存命中

[首版](../reports/tes4-1.0.228-cb6aa2fb/list-miss-stream-f358545cc792-local.json)把循环放入独立 Wasm 函数。与上一版精简写监视引擎比较，第 2 到第 106 个块的主体仍可找到，但起始位置整体偏移 1 B。参照各自完整构建的分块后仅复用 7 / 115 块。改为在原有冷分派函数内展开循环，避免新增函数，保留早期边界。

[内联成品](../reports/tes4-1.0.228-cb6aa2fb/list-miss-stream-7059923b76d0-local.json)的引擎首次传输 16,251,301 B，完整命中时 18,306 B。从上版精简写监视引擎升级可复用 112 / 115 块，只请求 303,302 B，首版为 13,277,814 B。两份数据均经实际解压、摘要校验、缓存和实例化，均不包含游戏资源。启动器校验上述两种引擎各自对应的完整父构建。[对比工具](../tools/perf/engine_reuse.mjs)新增 `--previous-parent`，用于还原旧版本原来使用的分块，不需要客户端持有完整父构建。

## 复现

在仓库根目录运行，先准备[完整七项构建依赖](combined.md)与室外存档。所有输出目录均使用未占用路径。

```sh
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/units-probe/base
.venv/bin/python -B -m tools.perf.store_release --build build/units-probe/base --output build/units-probe/release
.venv/bin/python -B -m tools.perf.list_miss --output build/units-probe/inlined
.venv/bin/python -B -m tools.perf.store_release --list-miss --build build/units-probe/inlined --output build/units-probe/inlined-lean
node tools/perf/list_miss_check.mjs build/units-probe/base build/units-probe/inlined
node tools/perf/list_miss_check.mjs build/units-probe/release build/units-probe/inlined-lean --lean --bench
node tools/perf/store_pair_check.mjs build/units-probe/base build/units-probe/inlined-lean --list-miss
node tools/perf/engine_reuse.mjs build/units-probe/release build/units-probe/inlined-lean --stream --anchor build/fps-stack-single/candidate --parent build/units-probe/inlined --previous-parent build/units-probe/base
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.check_compact_sidecar --build build/units-probe/inlined --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --list-miss --check-stream
.venv/bin/python -B -m unittest tests.test_list_miss tests.test_store_pair tests.test_play_compact tests.test_check_compact_sidecar
```

本机回环 HTTP 复核使用最终精简版。冷缓存下引擎加三个 64 KiB 资源样本页请求 16,447,909 B，共 172 个范围，单次最大 131,072 B。滚动 100 ms 和 1 s 请求峰值分别为 262,144 B 和 2,065,539 B。热缓存下发起 0 个范围请求，只读取 18,306 B 元数据。测试目录已回收。这项检查不含进场和持续播放的游戏资源读取。
