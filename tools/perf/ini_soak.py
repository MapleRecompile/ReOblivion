"""Time temporary graphics INI read overrides on a seeded exterior Continue."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import reference_soak
from tools.perf.scalar_soak import SAVE,SOAK

PROFILE='/web/vfs/profile.mjs'
WORKER='/tests/host/exterior_worker.mjs'
SETTINGS={
    'grass':('Display','bDoTallGrassEffect','0'),
    'water':('Water','bUseWaterReflections','0'),
    'objects':('LOD','fLODFadeOutMultObjects','3.0000'),
}
# Keep prior logs valid. Only this disposable distance trial reads five
# settings. Terrain, simulation cell count and actor visibility stay intact.
DISTANCE={
    **SETTINGS,
    'objects':('LOD','fLODFadeOutMultObjects','1.0000'),
    'buildings':('LOD','bDisplayLODBuildings','0'),
    'trees':('LOD','bDisplayLODTrees','0'),
}
PRESETS=('control',*SETTINGS,'distance','combined')


def settings(preset):
    require(preset in PRESETS,'unknown graphics preset')
    selected=DISTANCE if preset=='distance' else SETTINGS
    return {tag:dict(section=section,key=key,override=value if preset in (tag,'combined','distance') else None,
                     reads=0,writes=0,applied=0,effective=None,events=[])
            for tag,(section,key,value) in selected.items()}


def install(routes,preset,*,merge_passes=False,async_music=False):
    """Only the disposable worker receives this module. Keep template copy and writes intact."""
    config=json.dumps(settings(preset))
    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected private INI hook '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

    # A fresh ES module instance belongs to one worker. Observe only the
    # selected user keys, never unrelated settings or the install INI.
    edit(PROFILE,[
        ('export function profileServices(','''export const iniSettings='''+config+''';
const iniKeys=new Map(Object.values(iniSettings).map(row=>[
  (row.section+'.'+row.key).toLowerCase(),row]));
const iniKey=(section,key)=>iniKeys.get((section+'.'+key).toLowerCase());
export function profileServices('''),
        ('  const userKey=key(userIni);',"""  const userKey=key(userIni);
  if (existingIni!==undefined || saveIni!==undefined) throw Error('expected disposable INI');"""),
        ('return writeSetting(text(a),text(b),text(c,true),thread,frame);',
         """const section=text(a),item=text(b),value=text(c,true);
          const outcome=writeSetting(section,item,value,thread,frame);
          const row=iniKey(section,item);
          if (row) {
            row.writes++;
            if (row.events.length<32) row.events.push({name,value,eax:outcome.eax,
              error:outcome.error,pending:outcome.pending});
          }
          return outcome;"""),
        ('const value=lookup(path,text(a),text(b));',
         """const section=text(a),item=text(b),stored=lookup(path,section,item);
      const row=path===userKey && iniKey(section,item);
      const override=stored!==undefined && row && row.override!==null;
      const value=override?row.override:stored;
      function finish(eax,effective) {
        if (row) {
          row.reads++;
          row.effective=effective;
          if (override && String(effective)===row.override) row.applied++;
          if (row.events.length<32) row.events.push({name,stored:stored??null,effective});
        }
        return {eax};
      }"""),
        ('return {eax:n};','return finish(n,result.slice(0,n));'),
        ('if (value===undefined) return {eax:c};','if (value===undefined) return finish(c,c);'),
        ('return {eax:Number(value)>>>0};','return finish(Number(value)>>>0,Number(value)>>>0);')])
    edit(SOAK,[('gpu:memory(),','gpu:memory(),programTotals:target.programStats(),')])
    if async_music:
        marker='if (config.gate) action.soundProfile.music='
        edit(SAVE,[(marker,'if (config.gate) action.soundProfile.asyncMusicStart=true;\n    '+marker)])
    if merge_passes:
        edit(WORKER,[('display(device,canvas,{batch:true})',
                      'display(device,canvas,{batch:true,mergePasses:true})')])
    edit(WORKER,[
        ("import {saveDir} from '../../web/vfs/profile.mjs';",
         "import {saveDir,iniSettings} from '../../web/vfs/profile.mjs';"),
        ('return {...result,assets:source.stats(),','return {...result,iniSettings,assets:source.stats(),')])


def report(preset,rows):
    unobserved=[]
    incomplete=[]
    expected=settings(preset)
    require(isinstance(rows,dict) and rows.keys()==expected.keys(),'missing graphics INI report')
    for tag,initial in expected.items():
        row=rows[tag]
        require(all(row[k]==initial[k] for k in ('section','key','override')) and
                all(type(row[k]) is int and row[k]>=0 for k in ('reads','writes','applied')) and
                row['applied']<=row['reads'] and len(row['events'])==min(32,row['reads']+row['writes']),
                'invalid graphics INI counts')
        if row['override'] is None:
            require(not row['applied'],'unselected override')
        elif not row['reads']:
            unobserved.append(tag)
        elif row['applied']!=row['reads']:
            incomplete.append(tag)
    return dict(preset=preset,settings=rows,unobserved=unobserved,incomplete=incomplete)


def workload(samples,*,seconds=60):
    require(type(seconds) is int and seconds in (60,120) and len(samples)==1+seconds//30,
            'unexpected graphics windows')
    result=[]
    for before,after in zip(samples,samples[1:]):
        n=after['frame']-before['frame']
        prev,cur=before['programTotals'],after['programTotals']
        changes={k:cur[k]-prev[k] for k in ('draws','submissions','uploads','uploadBytes')}
        require(n==after['timing']['intervals'] and 0<n<=changes['submissions']<=changes['draws']
                and 0<=changes['uploads']<=changes['submissions'] and changes['uploadBytes']>=0,
                'inconsistent programmable workload')
        result.append(dict(frames=n,**changes))
    return result


def run(image,chrome,key,build,digest,*,preset,merge_passes=False,async_music=False):
    require(preset in PRESETS,'unknown graphics preset')
    original=reference_soak.standalone

    def start(routes,host,**options):
        original(routes,host,**options)
        install(routes,preset,merge_passes=merge_passes,async_music=async_music)

    with patch.object(reference_soak,'standalone',start):
        result=reference_soak.run(image,chrome,key,build,digest,inline=True,timing=True)
    record(result,preset,async_music=async_music)
    if merge_passes:
        result['mergeModes']='on'
    return result


def record(result,preset,*,async_music=False,seconds=60):
    result['ini']=report(preset,result['reload'].pop('iniSettings',None))
    result['ini']['windows']=workload(result['reload']['soak'],seconds=seconds)
    if async_music:
        music=result['reload']['music']
        require(0<music.get('asyncStarts',0)<=music['opened'] and music['maxStartReadMs']>=0,
                'missing async startup evidence')
        result['asyncMusicStart']=True


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--preset',choices=PRESETS,required=True)
    cli.add_argument('--async-music',action='store_true',help='allow verified base music to start asynchronously')
    cli.add_argument('--merge-passes',action='store_true',help='share the WebGPU encoder from startup')
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
             preset=args.preset,merge_passes=args.merge_passes,async_music=args.async_music)
    with args.output.open('x') as file:
        file.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['ini'])
    print(data['summary'])


if __name__=='__main__':
    main()
