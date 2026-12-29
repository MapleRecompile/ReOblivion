# 合并 0x4d8220 的两个虚调用与缺位检查

[室外采样](outdoor-cpu.md)四段均以 0x4d8200 为最热的区函数。实验只改七项组合构建的内联与外层两个入口。保留原路径、未启用的旧栈分派和默认关闭的试验开关。完整实现见 [C++](../tools/perf/object_chain.inc) 与 [构建脚本](../tools/perf/object_chain.py)。

## 先验证整条路径，再写客体

1. ECX 为对象，要求 +8 的 0x820 位全清。+0x1c 指向的记录类型字节不能是 0x1a、0x23、0x24，本对象 +4 字节不能是 0x32、0x33。
2. 每次重新读取虚表。+0x154 的目标须为 0x41fca0，返回对象 +0x3c 的指针。指针为空、+0x20a 计数为零、+0x204 数组首项为空或首项 +0xc 为零，分别对应深度 0 至 3。
3. 继续到 0x4d8322，+0x164 目标须为 0x4ce760。经 0x4ce791 到 0x41d130，要求键 0x15 缺位，即对象 +0x4e 字节的 0x20 位清零。经 0x4d832c 恢复，末块为 0x4d8356。
4. 总预算为 19 加深度，再分别加两个类型字节大于 0x22 和 0x33 的判断结果。首块已扣。剩余不足、指针越界、源与栈写入区重叠、内存基址变化、观察或脏区跟踪生效、存在故障时回到原块。未命中时没有客体写入。
5. 完整保留返回后栈下方的八个字。从 ESP−32 起依次写入对象、EBX、0x41d137、0x15、0x4d832c、EBP、EDI、对象。EAX 归零、EDX 为 0x20，AF、ZF、PF 置一，CF、OF、SF 清零。EIP 从原栈顶读取，ESP 增加四字节。

## 差分验证

[通用入口](../reports/tes4-1.0.228-cb6aa2fb/object-chain-full-2efa4d6e4038-local.json)覆盖 8,993 个入口，预算 1、2、4、8 分别对照 71,944、24,280、3,904、232 次，共 100,360 次，包含 622 次双方一致的陷阱。另有 88 项路由检查，排除 49 个无界 REP 入口。完整 1 GiB 客体内存最终一致。

[专项对照](../reports/tes4-1.0.228-cb6aa2fb/object-chain-cases-2efa4d6e4038-local.json)逐步比较 CPU、停止原因、写入区、观察状态和计数变化。4,248 步中一半开启试验，1,000 次尝试准确命中预期的 261 次。覆盖预算切分、两侧栈边界、类型与虚表变化、86 次陷阱和 18 次别名访问。由 0x4c553e 进入的 816 次访问中命中 64 次，其中 48 次在同一次 run 中完成，其余在 CALL 后恢复。返回 0x4c5548 后核对两个分支。最后再次比较完整客体内存。

按[组合构建](combined.md)准备本地缓存和未占用输出路径，在仓库根目录执行。

```sh
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/fps-locks/seven-full
.venv/bin/python -B -m tools.perf.object_chain --output build/fps-locks/object
.venv/bin/python -B -m tools.perf.arena_entries | node tools/perf/driver_entries.mjs --object-chain build/fps-locks/seven-full build/fps-locks/object
node tools/perf/object_chain.mjs build/fps-locks/seven-full build/fps-locks/object
.venv/bin/python -B -m unittest tests.test_object_chain
```

## 1080p 同次启动交替开关

[同帧时钟记录](../reports/tes4-1.0.228-cb6aa2fb/object-chain-pair-1920x1080-2efa4d6e4038-local.json)使用短视距、七项组合基础、锁批处理和独立游戏 Worker 时钟。两段各 30 秒，每段排除前 32 帧和末尾不足八帧的部分。A 走原块，B 打开守卫。每组分别计算四帧 A 和四帧 B 的平均值，再统计 A 减 B 的中位数。各段 B 帧平均均为 2,551 次尝试、2,519 次成功。入口计一次，每次成功还要至少 18 块，不能超过本帧开启的 run 调用总预算。

| 顺序 | 组数 | CPU 改善组数 | CPU 组差中位 ms | CPU 均值 A → B ms | 帧耗改善组数 | 帧耗组差中位 ms | 帧耗均值 A → B ms | P99 A → B ms |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| ABBABAAB | 183 | 104 | 0.123 | 19.335 → 19.145 | 100 | 0.075 | 20.118 → 19.822 | 44.4 → 37.4 |
| BAABABBA | 180 | 108 | 0.206 | 19.429 → 19.462 | 101 | 0.150 | 20.233 → 20.340 | 35.7 → 39.0 |

保留实验，暂不接入试玩。第二段平均值和 P99 反向，两段开启后仍分别有 727 / 732 和 684 / 720 帧仅游戏线程 CPU 就超出 16.67 ms。音乐最低缓冲 2,693 ms，调度欠载 0 次。此记录有开关和 Chrome 跟踪开销，独立室外稳定性须另外测量。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.paired_clock --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --mode object-chain --build build/fps-locks/object --output build/object-pair.json
.venv/bin/python -B -m unittest tests.test_locked_pair tests.test_paired_clock
```
