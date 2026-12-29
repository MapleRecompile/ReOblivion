# 短批次中的 WebGPU 资源登记

[普通帧采样](walk-cpu.md)记录了可编程绘制入口的 CPU 样本。[室外回放夹具](../tools/perf/program_fixture.mjs)采用原版 1.0.228 的 30,377 条管线编号顺序和采样器数，叠加合成的纹理、常量和每十条绘制提交一次的节奏。CPU 采样没有单独分出资源登记时间，下面用同一批命令单独比较[渲染器](../web/gpu/programmable.mjs)的改动。

每个编码器先把至多 32 个纹理或缓冲区引用追加到数组，后续登记继续用 Set。选择 32 是为了覆盖夹具里十条绘制、每两条切换四张纹理加顶点和索引缓冲的短批次，同时限制单次查询要扫描的引用数。即使多次登记同一资源，重复项也只占这 32 项。提交前只要数组或集合含有待改写的资源就提交。结束单个渲染通道时仍保留先前资源，提交整个编码器后才清空两处记录。

## 短测

基线为 f88eca79。Node v25.6.0 通过模拟设备检查命令数、校验和及渲染器统计。每种输入运行 8 个进程，正反顺序各 4 个，每个进程交替预热 3 轮，计时 13 轮。先对进程内每版本的线程 CPU 时间取中位数，计算新旧耗时比，再对进程间各列分别取中位数。

| 输入 | 基线 ms | 改后 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|
| 室外顺序，固定采样器 | 15.876 | 14.129 | −11.23% | 8/8 |
| 室外顺序，变化采样器，两阶段各一个 DEF，含整数和布尔区 | 19.323 | 16.742 | −12.51% | 8/8 |
| 256 条管线逐次轮换，四个采样器，每 10 条提交 | 2.959 | 2.419 | −17.19% | 8/8 |
| 同上，每 256 条提交 | 2.617 | 2.662 | +1.51% | 4/8 |

后两行各 5,300 次绘制。长批次仍需用集合，性能没有稳定改善。另在临时夹具中每条绘制后用未绑定对象调用一次 flush，模拟上传无关资源时的查询。第二行与第四行各测 6 进程，配对变化分别为 −10.20% 和 +2.34%。短批次收益平摊到夹具原始的 44 个间隔约为每间隔 0.04–0.06 ms。没有执行真实 GPU 指令或测量 Chrome 游戏帧率。

[回归测试](../tests/host/program_cache.test.mjs)覆盖第 32 与第 33 个资源、通道结束后的顶点和索引缓冲区、纹理与清屏目标，验证提交后旧引用不会导致额外提交。[常量队列回放](../tests/perf/program_uniforms.test.mjs)核对三组输入逐条提交时的常量字节。

## 复现

在仓库根目录运行。临时目录只保留基线的 web/gpu，完成后自动清理。

```sh
node --test tests/host/{program_cache,programmable,trace_program,d3d_shader,d3d9}.test.mjs tests/perf/{program_uniforms,draw_hot}.test.mjs
.venv/bin/python -B - <<'PY'
import json, statistics, subprocess, tempfile
from pathlib import Path
with tempfile.TemporaryDirectory() as tmp:
    old = Path(tmp)
    (old/'web/gpu').mkdir(parents=True)
    for module in Path('web/gpu').glob('*.mjs'):
        (old/module).write_bytes(subprocess.check_output(['git','show','f88eca79:'+str(module)]))
    walk = '10 @tests/perf/fixtures/program_walk.json'
    for flags in [walk, walk+' --vary-samplers --defaults=1,1 --registers', '10 4 1 256', '256 4 1 256']:
        rows = []
        for i in range(8):
            step = (-1)**i
            args = ['node','tools/perf/program_pass.mjs',*[old,'.'][::step],*flags.split(),'--cpu','--same-commands']
            a,b = json.loads(subprocess.check_output(args))['medianMs'][::step]
            rows.append((a,b,100*(b/a-1)))
        print(flags, list(map(statistics.median,zip(*rows))), sum(b<a for a,b,_ in rows))
PY
```

## 管线命中时的回调上下文

在上一项改动之上，单独比较 7d51ee20 与把链接回调移出 draw 的版本。原先 Promise 回调捕获顶点着色器和管线记录，Node v25.6.0 为 draw 生成的第一条字节码就是 CreateFunctionContext，包含两个槽。现在仅在插入管线时调用 finishLink 并捕获这两个引用。draw 的字节码里已没有这条指令。字节码反映解释器行为，优化编译后的实际分配次数没有单独测量。可在两个版本分别运行以下命令检查。

```sh
node --print-bytecode --print-bytecode-filter=draw tools/perf/program_pass.mjs . . 10 4 1 4 --cpu --same-commands | grep -E 'bytecode for|CreateFunctionContext'
```

沿用上面的复现脚本，把基线替换为 7d51ee20，并将 range(8) 改成 range(10)。正反各五个进程，四组的模拟设备命令和统计均匹配。

| 输入 | 基线 ms | 改后 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|
| 室外顺序，固定采样器 | 13.969 | 13.616 | −1.51% | 7/10 |
| 室外顺序，变化采样器，两阶段各一个 DEF，含整数和布尔区 | 16.153 | 16.005 | −2.28% | 8/10 |
| 256 条管线逐次轮换，四个采样器，每 10 条提交 | 2.266 | 2.261 | −1.22% | 7/10 |
| 同上，每 256 条提交 | 2.425 | 2.343 | −2.16% | 8/10 |

效果较小，前两组的耗时中位数之差平摊到 44 个间隔，仅约 0.003–0.008 ms/间隔。尚未测量浏览器帧率。新增测试让两个顶点着色器倒序完成链接，后一个先成功，前一个随后失败，检查各自的 Promise、错误与实际绑定的管线。
