# 临界区地址查询与宿主导入

[120 秒室外记录](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-120-d9d2d7b2943e-wakes-pages-spikes-poll-local.json)第 3,102 帧耗时 306.3 ms，包含 295,751 次导入，进入与退出临界区各 111,254 次。65,929 次进入后返回 `0x41cd8e`。该查找函数在 `0x41cd89` 对地址 `0xad5b00` 加锁，随后还要[遍历客体链表](x87-pair-store.md#独立版室外复测)。当帧没有异步等待。这里只测量同步导入，不能把整个长帧归因于锁或宿主。

## 保留记录与等待协议

[临界区宿主](../web/host/critical.mjs)用地址选择 509 个槽之一。选择质数是为了分散按 24 字节相邻和间距为整页的记录。每个槽只保存原始记录的引用。进入、退出和非阻塞尝试先检查线程、对齐和范围，再比较完整地址。碰撞时查原始 Map，删除成功时仅清除仍指向该记录的槽。调度器的可用性查询继续使用同一份原始记录。

每次成功操作仍同步写入 24 字节，包括自旋计数、持有线程和递归深度。没有缓存返回值、跳过导入或合并加锁与释放。竞争时保留调用帧和原持有者，调度器仍按逐次成功调用计数。支持固定标量绑定和动态服务查找。[回归测试](../tests/host/critical.test.mjs)覆盖地址冲突、删除与重新初始化、非对齐底层视图、跨线程等待与重试、错误所有者和调用栈与临界区重叠。

## 测量方法

使用 [scalar_turns.mjs](../tools/perf/scalar_turns.mjs) 的 `--locks` 选项，复用现有 `d9d2d7b2943e` Wasm。两边各有自己的运行时、栈、线程和计数器，激活主线程并保留一个挂起线程。每次通过原版导入桩进入 `rt.poll`，检查 EAX、ESP、EIP、完成事件和线程切换。每组结束再检查所有锁回到释放状态、完成次数、引用计数和 LastError。

- repeat 连续使用 `0xad5b00`。
- rotate 顺序取 160 个锁，逐个取得后释放。nested 取得 160 个锁后逆序释放。
- pages 的 160 个锁相隔一页，collision 的间距为 509 × 4 字节，刻意使每个地址指向同一槽，两组均逆序释放。
- peak 每 480 次调用含 216 次进入、216 次退出、20 次线程号查询和 14 对引用增减。128 次进入使用同一个查找锁，占 59.26%，近似实测的 59.3%。其余地址与顺序为合成值，不含长帧的其他导入和客体指令。
- steady 和 first 取[步行记录](../reports/tes4-1.0.228-cb6aa2fb/walk-import-runs.json)八种同步调用的占比，具体顺序见[标量导入对照](scalar-imports.md)。

复现时运行以下命令。旧宿主除临界区实现外与当前工作树相同。测试后可清理 `mktemp` 创建的目录。

```sh
base=$(mktemp -d)
mkdir -p "$base/third_party/RecompCore"
cp -R web "$base/"
cp -R third_party/RecompCore/web "$base/third_party/RecompCore/"
git show 1e2b11f:web/host/critical.mjs > "$base/web/host/critical.mjs"
for i in 1 2 3 4; do
  node tools/perf/scalar_turns.mjs "$base" . build/fps-pair-store-single/candidate --walk-mix --locks
  node tools/perf/scalar_turns.mjs "$base" . build/fps-pair-store-single/candidate --walk-mix --locks --reverse
done
node --test tests/host/{critical,modules,scheduler,threads,locals}.test.mjs
```

## 结果与边界

Node v25.6.0，八个新进程，初始化顺序和 ABBA / BAAB 计时次序各半。每个字母含 48,000 次实际导入。每项先预热两组，再取七组中位数。纳秒列为每个版本各自的线程 CPU 时间，变化率先在每组内计算，再取进程内及进程间中位数。初始化、编译和每组结束后的统计校验均排除在外，计时中包含布置 ESP、EIP 和检查返回值。启用 `--locks` 时双方均预先初始化 481 个记录，包含原基准中的一个锁。这是受控负载，实际活跃锁集合和缓存命中率尚未测量。

| 负载 | 旧 ns/次 | 新 ns/次 | CPU 变化 | 墙钟变化 | CPU 改善进程 |
|---|---:|---:|---:|---:|---:|
| steady | 47.219 | 45.443 | −5.29% | −5.52% | 8/8 |
| first | 43.625 | 41.557 | −4.96% | −5.02% | 8/8 |
| repeat | 46.745 | 40.932 | −11.30% | −11.32% | 8/8 |
| rotate | 52.766 | 40.667 | −23.14% | −23.19% | 8/8 |
| nested | 58.938 | 40.495 | −31.27% | −31.32% | 8/8 |
| pages | 56.755 | 40.792 | −27.83% | −27.84% | 8/8 |
| peak | 49.167 | 41.146 | −16.25% | −16.27% | 8/8 |
| collision | 47.802 | 50.042 | +4.64% | +4.68% | 0/8 |
| 引用增减对照 | 37.891 | 37.823 | +0.06% | −0.02% | 4/8 |
| TLS 对照 | 37.979 | 37.870 | −0.19% | −0.16% | 6/8 |

全部地址冲突时几乎每次都要在查槽后继续访问 Map，这组稳定变慢约 2.24 ns/次。按 43 个间隔内 2,012,446 次稳态调用和两列纳秒差粗算，约省 0.083 ms/间隔。若长帧中 222,508 次临界区进出及相邻的线程号与引用计数查询具有 peak 的构成，粗估约省 2 ms。两者均未测量 Chrome 整帧，无法据此推算 FPS。

30 项定向测试通过。此次只改动临界区查找和相应测试工具，`startupHost` 的签名、栈、调用线程、返回地址及事件分派检查继续走同一条路径。
