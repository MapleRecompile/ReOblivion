// Count real COM fallback arrays in the instrumented temporary host only.
import assert from 'node:assert/strict';
import {resolve} from 'node:path';
import {test} from 'node:test';
import {pathToFileURL} from 'node:url';
import {setup,sp,src} from '../../tools/perf/constant_direct.mjs';

const root=process.env.REOBLIVION_FRAME_SETTERS;
test('positional setters preserve argument reads and skip only built-in arrays',
  {skip:!root && 'run tools.perf.frame_setters'},async()=>{
    const counts=await import(pathToFileURL(resolve(root,'web/host/com.mjs')));
    const {com,device,display,call,banks,create}=await setup(root,5);
    const rows=[
      [57,'SetRenderState',7,0],
      [65,'SetTexture',0,0],
      [67,'SetTextureStageState',7,1,2],
      [69,'SetSamplerState',0,8,0x80000000],
      [92,'SetVertexShader',0],
      [94,'SetVertexShaderConstantF',3,src,1],
      [107,'SetPixelShader',0],
      [109,'SetPixelShaderConstantF',5,src+16,1]
    ];
    function frame([index,name,...args],ptr=device) {
      const key='IDirect3DDevice9#'+index+'.'+name;
      const invoke=com.provider.bindFrame(key);
      const end=sp+8+4*args.length;
      let next=sp+8;
      const value=invoke(ptr,1,{start:sp,end},address=>{
        assert.equal(address,next);
        next+=4;
        return args[(address-sp-8)/4];
      });
      assert.equal(next,value?.pending?sp+8:end);
      return value;
    }
    function replay(enabled) {
      counts.useSetters(enabled);
      const before=counts.arrays;
      for (const offline of [false,true]) {
        display.offline=offline;
        for (const row of rows) {
          const [index,,...args]=row;
          assert.equal(frame(row),call(device,index,...args));
        }
      }
      display.offline=false;
      return counts.arrays-before;
    }
    assert.equal(replay(false),16);
    assert.equal(replay(true),0);
    const before=counts.arrays;
    assert.equal(frame([95,'GetVertexShaderConstantF',0,src,1]),0);
    assert.equal(counts.arrays,before+1);
    const old=com.get(device);
    com.put(device,old+4);
    for (const row of rows) assert.equal(frame(row).pending,'invalid COM receiver');
    com.put(device,old);
    assert.equal(call(device,2).eax,0);
    com.put(device,old);
    assert.equal(frame(rows[1]).pending,'invalid COM receiver');
    const replacement=create();
    com.put(src,0x7f800031);
    assert.equal(frame(rows[5],replacement),0);
    assert.deepEqual(banks(replacement)[0].slice(48,64),com.guest.slice(src,src+16));
  });
