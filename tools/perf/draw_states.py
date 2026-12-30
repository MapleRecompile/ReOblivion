"""Count GPU state repetitions and uploads on the 44-interval Chrome walk."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior
from tools.analyze.pe import require


def instrument(routes):
    def edit(name, changes):
        mime, load = routes[name]
        code = load().decode()
        for old, new, *number in changes:
            require(code.count(old) == (number[0] if number else 1), 'unexpected GPU probe site ' + old)
            code = code.replace(old, new)
        routes[name] = mime, lambda: code.encode()

    routes['/tools/perf/draw_states.mjs'] = ('text/javascript', Path(__file__).with_suffix('.mjs').read_bytes)
    edit('/web/gpu/programmable.mjs', [
        ('const {pass}=open;', 'globalThis.gpuProbe.draw(open,row,offsets,packet,target); const {pass}=open;'),
        ('finishLink(row,vs,linkStrip(', 'globalThis.gpuProbe.counts.pipelines++; finishLink(row,vs,linkStrip('),
        *[(f'pass.set{name}(', f'(globalThis.gpuProbe.counts.{key}Calls++,pass).set{name}(', sites)
          for name, key, sites in [('BindGroup', 'bind', 2), ('StencilReference', 'stencil', 1),
                                   ('ScissorRect', 'scissor', 2)]],
    ])
    edit('/web/gpu/display.mjs', [
        ('flush(buffer);device.queue.writeBuffer(buffer,offset,data);',
         'globalThis.gpuProbe.counts.bufferWrites++; globalThis.gpuProbe.counts.bufferBytes+=data.length; '
         'flush(buffer);device.queue.writeBuffer(buffer,offset,data);')])
    edit('/tests/host/save_scene.mjs', [
        ('const pending=new Set(),times=[];', """const pending=new Set(),times=[];
  const {drawStates}=await import('/tools/perf/draw_states.mjs');
  const gpu=globalThis.gpuProbe=drawStates();"""),
        ('player?.present(rt,trace.sceneSwaps);', '''player?.present(rt,trace.sceneSwaps);
        gpu.mark(trace.sceneSwaps-player.quest.controlsAt-exterior.options.detour.record.exterior?.down,target);'''),
        ('return exterior.finish({','return {drawStates:gpu.rows,...await exterior.finish({'),
        ('audio:action.audio});','audio:action.audio})};')])
    return routes


def summarize(data):
    rows = data['drawStates']
    require(len(rows)==len(data['walkPrograms'])==44,'missing intervals')
    for row, draws in zip(rows, data['walkPrograms']):
        require(all(type(n) is int and n>=0 for n in row.values()) and row['draws']==draws and
                0<row['uploads']<=row['submissions']<=draws and row['writes']<=2*draws,
                'inconsistent GPU counters '+str(row))
        for key in ('bind','stencil','scissor'):
            requested = draws if key=='bind' else row[key+'Requests']
            require(row[key+'Repeats']<=requested and
                    requested-row[key+'Repeats']<=row[key+'Calls']<=requested,
                    'inconsistent '+key+' calls')
    return dict(mode=data['mode'],wasm=data['wasmSha256'],browser=data['browser'],timing=data['timing'],
                totals={k:sum(row[k] for row in rows) for k in rows[0]}, rows=rows)


if __name__=='__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--dispatch',type=Path)
    cli.add_argument('--output',required=True,type=Path)
    args = cli.parse_args()
    serve = accept_exterior.server_routes
    with patch.object(accept_exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw))):
        data = accept_exterior.check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,dispatch=args.dispatch)
    result = summarize(data)
    args.output.write_text(json.dumps(result,indent=2)+'\n')
    print(result['timing'],result['totals'])
