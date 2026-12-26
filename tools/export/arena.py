"""Derive a sealed larger fixed-arena trial without replacing the base profile."""
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, PROFILE, require, layout, BASE, SIZE
from tools.core_loader import activate
from tools.build_client import snapshot, sha
from tools.export.probe import save


def derive(source, output, mib):
    activate()
    manifest=snapshot(source)
    require(manifest['profile']==PROFILE and manifest.get('observedSha256') and
            'arenaMiB' not in manifest,'expected reviewed 512 MiB snapshot')
    require(mib in (768,1024),'unsupported arena trial')
    require(not output.is_symlink() and not output.resolve().is_relative_to(source.resolve()),
            'invalid output')
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        dest=Path(tmp)/'trial'
        shutil.copytree(source,dest)
        meta=dest/'initializers/initializers.json'
        data=json.loads(meta.read_bytes())
        stack=data['layout']['stackReserve']
        require(data['layout']==layout(BASE,SIZE,stack),'unexpected original layout')
        data['layout']=layout(BASE,SIZE,stack,mib)
        save(meta,data)
        header=dest/'include/layout.h'
        code=header.read_text()
        original='#define GUEST_SIZE 536870912u'
        require(code.count(original)==1,'unexpected arena constant')
        header.write_text(code.replace(original,f'#define GUEST_SIZE {mib<<20}u'))
        for file in (meta,header):
            manifest['files'][file.relative_to(dest).as_posix()]=sha(file)
        manifest['arenaMiB']=mib
        manifest['arenaSourceSha256']=sha(source/'manifest.json')
        manifest['generator']['tools/export/arena.py']=sha(Path(__file__))
        save(dest/'manifest.json',manifest)
        require(snapshot(dest)==manifest,'incomplete arena snapshot')
        if output.exists():
            require(snapshot(output)==manifest,'different arena snapshot present')
        else:
            dest.rename(output)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--source',type=Path,default=ROOT/'generated/refined')
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--mib',type=int,choices=(768,1024),required=True)
    args=cli.parse_args()
    derive(args.source,args.output,args.mib)
