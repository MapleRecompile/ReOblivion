# ReOblivion

经典版 TES IV 的 x86 静态翻译与浏览器运行实验。[实施计划](docs/plan/ReOblivion-static-recompilation-plan.md)描述目标，以下命令用于当前已实现的步骤。完整游戏尚不可运行。

## S0 · 维护环境

从本项目根目录执行。使用 Python 3.11+、Node 22+、emsdk 7.0.5 和同级的 RecompCore 完整 Git 仓库。Core 安装器离线读取 `tools/recompcore.rev`。默认从同级 Core 的 `vendor/recomp-kit` 查找干净的上游版本 `4a7da07447e59f02491484c17e4b35543f50f3dd`。其他位置可显式设置 `RECOMP_KIT_ROOT`。仅本地联调可用 `RECOMP_CORE_ROOT` 覆盖 Core 版本锁。

```sh
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install -r requirements.txt
source ../emsdk/emsdk_env.sh
python3 ../RecompCore/tools/install.py .
python3 tools/doctor.py maintainer
python3 tools/smoke.py --browser
python3 -m unittest discover -s tests
```

`smoke.py` 在临时目录用 Core 的合成 PE 生成 C++ 并编译 Wasm。Node 与 Chrome 均应得到 42。可用 `CHROME` 指定浏览器，省略 `--browser` 只测 Node。该样例不调用游戏。用 `doctor.py build` 单独检查编译器，`doctor.py play` 检查本地启动环境。WebGPU 需在实际浏览器场景另测。

[RecompCore](https://github.com/MapleRecompile/RecompCore) 和 [recomp-kit](https://github.com/veritr1x/recomp-kit) 为外部工具，按各自许可使用。游戏文件、临时分析和派生源码保留在本地，不随仓库提供。
