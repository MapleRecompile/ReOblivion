import {test} from 'node:test';
import assert from 'node:assert/strict';
import {englishLocale} from '../../web/host/locale.mjs';
import {codePages} from '../../web/host/codepage.mjs';

const src=0x10000,dst=0x11000;
function example() {
  const guest=new Uint8Array(0x12000);
  const words=(p,n)=>new Uint16Array(guest.buffer,p,n);
  return {guest,words,call:englishLocale(guest).call};
}
test('English CRT CTYPE1 flags include ASCII control, hex and blank categories',()=>{
  const {words,call}=example();
  words(src,7).set([65,97,49,32,9,33,0]);
  assert.equal(call('GetStringTypeW',[1,src,0xffffffff,dst]).eax,1);
  assert.deepEqual([...words(dst,7)].map(n=>n&511),[385,386,132,72,104,16,32]);
  assert.equal(call('GetUserDefaultLCID',[]).eax,0x409);
});
test('case mapping uses one code unit per character and checks the whole destination',()=>{
  const {words,call}=example();
  words(src,4).set([97,0xdf,0xff,0]);
  const map=(out,n)=>call('LCMapStringW',[0x409,0x200,src,0xffffffff,out,n]);
  assert.equal(map(0,0).eax,4);
  assert.equal(map(dst,3).error,122);
  assert.equal(map(src+2,4).error,87);
  assert.equal(map(src,4).eax,4);
  assert.deepEqual([...words(src,4)],[65,0xdf,0x178,0]);
  words(src,2)[1]=0xd800;
  assert.ok(map(dst,4).pending);
  assert.deepEqual([...words(dst,4)],[0,0,0,0]);
});
test('CP1252 byte table survives the actual wide uppercase conversion sequence',()=>{
  const {guest,call}=example();
  const cp=codePages(guest).call;
  for (let i=0;i<256;i++) guest[src+i]=i;
  assert.equal(cp('MultiByteToWideChar',[1252,0,src,256,dst,256]).eax,256);
  assert.equal(call('LCMapStringW',[0,0x200,dst,256,dst,256]).eax,256);
  assert.equal(cp('WideCharToMultiByte',[1252,0,dst,256,src,256,0,src+256]).eax,256);
  assert.equal(guest[src+97],65);
  assert.equal(guest[src+0x83],0x83);
  assert.equal(guest[src+0xb5],63);
  assert.equal(guest[src+256],1);
});
