# 顶点常量的差异检查

[室外两窗记录](gpu-hot-path.md#室外常量布局与绘制准备)中，顶点常量长度与上次相同的绘制有 426,577 和 472,877 次。其中首次差异在第 80–83 号字的分别有 83,537 和 91,776 次。[七项组合 CPU 采样](outdoor-cpu.md)里 uniform 整个函数占 175 / 51,619 个非空闲样本，比较只是其中一部分。

[绘制后端](../web/gpu/programmable.mjs)仍先完成打包。顶点常量等长且至少有 84 个字时，先顺序比较前四个字，再看第 80–83 号字。任一处不同就上传，否则从第 4 号字继续逐字比较到末尾。比较对象始终为打包后的原始 32 位字，位置从零起算。短布局、像素常量、回绕与提交逻辑不变。[探针](../tools/perf/uniform_profile.py)对提前判异的情况从第 4 号字补查首差，避免漏报更早的变化。

## Node 回放

[脚本](../tools/perf/uniform_prefix.mjs)按实测顶点常量长度分组，取每组相等及各首差次数的 1/16 四舍五入，固定种子打乱组内顺序。每组单独预热管线，按首差位置翻转一个字节或改变视口宽度。省略长度切换，保留两个采样器、固定像素常量和每十条绘制提交的合成负载。模拟设备逐轮核对命令计数、校验和与上传统计。对照使用原室外管线顺序，顶点常量仅改变首字，无法命中新增的提前判异。

Node v25.6.0，各组载入顺序正反各半，进程内交错预热四轮（对照三轮），测量十三轮。各版线程 CPU 毫秒及其配对变化均先取进程内两版中位数再分别跨进程统计。

| 输入 | 绘制数 | 基线 ms | 改后 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|---:|
| 首窗 | 26,662 | 12.401 | 11.605 | −4.03% | 5/8 |
| 次窗 | 29,556 | 13.965 | 13.407 | −4.58% | 8/8 |
| 首字对照 | 30,377 | 15.040 | 15.079 | +0.70% | 1/6 |

首窗波动较大，首字对照有小幅退化。这些是合成绘制准备时间，无法推算整帧收益。未测浏览器。136 项 JS 测试与一项 Python 探针测试通过，包括相同字节复用、短布局和探测范围前后变化、回绕、NaN 位样、负零、实际上传字节以及同时改动第 10 和 82 号字时的首差统计。

## 复现

在项目根目录运行。

```sh
node --test tests/host/{program_cache,programmable,trace_program,d3d_shader,d3d9}.test.mjs tests/perf/{program_uniforms,draw_hot}.test.mjs
.venv/bin/python -B -m unittest tests.test_uniform_profile
.venv/bin/python -B - <<'PY'
import subprocess, tempfile
from pathlib import Path
with tempfile.TemporaryDirectory() as tmp:
    (Path(tmp)/'web/gpu').mkdir(parents=True)
    for module in Path('web/gpu').glob('*.mjs'):
        (Path(tmp)/module).write_bytes(subprocess.check_output(['git','show','20382160:'+str(module)]))
    for i in range(8):
        subprocess.run(['node','tools/perf/uniform_prefix.mjs',*[tmp,'.'][::(-1)**i]],check=True)
    for i in range(6):
        subprocess.run(['node','tools/perf/program_pass.mjs',*[tmp,'.'][::(-1)**i],
            '10','@tests/perf/fixtures/program_walk.json','--vary-samplers','--defaults=1,1',
            '--registers','--cpu','--same-commands'],check=True)
PY
```
