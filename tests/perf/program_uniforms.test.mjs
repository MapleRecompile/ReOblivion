import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {prepareProgram} from '../../tools/perf/program_fixture.mjs';
import {packConstants,programRenderer} from '../../web/gpu/programmable.mjs';

for (const [defaults,registers] of [[[0,0],false],[[6,3],false],[[1,1],true]])
test('queued VS/PS bytes of every outdoor fixture draw with DEF counts '+defaults,async()=>{
  const trace=JSON.parse(await readFile(new URL('fixtures/program_walk.json',import.meta.url)));
  const ids=Uint8Array.from(trace.runs.flatMap(([id,n])=>Array(n).fill(id)));
  assert.equal(ids.length,trace.draws);
  const gpu=Buffer.alloc(1024*1024),pending=[];
  let offsets,checked=0,wraps=0,last=0;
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
  const run=await prepareProgram('.',trace.samplers,ids,10,{vary:true,inspect,defaults,registers});
  try {
    const {calls}=run.run();
    assert.equal(checked,trace.draws);
    assert.equal(checked,calls.draw);
    assert.ok(wraps>1);
  } finally {run.close();}
});

// Snapshot bind group descriptors at creation and dynamic offsets at bind,
// but read GPU memory only at submit. A later draw must never overwrite
// the bytes of an earlier draw, even across passes on the same encoder.
function recordingDevice(alignment) {
  const events=[],draws=[];
  let wraps=0,high=0;
  const device={
    limits:{minUniformBufferOffsetAlignment:alignment},
    createBuffer:({size})=>({data:new Uint8Array(size).fill(0xcd),destroy(){}}),
    createBindGroup:({entries})=>entries.slice(0,2).map(e=>({...e.resource})),
    createBindGroupLayout:()=>({}),createPipelineLayout:()=>({}),createShaderModule:()=>({}),
    createRenderPipelineAsync:async()=>({}),createSampler:()=>({}),
    createCommandEncoder() {
      const work=[];
      return {beginRenderPass() {
        let current;
        work.push('pass');
        return {setPipeline(){},setViewport(){},setVertexBuffer(){},setIndexBuffer(){},end(){},
          setBindGroup(slot,bindings,offsets,start=0) {
            current=bindings.map(({buffer,offset=0,size},i)=>{
              offset+=offsets?.[start+i]??0;
              assert.equal(offset%alignment,0);
              assert.ok(offset+size<=buffer.data.length);
              return {buffer,offset,size};
            });
          },
          drawIndexed(){assert.ok(current);work.push(current);}};
      },finish:()=>work};
    },
    queue:{
      writeBuffer(buffer,offset,bytes,start=0,n=bytes.length) {
        const data=bytes.slice(start,start+n);
        assert.equal(data.length,n);
        if (offset<high) wraps++;
        high=offset+n;
        // Include padding left between aligned snapshots in the comparison.
        events.push(['write',offset,data]);
        buffer.data.set(data,offset);
      },
      submit(commands) {
        events.push('submit');
        for (const work of commands) for (const command of work) {
          if (command==='pass') {events.push(command);continue;}
          events.push(command.map(b=>b.offset));
          draws.push(command.map(({buffer,offset,size})=>buffer.data.slice(offset,offset+size)));
        }
      }
    }
  };
  return {device,events,draws,wraps:()=>wraps};
}

function shader(kind,n,registers=false,defaults=false) {
  const vertex=kind==='vertex',extra=registers?16:0;
  const reflection={kind,version:{major:2},floatRegionBytes:n,intRegionBytes:extra,boolRegionBytes:extra,
    uniformBytes:n+2*extra+(vertex?16:0),samplers:[],floatDefaults:[],intDefaults:[],boolDefaults:[]};
  if (vertex) Object.assign(reflection,{viewportOffset:n+2*extra,inputs:[{usage:0,usageIndex:0,location:0}]});
  else reflection.colorOutputs=[0];
  if (defaults) {
    reflection.floatDefaults.push({register:0,values:[-0,1,2,-3]});
    reflection.intDefaults.push({register:0,values:[0xffffffff,1,2,3]});
    reflection.boolDefaults.push({register:2,value:true});
  }
  return {result:{reflection}};
}

async function replay(alignment,mergePasses,directUniforms) {
  const capture=recordingDevice(alignment);
  const renderer=programRenderer(capture.device,{batch:true,capacity:2819,mergePasses,directUniforms});
  const bank=()=>({F:new Uint8Array(1024),I:new Uint8Array(64),B:new Uint8Array(64)});
  const target={rtv:{},dsv:{}},expected=[];
  const packet={stride:12,elements:[[0,0,2,0,0,0]],images:[],constants:{vs:bank(),ps:bank()},
    viewport:[0,0,640,480,0,1],cull:2,compare:4,mask:7,vertices:{buffer:{}},indices:{buffer:{}},
    offset:0,start:0,base:0,primitives:3,indexSize:2,write:true};
  const layouts=[[768,192],[32,16],[736,160,true,true],[0,0,true],[32,32,true],[768,192]];
  const programs=layouts.map(([v,p,i,d])=>({vs:shader('vertex',v,i,d),ps:shader('pixel',p,i,d)}));
  const vsDef={register:42,values:[1,-0,3,4]},psDef={register:3,values:[5,6,7,8]};
  programs[5].vs.result.reflection.floatDefaults.push(vsDef);
  programs[5].ps.result.reflection.floatDefaults.push(psDef);
  const translator={linkShaderSemantics:()=>({ok:true}),specializeShader({reflection}) {
    const pos=reflection.uniformBytes;
    return {ok:true,reflection:{...reflection,alphaTestOffset:pos,uniformBytes:pos+16}};
  }};
  async function draw(layout) {
    Object.assign(packet,programs[layout]);
    const issue=()=>renderer.draw(target,translator,packet);
    let result=issue();
    if (result.pending==='io') {await result.ready;result=issue();}
    assert.equal(result,0);
    expected.push(['vs','ps'].map(k=>{
      const alpha=k==='ps'?packet.alphaTest:undefined;
      const ref=alpha?translator.specializeShader(packet[k].result).reflection:packet[k].result.reflection;
      return packConstants(new Uint8Array(ref.uniformBytes),ref,packet.constants[k],
        packet.viewport[2],packet.viewport[3],alpha);
    }));
  }
  const {vs,ps}=packet.constants;
  const word=(bank,x,at=0)=>new DataView(bank.F.buffer,bank.F.byteOffset).setUint32(at,x,true);
  for (const bits of [0,0x80000000,0x7f800001,0x7fc00001,0xffc00001,0x7f800000]) {
    word(vs,bits);
    word(ps,bits,188);
    await draw(0);
    await draw(0);
  }
  assert.equal(renderer.directCount()>0,directUniforms);
  for (const [bank,reg] of [[vs,20],[vs,42],[ps,3]]) {
    word(bank,0xff800001,reg*16);
    await draw(0);
    word(bank,0x80000000,reg*16);
    await draw(0);
  }
  await draw(5);
  word(vs,0xff800002,42*16);
  word(ps,0x7f800003,3*16);
  await draw(5);
  word(vs,0x7fc00002,20*16);
  word(ps,0x7fc00003);
  await draw(5);
  vsDef.values=new Float32Array([0,-0,1,2]);
  new Uint32Array(vsDef.values.buffer)[0]=0x7f800055;
  await draw(5);
  // Invalid DEF writes must be bounded by the shader's own uniform,
  // even if the upload arena has space beyond that shader's slice.
  psDef.register=12;
  word(ps,0xff800044);
  await assert.rejects(draw(5),RangeError);
  psDef.register=3;
  await draw(5);
  let frozen;
  for (let i=0;i<36;i++) {
    if (i===6 || i===26) {
      frozen=renderer.directCount();
      renderer.setDirectUniforms(false);
    }
    if (i===12 || i===30) {
      assert.equal(renderer.directCount(),frozen);
      renderer.setDirectUniforms(directUniforms);
    }
    if (i===20) renderer.setMergePasses(!mergePasses);
    if (i%3===0) target.rtv={};
    if (i%7===0) renderer.flush();
    // Switch between aligned and unaligned banks backed by the same bytes.
    if (i===4 || i===13) for (const b of [vs,ps]) for (const k of ['F','I','B'])
      b[k]=new Uint8Array(b[k].buffer,i===4?1:0);
    packet.viewport[2]=640+i;
    word(vs,0x7fc00000+i);
    ps.I[15]=i;
    vs.B[3]=i;
    await draw(2);
    // DEF/DEFI/DEFB hide these guest changes. A raw prefix mismatch
    // alone cannot justify advancing the cursor or uploading new bytes.
    vs.F[0]^=127;
    ps.I[4]^=255;
    ps.B[8]^=1;
    await draw(2);
    await draw(i%programs.length);
    if (i%2===0) {ps.F[15]++;await draw(1);}
  }
  assert.equal(renderer.directCount()>frozen,directUniforms);
  // The PS can reject a draw after the VS has already been packed. No
  // incomplete pixel data may be exposed by later bindings or padding.
  packet.alphaTest={reference:17,func:3};
  await draw(0);
  packet.alphaTest.reference=256;
  word(vs,0x7fc01234);
  word(ps,0x80000000,48);
  await assert.rejects(draw(0),/invalid alpha test/);
  packet.alphaTest.reference=255;
  await draw(1);
  await draw(0);
  const original=ps.F;
  ps.F=original.subarray(0,191);
  await assert.rejects(draw(0),/unsupported shader constant layout/);
  ps.F=original;
  await draw(0);
  renderer.close();
  assert.ok(capture.wraps()>1);
  assert.deepEqual(capture.draws,expected);
  const stats=renderer.stats();
  assert.equal(stats.draws,expected.length);
  assert.ok(stats.avoidedBytes>0);
  return {events:capture.events,stats};
}

for (const alignment of [16,64,256]) for (const merge of [true,false])
test('direct uniform staging preserves uploaded bytes and bindings, alignment '+alignment+', merge '+merge,async()=>{
  const baseline=await replay(alignment,merge,false);
  assert.deepEqual(await replay(alignment,merge,true),baseline);
});
