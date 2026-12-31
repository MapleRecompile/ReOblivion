import assert from 'node:assert/strict';
import { test } from 'node:test';
import { guestHeaps } from '../../web/host/heap.mjs';
import { virtualMemory, mediaAllocator } from '../../web/host/virtual.mjs';

const start = 0x20000, end = 0x50000, out = 0x10000, page = 4096;
const layout = {
  regions: {
    heap: { startVA: out, endVA: start },
    virtualAlloc: { startVA: start, endVA: end },
    stacks: { startVA: end, endVA: end + 65536 }
  },
  stackStride: 65536, stackReserve: 32768
};
function fixture() {
  const guest = new Uint8Array(end + 65536 + 16).subarray(16).fill(0xab);
  const { words, call, stats } = virtualMemory(guest, layout);
  const view = new DataView(guest.buffer, guest.byteOffset);
  function query(addr) {
    assert.deepEqual(call('VirtualQuery', [addr, out, 28], 1), { eax: 28 });
    return Array.from({length: 7}, (_, i) => view.getUint32(out + 4*i, true));
  }
  function unchanged(name, args, error) {
    const memory = guest.slice(), state = stats();
    const result = call(name, args, 1);
    if (error) assert.deepEqual(result, { eax: 0, error });
    else assert.ok(result.pending);
    assert.deepEqual(stats(), state);
    assert.deepEqual(guest, memory);
  }
  return { guest, view, words, call, query, stats, unchanged };
}

test('aligned reservation, partial commits, decommit and zero-filled reuse', () => {
  const { guest, call, words, query, stats } = fixture();
  assert.deepEqual(['VirtualAlloc','VirtualQuery','VirtualProtect','VirtualFree','other'].map(words),
    [4,3,4,3,undefined]);
  assert.deepEqual(query(start+3), [start,0,0,end-start,0x10000,0,0]);
  assert.equal(call('VirtualAlloc', [start+2*page-1,2,0x2000,4]).eax, start);
  assert.equal(guest[start], 0xab);
  assert.deepEqual(query(start+page), [start+page,start,4,2*page,0x2000,0,0x20000]);
  assert.equal(call('VirtualAlloc', [start+2*page-1,2,0x1000,4]).eax, start+page);
  assert.equal(guest[start], 0xab);
  assert.ok(guest.slice(start+page,start+3*page).every(x => !x));
  guest[start+page] = 27;
  assert.equal(call('VirtualAlloc', [start+page,page,0x1000,4]).eax, start+page);
  assert.equal(guest[start+page], 27);
  assert.equal(call('VirtualFree', [start+page+1,1,0x4000]).eax, 1);
  assert.equal(call('VirtualAlloc', [start+page,1,0x1000,4]).eax, start+page);
  assert.equal(guest[start+page], 0);
  assert.equal(call('VirtualFree', [start,0,0x4000]).eax, 1);
  assert.equal(stats().committed, 0);
  assert.equal(stats().reserved, 3*page);
  assert.equal(call('VirtualFree', [start,0,0x8000]).eax, 1);
  assert.deepEqual(stats(), { capacity:end-start, free:end-start, reserved:0, committed:0,
    peakReserved:3*page, peakCommitted:2*page, allocations:0 });
});

test('allocation granularity, conflicts, exhaustion and release', () => {
  const { call, unchanged, stats, query } = fixture();
  const alloc = n => call('VirtualAlloc', [0,n,0x1000,4]).eax;
  assert.equal(alloc(1), start);
  assert.equal(alloc(65536), start+65536);
  assert.equal(alloc(65536), start+131072);
  unchanged('VirtualAlloc', [0,1,0x3000,4], 8);
  unchanged('VirtualAlloc', [start+1,5,0x2000,4], 487);
  unchanged('VirtualAlloc', [start+page,1,0x1000,4], 487);
  unchanged('VirtualProtect', [end-65537,2,2,out], 487);
  unchanged('VirtualFree', [end-65537,2,0x4000], 487);
  unchanged('VirtualFree', [start,1,0x8000], 87);
  unchanged('VirtualFree', [start+1,0,0x8000], 487);
  assert.equal(call('VirtualFree', [start,0,0x8000]).eax, 1);
  unchanged('VirtualFree', [start,0,0x8000], 487);
  assert.equal(query(start)[3],65536);
  assert.equal(alloc(65536), start);
  assert.equal(stats().free, 0);
});

test('protect validates the entire range and all output pages before mutating', () => {
  const { call, view, query, unchanged } = fixture();
  call('VirtualAlloc', [start,3*page,0x3000,4]);
  const stack = end+65536-4;
  assert.equal(call('VirtualProtect', [start+page-1,2,2,stack]).eax, 1);
  assert.equal(view.getUint32(stack,true), 4);
  assert.deepEqual(query(start+1), [start,start,4,2*page,0x1000,2,0x20000]);
  assert.equal(call('VirtualProtect', [start+page,1,1,out]).eax, 1);
  assert.equal(view.getUint32(out,true), 2);
  assert.equal(query(start)[3],page);
  unchanged('VirtualQuery', [start,start,28], 998);
  unchanged('VirtualProtect', [start,1,4,start+page], 998);
  unchanged('VirtualProtect', [start+2*page,1,2,start+2*page]);
  unchanged('VirtualQuery', [start,start+3*page-16,28], 998);
  call('VirtualFree', [start+page,page,0x4000]);
  unchanged('VirtualProtect', [start,page+1,4,out], 487);
  unchanged('VirtualQuery', [start,start+page,28], 998);
});

test('no changes for invalid pointers, overflow or unsupported modes', () => {
  const { unchanged, call, guest } = fixture();
  call('VirtualAlloc', [0,page,0x3000,4]);
  unchanged('VirtualAlloc', [0,0,0x3000,4], 87);
  unchanged('VirtualAlloc', [1,page,0x3000,4], 487);
  unchanged('VirtualAlloc', [end-1,0xffffffff,0x3000,4], 487);
  unchanged('VirtualAlloc', [0,0xffffffff,0x1000,4], 8);
  unchanged('VirtualFree', [0,0,0x8000], 487);
  unchanged('VirtualQuery', [start,out,27], 87);
  unchanged('VirtualQuery', [start,0,28], 998);
  unchanged('VirtualQuery', [start,end+1,28], 998);
  unchanged('VirtualQuery', [out,out,28]);
  unchanged('VirtualProtect', [start,1,2,0xffffffff], 998);
  unchanged('VirtualProtect', [start,1,0x40,out]);
  unchanged('VirtualAlloc', [0,1,0x3000,0x10]);
  unchanged('VirtualAlloc', [0,1,0x100000,4]);
  unchanged('VirtualFree', [start,0,0]);
  assert.throws(() => call('VirtualFree', [-1,0,0x8000]), /DWORD/);
  assert.throws(() => virtualMemory(guest.subarray(0,end-1), layout), /bounds/);
  assert.throws(() => virtualMemory(guest, { regions: {
    ...layout.regions, bad: {startVA:start,endVA:end} } }), /overlapping/);
});

test('guest heap and secondary virtual range do not alias, even for explicit reservations',async()=>{
  const {allocatorLayout}=await import('../../web/host/virtual.mjs');
  const original={regions:{virtualAlloc:{startVA:0x10000,endVA:0x20000},
    heap:{startVA:0x30000,endVA:0xa0000}}};
  const split=allocatorLayout(original,0x40000);
  assert.equal(original.regions.heap.endVA,0xa0000);
  assert.equal(split.regions.heap.endVA,0x60000);
  assert.throws(()=>allocatorLayout(split,65536));
  const guest=new Uint8Array(0xa0000).fill(55);
  const {call,stats,writable}=virtualMemory(guest,split);
  assert.equal(call('VirtualAlloc',[0,4096,0x1000,4]).eax,0x10000);
  assert.equal(call('VirtualAlloc',[0,0x40000,0x1000,4]).eax,0x60000);
  assert.equal(call('VirtualAlloc',[0x50000,0x10000,0x3000,4]).error,487);
  assert.equal(call('VirtualAlloc',[0x1f000,0x2000,0x1000,4]).error,487);
  assert.equal(stats().free,0xf000);
  assert.equal(call('VirtualQuery',[0x11000,0x30000,28]).eax,28);
  assert.equal(new DataView(guest.buffer).getUint32(0x3000c,true),0xf000);
  assert.equal(guest[0x5ffff],55);
  assert.equal(guest[0x60000],0);
  assert.ok(writable(0x60000,4));
  assert.equal(call('VirtualFree',[0x60000,0,0x8000]).eax,1);
  assert.ok(!writable(0x60000,4));
  assert.equal(stats().free,0x4f000);
});

test('the 32 KiB water map can use virtual backing when the guest heap is fragmented',()=>{
  const guest=new Uint8Array(0x90000);
  const vm=virtualMemory(guest,{...layout,regions:{...layout.regions,
    largeVirtual:{startVA:0x80000,endVA:0x90000}}});
  const heaps=guestHeaps(guest,layout.regions.heap);
  const reserve=mediaAllocator({guestBytes:0x40000000},heaps,vm);
  const parts=Array.from({length:4},()=>reserve(16384));
  parts[0].dispose();
  parts[2].dispose();
  assert.equal(heaps.reserve(32768),undefined);
  assert.equal(mediaAllocator({guestBytes:0x20000000},heaps,vm)(32768),undefined);
  const water=reserve(32768);
  assert.equal(water.ptr,0x80000);
  assert.equal(vm.writable(water.ptr,32768),true);
  assert.equal(reserve(32768),undefined);
  water.dispose();
  parts[1].dispose();
  parts[3].dispose();
  assert.equal(heaps.stats().used,0);
  assert.equal(vm.stats().reserved,0);
});

test('graphics reservations grow down around live regions and cannot be released by the guest',()=>{
  const guest=new Uint8Array(0x110000).fill(0xaa);
  const vm=virtualMemory(guest,{...layout,regions:{...layout.regions,
    largeVirtual:{startVA:0x80000,endVA:0x110000}}});
  const alloc=(p,n,flags=0x3000)=>vm.call('VirtualAlloc',[p,n,flags,4]);
  const host=vm.reserveBacking;
  assert.equal(host(0),undefined);
  assert.equal(host(0x90001),undefined);
  assert.equal(alloc(0xd0000,0x18000).eax,0xd0000);
  guest[0xe1000]=0x5a;
  const top=host(0x10001),middle=host(0x28000);
  assert.equal(top.ptr,0xf0000);
  assert.equal(middle.ptr,0xa0000);
  assert.equal(host(0x30000),undefined);
  assert.equal(alloc(0,0x40000).eax,0);
  assert.equal(vm.stats().allocations,3);
  assert.equal(vm.writable(top.ptr,0x10001),true);
  assert.equal(vm.call('VirtualQuery',[top.ptr,out,28]).eax,28);
  const fields=new Uint32Array(guest.buffer,out,7);
  assert.deepEqual([...fields],[top.ptr,top.ptr,4,0x11000,0x1000,4,0x20000]);
  for (const type of [0x1000,0x2000,0x3000]) assert.equal(alloc(top.ptr,page,type).error,487);
  assert.equal(vm.call('VirtualProtect',[top.ptr,page,2,out]).error,487);
  assert.equal(vm.call('VirtualFree',[top.ptr,0,0x8000]).error,487);
  assert.equal(vm.call('VirtualFree',[top.ptr+page,page,0x4000]).error,487);
  guest[top.ptr]=0xff;
  top.dispose();
  assert.equal(vm.writable(top.ptr,1),false);
  const reused=host(0x10001);
  assert.equal(reused.ptr,top.ptr);
  assert.equal(guest[reused.ptr],0);
  assert.throws(()=>top.dispose(),/stale graphics/);
  assert.equal(vm.writable(reused.ptr,1),true);
  assert.equal(guest[0xe1000],0x5a);
  reused.dispose();
  middle.dispose();
  assert.equal(vm.stats().allocations,1);
  assert.equal(vm.stats().reserved,0x18000);
  assert.equal(vm.stats().committed,0x18000);
  assert.equal(virtualMemory(guest,layout).reserveBacking(page),undefined);
});

test('diagnostic walk omits inaccessible, uncommitted, freed and graphics pages',()=>{
  const guest=new Uint8Array(0x90000);
  const vm=virtualMemory(guest,{...layout,regions:{...layout.regions,
    largeVirtual:{startVA:0x60000,endVA:0x90000}}});
  const walk=()=>{
    const spans=[];
    vm.visitCommitted((...span)=>spans.push(span));
    return spans;
  };
  const gpu=vm.reserveBacking(page);
  assert.ok(gpu);
  const alloc=(addr,n,type,access)=>vm.call('VirtualAlloc',[addr,n,type,access]).eax;
  assert.equal(alloc(start,65536,0x2000,4),start);
  assert.deepEqual(walk(),[]);
  assert.equal(alloc(start,4*page,0x1000,2),start);
  assert.equal(alloc(start+page,page,0x1000,1),start+page);
  assert.equal(alloc(start+65536,page,0x3000,4),start+65536);
  assert.deepEqual(walk(),[[start,page,true],[start+2*page,2*page,false],[start+65536,page,true]]);
  vm.call('VirtualFree',[start,0,0x8000]);
  assert.deepEqual(walk(),[[start+65536,page,true]]);
  vm.call('VirtualFree',[start+65536,page,0x4000]);
  assert.deepEqual(walk(),[]);
  gpu.dispose();
});
