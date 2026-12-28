import test from 'node:test';
import assert from 'node:assert/strict';
import {gateRoute} from '../../tools/gate_input.mjs';

test('a muted Play keeps its own volume history when the buffer is updated and reused',()=>{
  const received=[];
  const gate=gateRoute(e=>received.push(e),{detour:{record:{}}});
  const {emit,onNaturalEnd}=gate.soundProfile;
  const play={id:1,type:'play',volume:-10000,pcm:new Uint8Array(2),bits:16,channels:1,rate:44100,offset:0},update={id:1,type:'update',volume:-1010};
  emit(play);
  emit({...update,id:2});
  emit({...update,volume:-10000});
  assert.equal(gate.audio[0].firstNonMuted,undefined);
  emit(update);
  emit({...update,volume:-300});
  assert.deepEqual(gate.audio[0].firstNonMuted,{n:0,volume:-1010});
  assert.equal(gate.audio[0].volume,-10000);
  for (const type of ['stop','dispose','ended','play']) {
    emit(play);
    const prior=gate.audio.at(-1);
    if (type==='ended') onNaturalEnd(1);
    else emit({type,id:1});
    emit(update);
    assert.equal(prior.firstNonMuted,undefined);
  }
  assert.equal(received.length,16);
});
