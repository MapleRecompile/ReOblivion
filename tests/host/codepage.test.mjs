import { test } from 'node:test';
import assert from 'node:assert/strict';
import { codePages } from '../../web/host/codepage.mjs';

const a=0x10001, b=0x10301, d=0x10701;
function fixture() {
  const guest=new Uint8Array(new ArrayBuffer(0x11020),13,0x11000).fill(0xa5);
  const view=new DataView(guest.buffer,guest.byteOffset,guest.byteLength);
  const {words,call}=codePages(guest);
  const mb=(...args)=>call('MultiByteToWideChar',args,1);
  const wc=(...args)=>call('WideCharToMultiByte',args,1);
  const read=(p,n)=>Array.from({length:n},(_,i)=>view.getUint16(p+2*i,true));
  const write=(p,...values)=>values.forEach((c,i)=>view.setUint16(p+2*i,c,true));
  return {guest,view,words,call,mb,wc,read,write};
}

test('profile, aliases, argument counts and CPINFO bounds',()=>{
  const {guest,words,call}=fixture();
  assert.deepEqual(['GetACP','GetOEMCP','IsValidCodePage','GetCPInfo','MultiByteToWideChar',
    'WideCharToMultiByte','unknown'].map(words),[0,0,1,2,6,8,undefined]);
  assert.equal(call('GetACP',[]).eax,1252);
  assert.equal(call('GetOEMCP',[]).eax,437);
  for (const id of [1252,437,65001,20127]) assert.equal(call('IsValidCodePage',[id]).eax,1);
  assert.equal(call('IsValidCodePage',[0]).eax,0);
  assert.equal(call('IsValidCodePage',[0xffffffff]).eax,0);
  assert.ok(call('GetCPInfo',[932,a]).pending);
  assert.deepEqual(call('GetCPInfo',[0,guest.length-19]),{eax:0,error:87});
  for (const id of [0,1,3,65001]) {
    assert.deepEqual(call('GetCPInfo',[id,a]),{eax:1});
    assert.deepEqual([...guest.slice(a-1,a+21)],[165,id===65001?4:1,0,0,0,63,...Array(15).fill(0),165]);
  }
});

test('all ANSI and OEM bytes round-trip with different high-byte mappings',()=>{
  const {guest,mb,wc,read}=fixture();
  for (const [id,euro,accent] of [[0,0x20ac,0x201a],[1,0xc7,0xe9],[3,0x20ac,0x201a]]) {
    const all=Uint8Array.from({length:256},(_,i)=>i);
    guest.set(all,a);
    assert.deepEqual(mb(id,9,a,256,b,256),{eax:256});
    assert.equal(read(b+256,1)[0],euro);
    assert.equal(read(b+260,1)[0],accent);
    guest.fill(0,a,a+256);
    assert.deepEqual(wc(id,0,b,256,a,256,0,0),{eax:256});
    assert.deepEqual(guest.slice(a,a+256),all);
  }
});

test('UTF-8 retains BOM, NUL and supplementary characters in both directions',()=>{
  const {guest,mb,wc,read}=fixture();
  const bytes=[0xef,0xbb,0xbf,0xe2,0x82,0xac,0xf0,0x9f,0x98,0x80,0,65];
  guest.set(bytes,a);
  assert.deepEqual(mb(65001,8,a,0xffffffff,0,0),{eax:5});
  assert.deepEqual(mb(65001,0,a,12,b,6),{eax:6});
  assert.deepEqual(read(b,6),[0xfeff,0x20ac,0xd83d,0xde00,0,65]);
  assert.deepEqual(wc(65001,0,b,-1,0,0,0,0),{eax:11});
  guest.fill(0,a,a+12);
  assert.deepEqual(wc(65001,0,b,6,a,12,0,0),{eax:12});
  assert.deepEqual([...guest.slice(a,a+12)],bytes);
  guest[a]=0;
  assert.deepEqual(mb(0,0,a,-1,b,1),{eax:1});
  assert.deepEqual(wc(0,0,b,-1,a,1,0,0),{eax:1});
});

test('strict and XP permissive UTF-8 paths, including lone surrogate',()=>{
  const {guest,mb,wc,read}=fixture();
  guest.set([65,0xc0,0x80,0xf4,0x90,0x80,0x80,66,0xe2],a);
  assert.deepEqual(mb(65001,8,a,9,b,9),{eax:0,error:1113});
  assert.equal(guest[b],165);
  assert.deepEqual(mb(65001,0,a,9,b,2),{eax:2,error:1113});
  assert.deepEqual(read(b,2),[65,66]);
  guest.set([0xed,0xa0,0x80],a);
  assert.deepEqual(mb(65001,0,a,3,b,1),{eax:1});
  assert.deepEqual(read(b,1),[0xd800]);
  assert.deepEqual(wc(65001,0,b,1,d,3,0,0),{eax:3});
  assert.deepEqual([...guest.slice(d,d+3)],[0xed,0xa0,0x80]);
});

test('ASCII, explicit substitution and best-fit refusal',()=>{
  const {guest,view,mb,wc,write}=fixture();
  guest.set([65,0xff],a);
  assert.deepEqual(mb(20127,8,a,2,b,2),{eax:0,error:1113});
  write(b,65,0x20ac,0);
  guest[d]=33;
  assert.ok(wc(20127,0,b,-1,a,3,d,d+1).pending);
  assert.equal(guest[d+1],165);
  assert.deepEqual(wc(20127,0x400,b,-1,a,3,d,d+1),{eax:3});
  assert.deepEqual([...guest.slice(a,a+3)],[65,33,0]);
  assert.equal(view.getUint32(d+1,true),1);
  assert.deepEqual(wc(1252,0,b,-1,a,3,0,d+1),{eax:3});
  assert.equal(view.getUint32(d+1,true),0);
});

test('bounds, invalid arguments, flags and short outputs never partially write',()=>{
  const {guest,mb,wc,write}=fixture();
  guest.set([65,0],a);
  write(b,65,0);
  const snapshot=guest.slice();
  for (const code of [mb(0,0,a,0,b,2),mb(0,0,a,1,a,1),mb(0,0,a,-2,b,1),
    mb(0,0,a,2,b,-1),mb(0,0,a,1,0,1),mb(0,0,0,1,b,2),mb(0,0,d,-1,b,4),
    wc(0,0,d,-1,b,4),wc(65001,0,b,1,a,4,d,0),wc(0,0,b,2,a,3,0,guest.length-3)]) {
    assert.deepEqual(code,{eax:0,error:87});
  }
  for (const code of [mb(65001,1,a,1,b,1),mb(0,3,a,1,b,1),wc(65001,0x400,b,1,a,1)])
    assert.deepEqual(code,{eax:0,error:1004});
  assert.deepEqual(mb(0,0,a,-1,b,1),{eax:0,error:122});
  assert.deepEqual(wc(0,0,b,-1,a,1,0,d),{eax:0,error:122});
  assert.deepEqual(guest,snapshot);
});

test('ANSI copy and concatenation preserve raw bytes, terminators and the base pointer',()=>{
  const {guest,call,words}=fixture();
  assert.deepEqual(['lstrcpyA','lstrcatA'].map(words),[2,2]);
  guest.set([68,97,116,97,92,0,9],a);
  guest.set([0xe9,0x81,0],b);
  assert.deepEqual(call('lstrcpyA',[d,a]),{eax:d});
  assert.equal(guest[d+6],0xa5);
  assert.deepEqual(call('lstrcatA',[d,b]),{eax:d});
  assert.deepEqual([...guest.slice(d-1,d+9)],[0xa5,68,97,116,97,92,0xe9,0x81,0,0xa5]);
  assert.deepEqual(call('lstrcpyA',[guest.length-1,a+5]),{eax:guest.length-1});
  assert.equal(guest.at(-1),0);
});

test('ANSI string failures do not partially modify the destination',()=>{
  const {guest,call}=fixture();
  guest.set([1,2,3,0],a);
  guest.set([1,0],guest.length-3);
  const before=guest.slice();
  for (const op of ['lstrcpyA','lstrcatA']) {
    for (const args of [[0,a],[d,0],[guest.length-3,a],[d,guest.length-1],[d,0xffffffff]])
      assert.equal(call(op,args).eax,0);
    assert.ok(call(op,[a,a+1]).pending);
  }
  assert.deepEqual(call('lstrcpyA',[a,a]),{eax:a});
  assert.deepEqual(call('lstrcpyA',[guest.length-1,guest.length-1]),{eax:0});
  assert.ok(call('lstrcatA',[a,a]).pending);
  assert.equal(call('lstrcatA',[guest.length-1,a]).eax,0);
  assert.deepEqual(guest,before);
});
