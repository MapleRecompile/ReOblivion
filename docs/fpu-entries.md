# x87 热块入口状态采样

在栈合并版 d8300c31 的 9,042 个热入口中，按原始分片的 fpush、fset、fdrop 筛得 1,072 块、5,102 个源码位置。与[既有普通转镜样本](../reports/tes4-1.0.228-cb6aa2fb/ordinary-blocks-d8300c31d256-512.json)按 PC 相交，共有 134,289 / 3,046,825 个样本落在这些块中（4.41%）。点积和成对写回可能已减少实际栈操作。该比值既非指令占比，也非节省时间的上限。

```sh
.venv/bin/python -m unittest tests.test_fpu_entries
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.fpu_entries --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-stack-single/candidate --resolution 1920x1080 --output build/fpu-entries.json
```

工具只在独立验收会话的内存路由中插桩。沿用 ordinary_blocks 的两个窗口（5–20 秒、35–50 秒）、超过 80,000 次驱动入口则跳帧的规则和平均每 512 块采一次的随机间隔。对选中间隔 n 先执行 n−1 块，在最后一块前读 PC、TOP 和完整控制字，单独执行一块并核对 last。n 为 1 时直接采第一块。遇宿主、故障或其他停点立即交还，不计未成功退役的样本。切分预算可能影响计时，不能据此比较 FPS。

摘要的计数按训练窗、留出窗排列。topCounts 按 TOP 0–7 排列，controlWords 和 states 分别列出训练窗计数最高的 16 个控制字与联合状态。globalMode 固定一组 TOP、控制字，perPcHits 为每个训练窗出现的入口各选一组。top32 按训练窗入口样本数排序，sites 只表示分片源码位置数，hits 表示该入口训练所得联合状态在两个窗口中的计数。没有保存逐次事件或栈值。仅当留出窗命中集中、且与高成本区重合时，再考虑以入口守卫选择特化实现。入口状态不能证明块内控制字不变。
