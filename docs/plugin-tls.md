# 双 ESP 启动时的 TLS 与排序成本

**TLS 快路已经命中。** [双插件记录](../reports/tes4-1.0.228-cb6aa2fb/mod-plugins.json)中，两个包都安装但不启用时，`TlsGetValue` 共 935,929 次。按 Alpha、Bravo 的顺序启用后升至 17,421,253 次。差额 16,485,324 次几乎全部可以由原版排序逻辑解释。

## 定位

[有界探针](../tools/perf/plugin_tls.mjs)以 1.0.228 的 a559c930 运行双插件正序夹具，最多执行 1,200 万次 `poll(65536)`。仅在该 Node 进程内统计三个标量入口、TEB 地址复用和线程切换。原始文件和客体状态不受探针写入。[九个观测点](../reports/tes4-1.0.228-cb6aa2fb/plugin-tls.json)中，标量分支的 GetLastError、TlsGetValue、SetLastError 次数始终逐项等于提交计数。从 3,497,050 到 11,497,066 次 poll 之间，TEB 缓存命中增加 8,000,016，未命中保持 35 次，线程切换保持 34 次。

* 0x523FC4 开始统计非空项，0x523FDD 取个数减一，0x52403F 每次遍历结束才递减。实测为一个无环的 2,872 节点链表，首次观察剩余 2,871 轮，末次还有 2,407 轮。
* 0x523FF6 起遍历相邻节点。0x524023 准备两个字符串，0x524025 调用比较器，0x524031 在逆序时交换对象指针。每轮都比较 2,871 对，即使顺序已正确也继续遍历。
* 0x961AAD 和本次调用的下级 0x960E7F 分别进入 0x968038。每次 CRT 查询都会保存 LastError、取 TLS、恢复 LastError，仍需三次宿主提交。因此每种 TLS 调用总增量预计为 2 × 2,871² = 16,485,282 次，与上述实测增量相差 42 次。

## 原始译块直连试验

[独立构建](../tools/perf/plugin_regions.py)只把现有的排序和字符串比较基本块纳入现有热区。使用校验过的原始译文和区内静态后继。所有比较、交换、排序轮数、标志、块预算、调度和 TLS 调用都保留。未改变默认导出与浏览器所用构建。

[配对回放](../tools/perf/plugin_paired.mjs)在同一 Wasm 中交替选择 A 原分派与 B 增补入口。Node v25.6.0、M1 Pro、模拟显示，并有并发工作负载。正序启用两个插件，400 万次 poll 后在第一个匹配的 0x968040 返回点开始，检查上层返回地址为 0x52402A。每个窗口严格对应 10 轮排序，共 172,260 次 poll。每个边界检查剩余轮数恰好减少 10 且返回位置不变。每次测 61 组，每组四窗口，第一组预热。每组分别求 A 和 B 两窗口均值，再取 60 组的中位数，单位 ms。B/A 另按组取比值中位数。

| A 基线 | B 新入口 | 顺序 | A | B | B/A | B 较快 |
|---|---:|---|---:|---:|---:|---:|
| a559c930 | 27 | ABBA | 24.416 | 17.521 | 0.720 | 60/60 |
| a559c930 | 27 | BAAB | 22.846 | 17.115 | 0.752 | 60/60 |
| 6b26739e | 16 | ABBA | 21.401 | 18.612 | 0.862 | 54/60 |
| 6b26739e | 16 | BAAB | 20.992 | 18.415 | 0.874 | 57/60 |

四次均在第 102 或 103 次 Present 到主菜单，验证了 68 条全局记录、插件覆盖及菜单控件。宽索引基线的两次组内节省中位数为 2.925 和 2.629 ms/10 轮，按全部 2,871 轮折算约节省 0.75–0.84 秒。该估计只描述加载期的排序过程。各轮有系统负载波动，未测 Chrome 的实际启动缩短量或步行 FPS。

## 单入口验证

在 6b26739e 上增补 16 个入口得到 cde570fd，Wasm 增加 3,893 字节，384 个对象中仅 driver.cpp 和 regions.cpp 改变。[原版排序差分](../tools/perf/plugin_sort.mjs)在两种配对模块以及独立候选对 6b26739e 上分别运行。6 种链表与 7 档预算交叉，包含空链、逆序、相同字符串、大小写和空指针。每轮实验核对 42 例、189 次字符串比较及 3,484 个停点，逐停点比对 CPU 字节、标志、PC、停点、测试工作区及 LastError，最终核对稳定顺序和调用次数。单入口候选另跑双 ESP 正序，在第 102 次 Present 到达主菜单。检查到 Alpha 新增值 123、Bravo 新增值 456 及覆盖后 HasGrace 为 13。

## 复现

需本地 1.0.228 快照与[插件夹具](../tools/mod_plugin_probe.mjs)。外层循环中的 `source_dir` 分别对应本机现役快照和[宽索引快照](performance.md)。所有新产物放在临时目录。以下缓存可用本地匹配的对象缓存副本预热。

```sh
tmp=$(mktemp -d)
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
node tools/perf/plugin_tls.mjs
for source_dir in generated/post build/fps-wide/source; do
  pair="$tmp/$(basename "$source_dir")"
  .venv/bin/python -m tools.perf.plugin_regions "$source_dir" "$pair" --cache "$tmp/cache"
  node tools/perf/plugin_sort.mjs "$pair"
  for order in ABBA BAAB; do
    node tools/perf/plugin_paired.mjs "$pair" "$order"
  done
done
.venv/bin/python -m tools.perf.plugin_regions build/fps-wide/source "$tmp/final" \
  --standalone --cache "$tmp/cache"
node tools/perf/plugin_sort.mjs "$tmp/final/candidate" build/fps-wide/candidate
node tools/perf/plugin_paired.mjs "$tmp/final/candidate" single
```
