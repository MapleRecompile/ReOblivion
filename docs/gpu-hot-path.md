# WebGPU 可编程绘制的 CPU 准备时间

[室外 Chrome 分项记录](../reports/tes4-1.0.228-cb6aa2fb/walk-costs.json)的抽样段每间隔约 719 次绘制，绘制后端同步工作约 4.69 ms。这里单独复测 [WebGPU JS 模块](../web/gpu/programmable.mjs)中的准备工作。[原有夹具](../tools/perf/program_fixture.mjs)提供模拟设备，使用[室外记录](../tests/perf/fixtures/program_walk.json)中 30,377 次绘制的管线编号顺序和采样器数量。常量值、材质、顶点偏移和状态描述符为合成数据。所有管线已经预热，约每十次绘制主动提交一次。

## 重用浮点常量的源视图

每条管线的顶点和像素阶段各自记录浮点源数组和本次需要的前缀视图。在源数组或有效长度改变时重建视图，原地修改时继续读取当前字节。每次仍复制到暂存区，随后按原顺序处理着色器默认值、视口、透明度和采样偏置。动态偏移计算、缓冲复用、容量回绕与提交顺序保持原样。源数组每次都会重新检查容量。

Node v25.6.0，每个进程对两个版本交替预热三轮、计时十三轮，取各版本墙钟中位数，再取各进程结果和耗时比的中位数。两个版本的加载顺序正反各半。同机有其他任务，耗时有波动。以 b7d6676 为基线，临时目录只需解开 web/gpu。

```sh
base=$(mktemp -d)
git archive b7d6676 web/gpu | tar -x -C "$base"
prefix=$(mktemp -d)
git archive 2fd6b22 web/gpu | tar -x -C "$prefix"
for i in 1 2 3 4; do
  node tools/perf/program_pass.mjs "$base" "$prefix" 10 @tests/perf/fixtures/program_walk.json
  node tools/perf/program_pass.mjs "$prefix" "$base" 10 @tests/perf/fixtures/program_walk.json
done
node --test tests/host/{program_cache,programmable,d3d_shader,d3d9}.test.mjs
```

| 顺序 | 每轮绘制 | 旧 ms | 新 ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|---:|
| 室外编号顺序 | 30,377 | 24.336 | 22.311 | −7.7% | 8/8 |
| 每条切换，256 种管线，4 个采样器 | 5,300 | 4.438 | 4.126 | −7.5% | 5/6 |

第二行将最后两个参数替换为 `10 4 1 256`，正反各三次。室外顺序每轮两侧都是 5,203 次管线设置、30,377 次绑定组设置和绘制、15,205 次顶点缓冲设置、3,066 次索引缓冲设置、视口设置、上传和提交。校验统计和、绘制计数和渲染器统计一致。100 项定向测试通过，覆盖非零字节偏移、同一缓冲上的不同数组视图、原地覆盖、区域变化、整批越界拒绝与动态上传快照。

模拟设备每 44 个间隔节省约 2.03 ms，粗略折合每间隔 0.046 ms。没有计入真实 WebGPU 调用、GPU 执行和完整游戏帧，不能用这个百分比缩放 Chrome 的后端耗时。

## 比较最近一次使用的管线

每次绘制按值记录着色器、顶点声明、输入格式、深度、混合、模板及其他状态。首先与上一个管线描述符逐项比较。只有全部字段相同才复用上次查询到的行。若不同，仍用数字字段选取 512 个桶之一，再逐项比较，保留 256 条全局先进先出上限。模板引用值继续在绘制时动态设置。管线尚在编译或链接失败时，同一行内的待定和错误状态仍然生效。

使用上节的 `$prefix` 作为基线，当前工作树作为候选。沿用相同的两个加载次序，三种参数都跑八次。最后一列使用舍入前的每进程中位数计算。

| 顺序 | 末尾参数 | 旧 ms | 新 ms | 配对墙钟变化 | 更快进程 |
|---|---|---:|---:|---:|---:|
| 室外编号顺序 | `10 @tests/perf/fixtures/program_walk.json` | 24.289 | 22.969 | −5.2% | 7/8 |
| 每条切换，256 种 | `10 4 1 256` | 4.228 | 3.957 | −6.0% | 8/8 |
| 每条切换，8 种 | `10 4 1 8` | 5.006 | 4.889 | −3.6% | 6/8 |

在临时副本中将夹具时钟换成 Node 当前线程的 CPU 时间，另外复测室外顺序。保持当前候选，分别与 2fd6b22 和最初的 b7d6676 比较。每轮保持相同的预热和交错次序。

```sh
cp tools/perf/program_pass.mjs "$base/"
sed 's/performance.now()/cpuNow()/g' tools/perf/program_fixture.mjs > "$base/program_fixture.mjs"
cat >> "$base/program_fixture.mjs" <<'JS'
function cpuNow() {
  const t=process.threadCpuUsage();
  return (t.user+t.system)/1000;
}
JS
for old in "$prefix" "$base"; do
  for i in 1 2 3 4; do
    node "$base/program_pass.mjs" "$old" . 10 @tests/perf/fixtures/program_walk.json
    node "$base/program_pass.mjs" . "$old" 10 @tests/perf/fixtures/program_walk.json
  done
done
```

| 基线 | 旧 CPU ms | 新 CPU ms | 配对变化 | 更快进程 |
|---|---:|---:|---:|---:|
| 已重用浮点源视图 | 24.780 | 23.210 | −3.5% | 8/8 |
| 两项改动前 | 28.274 | 23.167 | −14.9% | 8/8 |

合并对照粗略折算约 0.116 ms/间隔。耗时绝对值受同时运行的其他任务影响，应比较同一组内的数据。另一次临时逐项检查记录模拟设备的通道命令名、参数、对象编号、动态偏移、上传范围和每次上传的实际字节。三版共用相同的 30,377 次绘制顺序，逐版记录的 96,493 条命令和 33,050,416 字节上传内容完全一致。未检查 GPU 像素。103 项定向测试通过。新增用例逐项改变管线字段并恢复，检查着色器特化失败、异步链接重试和原地更新的混合及模板状态。原有用例继续覆盖同桶冲突与淘汰。复现后可移除由本页 `mktemp` 创建的 `$base` 和 `$prefix`。

## 多顶点流与室外停点

室外点积配对的一次运行在第 1,698 帧、调用点 `0x6cbf07` 因 `topology or layout` 停止。旧消息无法分辨图元、固定功能布局和可编程多流。现在出错时会报告图元、顶点范围、声明以及各槽位的步幅、偏移、容量和格式。加诊断后的下一次 90 秒测试没有复现，无法追认停点的确切原因。

在原有检查中，声明任一元素的流号非零都会触发该停点。对于可编程管线，现在按顶点着色器使用的语义和序号挑选流，未使用的槽位无需绑定。逐个检查读范围、对齐和锁状态，确认全部可用后再上传。按 D3D9 槽号排序，映射到连续 WebGPU 顶点缓冲区位置。管线缓存区分各槽号和步幅，资源和偏移变化只重新绑定，批处理跟踪所有引用的缓冲区。继续只支持三角列表和三角带，固定功能布局限制不变。

[第一组](../reports/tes4-1.0.228-cb6aa2fb/program-pair.json)和[第二组](../reports/tes4-1.0.228-cb6aa2fb/scene-pass-pair.json) Chrome 读回使用本机原版着色器及合成顶点数据。把 72 字节交错顶点拆为槽 2 的属性和槽 6 的位置，步幅 60 和 12，偏移 4 和 8。清除颜色后重绘，中心像素与原交错数据均为 `0xffff0000`，切回单流能复用原管线。只核对这些采样位置。用 `tools.accept_program_pair` 和其 `--next-pair` 选项复验。

## 批量常量只保存一份

[可编程后端](../web/gpu/programmable.mjs)的批处理模式按两个动态偏移直接比较上传暂存区内的上一份顶点和像素常量。比较和写入以原始 32 位字为单位，保留 NaN 的位模式和负零。每次内容变化只写一份，省去每个渲染器的两个 8 KiB 副本。提交后只要没有回绕，仍可复用这些字节。回绕时两个比较长度同时清零，立即提交模式继续用独立快照。

[单元测试](../tests/host/program_cache.test.mjs)覆盖跨通道修改单侧常量、末字变化、字节容量非 4 的倍数、回绕重写，以及 A→B→A 恢复。Chrome 用本地两组原版着色器在同一设备分别执行批量和逐条提交，核对 [第一组](../reports/tes4-1.0.228-cb6aa2fb/program-pair.json)及[第二组](../reports/tes4-1.0.228-cb6aa2fb/scene-pass-pair.json)所选像素、布局和管线结果。输入为合成几何。两个报告的 `batchMatched` 均为 true。

CPU 回放以 `092b3ee` 为基线，每种条件 8 个独立 Node 进程，顺序正反各 4 次。每进程交替预热 3 轮，测量 13 轮，每轮使用 30,377 次室外绘制对应的匿名管线和采样器数量。核对命令次数、校验和、上传统计。上传内容、几何和材质为合成输入，设备为替身。每列分别取中位数，比例先在同一进程中计算。Chrome 当时正在加载。两种条件均有 6/8 个进程减少了 CPU 时间。

| 采样器 | 原版 ms | 单份 ms | 配对变化 |
|---|---:|---:|---:|
| 固定模式 | 18.987 | 18.184 | −3.56% |
| 变化模式 | 19.611 | 19.168 | −2.36% |

这是整个回放的 CPU 用时，不能按同样比例推算 FPS。基线目录只需解出 `git archive 092b3ee web/gpu`，交替交换前两个路径。第二种条件追加 `--vary-samplers`。

```sh
node tools/perf/program_pass.mjs "$base" . 10 @tests/perf/fixtures/program_walk.json --cpu --same-commands
node --test tests/host/{program_cache,programmable,trace_program}.test.mjs
.venv/bin/python -m tools.accept_program_pair --image ../retro-gaming-site/game/oblivion.img --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
.venv/bin/python -m tools.accept_program_pair --image ../retro-gaming-site/game/oblivion.img --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --next-pair
```

[队列字节复核](../tests/perf/program_uniforms.test.mjs)在每次绘制时独立保存预期的 784 字节顶点常量和 192 字节像素常量，提交时才从模拟设备的上传结果和实际绑定偏移中取值比较。30,377 条绘制、两个阶段均通过，期间多次回绕。此项复核运行在独立测试进程，不进入上述计时。

## 室外常量布局与绘制准备

在原版 1.0.228 上使用查表引擎和数学批处理。[两个 30 秒窗口](../reports/tes4-1.0.228-cb6aa2fb/uniform-profile-1920x1080-e498f94dc7f1-local.json)合计 1,121 个帧间隔、936,672 次可编程绘制。[探针](../tools/perf/uniform_profile.py)按布局累计相同、长度变化和首个不同字的位置，不保存常量值。探针会增加 CPU 开销，本轮只看分布。

| 阶段 | 每窗布局数 | 与上次内容相同 | 平均比较的 32 位字 | DEF 总数 | 只有一个 DEF 的绘制 |
|---|---:|---:|---:|---:|---:|
| 顶点 | 14 | 272,027 | 53.1 | 1,036,039 | 798,621 |
| 像素 | 21 | 596,997 | 27.3 | 885,439 | 783,423 |

两阶段每次都有 16 字节整数和 16 字节布尔寄存器，原写法累计调用 3,746,688 次 `subarray`。新写法只缓存每个暂存区最后使用的源视图和前缀，源对象或长度改变时重取，每次照常复制最新数据。所有观测到的 DEF 值均为四元素普通数组，逐项写入浮点视图。类型化数组、特殊长度和越界继续交给 `set` 处理。测试覆盖[寄存器原地写入、换偏移和长度](../tests/host/program_cache.test.mjs)、[浮点默认值与别名](../tests/host/float_defaults.test.mjs)和[批次回绕后的逐条上传字节](../tests/perf/program_uniforms.test.mjs)。

### 回放与双序对照

用上面的 30,377 次绘制夹具、固定采样器和交替顺序。每行独立比较，三列中位数分别求取。最后一行保持每阶段上传总量不变，缩减浮点区以容纳整数和布尔区。前几行用于测试不同 DEF 密度，未模拟整数和布尔区。

| 改动 | VS/PS 的 DEF 数 | 原 CPU ms | 新 CPU ms | 配对变化 | 更快进程 |
|---|---|---:|---:|---:|---:|
| 四值 DEF 直接写入 | 0/0 | 17.789 | 17.660 | +0.17% | 3/6 |
| 同上 | 3/1 | 21.681 | 19.051 | −11.78% | 6/6 |
| 同上 | 6/3 | 26.497 | 19.364 | −26.23% | 6/6 |
| 复用整数和布尔视图 | 1/1 | 24.773 | 21.329 | −14.36% | 8/8 |

[Chrome 159 同实例对照](../reports/tes4-1.0.228-cb6aa2fb/gpu-preparation-1920x1080-e498f94dc7f1-local.json)使用 `6fc02278`。B 同时启用[对象编号复用](gpu-pipeline-ids.md)、多流槽位掩码和 DEF 直接写入。A 仍更新最近对象的引用，但强制走旧查询、旧多流筛选与旧 DEF 写入。两侧共用设备和管线，均未启用后加的整数和布尔视图复用。每窗前 32 帧预热，舍弃末尾不完整的组，所有帧的两侧绘制次数均与切换序列吻合。

| 顺序 | 组数 | B 更快的组数 | 每组 A−B 中位数 ms/帧 | A/B 的 P95 ms |
|---|---:|---:|---:|---:|
| ABBABAAB | 86 | 40 | −0.2125 | 52.7 / 53.4 |
| BAABABBA | 93 | 49 | +0.0250 | 52.0 / 52.7 |

两窗收益方向不同，两窗 B 的 P95 都略高。这组结果无法证明三项改动提升了整机帧率。不能将回放节省比例乘到帧时间上。音乐欠载为零。

复测时按[查表构建说明](lookup-batch.md)准备引擎。视图对照的 `$base` 取 `6fc02278` 的 `web/gpu`，候选取 `8955e836`。浮点写入对照分别取 `bfb1507b` 和 `4740f0c6`，省去 `--registers` 并替换 DEF 数量。以下浏览器命令各需新的输出文件。当前版本的双序测试会在两侧都复用整数和布尔视图，复现表中版本请用 `6fc02278`。

```sh
node tools/perf/program_pass.mjs "$base" . 10 @tests/perf/fixtures/program_walk.json --cpu --same-commands --defaults=1,1 --registers
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -m tools.perf.uniform_profile --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-vlook/candidate --output build/uniform-profile.json
.venv/bin/python -m tools.perf.gpu_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-vlook/candidate --output build/gpu-preparation.json
.venv/bin/python -m tools.perf.constant_soak --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-vlook/candidate --output build/draw-time.json --math --timing
```

### 独立运行与四项联合对照

三次独立运行按表中顺序执行。使用同一查表 Wasm、数学辅助模块、原版镜像、专用存档和 Chrome 159，1920×1080，每次室外转镜 60 秒，无 CPU 采样或路径切换。首轮加载阶段并行跑过回归，正式计时开始前已结束。旧版对照将 `web/gpu/programmable.mjs` 和 `web/host/d3d_draw.mjs` 的本机响应替换为 `831a55e2` 原文，报告附两份摘要。其余运行使用 `8955e836` 的两个文件。复测时可在对应版本分别执行上节最后一条命令并更换输出文件名。

| 版本 | 平均 FPS | 最差 10 秒 FPS | 两窗 P95 ms | 两窗 P99 ms | 超过 50 / 100 ms 帧数 | 音乐欠载 |
|---|---:|---:|---:|---:|---:|---:|
| [新版首轮](../reports/tes4-1.0.228-cb6aa2fb/draw-time-1920x1080-e498f94dc7f1-local.json) | 25.78 | 23.7 | 51.3 / 47.4 | 62.0 / 63.8 | 72 / 4 | 0 |
| [旧版对照](../reports/tes4-1.0.228-cb6aa2fb/draw-control-831a55e2-1920x1080-e498f94dc7f1-local.json) | 30.96 | 28.5 | 38.7 / 33.5 | 47.6 / 43.5 | 12 / 0 | 0 |
| [新版复测](../reports/tes4-1.0.228-cb6aa2fb/draw-repeat-1920x1080-e498f94dc7f1-local.json) | 29.84 | 29.2 | 39.8 / 38.4 | 47.9 / 48.2 | 7 / 0 | 0 |

新版复测 1,792 帧间隔平均 33.51 ms，显式等待和让出分别为 0.144 和 0.172 ms。扣除二者仍比 60 FPS 的预算多 16.53 ms。首轮和复测之间波动大，两个新版结果都低于旧版对照。[历史 31.75 FPS](batch-coverage.md#数学与常量组合独立计时)也不能代表每次启动的水平。音乐欠载计数不评估音质。

[四项联合对照](../reports/tes4-1.0.228-cb6aa2fb/gpu-with-views-1920x1080-e498f94dc7f1-local.json)用 `341c7dcf` 的 `tools.perf.gpu_soak`，在上节双序命令中另加 `--include-views`，更换输出文件名。A 每次构造整数和布尔前缀视图，B 复用视图。两侧都取当前寄存器值，沿用同一设备、管线和寄存器暂存区。用[切换测试](../tests/test_gpu_soak.py)验证 A/B 交替时的分配次数和实际字节。

| 顺序 | B 更快组数 | 每组 A−B 中位数 ms/帧 | A/B 平均 ms | A/B P95 ms | A/B P99 ms |
|---|---:|---:|---:|---:|---:|
| ABBABAAB | 71/118 | +0.1375 | 30.617 / 30.473 | 33.6 / 33.2 | 39.7 / 41.6 |
| BAABABBA | 69/118 | +0.0875 | 30.686 / 30.403 | 34.0 / 33.3 | 44.4 / 39.9 |

两窗平均值、组差中位数和 P95 都支持保留这组改动，第一窗 P99 变差。该轮音乐欠载为零。混合运行的 32.69 FPS 包含两个实现，不能视为新版独立试玩结果。相对 16.67 ms 的整帧预算，节省仍很小。后续优先测试[普通帧分派](walk-cpu.md#普通帧中主热区以外的分派)，并在其他路线复核长帧。

## 管线命中时直接比较绘制参数

[管线查找](../web/gpu/programmable.mjs)用当前绘制包与最近一条记录及桶内记录逐项比较，只在未命中时构造完整描述符。新建记录仍保存混合、模板等字段的数值，模板引用仍在通道内动态设置。对显式传入的顶点流，继续逐个检查槽号、步幅、偏移和缓冲区。每个有效槽号及步幅组合用 `slot * 512 + stride / 4` 表示，值域为 1 到 4,096。每项占 13 位，最多连续拼接四项，共 52 位，可由 JS 数字精确表示。五到八项沿用字符串比较。

以 `8955e836` 的渲染器作为对照。Node v25.6.0，每种条件用 8 个新进程，加载顺序各半，交替预热 3 轮后计时 13 轮。[回放](../tools/perf/program_pass.mjs)核对命令次数、统计与校验和。各列取进程中位数，比例先在同进程计算。五组条件各 8 次均减少了 JS 线程 CPU 时间。室外编号顺序包含 30,377 次绘制，逐条切换使用 5,300 次绘制。

| 条件 | 原 CPU ms | 新 CPU ms | 配对变化 |
|---|---:|---:|---:|
| 室外编号顺序 | 17.204 | 15.603 | −9.8% |
| 同上，变化采样器模式 | 17.388 | 15.966 | −8.0% |
| 同上，VS 与 PS 各 4 个默认值并启用整数和布尔区 | 19.852 | 18.557 | −6.6% |
| 逐条切换，256 种管线 | 3.152 | 2.924 | −7.4% |
| 室外编号顺序，合成双流 | 20.517 | 16.903 | −17.8% |

合成双流在临时夹具内增加槽 7、步幅 8、UV 属性，槽 0 跟随原始步幅与偏移。额外的 6 次双流回放启用混合和模板，19.974 → 17.050 ms，6 次均减少。实际室外多流占比未知。按默认回放的 44 个间隔折算，约省 0.036 ms/间隔。此处未测 Chrome 帧时间或 GPU 执行。

复现默认回放和另外三种单流条件。首个参数为放置基线的临时目录，交换前两个路径可改变加载顺序。

```sh
base=$(mktemp -d)
mkdir -p "$base/web/gpu"
git show 8955e836:web/gpu/programmable.mjs > "$base/web/gpu/programmable.mjs"
cp web/gpu/texture.mjs "$base/web/gpu/"
node tools/perf/program_pass.mjs "$base" . 10 @tests/perf/fixtures/program_walk.json --cpu --same-commands
node tools/perf/program_pass.mjs "$base" . 10 @tests/perf/fixtures/program_walk.json --cpu --same-commands --vary-samplers
node tools/perf/program_pass.mjs "$base" . 10 @tests/perf/fixtures/program_walk.json --cpu --same-commands --defaults=4,4 --registers
node tools/perf/program_pass.mjs "$base" . 10 4 1 256 --cpu --same-commands
rm "$base/web/gpu/programmable.mjs" "$base/web/gpu/texture.mjs"
rmdir "$base/web/gpu" "$base/web" "$base"
```

[缓存测试](../tests/host/program_cache.test.mjs)增加四、五和八个顶点流的步幅边界及恢复。独立的 [draw_prepare](../tools/perf/draw_prepare.py) 实验在查询、选桶和插入三处统一使用列表索引归一化规则，正常绘制路径仍区分实际索引宽度。

### 管线更新后独立运行

[关闭跟踪的室外转镜](../reports/tes4-1.0.228-cb6aa2fb/refscan-draw-time-1920x1080-ec00c32b8cf3-local.json)使用 `9c8b7da6` 的 WebGPU 路径、[延后链接版](reference-scan.md)及相同的数学和扫描开关。按引用扫描复测步骤的最后一条命令运行，输出文件名改为新的路径。

Chrome 159、1920×1080，60.039 秒共有 1,930 个间隔，平均 32.15 FPS。两个 30 秒窗口内的最差滑动 10 秒为 31.7 / 31.5 FPS，P99 为 45.4 / 45.3 ms，最慢 1% 为 15.67 / 17.48 FPS。每个间隔都超过 25 ms。13 帧超过 50 ms，其中第 684 帧 109 ms，显式让出 74.9 ms，收到 64 KiB 音乐页。音乐最低提前量 2,694 ms，欠载 0 次。全窗收到 10,443,547 字节，来自本地资源服务。

[逐帧预算](../tools/perf/frame_budget.py)给出平均 31.108 ms，扣去等待和让出后仍有 30.738 ms。仍有 8 帧的剩余时间超过 50 ms。原先独立运行的 32.66 FPS 与本次来自不同进程，不能凭这两次运行推断管线改动的正负收益。

## 跳过常量缓冲区开头的空隙

批量模式下每次上传从本批第一段常量的对齐地址开始。此前会从上一次上传的末尾开始，两处之间的字节没有任何绘制引用。提交顺序、动态偏移、缓冲区回绕和同一批内部的填充不变。[模拟队列回放](../tests/perf/program_uniforms.test.mjs)在提交时逐条核对 30,377 次绘制的顶点和像素常量，覆盖无默认值、两阶段有默认值、混合整数与布尔寄存器三种布局。每十次绘制提交一次的无默认值用例中，3,066 次上传共传 32,322,784 字节，少传 727,632 字节。该值衡量本机 GPU 队列传输，不涉及网络。

## D3D9 状态设置的参数传递

[120 秒同场交替实测](../reports/tes4-1.0.228-cb6aa2fb/setter-pair-lighting-120s-1920x1080-76eefdad55d6-local.json)使用短视距、简化光照、后台寻路和合并通道。A 将参数装入数组，B 直接传参，涉及八个设备方法，保留原有对象、虚表和参数长度检查。每 30 秒交换顺序，舍弃各窗开头 32 帧及末尾不完整组，逐组比较四个 A 与四个 B。正差表示 B 节省时间。

| 顺序 | B 较快的组数 | 每组 A−B 中位数 ms/帧 | 扣掉显式等待和让出后 | A / B 平均 ms | A / B P99 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| ABBABAAB | 188 / 361 | 0.0495 | 0.02475 | 20.28 / 20.33 | 41.60 / 43.30 |
| BAABABBA | 182 / 365 | −0.00025 | 0.00025 | 20.07 / 19.89 | 34.00 / 32.40 |

B 路径在纳入比较的 2,904 帧中直接传参 9,711,458 次。两种顺序下的平均值和尾部耗时变化方向不同，保留为独立实验。全程混合平均 49.59 FPS，最慢十秒 42.9 FPS。第 5,100 帧耗时最长，为 160 ms，锁缓存命中 95,407 次，显式等待为零，让出 0.2 ms。音乐最低提前量 2,693 ms，欠载为零。游戏 Worker 收到 14,942,208 字节资源页。此处未测独立试玩帧率或音质。

```sh
node --test tests/perf/program_uniforms.test.mjs tests/host/program_cache.test.mjs
.venv/bin/python -B -m unittest tests.test_setter_pair tests.test_frame_setters
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
.venv/bin/python -B -m tools.perf.setter_pair --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome' --from-wasm 01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b --build build/fps-compare-lean/candidate --output build/setter-pair.json
```

## 合并材质遍历与资源跟踪

一个批次内取纹理视图和采样器时，同时记录所引用的原始纹理。这样不需要再为资源冲突检查遍历一次材质。各采样位置只跳过相同底层资源，早先绑定的资源一直保留到提交。即使两个纹理解析到同一视图，或复用并修改了绑定对象，释放任一纹理时也会提交引用它的批次。测试还覆盖首槽未绑定、后续槽已绑定、合并渲染通道及重新绑定的情况。

对照基线为 `b498a257` 的 `web/gpu`。每个进程预热三轮，随后 13 轮交替测量 CPU，取中位数，输入来自 30,377 次绘制的管线顺序，材质和着色器参数为合成数据。四次独立进程按原版先行和新版先行各两次运行。命令计数、校验值和渲染统计逐轮一致。

| 回放 | 原版 CPU ms | 合并后 CPU ms | 合并后更快 |
| --- | --- | --- | ---: |
| 固定采样器 | 17.159 / 16.573 / 16.781 / 18.795 | 19.211 / 15.840 / 15.415 / 17.115 | 3/4 |
| 变化采样器 | 17.992 / 19.629 / 19.452 / 18.102 | 17.796 / 17.667 / 19.181 / 16.816 | 4/4 |
| 再加 DEF 和整数、布尔寄存器 | 21.062 / 20.884 / 20.825 / 21.083 | 20.732 / 20.237 / 20.599 / 20.882 | 4/4 |

固定采样器有一次回退。此处不测真实 GPU 时间。另两项宿主改动为顶点流及索引缓冲按槽位读取，和用已解码的深度范围直接构造独立视口快照。它们不改变批次提交次序。[整轮联测](reduced-graphics.md#简化光照与音乐恢复联测)同时包含音效解码和音乐页调度变化。

在含基线文件的目录上复测时，交换前两个参数可调换顺序。

```sh
node tools/perf/program_pass.mjs "$base" . 10 @tests/perf/fixtures/program_walk.json --cpu --same-commands --vary-samplers --defaults=6,3 --registers
node --test tests/host/program_cache.test.mjs tests/perf/program_uniforms.test.mjs tests/perf/draw_hot.test.mjs
```
