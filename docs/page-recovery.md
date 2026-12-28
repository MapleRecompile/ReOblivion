# 空闲后的按需页调度

**试验档 `balanced-recovery` 保持相同的请求范围。** 在同一条室外需求序列的本地回放中，累计前台读取等待平均从 822.44 ms 降到 677.71 ms，最长单个间隔中的读取等待约从 235 ms 降到 191 ms。1 秒峰值从 1.375 增至 1.5 MiB。[本机试玩](http://127.0.0.1:8939/#balanced-recovery-io3)使用独立读取 Worker 和三页窗口。更改地址末尾的选项后刷新页面，将鼠标停在状态栏可查看“平衡档 · 空闲后加速”。用 [#balanced-io3](http://127.0.0.1:8939/#balanced-io3) 切回原平衡档。默认配置不变。

## 长帧与实际请求

[原 Chrome 90 秒记录](walk-chrome.md)有 24 个间隔超过 100 ms，最长 470.2 ms，等待累计 3.94 秒。转向期间共接收 10,482,584 字节，按 192 kb/s 估算音乐消耗约 2.16 MB。常规音乐补包在后台读取，首次 RenderFile 和重新定位等操作仍会等待。既有报告没有把单个长帧与文件名关联，无法仅凭总量认定某帧的原因。

[有界记录工具](../tools/perf/exterior_resources.mjs)在 Node 回放 6b26739e，从同一闸门检查点出门并步行 44 个 Present 间隔。记录整个过程的 9,690 次逻辑读取，按请求次序重建 2,048 页 LRU。步行中有 104 次 Sounds.bsa 读取、16 次 MP3 读取和两次 Misc.bsa 读取。其中未命中 31 页音效和 16 页音乐，无其他新增页。Node 的游戏时钟和补包频率与浏览器不同，尤其不能用这 16 个包推断真实音乐码率。

零起算的第 16 个间隔有三个相邻音效读取，分别带来 3、2、2 个新页。第 33 个间隔的四次相邻读取分别带来 3、2、2、1 个新页。两者均来自客体 0x96F542 调用点。平衡档每个满页后间隔 31.25 ms，仅从第一至最后一页获准发起就至少需要 187.5 和 218.75 ms。即使一组可并行读取三页，这些相邻 ReadFile 仍各自等待。

## 策略与上限

[限速器](../web/r2/pacing.mjs)保留现有令牌桶、音频优先级、并发数、排队取消、重试及预取限制。试验档只接受 2 MiB/s 的初始速率，运行中降速仍受原有计费间隔约束。单次请求上限为 64 KiB，尾页也按一个发起时隙计算。通过 `createPacer`、`pacedReader` 或 `workerAssets` 的 profile 传入 `balanced-recovery`，无需改动客体。

* 间隔至少 93.75 ms，或者间隔至少 62.5 ms 且过去 250 ms 发起不足四页时，下一次真实需求启动短序列。快速阶段最多十个间隔，每个至少 25 ms，仅适用于真实需求。预取不会启动快速阶段。随后二十个间隔每个至少 34.375 ms，再恢复 31.25 ms。持续负载可能在后半段比默认档稍慢。
* 保留最近 32 次发起时间。新请求不得早于倒数第 4 次加 100 ms 和倒数第 32 次加 1 秒。按左开右闭滑窗，每 100 ms 至多 4 页、每秒 32 页，因而连续 5 秒和 30 秒分别至多 160 和 960 页。对应 256 KiB、2 MiB、10 MiB、60 MiB。取消和重试不返还时隙。只约束发起，网络抖动仍可使响应集中到达。
* 不跨 ReadFile 范围提前取数据，不新增网络请求，不改变音乐读取阈值或静音策略。

## 对照与音频检查

[本地镜像回放](../tools/perf/page_transfers.mjs)在 Node v25.6.0 使用实际 assets、三页窗口、pacedReader、传输调度和定时器。每次重建缓存，只保留本段会命中的 20 个旧页。冷页经固定 5 ms 延迟和本地镜像读取返回。按原间隔顺序发起读取，普通请求等待完成，音乐提交后继续，间隔末按采集的间隔长度暂停。四轮核对实际 URL 集、返回内容摘要、零取消及零剩余在途，每轮均为 47 页、3,080,192 字节。此处时间限于前台文件调用，未运行浏览器、游戏译码或远端 HTTP。

| 次序 | 档位 | 累计等待 ms | 7 页等待 ms | 8 页等待 ms | 音乐读取最长 ms | 1 秒峰值 MiB |
|---|---|---:|---:|---:|---:|---:|
| A | balanced | 819.084 | 202.418 | 235.094 | 58.502 | 1.375 |
| B | balanced-recovery | 682.928 | 165.708 | 190.826 | 27.505 | 1.500 |
| B | balanced-recovery | 672.496 | 163.518 | 190.370 | 26.993 | 1.500 |
| A | balanced | 825.796 | 204.635 | 235.028 | 33.450 | 1.375 |

四次 100 ms 峰值均为 256 KiB。该组 1 秒发起和到达峰值相同。[汇总和原始间隔](../reports/tes4-1.0.228-cb6aa2fb/page-recovery.json)中 peaks 依次为 100 ms、1 秒、5 秒，transfers 中每对为发起与到达。没有提交原始文件范围、游戏内容和存档。

[虚拟时钟](../tools/perf/page_recovery.mjs)对比相同 47 页的请求顺序，忽略消息传递和解码。表中音乐列另用 192 kb/s 周期代替采集中的 MP3 请求，均匀扫描 128 个起始相位，取最长音乐页服务时间。共 512 种条件，没有一种增加累计音效等待。各值单位为 ms，斜杠两侧分别为原档和试验档。

| 固定响应时间 | 累计等待 | 最长间隔内等待 | 周期音乐最慢页 |
|---:|---:|---:|---:|
| 5 | 768.75 / 625 | 223.75 / 180 | 94.679 / 78.512 |
| 40 | 1171.25 / 1065 | 285 / 260 | 131.190 / 105.492 |
| 80 | 1811.25 / 1705 | 445 / 420 | 168.523 / 144.512 |
| 150 | 2931.25 / 2825 | 725 / 700 | 239.345 / 223.773 |

[音乐调度回归](../tests/host/music.test.mjs)使用真实 musicOutput 和模拟解码器、音频时钟。每次补包均额外计入历史 Chrome 最慢帧 470.2 ms 及对应档位最慢音乐页延迟，两个档位连续超过 90 秒均无调度欠载。这只是调度余量检查，未测真实 WebCodecs 延迟。

## 复现

```sh
tmp=$(mktemp -d)
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
NODE_OPTIONS=--import=./tools/perf/exterior_resources.mjs \
  REOBLIVION_RESOURCE_EVENTS="$tmp/reads.json" \
  .venv/bin/python -m tools.perf.walk_blocks --time-build build/fps-wide/candidate \
    --from-wasm "$key" --output "$tmp/walk.json"
node tools/perf/page_recovery.mjs "$tmp/reads.json" "$tmp/walk.json"
node tools/perf/page_transfers.mjs "$tmp/reads.json" "$tmp/walk.json"
node --test --test-concurrency=1 tests/r2/*.mjs tests/host/{play_assets,play_pacing,media_graph,music}.test.mjs
```

不同回放中原版选中的音效与运动距离可能变化。仅比较同一份输入事件的结果。缺少本地游戏镜像时，`node --test tests/r2/page_recovery.mjs` 可用已保存的匿名序列重算虚拟时钟对照。

## Chrome 重启和室外实测

[原始记录](../reports/tes4-1.0.228-cb6aa2fb/exterior-chrome-soak-90-6b26739e6a78-balanced-recovery-io3-local.json)使用 6b26739e、640×480 WebGPU、独立读取 Worker、三页窗口和空闲后加速。临时浏览器配置使用本机原始镜像，禁用 HTTP 缓存，重启间保留 IndexedDB。两个进程的取页 Worker 均无错误、取消和未完成请求。第一次走出下水道写入 735,084 字节自动档。重启后由该档回到室外，第二次行走后继续测试 90 秒。两轮 Web Audio 静音运行，音乐调度欠载均为 0。没有核验扬声器听感。

| 行走阶段 | 44 间隔总时长 ms | 显式等待 ms | 行走取页量 KiB | 全程 1 秒发起峰值 MiB | 全程 1 秒到达峰值 MiB |
|---|---:|---:|---:|---:|---:|
| 出门 | 2,914 | 572 | 1,664 | 1.875 | 1.9375 |
| 重启 | 2,100 | 49 | 256 | 1.9375 | 1.9375 |

| 转向阶段 | 间隔数 | 平均 FPS | 最差 10 秒 FPS | P99 ms | 最长 ms | 超过 100 ms |
|---|---:|---:|---:|---:|---:|---:|
| 0–30 秒 | 627 | 20.87 | 19.6 | 189.8 | 343.2 | 17 |
| 30–60 秒 | 656 | 21.84 | 20.8 | 113.3 | 220.8 | 8 |
| 60–90 秒 | 678 | 22.62 | 22.0 | 98.9 | 334.4 | 6 |

90.0468 秒内 1,961 个间隔，平均 21.78 FPS，全部超过 33.3 ms。转向期间收到 11,571,660 字节，显式等待 3,632.4 ms。即使扣除这些等待也只有约 22.69 FPS。此前[平衡档](walk-chrome.md)同长度测试为 23.02 FPS，取页量、随机音效与并行任务负载不同，两轮不能证明启用新档位后整帧变快。页面静态文件和引擎下载不计入游戏资源请求峰值。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.accept_exterior --recovery-io3 --soak-seconds 90 \
  --dispatch build/fps-wide/candidate --report \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
```

[独立试玩页启动检查](../reports/tes4-1.0.228-cb6aa2fb/mod-manager-balanced-recovery-io3-local.json)使用 a559c930 和临时 Chrome 配置。测试从管理器选择 Sample.esp，确认改动文件会被阻止，恢复目录后启动游戏，检查独立存档配置、首帧和取页状态栏。此项不计帧率。

```sh
.venv/bin/python -m tools.accept_mod_play --pace balanced-recovery --io-window \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --report
```
