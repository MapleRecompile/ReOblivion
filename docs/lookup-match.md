# 已持锁的链表命中与缓存填充

[锁计数](lock-sites.md)和[上层调用](lookup-parents.md)定位到同一个长帧。原有[固定长度清零](lookup-clear.md)只处理换对象的一条指令。这次从进入临界区返回的 `0x41cd8e` 开始，把最多 32 个节点的搜索、可选的 93 槽清零和最终填槽放在同一个 Wasm 函数中。保持原始锁操作，未缓存跨查询结果。

[生成器](../tools/perf/lookup_match.py)仅替换活动分派表的一个分支。入口块已扣费。每跳过一个节点需要 3 块，命中后需要 5 块，换对象多 1 块，包含恢复执行的 `0x41cdcc`。预算不足、方向反转、监视、异常、越界、未命中或长链均在任何写入之前退回原路径。写完对象指针后重新读取标签，原来的后继块再读链指针，分别覆盖这两处内存别名。清零分支保留原比较的辅助进位标志。

## 验证

[检查结果](../reports/tes4-1.0.228-cb6aa2fb/lookup-match-checks-local.json)中，针对冷入口引擎的 [Node 差分](../tools/perf/lookup_match.mjs)覆盖 16,916 个用例，33,534 次检查，包括 18 次陷阱。通用测试对照延后链接的扫描版本，检查 100,360 次热入口和 18,681 次冷热边界，最终客体页面无差异。热入口集合排除 49 个无界重复入口。另覆盖 214 条尖峰分支和 128 次陷阱相关检查。

每轮 32,768 次，交换执行顺序，预热 6 轮后取 12 轮线程 CPU 时间中位数。表中数字为纳秒，包含恢复对象字段和 Wasm 调用。

| 命中节点 | 换对象，原版 → 试验 | 同对象，原版 → 试验 |
| --- | ---: | ---: |
| 第 1 个 | 156.1 → 32.2 | 36.9 → 28.3 |
| 第 2 个 | 171.8 → 33.8 | 44.4 → 27.6 |
| 第 8 个 | 227.3 → 38.4 | 101.4 → 32.4 |

按旧记录中 57,260 次换对象命中和首节点配对差额粗算，约能省 7.05 ms。普通帧通常只有约百次查询，无法靠此处填平普通帧预算缺口。实际命中分布、Chrome 编译状态和每次寻路规模都影响结果。

## 浏览器结果

[试验记录](../reports/tes4-1.0.228-cb6aa2fb/lookup-match-distance-120s-1920x1080-fea6f670d31f-local.json)使用带名称段的完整模块。[历史对照](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)使用去掉调试段的冷入口模块。两次均为 1.0.228、1080p 短视距、同存档、固定步行节奏，镜头检查通过，最大 XY 偏移 0.79。两次运行独立，不能把差值全归因于单处更改。

| 120 秒 | 平均 FPS | P95 ms | P99 ms | 最长 ms |
| --- | ---: | ---: | ---: | ---: |
| 既有对照 | 53.74 | 20.20 | 27.2 | 239.6 |
| 查询合并 | 48.08 | 25.60 | 39.5 | 286.5 |

第 4,847 帧结束于 101.94 秒，记录了 194,766 次锁操作命中，主动让出 14.2 ms，显式等待为零，收到 64 KiB 音乐页。另三帧也超过 100 ms，锁命中均不到 5,500，均未收到资源页。整个窗口收到约 13.56 MiB 资源，音乐缓冲最低提前 2,699 ms，欠载为零，未试听。扣除显式等待和让出后平均仍超出 60 FPS 预算约 3.86 ms。保留为独立实验。

## 本地复测

```sh
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.lookup_match --output build/fps-lookup-match/candidate
node tools/perf/lookup_match.mjs --bench
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.approach --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-lookup-match/candidate --output build/lookup-match-local.json --sha256 fea6f670d31fc1f1c2e8e67ff56ffae7ec05de7f61ed307ffb1700df8cf636bc --seconds 120 --preset distance
```
