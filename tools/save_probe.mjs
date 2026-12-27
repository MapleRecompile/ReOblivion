// Private local diagnostic. The database path comes from the test harness,
// never from Win32 file arguments. No player data is returned in the report.
import {DatabaseSync} from 'node:sqlite';
import {join} from 'node:path';
import {serialize,deserialize} from 'node:v8';
import {restoreSaves} from '../web/vfs/save_store.mjs';

export async function openProbe(dir,plan,{readOnly=false}={}) {
  const db=new DatabaseSync(join(dir,'probe.sqlite'),{readOnly});
  if (!readOnly) db.exec('CREATE TABLE IF NOT EXISTS slots(name TEXT PRIMARY KEY, revision INTEGER, data BLOB)');
  const insert=db.prepare('INSERT OR IGNORE INTO slots VALUES (?, ?, ?)');
  const update=db.prepare('UPDATE slots SET revision=?,data=? WHERE name=? AND revision=?');
  const loaded=new Map();
  const storage={
    load:()=>db.prepare('SELECT data FROM slots').all().map(r=>{
      const row=deserialize(r.data);
      loaded.set(row.key,row.revision);
      return row;
    }),
    replace(row) {
      const {key,revision}=row,bytes=serialize(row);
      const result=revision===1?insert.run(key,revision,bytes):update.run(revision,bytes,key,revision-1);
      if (result.changes!==1) throw Object.assign(Error('stale save'),{name:'SaveConflict'});
    }
  };
  try {
    const context=JSON.stringify(['tes4-1.0.228-cb6aa2fb',plan.ordered.map(p=>[p.key,p.provider])]);
    const {saves,recovered,revisions}=await restoreSaves(storage,context);
    const before=revisions();
    return {saves,loaded,summary:()=>({before,after:revisions(),recovered:recovered.length}),close:()=>db.close()};
  } catch (error) {db.close();throw error;}
}
