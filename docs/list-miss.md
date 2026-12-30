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
