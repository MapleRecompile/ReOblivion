// Private post-link experiment for the non-shared cold-spike module.
// node tools/perf/watch_pair.mjs build/fps-cold-spike/candidate build/fps-watch-pair/candidate
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {mkdirSync,readFileSync,writeFileSync} from 'node:fs';
import {dirname,join} from 'node:path';
import {pathToFileURL} from 'node:url';

const cold='da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9';
const digest=b=>createHash('sha256').update(b).digest('hex');

function leb(n) {
  const out=[];
  while(n>=128) { out.push(128|(n&127)); n>>>=7; }
  return Buffer.from([...out,n]);
}

// Input has passed WebAssembly.validate. Skip a signed or unsigned LEB.
function skip(b,p) {
  while(b[p++]>=128) {}
  return p;
}
function count(b,p) {
  let n=0,shift=0;
  do { n|=(b[p]&127)<<shift; shift+=7; } while(b[p++]>=128);
  return n>>>0;
}

// Decode only the validated module's instruction subset. In particular, a
// br_table, constant or load offset may itself contain opcode-looking bytes.
function next(b,p) {
  const op=b[p++];
  if(op<=1 || op===5 || op===11 || op===15 || op===26 || op===27 ||
     (op>=0x45 && op<=0xc4)) return p;
  if((op>=2 && op<=4) || op===12 || op===13 || op===16 ||
     (op>=32 && op<=36) || (op>=63 && op<=66)) return skip(b,p);
  if(op===17 || (op>=40 && op<=62)) return skip(b,skip(b,p));
  if(op===14) {
    const labels=count(b,p);
    p=skip(b,p);
    for(let i=0;i<=labels;i++) p=skip(b,p);
    return p;
  }
  if(op===67) return p+4;
  if(op===68) return p+8;
  if(op===0xfc) {
    const sub=count(b,p);
    p=skip(b,p);
    if(sub<=7) return p;
    if(sub===10) return skip(b,skip(b,p)); // memory.copy
    if(sub===11) return skip(b,p); // memory.fill
  }
  throw Error('unsupported Wasm opcode 0x'+op.toString(16));
}

function codeSection(b,offset) {
  // No interior jump targets in a straight-line Wasm expression. Keep the
  // branch and depth intact. Both loads use address operand zero. The 8-byte
  // load has 4-byte alignment and reads exactly the two original words.
  const before=Buffer.from([65,0,40,2,...leb(offset+4),65,0,40,2,...leb(offset),0x72,0x45,13]);
  const after=Buffer.from([65,0,41,2,...leb(offset),0x50,13]);
  const output=Buffer.allocUnsafe(b.length);
  let functions=0,sites=0,p=skip(b,0),out=p;
  b.copy(output,0,0,p);
  for(let i=0;i<count(b,0);i++) {
    const start=p,body=skip(b,p),end=body+count(b,p);
    p=end;
    const chunk=b.subarray(body,end);
    if(!chunk.includes(before)) {
      out+=b.copy(output,out,start,end);
      continue;
    }
    let pos=skip(chunk,0);
    for(let j=count(chunk,0);j>0;j--) {
      pos=skip(chunk,pos);
      assert.ok(chunk[pos]>=0x7c && chunk[pos]<=0x7f,'unsupported local type');
      pos++;
    }
    const hits=[];
    while(pos<chunk.length) {
      if(chunk[pos]===65 && chunk.subarray(pos,pos+before.length).equals(before)) hits.push(pos);
      pos=next(chunk,pos);
    }
    assert.equal(pos,chunk.length);
    if(!hits.length) {
      out+=b.copy(output,out,start,end);
      continue;
    }
    functions++;
    sites+=hits.length;
    out+=leb(chunk.length-hits.length*(before.length-after.length)).copy(output,out);
    let from=0;
    for(const hit of hits) {
      out+=chunk.copy(output,out,from,hit);
      out+=after.copy(output,out);
      from=hit+before.length;
    }
    out+=chunk.copy(output,out,from);
  }
  assert.equal(p,b.length);
  return {code:output.subarray(0,out),sites,functions};
}

export function rewrite(bytes,offset) {
  assert.ok(WebAssembly.validate(bytes),'invalid input');
  assert.ok(Number.isInteger(offset) && offset>=0 && offset<=0xfffffff8);
  const parts=[],removed=[];
  let memory=false,result,last=0;
  for(let p=8;p<bytes.length;) {
    const start=p,id=bytes[p++],body=skip(bytes,p);
    p=body+count(bytes,p);
    assert.notEqual(id,2,'imports not supported');
    if(id===5) {
      assert.equal(count(bytes,body),1);
      const flags=skip(bytes,body);
      assert.ok(count(bytes,flags)<=1,'requires unshared wasm32 memory');
      assert.ok(count(bytes,skip(bytes,flags))*65536>=offset+8,'controls outside initial memory');
      memory=true;
    }
    // DWARF addresses refer to the previous code offsets. Keep name and
    // all other sections byte-for-byte (the function indices are stable).
    if(id===0) {
      const pos=skip(bytes,body);
      const name=bytes.toString('utf8',pos,pos+count(bytes,body));
      if(name.startsWith('.debug_')) {
        removed.push(name);
        parts.push(bytes.subarray(last,start));
        last=p;
      }
    }
    if(id!==10) continue;
    assert.ok(memory);
    const {code,sites,functions}=codeSection(bytes.subarray(body,p),offset);
    parts.push(bytes.subarray(last,start+1),leb(code.length),code);
    last=p;
    result={sites,functions};
  }
  assert.ok(result,'missing code');
  const binary=Buffer.concat([...parts,bytes.subarray(last)]);
  assert.ok(WebAssembly.validate(binary),'invalid output');
  return {binary,removed,...result};
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const [source,target]=process.argv.slice(2);
  assert.equal(process.argv.length,4,'expected input and fresh output directories');
  const manifest=JSON.parse(readFileSync(join(source,'objects.json')));
  const bytes=readFileSync(join(source,'oblivion.wasm'));
  assert.equal(manifest.wasm.sha256,cold);
  assert.equal(digest(bytes),cold);
  const {binary,removed,sites,functions}=rewrite(bytes,1080994624+4);
  assert.ok(sites>0);
  manifest.watchPair={baseline:cold,sites,functions,removed,savedBytes:bytes.length-binary.length};
  manifest.wasm.sha256=digest(binary);
  mkdirSync(dirname(target),{recursive:true});
  mkdirSync(target);
  writeFileSync(join(target,'oblivion.wasm'),binary,{flag:'wx'});
  writeFileSync(join(target,'objects.json'),JSON.stringify(manifest,null,2)+'\n',{flag:'wx'});
  console.log(JSON.stringify({sha256:manifest.wasm.sha256,...manifest.watchPair}));
}
