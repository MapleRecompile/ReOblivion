# 桌面播放器构建与发布

[工作流](../.github/workflows/build.yml) 从 Git 跟踪的 [静态翻译源码](../generated/release/) 编译主引擎和菜单扩展。CI 和本地编译不需要游戏安装目录、镜像、EXE、RecompCore 检出或已编译的游戏模块。安装和存档说明见[玩家指南](player.md)。

## 从干净检出构建

使用 Linux 或 macOS、Python 3.14、Node.js 24+，先激活 emsdk 7.0.5。

```sh
JOBS=4 ./build.sh wasm
node tests/scene_routes.mjs
python3 -B tools/package_web.py
python3 -B tests/portable.py build/ReOblivion-wasm.zip
```

[发布构建](../tools/build_release.py) 调用现有快照校验和编译器。默认无对象缓存。本机开发可用 `python3 -B -m tools.build_release --cache build/obj-cache`。输出位于 `build/release/`，与实验目录分开。[打包脚本](../tools/package_web.py) 校验选定的引擎摘要，打包 Web 宿主、菜单模块、布局、导入表、资源清单、依赖、许可与启动器。归档中仅创建空的 `oblivion/`，不会遍历本地游戏目录。

[场景执行路径](../tools/scene_routes.py)在临时目录中从已校验的原分片提取译块，按[开场分组](../tools/perf/opening_routes.json)和[市场区补充分组](../tools/perf/market_routes.json)生成第二个入口 `run_scene`。原有 `run`、冷区分片和源码快照保留。编译和打包使用 [opening 摘要](../tools/perf/dispatch_builds.json)。旧的 `stack-single` 摘要仍指向历史实验的对照构建。分组来源、回退条件与测量见[开场牢房](prison-draws.md)和[帝都市场区](market-district.md)。

## 验证和发布

PR、分支推送、v 开头的标签和手动运行均触发构建。Linux 和 Windows 分别下载同一个 ZIP，核对 SHA-256 后在含空格的临时目录解压。[验收脚本](../tests/portable.py) 运行 Wasm 入口探针、检查缺文件和摘要错误提示，并用合成数据验证启动脚本、回环 HTTP 服务、资源页和压缩引擎 Range 请求。该测试不涉及真实 GPU 渲染或完整游戏流程。

仅本仓库 main 推送可发布。验证通过后，release 作业核对 ZIP 摘要和远端 main HEAD，跳过被后续提交取代的版本。它把已测 ZIP 和校验文件上传到以运行号和重试号命名的 [Release](https://github.com/MapleRecompile/ReOblivion/releases)，标记 Latest。只有该作业拥有 contents 写权限。

## 更新翻译源码

维护者已有匹配的 `generated/post`、`generated/video` 和分析环境时，可执行以下命令在新目录生成候选。发布构建本身不需要执行这一步。

```sh
.venv/bin/python -B -m tools.export.release build/source-candidate
```

[导出器](../tools/export/release.py) 在 post 上应用 1,439 区、点积、成对存储和栈合并优化，另从 video 提取 332 个菜单基本块，连同鼠标弹簧、控制台、回调和虚函数生成 16,208 块的[补充模块](aot-gaps.md#虚表候选复核)。提交生成源码时同步更新同目录的 `blocks.jsonl`。引擎初始化表含原版程序段，用于还原初始内存。只维护选定的 `engine/` 与 `menu/`，保留上游声明。变更后检查 manifest 与生成文件的一致性、入口和布局，核对 [引擎](../tools/perf/dispatch_builds.json) 和 [菜单模块](../tools/export/menu_blocks.py) 的摘要，再更新发布树和相关校验。游戏资源、存档、开发构建和对象缓存不入库。

## 资源大小

英文经典版 1.0.228 的 65 个玩家文件总计 4,657,115,919 字节。[Rice v3](../reports/tes4-1.0.228-cb6aa2fb/packs-sound-rice.json) 压缩对象共 4,368,818,440 字节，加上目录和索引共 4,374,678,753 字节。桌面版直接读取玩家的原始文件，无需生成压缩包。
