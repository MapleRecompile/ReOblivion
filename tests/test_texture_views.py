from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf.texture_views import prepare


class TextureViewTrial(unittest.TestCase):
    def test_private_renderer_revisits_primary_and_overflow_views(self):
        fixture=(ROOT/'tests/host/program_cache.test.mjs').read_text()
        setup=fixture[:fixture.index("test('an unbound programmable cube")]
        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            prepare(host)
            probe=host/'tests/host/probe.mjs'
            probe.parent.mkdir(parents=True)
            probe.write_text(setup+"""
for (const type of ['2d','cube']) {
  test('reuse every '+type+' LOD and range after wrapper mutations',async t=>{
    const {draw,renderer,packet,groups}=setup(t,{batch:true});
    const item=packet.images[0],created=[[],[]];
    const textures=created.map(log=>({createView(options){
      log.push(options);
      return {options};
    }}));
    item.s.type=type;
    item.image={texture:textures[0],layout:{cube:type==='cube'},lod:0};
    for (const i of [0,1,0,1]) {
      item.image.texture=textures[i];
      for (const lod of [2,0,1,7,0,7,2]) {
        item.image.lod=lod;
        for (const mip of [0,2,0]) {
          item.mip=mip;
          await draw();
        }
      }
    }
    for (const log of created) assert.deepEqual(log,[2,0,1,7].flatMap(baseMipLevel=>
      [1,undefined].map(mipLevelCount=>({baseMipLevel,mipLevelCount,
        ...(type==='cube'?{dimension:'cube'}:{})}))));
    assert.equal(groups.length,16);
    renderer.close();
  });
}
""")
            subprocess.run(['node','--test',probe],check=True,cwd=host)
