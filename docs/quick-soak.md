# 室外转镜快速试跑

[快速工具](../tools/perf/quick_soak.py)用于反复检查同一路线的帧时间。完整的出门、自动档轮换、Chrome 重启和数据库持久化仍用 [accept_exterior](../tools/accept_exterior.py) 验收。

## 准备一次测试副本

从仓库根目录运行。需要原始本机镜像、已验证的 `build/passage-cache/<key>/gate` 和 `build/post`。准备阶段在临时副本上调用原有 Node 出门路线，检查菜单选择、落地点、HUD、移动和四个文件的存档轮换，再保存游戏生成的自动档与另外三份测试文件。不会打开浏览器。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
.venv/bin/python -m tools.perf.quick_soak --from-wasm "$key" --prepare
```

缓存位于本机 Git 忽略的 `build/perf-outdoor/<key>/`。其中 `slots.json` 含完整测试存档，不能分享或放入报告。已有缓存时省略准备步骤。程序拒绝覆盖、读取重定向目录或使用摘要不匹配的数据。

## 测量

```sh
.venv/bin/python -m tools.perf.quick_soak --from-wasm "$key" \
  --build build/fps-stack-single/candidate --batch --resolution 1920x1080 --soak 30 \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
  --output build/outdoor-batch-30.json
```

每次指定新输出路径。去掉 `--batch` 可对照普通 poll。默认构建为 `build/post`，其他构建沿用分派试验的对象检查。允许转镜 30、60、90 或 120 秒。每次只启动一次无头 Chrome，在临时配置和回环地址上仅向空数据库导入测试副本。游戏仍须从原版菜单 Continue，读入室外自动档、确认任务通知、步行并开始转镜。检查包括角色与物品、四份文件摘要、画面变化、音频时钟与欠载、内存和逐帧分页记录。

在含一个 `prefix.cpp` 的双内核构建上，换用该目录作为 `--build`，加 `--paired-soak` 在同一实例中按 ABBABAAB 轮换。使用 `--reverse-pair` 自动启用双内核，顺序为 BAABABBA。两种顺序均可叠加 `--batch`，报告会分别校验分批次数及内核顺序，并在 `summary.paired` 汇总每窗预热后的完整八帧组。单内核构建不能使用这两个对照选项。

`untilSoakSeconds` 为从试跑开始到首次转镜采样请求抵达的墙钟时间，包含读取缓存、构建校验和场景加载。`wallSeconds` 还包含转镜、浏览器退出与结果检查。`summary` 仅统计转镜。输出保留 `reload` 供逐帧分析，不生成虚构的首次启动记录。缓存导入会改变浏览器预热条件，比较两个候选时应采用相同的准备数据、构建模式、分辨率和时长。

```sh
.venv/bin/python -m unittest tests.test_quick_soak
.venv/bin/python -m tools.perf.frame_budget build/outdoor-batch-30.json
```

## 同一次读档中交换顺序

`--alternate --soak 60` 自动启用双内核，第一个 30 秒窗口用 ABBABAAB，第二个用 BAABABBA。加 `--reverse-pair` 可对调先后。120 秒时各测两个窗口。每个窗口先丢弃 32 帧，再按完整八帧组比较，两个顺序分别保存在 `summary.orders`。每次切换前先保存已完成窗口的顺序和计数，下一帧从新顺序第一项开始。这样一次读档可以同时考察两个顺序，但后一个窗口会继承缓存、编译状态和场景进度，不能替代独立冷启动复测。
