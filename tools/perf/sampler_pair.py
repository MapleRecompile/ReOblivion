"""Install an alternating sampler trial in a disposable renderer route."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import require

PATH='/web/gpu/programmable.mjs'


def install(routes):
    mime,read=routes[PATH]
    original=read().decode()
    with TemporaryDirectory() as folder:
        copy=Path(folder)/PATH[1:]
        copy.parent.mkdir(parents=True)
        copy.write_text(original)
        delta=Path(__file__).with_name('draw_hot.patch').read_bytes()
        subprocess.run(['git','apply','--no-index','-'],input=delta,cwd=folder,check=True)
        source=copy.read_text()
    # Keep the original branch intact. B counts a slot hit only when both
    # resources can bypass resolution. Encoder flushes still invalidate views.
    begin='    let pos=2;'
    start='    let pos=2,index=0;'
    end='    row.group??=bindGroup(row);'
    require(original.count(begin)==source.count(start)==original.count(end)==source.count(end)==1,
            'unexpected sampler loop')
    plain=original[original.index(begin):original.index(end)]
    hot=source[source.index(start):source.index(end)]
    for old,new in [
        ('let texture=slot.texture,sampler=slot.sampler;', 'let texture=slot.texture,sampler=slot.sampler,reuse=true;'),
        ('texture=cube?cubeView', 'reuse=false; texture=cube?cubeView'),
        ('sampler=sample(item);', 'reuse=false; sampler=sample(item);'),
        ('pos+=2;', 'pos+=2; if (reuse) hits++; else misses++;')]:
        require(hot.count(old)==1,'unexpected sampler branch')
        hot=hot.replace(old,new)
    body=source[:source.index(start)]+'    if (enabled) {\n'+hot+'    } else {\n'+plain+'    }\n'+source[source.index(end):]
    require(body.count('stats.draws++;')==1,'unexpected draw counter')
    body=body.replace('stats.draws++;','stats.draws++; if (enabled) completed++;')
    body="""let enabled=false,hits=0,misses=0,completed=0;
export function selectSamplerTrial(on) { enabled=on; }
export function samplerStats() { return {hits,misses,completed}; }
"""+body
    routes[PATH]=(mime,lambda:body.encode())
