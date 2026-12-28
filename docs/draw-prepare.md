# 区分室外首次绘制等待与重复准备

[0x6cbf07 等待记录](graphics-waits.md)只显示负责唤醒调度器的导入。一次 DrawIndexedPrimitive 可能要先补齐已逐出的顶点或索引缓冲，再取得管线。仅凭这个调用点无法断定耗时都在编译。

[独立试验](../tools/perf/draw_prepare.py)复用[快速室外自动档](quick-soak.md)。只在临时服务的 GPU 和验收模块中插入探针，不替换宿主导入、Promise 或调度器。就绪对象使用 WeakMap 打标。阻塞时保存客体线程、调用点和标记，等该线程的绘制真正唤醒时记录耗时。无法匹配的保留为 `unknown`。逐窗核对每个线程和调用点的等待次数及微秒总和，须与原有 frameIO 调度记录完全一致。

```sh
.venv/bin/python -m unittest tests.test_draw_prepare
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
for mode in baseline reuse; do
  extra=()
  if [ "$mode" = reuse ]; then extra=(--reuse); fi
  .venv/bin/python -m tools.perf.draw_prepare --from-wasm "$key" \
    --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' \
    --build build/fps-stack-single/candidate --batch --soak 30 \
    --output "build/draw-prepare-$mode.json" "${extra[@]}"
done
```

## 读报告

- `drawPreparation.beforeSoak` 和 `duringSoak` 统计准备启动次数，包含未阻塞游戏的工作和普通缓冲创建。`drawWakes` 只计转镜期间绘制胜出的等待。等待可以包含调度延迟，不代表设备执行时间。
- `vertex`、`index` 分别是顶点、索引缓冲的异步准备，`fixed` 是固定功能管线。可编程管线按着色器和状态分组，最近 512 个不同规范键中未见过记作 `program-new`。相同键因声明对象不同、列表索引宽度不同、两者皆不同或再次出现，分别记为 `program-declaration`、`program-index`、`program-both`、`program-repeat`。诊断历史可能比实际管线表保留更久，重复次数不能直接当作命中收益。
- `--reuse` 只对当前渲染器内不可变的声明快照按六个整数的完整序列复用标识，保留最多 256 个不同序列。三角列表的管线描述没有 stripIndexFormat，允许 16 位与 32 位索引共用管线。绘制时仍按实际宽度重新绑定索引缓冲。三角条带、不同布局、偏移或步幅仍须分别验证。

[离线差分](../tests/perf/draw_prepare.mjs)使用真实的管线准备逻辑与模拟设备。前 257 次绘制各用一个内容相同、身份不同的声明，第 258 次沿用最后一个声明并将列表索引切换到 32 位。管线创建从 258 次降至 1 次。之后的条带索引宽度、步幅和属性偏移变化，两边均新增 4 条管线，非法宽度均拒绝。全部 262 次实际使用的描述符、索引绑定、绘制参数和上传数据逐项相同。

该压力序列不能证明游戏里存在相同重复率。只有同一路线的实际报告表明重复等待减少、画面和音频检查通过且常规帧无回退，才值得考虑在试玩页启用。

## 1080p 的实测决定

[Chrome 159 基线](../reports/tes4-1.0.228-cb6aa2fb/draw-prepare-1920x1080-d8300c31d256-batch-local.json)使用上面的 baseline 命令、自动档测试副本及批量轮询。启动至转镜前，54 个新可编程键之外有 2 次内容相同的不同声明。转镜中仅新增 5 个键，没有重复。此前记录的顶点、索引和纹理准备计数含所有创建调用，不能直接当成绘制等待。

| 终点帧 | 间隔 ms | 0x6cbf07 唤醒分段 ms | 扣除这些分段后 ms |
|---:|---:|---|---:|
| 567 | 60.200 | 8.4、2.7、1.4、2.0 | 45.700 |
| 809 | 58.301 | 11.1 | 47.201 |

五次均等待新的可编程管线准备。两帧均无资源页到达，且没有缓冲重建唤醒。该结果只解释本轮两个长帧，无法据此断定旧报告中数百毫秒的等待也出自相同原因。

30.089 秒共 812 个间隔，平均 26.987 FPS，P95 为 44.3 ms，22 帧超过 50 ms，全部超过 16.67 ms。即使把这 25.6 ms 全扣掉，平均也只到 27.010 FPS。音乐提交 52 包，实时静音检查欠载为零。暂不启用复用选项，本次未运行候选 Chrome。若继续追查连续四次准备，可先记录实际着色器及状态出现次序，确认所需资源能提前就绪后再测试异步预热。
