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
