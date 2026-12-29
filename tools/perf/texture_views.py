"""Replay the programmable texture-view cache using one inline descriptor per texture."""
import argparse
import json
from pathlib import Path
import shutil
from statistics import median
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT,require


def prepare(root):
    shutil.copytree(ROOT/'web/gpu',root/'web/gpu')
    path=root/'web/gpu/programmable.mjs'
    text=path.read_text()
    start=text.index('  function view(texture,mip,single) {')
    end=text.index('  const black=new Map();',start)
    require(text[start:end].count('cache.get(key)')==1,'unexpected view lookup')
    text=text[:start]+"""  function view(texture,mip,single,cube=false) {
    const key=2*mip+(single?1:0);
    const hit=views.get(texture);
    // The common sole view needs no per-texture Map. Preserve Map semantics
    // for signed zero and NaN, and retain every further descriptor.
    if (hit) {
      if (key===hit.key || Object.is(key,hit.key)) return hit.value;
      if (hit.extra?.has(key)) return hit.extra.get(key);
    }
    const desc={baseMipLevel:mip,mipLevelCount:single?1:undefined};
    if (cube) desc.dimension='cube';
    const value=texture.createView(desc);
    if (!hit) views.set(texture,{key,value,extra:null});
    else (hit.extra??=new Map()).set(key,value);
    return value;
  }
"""+text[end:]
    start=text.index('      let cache=views.get(image.texture);')
    end=text.index('    }\n    return blackView',start)
    require(text[start:end].count('cache.get(key)')==1,'unexpected cube lookup')
    text=text[:start]+'      return view(image.texture,image.lod,single,true);\n'+text[end:]
    path.write_text(text)


def shared_mip_fixture(root):
    # Synthetic stress case. Share one GPU texture across all 32 materials
    # of a given slot and vary both LOD and single/multiple mip range.
    shutil.copyfile(ROOT/'tools/perf/program_pass.mjs',root/'program_pass.mjs')
    body=(ROOT/'tools/perf/program_fixture.mjs').read_text()
    marker='    const materials=Array.from('
    old='s,image:{texture:{createView:()=>({})},lod:i&1}'
    require(body.count(marker)==body.count(old)==1,'unexpected material builder')
    body=body.replace(marker,'    const shared=samplers.map(()=>({createView:()=>({})}));\n'+marker)
    (root/'program_fixture.mjs').write_text(body.replace(old,'s,image:{texture:shared[s.index],lod:i%8}'))


def measure(root,repeat,options,*,shared=False):
    bench=root/'program_pass.mjs' if shared else ROOT/'tools/perf/program_pass.mjs'

    values=[]
    for i in range(2*repeat):
        pair=[ROOT,root]
        if i%2:
            pair.reverse()
        cmd=['node',bench,*pair,'10',*options,'--cpu','--same-commands']
        row=json.loads(subprocess.check_output(cmd,cwd=ROOT))
        a,b=row['medianMs'][::(-1 if i%2 else 1)]
        values.append((a,b,b/a))
    a,b,ratio=map(median,zip(*values))
    print('shared' if shared else 'normal',*options,round(a,3),round(b,3),round((ratio-1)*100,2),sum(a>b for a,b,_ in values),
          '/',len(values),flush=True)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--pairs',type=int,default=4)
    args=cli.parse_args()
    require(0<args.pairs<=20,'invalid pairs')
    with TemporaryDirectory() as folder:
        root=Path(folder)
        prepare(root)
        trace='@tests/perf/fixtures/program_walk.json'
        for options in ([trace],[trace,'--vary-samplers','--defaults=6,3','--registers'],['4','1','256']):
            measure(root,args.pairs,options)
        shared_mip_fixture(root)
        measure(root,args.pairs,[trace,'--vary-samplers','--defaults=6,3','--registers'],shared=True)
