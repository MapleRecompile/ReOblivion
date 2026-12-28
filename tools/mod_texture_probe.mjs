// Synthetic image only. Return a 64 x 16 black and yellow checkerboard.
// The input contains one BGRA8 level. D3DX generates the smaller levels.
import {strict as assert} from 'node:assert';
import {createHash} from 'node:crypto';
import {fatMillis} from '../web/vfs/search.mjs';

const digest=data=>createHash('sha256').update(data).digest('hex');
export function checkerboard() {
  const width=64,height=16,data=Buffer.alloc(128+width*height*4);
  for (const [p,v] of [[0,0x20534444],[4,124],[8,0x100f],[12,height],[16,width],[20,width*4],
    [76,32],[80,0x41],[88,32],[92,0xff0000],[96,0xff00],[100,255],[104,0xff000000],[108,0x1000]])
    data.writeUInt32LE(v,p);
  for (let y=0;y<height;y++) for (let x=0;x<width;x++)
    data.writeUInt32LE((x^y)&4?0xffffff00:0xff000000,128+4*(x+y*width));
  return data;
}

const path='Data/Textures/Menus/Loading/',name='tes_oblivion_logo_final.dds';
const half='Data/Textures/Menus50/Loading/';
const other='probe'.padEnd(name.length-4,'_')+'.dds';
const archive='Data/Oblivion - Textures - Compressed.bsa';
export const textureModes=['dds-base','dds-old','dds-equal','dds-new','dds-full','dds-path','dds-pair'];

export async function textureExperiment({mode,baseMount,layer,selection,xml,menu,archiveMs,installed}) {
  const image=checkerboard(),payload=digest(image.subarray(128));
  const textureMs=fatMillis(baseMount.stat(archive).fatTime);
  const delta={'dds-old':-2000,'dds-equal':0,'dds-new':2000}[mode];
  if (delta!==undefined)
    installed.push(await layer('checker',half+name,image,textureMs+delta));
  if (mode==='dds-full') installed.push(await layer('checker',path+name,image,textureMs+2000));
  if (mode==='dds-path' || mode==='dds-pair') {
    const modified=xml.slice();
    const at=Buffer.from(modified).indexOf(name);
    assert.ok(at>=0);
    modified.set(Buffer.from(other),at);
    installed.push(await layer('redirect',menu,modified,archiveMs+2000));
    installed.push(await layer('checker',path+other,image,textureMs+2000));
    if (mode==='dds-pair') installed.push(await layer('older',path+name,image,textureMs-2000));
  }

  let uploads=0;
  const textures=new WeakSet(),drawX=[];
  return {
    selection:{paths:[...selection.paths,path+name,path+other,half+name],archives:[...selection.archives,archive]},
    attach(target) {
      const create=target.createTexture;
      target.createTexture=layout=>{
        const resource=create(layout);
        if (layout.width!==64 || layout.height!==16 || layout.format!==21) return resource;
        const upload=resource.upload;
        resource.upload=(level,rect,bytes,face)=>{
          upload(level,rect,bytes,face);
          if (level) return;
          textures.delete(resource.texture);
          if (rect.start===0 && rect.rowBytes===256 && rect.rows===16 && digest(bytes)===payload) {
            textures.add(resource.texture);
            uploads++;
          }
        };
        return resource;
      };
    },
    draw(packet) {
      if (packet.primitives===2 && textures.has(packet.image?.texture)) drawX.push(packet.world[12]);
    },
    clear(){drawX.length=0;},
    snapshot:()=>({bgraSha256:payload,uploads,drawX})
  };
}

export function verifyTextureExperiment(row) {
  const {mode,texture,worldX,resources:[xml,,full,renamed,half]}=row;
  const redirect=mode==='dds-path' || mode==='dds-pair',replace=mode==='dds-new';
  const rendered=redirect || replace;
  assert.equal(full.members[0].reads,0);
  assert.equal(full.loose?.reads??0,0);
  assert.equal(half.members[0].overlapBytes,rendered?0:half.members[0].bytes);
  assert.equal(half.loose?.exact??0,replace?1:0);
  assert.equal(half.loose?.reads??0,replace?1:0);
  assert.equal(renamed.members.length,0);
  assert.equal(renamed.loose?.exact??0,redirect?1:0);
  assert.equal(xml.loose?.exact??0,redirect?1:0);
  assert.equal(xml.members[0].overlapBytes,redirect?0:xml.members[0].bytes);
  assert.equal(texture.uploads,rendered?1:0);
  assert.deepEqual(texture.drawX,rendered?[-371]:[]);
  assert.deepEqual(worldX,rendered?[-376]:[-371,-376]);
}
