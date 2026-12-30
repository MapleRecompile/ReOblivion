# 16 字节整数和布尔常量的打包

[两窗室外记录](gpu-hot-path.md#室外常量布局与绘制准备)的 936,672 次绘制中，顶点和像素阶段的整数、布尔区各占 16 字节。每条绘制要复制四次这样的区域。[打包函数](../web/gpu/programmable.mjs)在原有字节前缀旁缓存对齐的四字视图，每次读取当前内容，按原始位模式写入。源对象或长度变化时重取视图。其他长度、非对齐地址、共享源和源目标共用缓冲区继续使用 TypedArray.set。常量比较与上传策略保持不变。[直接写入实验](../tools/perf/direct_uniforms.patch)同步调整目标偏移。

## 模拟回放

Node v25.6.0，基线 4c182520。每组 8 个独立进程，交换加载顺序各 4 次，每进程交错预热 3 轮、计时 13 轮。各列分别取进程中位数，比例先按同一进程的两版中位时间计算。每轮核对命令计数、校验和及渲染器统计。30,377 条绘制的管线编号与采样器数量来自室外记录，常量、材质和设备为模拟输入。前两组两个阶段各有一个浮点默认值。

| 条件 | 原线程 CPU ms | 新线程 CPU ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|
| 16 字节两区，变动采样器 | 14.793 | 14.074 | −4.82% | 8/8 |
| 16 字节两区，固定采样器 | 14.156 | 13.449 | −5.67% | 8/8 |
| 无整数、布尔区及默认值 | 12.653 | 12.538 | −1.37% | 5/8 |

按原记录 44 个间隔平摊，前两组约节省 0.016 ms/间隔。第三组不进入新路径，波动较大。未测浏览器整帧、像素或 GPU 时间。137 项 JS 测试和 11 项 Python 测试通过，包含逐条上传字节、非对齐和重叠输入、寄存器原地变化以及实验补丁应用。

## 复现

在项目根目录执行。

```sh
node --test tests/host/{program_cache,programmable,trace_program,d3d_shader,d3d9}.test.mjs tests/perf/{program_uniforms,draw_hot}.test.mjs
.venv/bin/python -B -m unittest tests.test_gpu_soak tests.test_merge_soak tests.test_uniform_profile
.venv/bin/python -B - <<'PY'
import json, statistics, subprocess, tempfile
from pathlib import Path
with tempfile.TemporaryDirectory() as tmp:
    (Path(tmp)/'web/gpu').mkdir(parents=True)
    for module in Path('web/gpu').glob('*.mjs'):
        (Path(tmp)/module).write_bytes(subprocess.check_output(['git','show','4c182520:'+str(module)]))
    for flags in ['--registers --defaults=1,1 --vary-samplers','--registers --defaults=1,1','']:
        rows=[]
        for i in range(8):
            step=(-1)**i
            out=subprocess.check_output(['node','tools/perf/program_pass.mjs',*[tmp,'.'][::step],
                '10','@tests/perf/fixtures/program_walk.json','--cpu','--same-commands',*flags.split()])
            a,b=json.loads(out)['medianMs'][::step]
            rows.append((a,b,100*b/a-100))
        print(flags,*map(statistics.median,zip(*rows)),sum(b<a for a,b,_ in rows))
PY
```
