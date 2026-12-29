import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {prepareProgram} from '../../tools/perf/program_fixture.mjs';

for (const [defaults,registers] of [[[0,0],false],[[6,3],false],[[1,1],true]])
test('queued VS/PS bytes of every outdoor fixture draw with DEF counts '+defaults,async()=>{
  const trace=JSON.parse(await readFile(new URL('fixtures/program_walk.json',import.meta.url)));
  const ids=Uint8Array.from(trace.runs.flatMap(([id,n])=>Array(n).fill(id)));
  assert.equal(ids.length,trace.draws);
  const gpu=Buffer.alloc(1024*1024),pending=[];
  let offsets,checked=0,wraps=0,last=0,skipped=0,uploaded=0;
  function inspect({device,pass,packet}) {
    if (registers) {
      packet.constants.vs.I.fill(1);
      packet.constants.vs.B.fill(2);
      packet.constants.ps.I.fill(3);
      packet.constants.ps.B.fill(4);
    }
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
      function fill(bytes,bank,n) {
        const f=registers?n-32:n;
        bytes.set(bank.F.subarray(0,f));
        if (registers) {
          bytes.set(bank.I.subarray(0,16),f);
          bytes.set(bank.B.subarray(0,16),f+16);
        }
      }
      fill(vs,packet.constants.vs,768);
      vs.writeFloatLE(packet.viewport[2],768);
      vs.writeFloatLE(packet.viewport[3],772);
      const ps=Buffer.alloc(192);
      fill(ps,packet.constants.ps,192);
      for (const [bytes,shader] of [[vs,packet.vs],[ps,packet.ps]]) {
        for (const {register,values} of shader.result.reflection.floatDefaults)
          values.forEach((v,j)=>bytes.writeFloatLE(v,16*register+4*j));
      }
      pending.push({offsets,vs,ps});
      drawIndexed(...args);
    };
    pass.end=()=>{offsets=undefined;end();};
    device.queue.writeBuffer=(buffer,offset,source,start,n)=>{
      if (offset<last) {
        wraps++;
        assert.equal(offset,0);
        last=0;
      }
      assert.equal(offset,Math.ceil(last/256)*256);
      assert.equal(start,offset);
      assert.ok(n>0);
      skipped+=offset-last;
      uploaded+=n;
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
  const run=await prepareProgram('.',trace.samplers,ids,10,{vary:true,inspect,defaults,registers});
  try {
    const {calls,stats}=run.run();
    assert.equal(stats.uploadBytes,uploaded);
    assert.ok(skipped>0);
    assert.equal(checked,trace.draws);
    assert.equal(checked,calls.draw);
    assert.ok(wraps>1);
  } finally {run.close();}
});
