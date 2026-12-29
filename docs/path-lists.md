# 室外调度和锁内链表遍历

## 常规调度

在[先前的室外冷入口记录](../reports/tes4-1.0.228-cb6aa2fb/outdoor-cold-120s-1920x1080-76eefdad55d6-local.json)里，前 90 秒有三个线程，完成约 1.46 亿逻辑步，切换计数没有增加。两个休眠任务仍须在时间片边界检查唤醒条件。

- [线程表](../web/host/threads.mjs)保留按 ID 查询的 Map，另外用最多为客体槽位数的数组按创建顺序检查存活任务。回收中间槽后新任务排在最后。挂起、超时、优先级与每轮最多执行的逻辑步数不变。
- [信号量](../web/host/semaphore.mjs)等待建立时按句柄查找记录。[调度器](../web/host/scheduler.mjs)随后只查询它的实时计数。直到客体重新执行等待调用时才扣减。重试恰逢超时，仍按原次序判断。关闭后旧查询返回假。其他等待继续走原就绪判断。
- [扫描短测](../tools/perf/wait_scan.mjs)每组在 32 步边界重复 20 万次，预热五组后取十六组，两版本正反交换，两种加载顺序各两进程。与 `48aaf8e2` 相比，两个阻塞任务时每次扫描节省约 10–11 ns，三个时约 20 ns。短测结束时释放最后一个信号量，核对实际切换。真实 Wasm 另有 218 次新旧状态比对，含十次切换。这个量级无法独自解决整帧瓶颈。

## 额外数据查询

[先前长帧定位](path-phases.md)在两个提交间隔中发现 13,505 次过滤加锁和 13,083 次计数加锁。[实验辅助模块](../tools/perf/path_lists.inc)只处理从进入临界区返回到 `0x41e5d2`、`0x41cb73` 的情况，要求调度器已经授予至少两步。保持每个节点的读取顺序、跳表、标志位、返回栈、锁镜像及进入和离开两次计数。遇到观察器、无效范围、预算不足或超过 64 个节点时，回到原执行器。

[差分测试](../tests/perf/path_lists.test.mjs)用同一精简引擎检查 54 种情形，包括空表、循环、边界地址、递归锁、预算边界、两张跳表及之后的第三次调用。启用候选仅影响私有测试构建，试玩器仍用原锁辅助模块。

## 两次 120 秒转镜

两轮均为本机 Chrome、1920×1080、短视距、简化光照、后台寻路、异步音乐、三页限速读取和后台内存采样。使用同一闸门存档和主 Wasm，资源按原始页读取。五个位置检查点最大水平差 0.777 个游戏单位以内，朝向逐一相同。

| 运行 | 帧间隔数 | 平均 FPS | 最差十秒 FPS | P99 ms | 最慢 1% FPS | 锁命中最多的一帧 ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| [原调度与原锁缓存](../reports/tes4-1.0.228-cb6aa2fb/outdoor-cold-async-rss-io3-120s-1920x1080-76eefdad55d6-local.json) | 5,902 | 49.17 | 40.0 | 48.40 | 10.22 | 147.301 |
| [新调度与链表实验](../reports/tes4-1.0.228-cb6aa2fb/path-lists-async-rss-io3-120s-1920x1080-76eefdad55d6-local.json) | 6,479 | 53.98 | 49.3 | 31.50 | 12.03 | 146.101 |

第二轮只有 7 帧命中合并路径。共 12,796 次计数、13,268 次过滤、读取 30,721 个节点。其中 26,023 次查询集中在第 5,547 帧，该帧共命中 115,604 次锁操作，显式等待为零。首轮对应峰值有 95,250 次锁操作。两轮的宿主、系统负载、逐帧工作量和音效需求都有差别，均速相差 4.81 FPS 无法归因于合并。**保持实验开关，暂不加入试玩器。**

第二轮音乐最低提前量 2,699 ms、欠载 0，未试听。转镜请求 14,087,064 B，100 ms 和 1 秒请求峰值为 256 KiB 和 2 MiB。仍有 21 帧超过 100 ms。第 6,196 帧 337.2 ms，有七页音效到达，等待 314.2 ms。第 5,510 帧 242.801 ms，音乐读取期间主动让出 224 ms。第 3,214 帧 211.301 ms，没有新页和显式等待，主动让出 0.2 ms。

按每帧超过 1/60 秒的时间累计，不用更快的帧抵消。第二轮共超时 12,458.8 ms，其中等待与让出覆盖 3,882.5 ms。剩余的 8,576.3 ms 中，**7,935.1 ms 来自不超过 50 ms 的帧**，641.1 ms 来自更慢帧。即便扣掉所有显式等待和主动让出，平均还差 1.25 ms。后续优先测量大量帧共同执行的游戏代码与分派，同时区分音乐定时器迟到、普通任务排队和音效页等待。

## 同实例两步短测

[Node 工具](../tools/perf/path_lists.mjs)在同一个 Wasm 实例上切换合并开关。两条路径都从原函数入口开始，每轮执行 50,000 次，每次恰好两个调度步。断言锁计数、镜像深度和合并次数。合成链表中的节点均为类型 18，过滤走完整链。交替顺序，去掉前三组，取余下十一组的单次 CPU 耗时差中位数。下表单位为纳秒，正值表示合并少用的时间。

| 节点数 | 0 | 1 | 4 | 16 | 64 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 计数 | 16.62 | 19.32 | 23.40 | 51.46 | 151.50 |
| 过滤 | 22.40 | 26.22 | 81.70 | 298.28 | 1,152.38 |

实际峰值平均每次查询只看了约 1.18 个节点。短测中长链的优势不适合直接外推到整帧。

## 复测

先按[后台采样复测](thread-tail.md#限速路线复测后台采样)生成精简构建。运行脚本不会部署服务。可加 `--baseline` 在同一实验辅助模块上关闭合并，另选输出文件。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.path_lists --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --io3 --build build/fps-rss-check/candidate --output build/path-lists-trial.json
.venv/bin/python -B -m tools.perf.path_lists --micro --build build/fps-rss-check/candidate
.venv/bin/python -B -m tools.perf.path_lists --replay reports/tes4-1.0.228-cb6aa2fb/path-lists-async-rss-io3-120s-1920x1080-76eefdad55d6-local.json
REOBLIVION_SCALAR_BUILD=build/fps-rss-check/candidate .venv/bin/python -B -m unittest tests.test_path_lists
node --test tests/host/{scheduler,threads,semaphore}.test.mjs
```
