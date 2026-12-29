# 连续常量上传的辅助模块实验

[原有客体内优化](constant-chain.md)把两次 D3D9 调用之间的分支折叠到下个 CALL。此次在[辅助 Wasm](../tools/perf/constant_resume.inc)中直接构造下一次调用帧，仍通过同一 JS 回调检查设备和处理常量写入，减少重复进入主 Wasm 的次数。只用于固定的 1.0.228 精简冷入口引擎，试玩默认配置不变。

## 适用条件与失败恢复

1. 由正常的顶点或像素常量上传成功完成一个调度步。先发布其 EIP、ESP、前一块和已完成步数。回调抛错时只能向调度器结算实际完成的前缀。
2. 核对返回地址 0x933ae5 或 0x933b19、对应的原 CALL 地址、非负 HRESULT、引擎布局、无观察器和剩余调度步数。下一次轮询的译块预算至少为 11 或 12，包含识别宿主停点的一步。
3. 读取条目索引、启用位、常量类型、寄存器和渲染阶段。间接目标必须与已绑定的 D3D9 私有桩完全一致。所有推迟的写入与预读区域不能重叠。任何一项不能确定，就从尚未修改的状态运行原引擎。
4. 成功时重建两处索引写入、源指针、五个栈字、比较标志、通用寄存器和 CALL 地址。下一次回调重新验证接收者、设备状态和源区域，保留 HRESULT、重试和异常。计数器记录构造的调用帧，并不表示写入一定成功。

[差分测试](../tests/perf/constant_resume.mjs)在两个实例中分别开启和关闭该路径。512 组对照共 1,032 次命中，比较完整 CPU、栈、前驱、返回结果、着色器常量回读、调用计数与调度快照。覆盖全部四种阶段转换、预算切点、错位、别名、虚表改向、监视、脏区、错误参数、设备丢失、无效接收者和第二次回调异常。

## 实测与结论

[1080p 短视距同实例对照](../reports/tes4-1.0.228-cb6aa2fb/constant-resume-distance-60s-1920x1080-34c86a321685-local.json)中，A 为原始锁缓存批处理，B 同时开启连续上传。两窗各 30 秒，每窗前 32 帧和末尾残组不参与配对。每组 8 帧，节省量为 A 平均帧耗减 B 平均帧耗。

| 顺序 | 每 B 帧命中 | B 更快组数 | 组差中位数 | 平均 A → B | P99 A → B |
| --- | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 1,672 | 97 / 179 | 0.075 ms | 20.317 → 20.343 ms | 32.0 → 33.1 ms |
| BAABABBA | 1,677 | 87 / 174 | 0.025 ms | 20.968 → 21.026 ms | 37.7 → 40.2 ms |

两窗约 69.3% 的尝试成功，累计命中 2,364,602 次。音乐最低提前 2,707 ms，欠载为零。两种顺序的均值和 P99 都略有回退，保留为测量工具。试验只把辅助模块从 5,285 B 增至 6,327 B，主引擎没有变化。

## 本地复现

从已准备的 stack-single 和原版镜像开始，在仓库根目录执行。已有匹配的完整和精简构建时可跳过前两行构建。

```sh
.venv/bin/python -B -m tools.perf.cold_spike --output build/fps-cold-spike/candidate && .venv/bin/python -B -m tools.perf.lean_engine --build build/fps-cold-spike/candidate --output build/fps-compare-lean/candidate
.venv/bin/python -B -m tools.perf.constant_resume --build build/fps-compare-lean/candidate
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.locked_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --output build/resapp-local.json --sha256 76eefdad55d6ab3e71508134bf119d256b29bf9edf17d978f9181d96aa7d1822 --mode constant-resume --short-distance
.venv/bin/python -B -m unittest tests.test_locked_pair
```
