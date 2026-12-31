# 试玩页个人设置

在主菜单打开 Options，修改 Gameplay、Video、Audio 或 Controls 后点 Return 退出相应页面，等写入完成再关闭标签页。重开同一浏览器配置下、同一地址和端口的页面即可读回。将鼠标停留在 FPS 上查看个人设置版本。每次写入都会递增，一次操作可能写多次。

试玩 Worker 为 1.0.228 原版和各个 Mod 锁文件指纹分别打开 IndexedDB 的 `ReOblivion-profiles/ini`。更换插件顺序或内容会切换配置，切回原配置可取回原设置。带宽档位不参与分区。INI 与 ESS 独立，[备份存档](save-backups.md)不包含 INI。清除站点数据会同时清理两者。

首次启动使用原版模板，后续由运行时使用已保存的字节。游戏通过原生 INI 接口写入玩法和按键，也能在已有分节内补入模板缺少的键。音量、显示和鼠标设置在退出子菜单时按页保存，只写入有变化的值。遇到冲突、配额不足或其它写入错误时，页面会报告失败。两个标签页同时修改时，过期版本不能覆盖新版本。重新打开页面后再修改。

亮度通过 Direct3D 9 的三通道 Gamma 表作用于最终画面。新配置默认使用 1024×768，已有配置保留上次保存的分辨率。Video 中切换 640×480、800×600 或 1024×768 会立即更新画面和鼠标位置，点 Return 保存。部分其他画质设置仍需按游戏提示重启。

**Options → Video** 默认启用 **Shadows on Grass** 和 **HDR Lighting**，**Shadow Filtering** 默认为 **High**。原版 HDR 与 Bloom、MSAA 互斥，因此默认关闭后两项。旧版试玩器保存的配置若同时缺少 `bShadowsOnGrass` 和 `iShadowFilter`，载入时也会应用这些默认值，保留原来的分辨率和其他个人设置。下次保存设置时一并写入。之后可自由切换三项，点 **Return** 保存，并按游戏提示重新载入页面。

在 **Options → Video** 底部的 **Anti-aliasing** 选择 **4x** 或 **Off**。点 **Return** 保存后，重新载入同一地址。下一次创建设备时，游戏会读取 `Display` 下的 `iMultiSample`。原版菜单将 HDR 与 MSAA 视为互斥，选择 4× 时可能提示关闭 HDR。试玩器不会自动修改已有配置来开启 MSAA。

试玩器按个人配置读取视距、高草、远景建筑和树木、水面反射、树冠阴影、高光与水深。旧命令中的 `--short-distance`、`--reduced-graphics` 和 `--reduced-lighting` 不再覆盖这些设置。原版菜单中其他灰色选项仍受设备能力限制。

## 构建与性能版兼容

试玩器通过 D3D9 的扩展 Shader Model 2 能力选择原版第 5 档着色器，使用 WebGPU 的 `rgba16float` 纹理支持 HDR 渲染、混合与过滤。诊断程序仍可使用原来的设备配置。

新生成的 post-window 构建包含着色器档位分支、Video 点击分支、HDR 冲突提示和重置键位回调。保留 418733 个基本块的旧版 `generated/post` 或锁定该版本的性能构建时，需要用前两条命令生成新版补充模块。使用 Emscripten 7.0.5。

```sh
.venv/bin/python -m tools.export.refine --post-window --source generated/arena1024 --output generated/video
.venv/bin/python -m tools.export.menu_blocks
JOBS=6 .venv/bin/python tools/build_client.py --source generated/video --output build/video --cache build/obj-cache
```

第二条命令核对两份源码映射和编译结果，生成仅供本机使用的 `web/host/menu_blocks_local.mjs`。其中 332 个基本块来自菜单和着色器分支，另有 42 个基本块覆盖抓取物体时用到的 Havok 鼠标弹簧动作。4,179 块来自[命令表、解析器和已核对的回调](aot-gaps.md#控制台执行与参数解析)。[虚表复核](aot-gaps.md#虚表候选复核)再补充 9,427 块。首次遇到相应未映射入口时加载并校验模块，其余未知入口仍会中断。新版 post-window 构建自带菜单分支，仍需该文件补充物理方法与控制台命令。最后一条命令生成独立的完整构建，不会替换性能版。

## 本机验收

使用临时 Chrome 配置操作四个子菜单，检查 46 个 INI 键、游戏内存里的实际阴影过滤档位与 HDR 状态、Gamma 表和重启后的 WebGPU 缓冲区尺寸及采样数。测试还会处理键位重置确认和画质提示。以下命令针对独立构建，移除 `--build build/video` 则测试默认的 `build/post`。

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m tools.accept_play_settings \
  --options --batch --build build/video --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

只测试普通字幕的双向切换可执行以下命令。


```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m tools.accept_play_settings --report \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

[独立 Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/play-settings-restart-local.json)使用临时配置，通过试玩页 Worker 和原版菜单点击切换普通字幕。首轮从 0 改到 1，设置版本从 0 增至 2。关闭 Chrome 再打开，读到版本 2，反向点击改回 0，版本增至 3。两次核对菜单回调、复选框图形和界面音效播放事件。此项不测试扬声器输出。
