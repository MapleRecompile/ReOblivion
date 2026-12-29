import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {prepareProgram} from '../../tools/perf/program_fixture.mjs';

for (const defaults of [[0,0],[6,3]])
test('queued VS/PS bytes of every outdoor fixture draw with DEF counts '+defaults,async()=>{
  const trace=JSON.parse(await readFile(new URL('fixtures/program_walk.json',import.meta.url)));
  const ids=Uint8Array.from(trace.runs.flatMap(([id,n])=>Array(n).fill(id)));
  assert.equal(ids.length,trace.draws);
  const gpu=Buffer.alloc(1024*1024),pending=[];
  let offsets,checked=0,wraps=0,last=0;
  function inspect({device,pass,packet}) {
    const {setBindGroup,drawIndexed,end}=pass;
    const {writeBuffer,submit}=device.queue;
    pass.setBindGroup=(...args)=>{
      offsets=Array.from(args[2]);
      setBindGroup(...args);
    };
    pass.drawIndexed=(...args)=>{
      // Independent expected snapshot at draw time, before the next bank
      // mutation. The mock GPU sees only the later queue writes.
      const vs=Buffer.alloc(784);
      vs.set(packet.constants.vs.F.subarray(0,768));
      vs.writeFloatLE(packet.viewport[2],768);
      vs.writeFloatLE(packet.viewport[3],772);
      const ps=Buffer.from(packet.constants.ps.F.subarray(0,192));
      for (const [bytes,shader] of [[vs,packet.vs],[ps,packet.ps]]) {
        for (const {register,values} of shader.result.reflection.floatDefaults)
          values.forEach((v,j)=>bytes.writeFloatLE(v,16*register+4*j));
      }
      pending.push({offsets,vs,ps});
      drawIndexed(...args);
    };
    pass.end=()=>{offsets=undefined;end();};
    device.queue.writeBuffer=(buffer,offset,source,start,n)=>{
      if (offset<last) wraps++;
      last=offset+n;
      gpu.set(source.subarray(start,start+n),offset);
      writeBuffer(buffer,offset,source,start,n);
    };
    device.queue.submit=commands=>{
      for (const {offsets:[v,p],vs,ps} of pending) {
        assert.ok(vs.equals(gpu.subarray(v,v+vs.length)),'VS draw '+checked);
        assert.ok(ps.equals(gpu.subarray(p,p+ps.length)),'PS draw '+checked);
        checked++;
      }
      pending.length=0;
      submit(commands);
    };
  }
  const run=await prepareProgram('.',trace.samplers,ids,10,{vary:true,inspect,defaults});
  try {
    const {calls}=run.run();
    assert.equal(checked,trace.draws);
    assert.equal(checked,calls.draw);
    assert.ok(wraps>1);
  } finally {run.close();}
});
