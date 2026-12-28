# 试玩页个人设置

在游戏的选项菜单修改字幕，退出菜单并等游戏完成写入。重开同一浏览器配置下、同一地址和端口的页面即可读回。将鼠标停留在 FPS 上查看个人设置版本。每次写入都会递增，一次操作可能写多次。

试玩 Worker 为 1.0.228 原版和各个 Mod 锁文件指纹分别打开 IndexedDB 的 `ReOblivion-profiles/ini`。更换插件顺序或内容会切换配置，切回原配置可取回原设置。带宽档位不参与分区。INI 与 ESS 独立，[备份存档](save-backups.md)不包含 INI。清除站点数据会同时清理两者。

首次启动使用原版模板，后续由运行时使用已保存的字节。当前支持原版英文 INI 的既有键，设置能保存不代表渲染器已实现所有画质选项。遇到冲突、配额不足或其它写入错误时，页面会报告失败。两个标签页同时修改时，过期版本不能覆盖新版本。重新打开页面后再修改。

## 本机验收

```sh
REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img .venv/bin/python -m tools.accept_play_settings --report \
  --chrome '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'
```

[独立 Chrome 记录](../reports/tes4-1.0.228-cb6aa2fb/play-settings-restart-local.json)使用临时配置，通过试玩页 Worker 和原版菜单点击切换普通字幕。首轮从 0 改到 1，设置版本从 0 增至 2。关闭 Chrome 再打开，读到版本 2，反向点击改回 0，版本增至 3。两次核对菜单回调、复选框图形和界面音效播放事件。此项不测试扬声器输出。
