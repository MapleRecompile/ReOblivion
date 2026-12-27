import {test} from 'node:test';
import assert from 'node:assert/strict';
import {mockDisplay} from '../../tools/display_fixture.mjs';

test('menu diagnostic accepts observed color clear without weakening earlier checkpoints',()=>{
  const boot=mockDisplay().target,menu=mockDisplay({menu:true}).target;
  assert.throws(()=>boot.clear(7,0xff000000,1,0),/unexpected frame/);
  assert.equal(menu.clear(7,0xff000000,1,0),0);
  for (const target of [boot,menu]) {
    assert.equal(target.clear(6,0xff000000,1,0),0);
    assert.ok(target.present().pending);
    for (const args of [[1,0xff000000,1,0],[7,0,1,0],[7,0xff000000,0,0],
                         [7,0xff000000,1,1],[7,0xff000000,1,0,{}]])
      assert.throws(()=>target.clear(...args),/unexpected frame/);
  }
});

test('world diagnostic only accepts a live render target level with matching metadata',()=>{
  const target=mockDisplay({menu:true,world:true}).target;
  const gpu=target.createRenderTexture({levels:[{w:640,h:480}],opaque:false});
  const surface={texture:gpu.texture,mip:0,width:640,height:480,opaque:false};
  const clear=s=>target.clear(7,0x121b1b,1,0,s);
  assert.equal(clear(surface),0);
  for (const change of [{mip:1},{width:320},{height:240},{texture:{}},{opaque:true}])
    assert.throws(()=>clear({...surface,...change}),/unexpected frame/);
  assert.throws(()=>mockDisplay({menu:true}).target.clear(7,0x121b1b,1,0,surface),/unexpected frame/);
  assert.equal(target.clear(2,0x121b1b,1,0,surface),0);
  for (const args of [[2,0x121b1b,1,0],[2,0,1,0,surface],[2,0x121b1b,0,0,surface],
                       [2,0x121b1b,1,1,surface],[2,0x121b1b,1,0,{...surface,mip:1}]])
    assert.throws(()=>target.clear(...args),/unexpected frame/);
  gpu.destroy();
  assert.throws(()=>clear(surface),/unexpected frame/);
});

test('the world can clear back buffer color alone after the screen passes',()=>{
  const world=mockDisplay({world:true,menu:true}).target;
  assert.equal(world.clear(1,0x121b1b,1,0),0);
  assert.equal(world.clear(6,0x121b1b,1,0),0);
  assert.throws(()=>mockDisplay({menu:true}).target.clear(1,0x121b1b,1,0),/unexpected frame/);
  for (const args of [[1,0,1,0],[1,0x121b1b,1,1],[1,0x121b1b,0,0],[7,0x121b1b,1,0]])
    assert.throws(()=>world.clear(...args),/unexpected frame/);
});

test('managed cubes have distinct identities from render targets and the back buffer',()=>{
  const {target}=mockDisplay({world:true});
  const layout={width:128,height:128,cube:true};
  const a=target.createTexture(layout),b=target.createTexture(layout);
  assert.ok(a.texture);
  assert.notEqual(a.texture,b.texture);
  assert.notEqual(a.texture,target.createRenderTexture(layout).texture);
});

test('the active dungeon cell determines fog RGB for the diagnostic clears',()=>{
  let id=0x1fbb9;
  const {target}=mockDisplay({menu:true,world:true,currentCell:()=>id});
  const {texture}=target.createRenderTexture({levels:[{w:640,h:480}],opaque:false});
  const surface={texture,mip:0,width:640,height:480,opaque:false};
  for (const [cell,rgb,wrong] of [[0x1fbb9,0x121b1b,0x181a15],[0x22ff6,0x181a15,0x121b1b],[0x380bd,0x171814,0x181a15],
      [0x22288,0x131c1c,0x171814]]) {
    id=cell;
    for (const flags of [1,2,6]) {
      const s=flags===2?surface:undefined;
      assert.equal(target.clear(flags,rgb,1,0,s),0);
      if (cell!==0x1fbb9 && flags===2) assert.equal(target.clear(flags,wrong,1,0,s),0);
      else assert.throws(()=>target.clear(flags,wrong,1,0,s),/unexpected frame/);
      assert.throws(()=>target.clear(flags,rgb,0,0,s),/unexpected frame/);
    }
  }
});

test('the previous back buffer color expires on the first destination color clear',()=>{
  let cell=0x1fbb9;
  const {target}=mockDisplay({world:true,currentCell:()=>cell});
  assert.equal(target.clear(1,0x121b1b,1,0),0);
  cell=0x22ff6;
  assert.equal(target.clear(1,0x121b1b,1,0),0);
  assert.equal(target.clear(1,0x181a15,1,0),0);
  assert.throws(()=>target.clear(1,0x121b1b,1,0),/unexpected frame/);
  assert.throws(()=>target.clear(1,0x191a15,1,0),/unexpected frame/);
  cell=0x380bd;
  assert.throws(()=>target.clear(1,0x121b1b,1,0),/unexpected frame/);
  assert.equal(target.clear(1,0x181a15,1,0),0);
  assert.equal(target.clear(1,0x171814,1,0),0);
  assert.throws(()=>target.clear(1,0x181a15,1,0),/unexpected frame/);
  cell=0x22288;
  assert.throws(()=>target.clear(1,0x121b1b,1,0),/unexpected frame/);
  assert.equal(target.clear(1,0x171814,1,0),0);
  assert.equal(target.clear(1,0x131c1c,1,0),0);
  assert.throws(()=>target.clear(1,0x171814,1,0),/unexpected frame/);
});

test('direct cavern Continue can finish the initial scene with no intervening hall',()=>{
  let cell=0;
  const {target}=mockDisplay({world:true,currentCell:()=>cell,fromCavern:true});
  target.clear(1,0x121b1b,1,0);
  cell=0x380bd;
  assert.throws(()=>target.clear(1,0x181a15,1,0),/unexpected frame/);
  target.clear(1,0x121b1b,1,0);
  target.clear(1,0x171814,1,0);
  assert.throws(()=>target.clear(1,0x121b1b,1,0),/unexpected frame/);
});

test('direct Subterrane Continue retires the initial fog without passing through the caverns',()=>{
  let cell=0;
  const {target}=mockDisplay({world:true,currentCell:()=>cell,fromSubterrane:true});
  target.clear(1,0x121b1b,1,0);
  cell=0x22288;
  assert.throws(()=>target.clear(1,0x171814,1,0),/unexpected frame/);
  target.clear(1,0x121b1b,1,0);
  target.clear(1,0x131c1c,1,0);
  assert.throws(()=>target.clear(1,0x121b1b,1,0),/unexpected frame/);
});

test('Subterrane and Sanctum share 0x131c1c, older dungeon colors are invalid there',()=>{
  let cell=0x22288;
  const {target}=mockDisplay({world:true,currentCell:()=>cell,fromSubterrane:true});
  target.clear(1,0x131c1c,1,0);
  cell=0x22282;
  for (const flags of [1,6]) {
    assert.equal(target.clear(flags,0x131c1c,1,0),0);
    for (const stale of [0x121b1b,0x181a15,0x171814])
      assert.throws(()=>target.clear(flags,stale,1,0),/unexpected frame/);
  }
});

test('a direct Sanctum Continue retires the menu clear on the first room frame',()=>{
  let cell=0;
  const {target}=mockDisplay({world:true,currentCell:()=>cell,fromSanctum:true});
  target.clear(1,0x121b1b,1,0);
  cell=0x22282;
  target.clear(1,0x121b1b,1,0);
  target.clear(1,0x131c1c,1,0);
  assert.throws(()=>target.clear(1,0x121b1b,1,0),/unexpected frame/);
});

test('sewer clear uses its own XCLL color and retires the previous Sanctum color',()=>{
  let cell=0x22282;
  const {target}=mockDisplay({world:true,currentCell:()=>cell,fromSanctum:true});
  target.clear(1,0x131c1c,1,0);
  assert.throws(()=>target.clear(1,0x223129,1,0),/unexpected frame/);
  cell=0x272f2;
  target.clear(6,0x131c1c,1,0);
  assert.throws(()=>target.clear(1,0x121b1b,1,0),/unexpected frame/);
  target.clear(1,0x223129,1,0);
  target.clear(6,0x223129,1,0);
  assert.throws(()=>target.clear(1,0x131c1c,1,0),/unexpected frame/);
});

test('direct Sewers Continue allows the loading clear only during the first two swaps',()=>{
  let cell=0,swap=1;
  const {target}=mockDisplay({world:true,currentCell:()=>cell,sceneSwaps:()=>swap,fromSewer:true});
  assert.throws(()=>target.clear(1,0x15140b,1,0),/unexpected frame/);
  cell=0x272f2;
  target.clear(1,0x223129,1,0);
  target.clear(1,0x15140b,1,0);
  swap=2;
  target.clear(6,0x15140b,1,0);
  swap=3;
  assert.throws(()=>target.clear(1,0x131c1c,1,0),/unexpected frame/);
  target.clear(1,0x223129,1,0);
  assert.throws(()=>target.clear(1,0x15140b,1,0),/unexpected frame/);
  const walk=mockDisplay({world:true,currentCell:()=>cell,fromSanctum:true});
  assert.throws(()=>walk.target.clear(1,0x15140b,1,0),/unexpected frame/);
});

test('only the confirmed exterior destination accepts weather clears',()=>{
  let cell=0x272f2,leaving=false;
  const {target}=mockDisplay({world:true,fromSewer:true,currentCell:()=>cell,leavingSewer:()=>leaving});
  const gpu=target.createRenderTexture({levels:[{w:640,h:480}],opaque:false});
  const surface={texture:gpu.texture,mip:0,width:640,height:480,opaque:false};
  target.clear(1,0x223129,1,0);
  cell=0x5e3d;
  assert.throws(()=>target.clear(2,0x223129,1,0,surface),/unexpected frame/);
  leaving=true;
  target.clear(2,0x223129,1,0,surface);
  target.clear(6,0x223129,1,0);
  assert.throws(()=>target.clear(7,0xff7f7f7f,1,0),/unexpected frame/);
  target.clear(1,0x607599,1,0);
  assert.equal(target.clear(7,0xff7f7f7f,1,0),0);
  for (const args of [[7,0xff7f7f7e,1,0],[7,0xff7f7f7f,0,0],[7,0xff7f7f7f,1,1]])
    assert.throws(()=>target.clear(...args),/unexpected frame/);
  for (const args of [[1,0x1000000,1,0],[1,0x607599,0,0],[2,0x607599,1,0],
                       [2,0x607599,1,0,{...surface,width:128}]])
    assert.throws(()=>target.clear(...args),/unexpected frame/);
  cell=0x5e3e;
  assert.throws(()=>target.clear(7,0xff7f7f7f,1,0),/unexpected frame/);
  assert.throws(()=>target.clear(1,0x607599,1,0),/unexpected frame/);
  gpu.destroy();
});

test('a sewer return can finish clearing outdoor depth only until the first indoor fog',()=>{
  let cell=0x5e3d;
  const {target}=mockDisplay({world:true,fromSewer:true,returning:true,currentCell:()=>cell,leavingSewer:()=>true});
  const gpu=target.createRenderTexture({levels:[{w:640,h:480}],opaque:false});
  const surface={texture:gpu.texture,mip:0,width:640,height:480,opaque:false};
  target.clear(1,0x628ab6,1,0);
  cell=0x272f2;
  assert.equal(target.clear(2,0x628ab6,1,0,surface),0);
  assert.equal(target.clear(6,0x628bb6,1,0),0);
  assert.throws(()=>target.clear(2,0x1000000,1,0,surface),/unexpected frame/);
  target.clear(1,0x223129,1,0);
  assert.throws(()=>target.clear(2,0x628ab6,1,0,surface),/unexpected frame/);
  gpu.destroy();
});
