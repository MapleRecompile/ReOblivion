# COM 接收者查找耗时

`web/host/com.mjs` 的 `make()` 从回调区预留 64 KiB 虚表空间，再以 16 字节递增分配对象，已用地址不会复用。因此分发时可以按对象地址直接定位记录。索引表随分配增长，按当前 1 MiB 回调区计算最多 61,440 个元素，实际占用取决于 JS 引擎。销毁时保留空槽，清除对象引用。

`coreCom` 的 Map 仍维护接口、身份和引用计数。普通分发与绑定的 stdcall 路径都先验证整数、已分配地址范围与对齐，再计算索引，拒绝小数、负数和可截断到有效地址的大数。每次调用都核对存活对象的类型，并重新读取客体虚表。最后一个引用释放时先清除索引，再清零虚表、释放视图和运行销毁回调。即使回调重入并恢复虚表，过期指针也无法重新取得对象。

## 对照范围

使用 Node v25.6.0，在相同进程中交替运行旧版与新版，正反加载顺序各半。对照版本 `c3c6deb`。两组测试交叠，不能将收益相加。

- [D3D9 设备回放](../tools/perf/draw_device.mjs) 使用室外 30,377 次可编程绘制的匿名顺序和采样器数量，真实 COM 绑定与 D3D9 宿主，合成纹理与状态。根据 `walk-steady.json` 的调用频率，常量组加入 177,817 次 VS 和 77,934 次 PS 更新，状态组加入 39,702 次纹理和 38,956 次采样状态更新。混合组包含全部更新。预热 4 轮，计时 13 轮。每轮核对绘制数与纹理摘要，按组复核常量字节和状态写入数。
- [动态桩测试](../tools/perf/com_frames.mjs) 使用本地已有 Wasm，交替执行 10 万次 VS 与 PS 短常量更新，覆盖动态导入、栈检查和寄存器读写。每进程预热 3 轮，计时 11 轮。每次校验返回状态，计时后读回常量字节。调用比例见[宿主性能记录](host-performance.md)。

## 结果

设备回放每侧取进程内线程 CPU 毫秒中位数，再取进程间中位数。相对变化先按同轮新旧比值取中位数，再跨进程取中位数。

| 设备回放 | 原版 ms | 直接索引 ms | CPU 变化 | 墙钟变化 | CPU 更快进程 |
|---|---:|---:|---:|---:|---:|
| 仅绘制 | 8.409 | 8.273 | −1.7% | −1.8% | 8/8 |
| 加常量 | 23.267 | 21.150 | −9.2% | −9.4% | 8/8 |
| 加状态 | 15.412 | 14.838 | −4.1% | −3.9% | 8/8 |
| 混合 | 30.402 | 27.676 | −9.0% | −9.1% | 8/8 |

将混合组两列 CPU 中位数之差平摊至原采样的 44 个间隔，每间隔约节省 0.062 ms。真实绘制的逐帧边界、GPU 提交和浏览器整帧耗时均未测量，无法据此推算帧率。

动态桩单独复测 8 次，10 万次调用墙钟中位数 6.530 → 6.231 ms，5/8 更快，进程内中位耗时比值的中位数降低 3.7%。这组波动较大，仅作交叉检查。

另试过为六参数方法扩展 `bindFrame` 的分支，显式一次读完六个参数。单独加入这个分支，混合设备回放 CPU 仅降低 0.5%，动态桩常量测试 4 次均变慢，中位比值上升 8.5%。与直接索引一起测试时，动态桩也在 8 次中全部变慢，中位比值上升 2.6%。最终仅合入直接索引。

## 复现

在仓库根目录运行。Wasm 路径可以替换成与本地 `generated/post` 配套的同版构建，两侧共享同一实例。旧目录仅需宿主脚本及 RecompCore 依赖。反向动态桩测试时 `currentMs` 表示旧版。

```sh
node --test tests/host/com.test.mjs tests/host/com_frames.test.mjs
base=$(mktemp -d)
mkdir -p "$base/third_party/RecompCore" "$base/tools/perf"
git archive c3c6deb web | tar -x -C "$base"
cp -R third_party/RecompCore/web "$base/third_party/RecompCore/"
cp tools/perf/com_frames.mjs "$base/tools/perf/"
wasm=build/fps-pair-store-single/candidate
for i in 1 2 3 4
do
  node tools/perf/draw_device.mjs "$base" . --updates
  node tools/perf/draw_device.mjs "$base" . --updates --reverse
  node tools/perf/com_frames.mjs "$wasm" --baseline-host "$base" --registers mixed
  node "$base/tools/perf/com_frames.mjs" "$wasm" --baseline-host . --registers mixed
done
rm -rf -- "$base"
```
