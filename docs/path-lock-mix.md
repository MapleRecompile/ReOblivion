# 后台寻路峰值帧的锁分布

[链表合并实验](path-lists.md)记录了命中合并的过滤与计数次数，预算不足、观察器等情况会使原调用绕过合并。[查找来源记录](lookup-parents.md)来自另一轮运行。[独立探针](../tools/perf/path_lock_mix.py)在同一帧统计四处成功进入锁缓存的次数，便于先核对后台寻路时值得合并的路径。它不启动链表合并，不改变游戏或试玩器。每次额外数据锁成功进入时增加计数，只有查找才额外读取表头，最多读首项。计数在私有 Wasm 全局变量内完成，每帧取一次差分。没有逐次 JS 回调、指针日志或整链扫描。

## 运行

按[三页并发实验](audio-window.md)准备原版镜像、室外检查点和精简 cold 引擎。设置 CHROME 和 SEED_SHA，后者是生成检查点的引擎摘要。默认后台寻路、简化灯光、短视距、异步音乐和读页后恢复。三页并发与定时恢复分别由两个参数开启。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
export REOBLIVION_SCALAR_BUILD=build/fps-source/cold
.venv/bin/python -B -m unittest tests.test_path_lock_mix
.venv/bin/python -B -m tools.perf.path_lock_mix \
  --chrome "$CHROME" --from-wasm "$SEED_SHA" --build "$REOBLIVION_SCALAR_BUILD" \
  --io3 --music-timer --output build/path-mix.json
.venv/bin/python -B -m tools.perf.path_lock_mix --replay build/path-mix.json
```

## 读数

`lockMix.near102s` 和 `near102sSlowest` 分别为 95–110 秒内锁命中最多和耗时最长的帧。按逐帧微秒累加得到结束时刻，存在取整误差。`mostLocks`、`mostLookup` 覆盖整轮。并列取最早一帧。各窗口的 `mixRows` 顺序与 `frameRows` 一致，列名见 `lockMix.fields`。报告另给出整轮增量 totals，排除计时前活动。

| 读数 | 含义 |
| --- | --- |
| locks | 成功进入 enters 与释放 leaves 合计 |
| extra | 进入 0xad5b00 的次数，其他锁进入次数见 otherLocks |
| filter / count / site41e513 | 进入后分别返回 0x41e5d2、0x41cb73、0x41e513 |
| lookup | 进入后返回 0x41cd8e，其余尚未分类的额外数据锁进入次数见 otherExtra |
| empty / firstMatch / firstMismatch / unknown | 查找中空链、首项标签匹配、不匹配、地址越界无法判断的次数，合计等于 lookup |

查找取锁镜像发布后的 EBX+4 处链头，将首节点偏移 4 的字节与恢复时 ESP+20 的字节比较。首项匹配只说明当时标签相等，后续预算、切换和写入都可能改变执行路径。首项不匹配仍可能在后面命中。统计不含 JS 回退。ms、waitMs、yieldMs 为墙钟帧耗、显式等待与让出，不能直接用命中占比估算线程 CPU。探针有额外开销，正式帧率须另测。

短测使用精简引擎的导入与锁缓存，覆盖锁镜像写回覆盖键、末端栈、无效对象和其他锁。报告测试在历史数据的内存副本中填入合成行，仅验证格式和拒绝条件，不代表实测分布。
