import {test} from 'node:test';
import assert from 'node:assert/strict';
import {passageHeaders} from '../../tools/passage_headers.mjs';

const plan={ordered:[{key:'oblivion.esm'},{key:'check.esp'}]};
function save(n,place='Imperial Prison') {
  const start=49+place.length,end=start+36+256*192*3;
  const b=Buffer.alloc(end+32);
  b.write('TES4SAVEGAME\x00\x7d',0,'latin1');
  b.writeUInt32LE(end-38,34);
  b.write('\x02r\0\x01\x00',42,'latin1');
  b[47]=place.length+1;
  b.write(place+'\0',48,'latin1');
  b.writeFloatLE(1+n/50,start);
  b.writeUInt32LE(n*1000,start+4);
  b.writeUInt32LE(end-start-28,start+24);
  b.writeUInt32LE(256,start+28);
  b.writeUInt32LE(192,start+32);
  b.write('\x02\x0cOblivion.esm\x09Check.esp',end,'latin1');
  return b;
}

test('pit save metadata uses the active plugin order and both clocks, without exporting player data',()=>{
  const files={'autosave.bak':save(1),'quicksave.ess':save(2),'autosave.ess':save(3)};
  assert.deepEqual(passageHeaders(files,plan),{verifiedHeaders:3,characterAndLevel:true,
    location:true,masters:2,gameClockAdvanced:true,elapsedTicksAdvanced:true});
  const changed=b=>passageHeaders({...files,'quicksave.ess':b},plan);
  for (const i of [0,13,34,42,43,44,45,47,48,63,88,92,96,147556,147557,147558,147571]) {
    const b=save(2);
    b[i]^=1;
    assert.throws(()=>changed(b),/passage ESS/);
  }
  for (const i of [64,68]) {
    const b=save(2);
    save(1).copy(b,i,i,i+4);
    assert.throws(()=>changed(b),/progression/);
  }
  assert.throws(()=>changed(save(2).subarray(0,147572)),/master/);
  assert.throws(()=>passageHeaders(files,{ordered:[...plan.ordered].reverse()}),/master/);
});

test('second F5 moves the first quicksave ahead of the new autosave in the save timeline',()=>{
  const files={'autosave.bak':save(1),'quicksave.bak':save(2),'autosave.ess':save(3),'quicksave.ess':save(4)};
  assert.equal(passageHeaders(files,plan).verifiedHeaders,4);
  for (const [leaf,n] of [['quicksave.bak',3],['quicksave.ess',3],['autosave.ess',1]])
    assert.throws(()=>passageHeaders({...files,[leaf]:save(n)},plan),/progression/);
});

test('third F5 places the dungeon after both autosaves and the prison equipment checkpoint',()=>{
  const files={'autosave.bak':save(1),'autosave.ess':save(3),'quicksave.bak':save(4),
    'quicksave.ess':save(5,'Imperial Substructure')};
  assert.equal(passageHeaders(files,plan,3).verifiedHeaders,4);
  assert.throws(()=>passageHeaders(files,plan),/location/);
  for (const [leaf,value] of [['quicksave.bak',save(2)],['quicksave.ess',save(5)],
    ['quicksave.ess',save(5,'Imperial Substructure').subarray(0,100)]])
    assert.throws(()=>passageHeaders({...files,[leaf]:value},plan,3),/passage ESS/);
});

test('fourth F5 verifies both underground quick slots and leaves autosaves in the prison',()=>{
  const files={'autosave.bak':save(1),'autosave.ess':save(3),
    'quicksave.bak':save(5,'Imperial Substructure'),'quicksave.ess':save(6,'Imperial Substructure')};
  assert.equal(passageHeaders(files,plan,4).verifiedHeaders,4);
  assert.throws(()=>passageHeaders(files,plan,3),/location/);
  files['quicksave.bak']=save(5);
  assert.throws(()=>passageHeaders(files,plan,4),/location/);
});

test('fifth F5 crosses into Natural Caverns with only the previous quick slot underground',()=>{
  const files={'autosave.bak':save(1),'autosave.ess':save(3),
    'quicksave.bak':save(6,'Imperial Substructure'),'quicksave.ess':save(7,'Natural Caverns')};
  assert.equal(passageHeaders(files,plan,5).verifiedHeaders,4);
  assert.throws(()=>passageHeaders(files,plan,4),/location/);
  files['quicksave.bak']=save(6,'Natural Caverns');
  assert.throws(()=>passageHeaders(files,plan,5),/location/);
});

test('scripted patrol autosave follows both quick slots and retains one prison backup',()=>{
  const files={'autosave.bak':save(3),'quicksave.bak':save(6,'Imperial Substructure'),
    'quicksave.ess':save(7,'Natural Caverns'),'autosave.ess':save(8,'Natural Caverns')};
  const check=()=>passageHeaders(files,plan,5,3);
  assert.equal(check().verifiedHeaders,4);
  files['autosave.ess']=save(7,'Natural Caverns');
  assert.throws(check,/progression/);
  files['autosave.ess']=save(8);
  assert.throws(check,/location/);
});

test('a sixth F5 follows the patrol autosave, retaining the cavern entrance as backup',()=>{
  const files={'autosave.bak':save(3),'quicksave.bak':save(7,'Natural Caverns'),
    'quicksave.ess':save(9,'Natural Caverns'),'autosave.ess':save(8,'Natural Caverns')};
  const check=()=>passageHeaders(files,plan,6);
  assert.equal(check().verifiedHeaders,4);
  files['quicksave.bak']=save(6,'Imperial Substructure');
  assert.throws(check,/location/);
  files['quicksave.bak']=save(8,'Natural Caverns');
  assert.throws(check,/progression/);
});

test('seventh quicksave follows both the patrol autosave and sixth quicksave',()=>{
  const files={'autosave.bak':save(3),'quicksave.bak':save(9,'Natural Caverns'),
    'quicksave.ess':save(10,'Natural Caverns'),'autosave.ess':save(8,'Natural Caverns')};
  const check=()=>passageHeaders(files,plan,7);
  assert.equal(check().verifiedHeaders,4);
  files['quicksave.bak']=save(7,'Natural Caverns');
  assert.throws(check,/progression/);
  files['quicksave.bak']=save(9,'Imperial Substructure');
  assert.throws(check,/location/);
});

test('eighth quicksave changes only the current location to Imperial Subterrane',()=>{
  const files={'autosave.bak':save(3),'quicksave.bak':save(10,'Natural Caverns'),
    'quicksave.ess':save(11,'Imperial Subterrane'),'autosave.ess':save(8,'Natural Caverns')};
  const check=()=>passageHeaders(files,plan,8);
  assert.equal(check().verifiedHeaders,4);
  files['quicksave.ess']=save(11,'Natural Caverns');
  assert.throws(check,/location/);
  files['quicksave.ess']=save(10,'Imperial Subterrane');
  assert.throws(check,/progression/);
  files['quicksave.ess']=save(11,'Imperial Subterrane');
  files['quicksave.bak']=save(10,'Imperial Subterrane');
  assert.throws(check,/location/);
});

test('ninth quicksave retains the first Subterrane backup and the cavern autosave',()=>{
  const files={'autosave.bak':save(3),'quicksave.bak':save(11,'Imperial Subterrane'),
    'quicksave.ess':save(12,'Imperial Subterrane'),'autosave.ess':save(8,'Natural Caverns')};
  const check=()=>passageHeaders(files,plan,9);
  assert.equal(check().verifiedHeaders,4);
  files['quicksave.bak']=save(11,'Natural Caverns');
  assert.throws(check,/location/);
  files['quicksave.bak']=save(12,'Imperial Subterrane');
  assert.throws(check,/progression/);
});

test('tenth quicksave moves to The Sanctum and keeps the birthsign backup',()=>{
  const files={'autosave.bak':save(3),'quicksave.bak':save(12,'Imperial Subterrane'),
    'quicksave.ess':save(13,'The Sanctum'),'autosave.ess':save(8,'Natural Caverns')};
  const check=()=>passageHeaders(files,plan,10,3);
  assert.equal(check().verifiedHeaders,4);
  for (const pair of [[10,2],[11,3],[0,3],[4,3],[6,2]])
    assert.throws(()=>passageHeaders(files,plan,...pair),/generations/);
  files['quicksave.bak']=save(12,'The Sanctum');
  assert.throws(check,/location/);
  files['quicksave.bak']=save(13,'Imperial Subterrane');
  assert.throws(check,/progression/);
});

test('fourth autosave follows the Sanctum entrance and precedes the exit key F5',()=>{
  const files={'autosave.bak':save(8,'Natural Caverns'),'quicksave.bak':save(12,'Imperial Subterrane'),
    'quicksave.ess':save(13,'The Sanctum'),'autosave.ess':save(14,'The Sanctum')};
  assert.equal(passageHeaders(files,plan,10,4).verifiedHeaders,4);
  files['quicksave.bak']=files['quicksave.ess'];
  files['quicksave.ess']=save(15,'The Sanctum');
  assert.equal(passageHeaders(files,plan,11,4).verifiedHeaders,4);
  assert.throws(()=>passageHeaders(files,plan,11,3),/generations/);
  files['autosave.ess']=save(16,'The Sanctum');
  assert.throws(()=>passageHeaders(files,plan,11,4),/progression/);
  files['autosave.bak']=save(8);
  assert.throws(()=>passageHeaders(files,plan,11,4),/location/);
});

test('Sewers F5 follows the last Sanctum quicksave without rotating autosave',()=>{
  const files={'autosave.bak':save(8,'Natural Caverns'),'autosave.ess':save(14,'The Sanctum'),
    'quicksave.bak':save(15,'The Sanctum'),'quicksave.ess':save(16,'Sewers')};
  const check=()=>passageHeaders(files,plan,12,4);
  assert.equal(check().verifiedHeaders,4);
  files['quicksave.bak']=save(13,'The Sanctum');
  assert.throws(check,/progression/);
  files['quicksave.bak']=save(15,'Sewers');
  assert.throws(check,/location/);
});

test('gate F5 at the sewer exit keeps both quicksaves in Sewers',()=>{
  const files={'autosave.bak':save(8,'Natural Caverns'),'autosave.ess':save(14,'The Sanctum'),
    'quicksave.bak':save(16,'Sewers'),'quicksave.ess':save(17,'Sewers')};
  const check=()=>passageHeaders(files,plan,13,4);
  assert.equal(check().verifiedHeaders,4);
  files['quicksave.bak']=save(15,'The Sanctum');
  assert.throws(check,/location/);
});
