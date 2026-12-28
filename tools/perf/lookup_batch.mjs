import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const base=0x20000;
function instance(){
  const w=new WebAssembly.Instance(mod).exports, mem=w.memory.buffer;
  const cpu=new Uint8Array(mem,w.regs(),w.bytes()),r=new Uint32Array(mem,w.regs(),9);
  const ram=new DataView(mem,w.guest()), dirty=new Uint32Array(mem,w.dirty(),4);
  const data=new Uint8Array(mem,w.guest()+base,16384);
  const tables=new Uint8Array(mem,w.guest()+0xae7150,256);
  function init({n,mask,offset=0,watch=0,bad='',slot=3}){
    w.reset(watch);
    cpu.fill(0x5a);
    data.fill(0);
    tables.fill(0);
    const five=n===5,table=base+512+offset,self=base+1024+offset;
    const put=(a,v)=>ram.setUint32(a,v,true);
    const p=base+offset, values=p+256,sp=p+14336;
    r.set([0x88223344,0,0,slot,sp,p,0,values,five?0x6d8160:0x6d8100]);
    put(0xae71d4,self);
    put(self,table);
    put(table+(five?0xd0:0xc8),bad==='target'?0xdeadbeef:five?0x6e03f0:0x6dff70);
    for(let i=0;i<n;i++){
      const key=n-i-1,value=(0x8833aa87+i*0x10001)>>>0;
      const address=self+(five?0xd20:0x920)+8*(n*slot+i);
      data[offset+(five?0xa4:0x5c)+i]=mask>>i&1;
      if(five) put(0xae716c+4*i,key);
      else ram.setUint16(0xae71c4+2*i,key,true);
      ram.setUint16((five?0xae7150:0xae7180)+2*key,bad==='index'&&i===n-1?n:i,true);
      put(values+(five?0x24:0x30)+4*i,value);
      put(address,bad==='miss'&&i===n-1?0:value);
      if(bad==='alias'&&i===n-1) r[4]=address+32;
    }
    if(bad==='trap') r[3]=0x100000;
    if(bad==='vtable') put(self,0x50000000);
    if(bad==='stack') r[4]=0x50000000;
    if(bad==='inputs') r[4]=values+64;
    if(bad==='wrap') r[5]=0xfffffffe;
    if(bad==='alternate'){
      data[offset+(five?0xa4:0x5c)]=0;
      data[offset+(five?0x80:0x2c)]=1;
    }
  }
  function run(budget,trial){
    let status;
    try{status=w.probe(1,budget,+trial);}
    catch(e){
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      status=e.message;
    }
    return [status,w.last(),w.watch(),dirty.slice(),cpu.slice(),data.slice(),tables.slice()];
  }
  return {init,run,w,r};
}
const ref=instance(),alt=instance();
let checks=0,traps=0,hits=0;
function compare(args,budget,hit){
  ref.init(args);
  alt.init(args);
  const want=ref.run(budget,false);
  assert.deepEqual(alt.run(budget,true),want,JSON.stringify({args,budget}));
  assert.equal(alt.w.fast(),+hit,JSON.stringify({args,budget}));
  if(typeof want[0]==='string') traps++;
  hits+=alt.w.fast();
  checks++;
  return want[0];
}
const cost=(n,mask)=>3*n+mask.toString(2).replaceAll('0','').length*(n===5?5:6);
for(const n of [5,8]){
  const all=(1<<n)-1;
  for(let mask=0;mask<=all;mask++){
    const budget=cost(n,mask);
    if(!mask || (n===5 && mask!==all)){
      compare({n,mask,offset:mask%4},budget,false);
      continue;
    }
    compare({n,mask,offset:mask%4},budget,true);
    assert.equal(alt.r[8],n===5?0x6d81a0:0x6d813b);
  }
  for(const mask of new Set(n===5?[all]:[all,31,5])) for(let offset=0;offset<4;offset++){
    const budget=cost(n,mask);
    for(let i=0;i<=budget+1;i++){
      compare({n,mask,offset},i,i>=budget);
      if(i<budget){
        assert.deepEqual(alt.run(budget-i,true),ref.run(budget-i,false));
        checks++;
      }
    }
  }
  for(let watch=1;watch<=7;watch++) compare({n,mask:all,watch},cost(n,all),false);
  for(const bad of ['trap','vtable','stack','miss','target','index','alias','inputs','wrap','alternate']){
    for(let i=0;i<=cost(n,all);i++){
      const out=compare({n,mask:all,bad},i,false);
      if(['trap','vtable','stack'].includes(bad)&&i===cost(n,all)) assert.match(out,/out of bounds/);
    }
  }
}
console.log({checks,hits,traps});
const rounds=16384;
function median(a){return a.sort((x,y)=>x-y)[a.length>>1];}
for(const [n,mask] of [[8,31],[8,255],[5,31]]){
  const args={n,mask},budget=cost(n,mask),t=[[],[]],diff=[];
  // Same instance and original dispatcher. Switch sides every pair.
  for(let j=-6;j<21;j++){
    for(const trial of [j&1,1-(j&1)]){
      alt.init(args);
      const start=performance.now();
      const status=alt.w.probe(rounds,budget,trial);
      const ns=(performance.now()-start)*1e6/rounds;
      assert.equal(status,0);
      assert.equal(alt.w.fast(),trial*rounds);
      if(j>=0) t[trial].push(ns);
    }
    if(j>=0) diff.push(t[0].at(-1)-t[1].at(-1));
  }
  console.log({n,mask,budget,base:median(t[0]),batch:median(t[1]),savedNs:median(diff),wins:diff.filter(x=>x>0).length});
}
