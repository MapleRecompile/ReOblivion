# 类型转换失败时只读一次继承表

[调用点记录](type-parents.md)显示，两个转换占尖峰帧比较次数的 93%。[上一轮](type-scan.md)只合并单行的字符串比较。这次沿用原始函数序言，在 `0x96162c` 验证表中没有目标。原函数会按相同顺序扫描两遍，第一次查源类型关系，第二次检查访问属性。两次查找都会先比较目标类型。只有逐行排除了指针命中和名称相等，才能合并两个循环。

[实现](../tools/perf/type_miss.py)检查帧指针、栈顶、表起点、偏移和初始索引。最多处理 256 行，每次最多比较 256 字节。拒绝所有与临时栈区重叠的读取，遇到内存边界、监视、方向反转、故障或执行预算不足则从原入口继续。仅在全部验证完毕后恢复最后一轮的压栈残留、索引、寄存器、标志和上一块地址，交回原来的 `0x9616fb`。没有跨调用缓存，不依赖类型或对象地址保持不变。

## 真实 Wasm 差分

[原始结果](../reports/tes4-1.0.228-cb6aa2fb/type-miss-checks-local.json)中，[专项工具](../tools/perf/type_miss.mjs)完成 4,350 个用例、8,472 次检查，包括 15 次陷阱。另验证了 100,360 次热入口、18,681 次冷热边界、214 条分支和 128 次陷阱相关检查。热入口测试排除 49 个无界重复入口。表内数值是 12 轮 Node 测量的单次调用线程 CPU 时间中位数。

| 行数 | 首个差异偏移 | 块数 | 冷入口版 ns | 合并版 ns |
| ---: | ---: | ---: | ---: | ---: |
| 1 | 0 | 16 | 221.3 | 144.6 |
| 8 | 3 | 210 | 1043.0 | 86.4 |
| 8 | 12 | 498 | 1708.0 | 116.0 |
| 32 | 0 | 450 | 2055.7 | 206.1 |

## 120 秒独立计时

[控制版逐帧数据](../reports/tes4-1.0.228-cb6aa2fb/type-miss-distance-120s-1920x1080-c20a7dfeeec7-local.json)使用 1080p 短视距和固定步行节奏，通过与[参考运行](../reports/tes4-1.0.228-cb6aa2fb/resident-distance-120s-1920x1080-76eefdad55d6-local.json)的镜头核对。每个命中表示整张表无匹配，第三个计数器累加两遍按原本顺序应做的比较数，实际仍需一遍读取。

- 整段合并 15,939 次，回退 52,641 次，覆盖 578,866 次原始比较。每个窗口中位数分别为 3、1、1、1 次合并。
- 第 4,915 帧合并 7,749 次，回退 28,370 次，覆盖 324,340 次原比较，即少遍历 162,170 行。该帧仍用时 289.6 ms，显式等待为零，主动让出 0.4 ms，无资源页送达。调用点和双扫合并测量来自不同运行，不能把这一帧的覆盖数除以另一次运行的比较总数。
- 共 5,752 帧，平均 47.92 FPS，P95 为 26.2 ms，P99 为 38.3 ms。超过 100 ms 的六帧中，有一帧等待 147 ms 并收到 448 KiB 音效页，另一帧主动让出 92.6 ms 并收到 192 KiB 音乐页。扣除已测等待和让出后仍有四帧超过 100 ms。整段接收 15,324,599 字节。音乐提前量最低 2,700 ms，欠载为零，未试听。
- 这是带控制计数器的独立运行，未证明整体提速。保留实验，普通帧继续检查渲染状态。

```sh
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate
.venv/bin/python -B -m tools.perf.type_miss --control --output build/fps-type-miss/candidate
node tools/perf/type_miss.mjs --bench
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.type_scan_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-type-miss/candidate --output build/type-miss-local.json --sha256 c20a7dfeeec7b1b7832aaa575f30f29358a9874d0c6b9b01ef93d7863d83327c --double
```
