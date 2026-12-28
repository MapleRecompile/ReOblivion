# D3D9 短浮点常量上传

[着色器常量](../web/host/d3d_shader.mjs)每个浮点寄存器占 16 字节。VS 和 PS 的 1–4 寄存器上传先验证完整源范围和目标寄存器组边界，再用两对小端 `DataView.getBigUint64` 和 `setBigUint64` 逐寄存器拷贝。直接沿用 COM 的客体视图，保留非零 `byteOffset` 和未对齐地址。全程按位复制，不把数据转换成浮点数。较长写入、整数、布尔和读回路径不变。

[测试](../tests/host/d3d_shader.test.mjs)覆盖 ArrayBuffer 和 SharedArrayBuffer，客体视图从底层偏移 5 字节处开始。源地址遍历对 8 取模的全部余数，包含刚好触及视图末端的读取。写入后比较整个目标寄存器组和源字节，清除源后再验证回读及首尾保护字节。输入含 32 位和 64 位信令 NaN、负零、无穷和次正规数。原有检查涵盖越界和调用栈仅重叠末字节时拒绝整批写入。另一次临时随机差分比较 100,000 条 0–6 寄存器请求的返回值和目标寄存器组，60,945 条成功，两种 64 位循环均与旧版一致。

## 真实 Wasm 动态桩

Node v25.6.0，使用已有的 `build/post/oblivion.wasm`，SHA-256 前缀 `58b43e8112c076e5`。以 12cb022 为基线，每进程新旧两侧共用同一个 Wasm 实例，各自持有独立宿主和寄存器。在 [COM 计时脚本](../tools/perf/com_frames.mjs)中以实际动态桩进入设备方法，检查返回寄存器、栈、每轮读回字节和完成次数。不运行完整游戏。混合序列沿用[室外短写入比例](host-performance.md#短矩阵常量上传)，每 36 次有单寄存器 VS 19 次与 PS 11 次、三寄存器 VS 1 次、四寄存器 VS 5 次。

每轮每侧 100,000 次调用，交替预热 3 轮、计时 11 轮。每进程先取两侧各自的墙钟中位数，再求比值。表列出八个进程的各列中位数，正反加载顺序各半。同机有其他任务，实际耗时会波动。

| 写入 | 旧 ms | 新 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|
| 混合，源地址 0x11041 | 6.952 | 6.542 | −6.4% | 7/8 |
| 混合，源地址 0x11040 | 6.746 | 6.426 | −5.2% | 8/8 |
| 单寄存器，0x11041 | 6.357 | 6.307 | −2.4% | 5/8 |
| 四寄存器，0x11041 | 7.951 | 6.967 | −13.9% | 8/8 |

单寄存器独测收益不稳定。其他候选在非对齐混合序列上分别为每寄存器展开四次 32 位读写 −0.6%、仅多寄存器改用 64 位 +1.4%、以 8 字节步长逐个复制 −4.0%。最终保留 16 字节步长。

## 含绘制与纹理绑定的对照

[设备回放](device-draw.md#优先分派常量纹理和采样器更新)用室外记录的 30,377 次绘制和按频率合成的调用序列。这里计量 JS 线程时间，不执行 Wasm 动态桩或 GPU 指令。交替加载、预热四轮、测量十三轮，取每进程各轮配对比值的中位数，再跨八个进程取中位数。

| 额外更新 | 旧 CPU ms | 新 CPU ms | 配对 CPU 变化 | 配对墙钟变化 | CPU 下降进程 |
|---|---:|---:|---:|---:|---:|
| 无 | 9.024 | 8.893 | −1.3% | −0.7% | 7/8 |
| 常量 | 27.991 | 25.157 | −11.1% | −11.1% | 8/8 |
| 纹理和采样器 | 17.135 | 16.801 | −1.2% | −1.2% | 5/8 |
| 全部 | 35.498 | 33.115 | −7.5% | −6.7% | 8/8 |

无常量的两组未触及优化，变化反映测量波动。全部更新时每 44 个间隔节省约 2.38 ms，粗略折算约 0.054 ms/间隔。每次复制 8 字节的备选循环在全部更新中也更快，配对 CPU 下降 8.2%，但在独立实桩的混合和单寄存器负载上收益较弱。两项基准互有重叠，不能叠加。本轮未测浏览器整帧、GPU 时间或其他 JS 引擎的 BigInt 开销。

## 复现

仓库根目录执行。脚本临时复制新旧 JS 模块，在临时副本中生成唯一差异为源地址的对齐测试，再交替启动独立进程。两组宿主使用同一个 RecompCore 版本。定向测试共 119 项通过。

```sh
node --test tests/host/d3d{9,_state,_shader,x}.test.mjs tests/host/com{,_frames}.test.mjs tests/host/{program_cache,programmable}.test.mjs
python3 - <<'PY'
from pathlib import Path
from tempfile import TemporaryDirectory
import shutil, subprocess

with TemporaryDirectory() as tmp:
    old, new = (Path(tmp) / name for name in ('old', 'new'))
    for root in (old, new):
        perf = root / 'tools/perf'
        perf.mkdir(parents=True)
        shutil.copytree('web', root / 'web')
        shutil.copytree('third_party/RecompCore/web', root / 'third_party/RecompCore/web')
        test = Path('tools/perf/com_frames.mjs').read_text()
        (perf / 'com_frames.mjs').write_text(test)
        (perf / 'aligned.mjs').write_text(test.replace('src=p+65', 'src=p+64'))
    file = 'web/host/d3d_shader.mjs'
    (old / file).write_bytes(subprocess.check_output(['git', 'show', '12cb022:' + file]))
    for i in range(8):
        # Reverse the two output columns for odd i in the real-stub run.
        first, second = (new, old) if i % 2 else (old, new)
        for script, count in [('com_frames', 'mixed'), ('aligned', 'mixed'),
                              ('com_frames', '1'), ('com_frames', '4')]:
            print(i, script, count, flush=True)
            subprocess.run(['node', second / 'tools/perf' / (script + '.mjs'),
                            'build/post', '--baseline-host', first, '--registers', count], check=True)
        subprocess.run(['node', 'tools/perf/draw_device.mjs', old, new,
                        '--updates', *(['--reverse'] if i % 2 else [])], check=True)
PY
```
