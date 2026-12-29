# 类型名比较来自哪些调用点

[120 秒逐帧记录](../reports/tes4-1.0.228-cb6aa2fb/type-parents-distance-120s-1920x1080-30f619233b8d-local.json)在第 5,084 帧记录到 336,343 次比较。其中 312,808 次来自 `0x4c0d00` 内两个相邻的类型转换，占 93.0%。最多的是尝试把 `TESForm` 转为 `TESFaction`，两遍共 279,096 次，占 83.0%。这一帧耗时 250.7 ms。

| 返回地址 | 调用块 | 目标 | 进入双扫描函数 | 第一遍比较 | 第二遍比较 |
| --- | --- | --- | ---: | ---: | ---: |
| 0x4c0d4d | 0x4c0d37 | TESNPC | 7,220 | 16,856 | 16,856 |
| 0x4c0d63 | 0x4c0d4d | TESFaction | 7,220 | 139,548 | 139,548 |
| 0x483213 | 0x4831ff | 其他调用 | 8,253 | 8,253 | 0 |
| 0x4d372d | 0x4d371b | 其他调用 | 7,705 | 7,705 | 0 |
| 全部调用点 | | | 34,961 | 177,137 | 159,206 |

两个相邻调用都传入 EDI，源类型描述符为 `0xaaf688`，目标依次是 `0xaaf6a0` 和 `0xab19dc`。从本地 1.0.228 Wasm 初始化的客体内存核对了三个描述符偏移 8 处的名称。两次转换的结果被后续分支使用，仍需分别执行。两遍比较数相同也不能证明每次转换都失败，按指针直接匹配不会调用字符串比较。

## 统计方式及限制

[观察器](../tools/perf/type_parents.py)复用[逐行折叠](type-scan.md)控制版。只在 `0x961899` 调用 `0x961610` 和两处比较 CALL 执行后读取返回点。内层保存的返回地址必须为 `0x96189f`，由保存的 EBP 回到外层，读取外层栈帧的返回地址。计数放在独立的 Wasm 全局变量里，避免改动线性内存布局。

[窗口采集](../tools/perf/type_parent_soak.py)仅保留每 30 秒比较次数最多的帧，按映射中 1,764 个直接 CALL 的续点过滤。四个窗口都没有未知续点或槽位溢出。各窗口的峰值分别为 356、220、179、336,343 次，比较总数与原计数器逐窗核对。未保存对象地址、字符串或栈内容。这些数字描述的是同一帧的工作分布，无法直接算出各调用的用时。

[差分检查](../reports/tes4-1.0.228-cb6aa2fb/type-parents-checks-local.json)覆盖 8,482 次针对性检查和原有热区、冷热边界、尖峰及陷阱检查。本次 1080p 短视距运行平均 49.86 FPS，音乐最低提前 2,700 ms，欠载为零，未试听。开启了调用点计数，不能用于评估发布版帧率。

```sh
.venv/bin/python -B -m tools.perf.type_parents --output build/fps-type-parents/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.type_parent_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-type-parents/candidate --output build/type-parents-local.json --sha256 30f619233b8d395f518c8bd5224b794ce51229f9b5c0d4c60cf2751fe16ab348
```
