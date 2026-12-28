# 按入口访问频率扩展室外热区

之前的 [723 区构建](walk-chrome.md#更新译块后的双向实绘对照)按区内静态边选址。单块返回、动态目的地较多的块及跨区调用也会频繁进入冷区。新试验把同一源 PC 发往不同目的地的样本相加。只在第一半样本命中至少两次且位于现有路由页范围内时加入该 PC。保留所有原热块。完整地址匹配、客体指令、预算、故障、单步路径和冷区回退规则沿用现有构建器。源映射、基线驱动与热区文件摘要不符就拒绝扩展。

[选址记录](../reports/tes4-1.0.228-cb6aa2fb/walk-visits.json)由 `be6dc3f5` 读取同一闸门快存，跳过室外首个步行间隔，43 个间隔共 30,551 次绘制。退役块采样周期为 128，总共 732,696 个样本，按执行次序均分。添加 3,990 个入口，合计 9,042 个入口、1,439 个区。前半段命中 29,226 / 33,190 个原冷区样本，后半段命中 26,662 / 33,608 个，约 79.3%。覆盖率不等于可消除的分派时间。

独立候选 `ad8d5668` 为 128,036,627 字节，比原 723 区构建多 1,926,910 字节。384 个对象只有 driver.cpp 与 regions.cpp 的摘要改变。用 603 个安全寄存器入口、四种寄存器初值比对，2,412 个单步和 349 个双步通过。其中 1,864 个单步需要宽索引。另通过 112 项实际 Wasm 启动后回归。双步仅检查同区内可以安全继续执行的后继。

## 复现

在已有 723 区源码与构建的本机运行。选址可复用报告。独立复采样可将输出写到临时目录，再替换 `selection` 变量。重采样受每次运行路线和执行时序影响。

```sh
export REOBLIVION_IMAGE=../retro-gaming-site/game/oblivion.img
export key=01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b
work=$(mktemp -d)
selection=reports/tes4-1.0.228-cb6aa2fb/walk-visits.json
# .venv/bin/python -m tools.perf.visit_regions build/fps-wide/source build/fps-wide/candidate \
#   --from-wasm "$key" --minimum 2 --output "$work/visits.json"
.venv/bin/python -m tools.perf.steady_regions --source build/fps-wide/source \
  --expand "$selection" --output "$work/source"
JOBS=1 .venv/bin/python -m tools.build_client --source "$work/source" \
  --output "$work/candidate" --cache build/obj-cache
node tools/perf/steady_wide.mjs build/fps-wide/candidate "$work/candidate" "$work/source" "$selection"
node tests/post_window.mjs "$work/candidate"
```
