"""Private, optional cache of the New Game leg. Continue only sees a copy."""
from contextlib import closing
import hashlib
import json
from pathlib import Path
import sqlite3
from tempfile import TemporaryDirectory

from tools.analyze.pe import require


def digest(file):
    with file.open('rb') as stream:
        return hashlib.file_digest(stream,'sha256').hexdigest()


def copy_slots(source,destination,revision=1):
    path=destination/'probe.sqlite'
    require(not path.exists(),'checkpoint destination must be empty')
    with closing(sqlite3.connect((source/'probe.sqlite').resolve().as_uri()+'?mode=ro',uri=True)) as db:
        with closing(sqlite3.connect(path)) as out:
            db.backup(out)
            slots=out.execute('SELECT revision,length(data) FROM slots').fetchall()
            expected=revision if isinstance(revision,tuple) else (revision,revision)
            require(len(slots)==2 and sorted(rev for rev,size in slots if size>0)==list(expected),
                    f'expected two generation {revision} saves')


def checkpoint(folder,work,wasm,create):
    """Use one read-only F5 snapshot per Wasm. Keep transient data outside git."""
    work=Path(work)
    key=digest(wasm)
    folder.mkdir(mode=0o700,parents=True,exist_ok=True)
    saved=folder/key
    if saved.exists():
        data=json.loads((saved/'checkpoint.json').read_bytes())
        require(data['build']['wasmSha256']==key and
                data['database']==digest(saved/'probe.sqlite'),'changed passage checkpoint')
        copy_slots(saved,work)
        return data,True
    first=create()
    require(first['stop']['reason']=='player route collected','first route stopped')
    b=first['build']
    require(b['wasmSha256']==key and b['saveProbe']==dict(before=[],after=[1,1],recovered=0) and
            b['passage']['polls']==2 and not b['saveStats']['writers'],'incomplete passage checkpoint')
    # Store only the measurements required by check(), phase() and page_demand().
    fields=('wasmSha256','saveProbe','saveStats','quest','slots','passage','saveOpens',
            'saveDigests','sceneSwaps','pageReuse','presents','startPresent')
    small={k:b[k] for k in fields}
    gate=b['playerResult']['gate']
    small.update(gate={k:gate[k] for k in ('stages','audio','party')},
                 music=dict(packets=b['music']['packets']),saveIO=dict(events=b['saveIO']['events']))
    with TemporaryDirectory(dir=folder) as tmp:
        staging=Path(tmp)
        copy_slots(work,staging)
        data=dict(stop=dict(reason='player route collected'),build=small,database=digest(staging/'probe.sqlite'))
        (staging/'checkpoint.json').write_text(json.dumps(data))
        staging.rename(saved)
    return first,False


def gear_checkpoint(folder,work,wasm,verified=None):
    """Keep a validated second F5 independent of the opening checkpoint."""
    key=digest(wasm)
    parent=folder/key
    saved=parent/'gear'
    work=Path(work)
    if verified is not None:
        b=verified['build']
        require(b['wasmSha256']==key and b['saveProbe']==dict(before=[1,1],after=[2,2],recovered=0)
                and b['gearCheck']['down'] and b['saveStats']['files']==4 and not b['saveStats']['writers']
                and len(b['saveDigests'])==4,'incomplete gear checkpoint')
        if saved.exists():
            return False
        parent.mkdir(mode=0o700,parents=True,exist_ok=True)
        fields=('wasmSha256','quest','slots','saveProbe','saveStats','saveDigests','saveRotation','gearCheck')
        small={k:b[k] for k in fields}
        small['pitGear']=dict(clicks=[c for c in b['pitGear']['clicks'] if c['kind']=='equip'])
        with TemporaryDirectory(dir=parent) as tmp:
            staging=Path(tmp)
            copy_slots(work,staging,2)
            data=dict(build=small,database=digest(staging/'probe.sqlite'))
            (staging/'checkpoint.json').write_text(json.dumps(data))
            staging.rename(saved)
        return True
    require(saved.is_dir(),'run --gear-roundtrip --cache-checkpoint for this Wasm first')
    data=json.loads((saved/'checkpoint.json').read_bytes())
    require(data['build']['wasmSha256']==key and data['database']==digest(saved/'probe.sqlite'),
            'changed gear checkpoint')
    copy_slots(saved,work,2)
    return data


# Private directory, trace section containing the F5 samples, quicksave
# generation. Later saves may include a trace of an earlier section.
DUNGEON_SAVES=(
    ('gate','escape',13), ('sewer','sewer',12), ('exit_key','amulet',11), ('sanctum','sanctum',10), ('sign','ambush',9), ('subterrane','camp',8),
    ('chest','fire',7), ('tripwire','tripwire',6), ('cavern','cavern',5),
    ('hall','zombie',4), ('dungeon','dungeon',3),
)


def autosave_at(step):
    # The patrol and the last conversation with Baurus each add one autosave.
    return 2+int(step>=6)+int(step>=11)


def dungeon_slot(*,hall=False,cavern=False,tripwire=False,chest=False,subterrane=False,sign=False,sanctum=False,exit_key=False,sewer=False,gate=False):
    flags=dict(hall=hall,cavern=cavern,tripwire=tripwire,chest=chest,subterrane=subterrane,sign=sign,sanctum=sanctum,exit_key=exit_key,sewer=sewer,gate=gate,dungeon=True)
    return next(slot for slot in DUNGEON_SAVES if flags[slot[0]])


def dungeon_checkpoint(folder,work,key,verified=None,*,hall=False,cavern=False,tripwire=False,chest=False,subterrane=False,sign=False,sanctum=False,exit_key=False,sewer=False,gate=False):
    """Keep each underground F5 under its producing Wasm digest, even across AOT fixes."""
    require(sum((hall,cavern,tripwire,chest,subterrane,sign,sanctum,exit_key,sewer,gate))<=1,'conflicting dungeon checkpoints')
    name,part,step=dungeon_slot(hall=hall,cavern=cavern,tripwire=tripwire,chest=chest,
                                subterrane=subterrane,sign=sign,sanctum=sanctum,exit_key=exit_key,sewer=sewer,gate=gate)
    auto=autosave_at(step)
    require(len(key)==64 and all(c in '0123456789abcdef' for c in key),'invalid source Wasm digest')
    parent=folder/key
    saved=parent/name
    work=Path(work)
    if verified is not None:
        b=verified['build']
        require(b['wasmSha256']==key and b['saveProbe']==dict(before=[autosave_at(step-1),step-1],after=[auto,step],recovered=0)
                and b[part]['save']['down'] and b['saveStats']['files']==4 and not b['saveStats']['writers']
                and len(b['saveDigests'])==4,'incomplete dungeon checkpoint')
        if saved.exists():
            return False
        parent.mkdir(mode=0o700,parents=True,exist_ok=True)
        keep=('wasmSha256','slots','saveProbe','saveStats','saveDigests')
        small={k:b[k] for k in keep}
        small[part]=dict(save=b[part]['save'])
        with TemporaryDirectory(dir=parent) as tmp:
            staging=Path(tmp)
            copy_slots(work,staging,(auto,step))
            data=dict(build=small,database=digest(staging/'probe.sqlite'))
            (staging/'checkpoint.json').write_text(json.dumps(data))
            staging.rename(saved)
        return True
    option='--exit-key' if exit_key else f'--save-{name}'
    require(saved.is_dir(),f'run {option} --cache-checkpoint for this Wasm first')
    data=json.loads((saved/'checkpoint.json').read_bytes())
    require(data['build']['wasmSha256']==key and data['database']==digest(saved/'probe.sqlite'),
            'changed dungeon checkpoint')
    copy_slots(saved,work,(auto,step))
    return data
