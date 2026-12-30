# 室外对象查询与链表合并版

## 本机试玩

沿用[链表版](list-miss.md)的私有构建依赖和 1.0.228 输入镜像。下面的命令会临时构建完整引擎，生成精简版，启动本地试玩器，退出后清理本次构建。去掉 `--object-chain` 可切回链表版。若要复用构建，`--build` 必须指向与所选模式一致的完整引擎目录。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.play_compact --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --list-miss --object-chain --budget balanced-audio
```

## 执行条件和回退

1. [构建器](../tools/perf/object_list.py)先调用原链表生成器，核对七项驱动摘要，保留原有的末尾链接对象。接着只在 0x4d8220 的内联入口和外层调度入口插入[对象查询](../tools/perf/object_chain.inc)。使用与[开关实验](object-chain.md)相同的判断，不导出计数器。
2. 每次检查当前虚表的两个槽、对象标志与类型、位图查找结果、访存范围和栈别名。监视、脏区记录、故障、预算不足或对象状态不匹配时，执行原译块。查询结果不跨对象或帧保存。通过全部检查后才写入栈、寄存器、标志、下一指令和剩余块预算。
3. 精简版仍须识别 12,185 个写监视合并位置。启动器同时验证驱动、链表前缀、父构建、处理模式和精简摘要，拒绝混用两个版本的对象。
4. 相对链表精简版，[专项差分](../reports/tes4-1.0.228-cb6aa2fb/object-list-cases-f7d07887f563-local.json)完成 2,124 组检查，包括 43 次陷阱、9 组地址重叠和调用方切入。261 组符合快路径前提，发布构建没有实测命中计数。[通用差分](../reports/tes4-1.0.228-cb6aa2fb/object-list-entries-f7d07887f563-local.json)完成 100,360 组入口、88 组路由和 2,968 组写入检查。两项测试均核对最终 1 GiB 客体内存，通用测试沿用原有的 49 个无界入口排除项。

## 升级带宽

从上一版精简引擎 `7059923b76d0` 升级到 `f7d07887f563` 时，驱动在文件开头增加了 1,655 B。逐字节检查发现，从旧文件偏移 1 MiB 到结尾的内容与新文件偏移 1 MiB + 1,655 B 到结尾完全相同。原来的两级分块在后部才找到相同内容，前面的大量分块整体错位。

[分块修正](../tools/perf/reference_build.mjs)只用于这对已锁定的完整与精简摘要，验证原先的 115 块布局，把第 108 块中的 1,655 B 长度移到第一个 MiB 之后单独成块。引擎字节顺序、客户端解码和摘要检查均不变。客户端不需要旧版完整引擎。后续构建需重新测量布局。

| 本机引擎下载 | 首次请求 | 完整缓存 | 从链表版升级 | 复用块 |
|---|---:|---:|---:|---:|
| [原分块](../reports/tes4-1.0.228-cb6aa2fb/object-list-stream-f7d07887f563-local.json) | 16,253,050 B | 18,306 B | 13,279,554 B | 7 / 115 |
| [修正分块](../reports/tes4-1.0.228-cb6aa2fb/object-list-shifted-f7d07887f563-local.json) | 16,252,483 B | 18,453 B | 146,386 B | 114 / 116 |

修正后升级发起两个数据范围请求，最大 127,246 B。表内含目录，不含解码器与游戏资产。另在本地试玩器用 `balanced-audio` 检查冷、热启动。冷启动取引擎和三页资产共 16,449,091 B，热启动没有数据范围请求。

## 复现

在仓库根目录使用空闲输出路径。下列命令依次生成父构建和精简构建，执行两种差分，最后用实际分块加载器验证缓存。原分块数据对应提交 `91bd4de8`。

```sh
.venv/bin/python -B -m tools.perf.list_miss --output build/units-probe/inlined
.venv/bin/python -B -m tools.perf.store_release --list-miss --build build/units-probe/inlined --output build/units-probe/inlined-lean
.venv/bin/python -B -m tools.perf.object_list --output build/units-probe/objects
.venv/bin/python -B -m tools.perf.store_release --list-miss --object-chain --build build/units-probe/objects --output build/units-probe/objects-lean
node tools/perf/object_chain.mjs build/units-probe/inlined-lean build/units-probe/objects-lean --release
node tools/perf/store_pair_check.mjs build/units-probe/inlined-lean build/units-probe/objects-lean --object-chain
node tools/perf/engine_reuse.mjs build/units-probe/inlined-lean build/units-probe/objects-lean --stream --anchor build/fps-stack-single/candidate --parent build/units-probe/objects --previous-parent build/units-probe/inlined
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -B -m tools.perf.check_compact_sidecar --build build/units-probe/objects --lock-cache --merge-passes --async-music --music-timer --short-distance --reduced-lighting --background-pathing --combined-transform --lean-engine --store-pair --list-miss --object-chain --check-stream
```
