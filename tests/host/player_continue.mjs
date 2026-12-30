// Passive observer. The player drives Continue and chooses the generation.
import {saveHash} from '../../web/vfs/save_store.mjs';

export function observeContinue(saves,target,view) {
  let hash,hudFrames=0;
  const [selected]=saves.list(),reader=saves.reader;
  saves.reader=path=>{
    const read=reader(path);
    if (!read) return read;
    let covered=0;
    const data=new Uint8Array(selected.bytes);
    return (at,n)=>{
      const bytes=read(at,n);
      if (at<=covered && covered<data.length) {
        data.set(bytes,at);
        covered=Math.max(covered,at+bytes.length);
        if (covered===data.length) saveHash(data).then(result=>{hash=result;});
      }
      return bytes;
    };
  };
  const present=target.present;
  target.present=()=>{
    const code=present();
    if (!code && hash) {
      const word=p=>view.getUint32(p,true),table=word(0xabee6c);
      if (table && view.getUint16(0xabee72,true)>43 && word(table+12) &&
          !word(table+43*4) && !word(table+6*4) && ++hudFrames===10)
        postMessage({restoredHash:hash});
    }
    return code;
  };
}
