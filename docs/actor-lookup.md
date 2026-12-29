# 角色更新后的状态表查询

[相邻角色记录](path-handoff.md)在首个密集更新帧中观察到多次返回到 `0x453bf9`。此前没有测量哪些分支实际调用了查表函数，也不能把相邻标记之间的时间全部计入查表。

## 实测结果

[Chrome 159 记录](../reports/tes4-1.0.228-cb6aa2fb/actor-lookup-io3-120s-1920x1080-14b7c4995f6a-local.json)采用七项组合计数版 `14b7c4995f6a` 和 outdoor_io 相同的 1080p 室外存档、短视距、简化光照、后台寻路、锁缓存、三页音频限速和音乐定时恢复。转镜 120 秒，共 6,160 帧，平均 51.32 FPS。音乐欠载 0 次。整轮发起峰值 256 KiB / 100 ms、2 MiB / 秒。

| 帧区间 | AL 为零 | 直接查表 | 命中 | 未命中 | 写回 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 1–1,524 | 27,037 | 27,037 | 27,037 | 0 | 27,037 |
| 1,525–3,130 | 27,525 | 27,525 | 27,525 | 0 | 27,525 |
| 3,131–4,684 | 27,395 | 27,395 | 27,395 | 0 | 27,395 |
| 4,685–6,160 | 28,429 | 28,429 | 28,427 | 2 | 28,429 |
| 合计 | 110,386 | 110,386 | 110,384 | 2 | 110,386 |

转镜阶段 AL 非零、条件查表和其他调用方的次数均为零。两个未命中均发生在第 5,317 帧。进入转镜前已有 1,829 次直接路径未命中和 8,031 次其他调用，任何合并都必须保留这些分支。

**第 5,293 帧同时是查表与锁计数最高的帧**，约在转镜第 102.95 秒结束。耗时 131.9 ms，显式等待 0，主动让出 0.2 ms，锁操作 53,324 次。1,919 次查表全部命中并写回。其余帧最多 76 次，全程中位数 17 次。若期望仅在这个峰值帧省下 1 ms，每次需净省约 521 ns。计数没有测独占耗时，也未确认虚调用目标，无法据此预测实际收益。

## 计数位置

[私有构建](../tools/perf/actor_lookup.py)在带符号的[七项组合引擎](outdoor-cpu.md)上只改动驱动对象。12 个 Wasm 全局计数器在游戏 Worker 完成每个 Present 后读取一次。各帧差分保存在 `reload.soak[].actorRows`，按顺序与 `frameRows`、`locks` 对齐。每个检查点的 `actorCounts` 含转镜前的累计值。日志不保存客体栈、对象指针或键。

| 字段 | 原版 1.0.228 的语义 |
| --- | --- |
| zero、nonzero | `0x453bf9` 判断 AL。零走 `0x453c1f`，非零还需检查 `[ESI+0x18]` 的位 3 与 `[ESI+4]` 才可能查表 |
| direct、conditional | `0x452f10` 入口，栈顶返回地址分别为 `0x453c2c`、`0x453c1a`。以传入对象偏移 12 的整数字段为键 |
| hit、miss | `0x452f29` 检查查表返回的 AL。命中时 `0x6e0f9e` 路径已保存结果并设置 AL 为 1，未命中时 `0x6e0f96` 路径清零 AL。未命中随后尝试分配与插入 |
| write | 结果的偏移 4 字段为零时，`0x452f6f` 合并掩码并在 `0x452f77` 写入首字。只计实际完成写入，不区分写入值是否改变。命中和插入后均可能写入 |
| other、otherHit、otherMiss、otherWrite | 不属于上述两个返回地址的调用，单独统计 |
| badStack | 栈地址超出可读范围，非零时拒绝记录 |

`0x6e0f60` 的两条退出路径都会弹出两个参数。回到 `0x452f29` 后，原函数仍保存三个寄存器，因此直到掩码写回，调用方返回地址均从 `[ESP+12]` 读取。每处独立计数，允许不同线程交错及相邻事件跨帧。两个调用点也可由其他游戏逻辑触发，无法仅凭返回地址断言它们源自某个角色或某次寻路。

## 复核

[真实 Wasm 差分](../tools/perf/actor_lookup.mjs)对照 24 组译块序列，核对返回状态、最后执行块、完整 CPU 字节、局部栈和掩码。包含 AL 高位保留、零值与非零分支、条件不满足时跳过查表、真实查表命中与未命中返回块、阻止写回和其他调用方。两种构建都使用相同的未修改分片。下列命令需要本地原版镜像、构建缓存和已有室外存档，输出路径须未使用。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.compose_cold --combined-transform --output build/actor-lookup-base
.venv/bin/python -B -m tools.perf.actor_lookup --build build/actor-lookup-trial
node tools/perf/actor_lookup.mjs build/actor-lookup-base build/actor-lookup-trial
.venv/bin/python -B -m tools.perf.actor_lookup --build build/actor-lookup-trial \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b \
  --output build/actor-lookup.json
.venv/bin/python -B -m unittest tests.test_actor_lookup
```
