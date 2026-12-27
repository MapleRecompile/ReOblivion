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


def copy_slots(source,destination):
    path=destination/'probe.sqlite'
    require(not path.exists(),'checkpoint destination must be empty')
    with closing(sqlite3.connect((source/'probe.sqlite').resolve().as_uri()+'?mode=ro',uri=True)) as db:
        with closing(sqlite3.connect(path)) as out:
            db.backup(out)
            slots=out.execute('SELECT revision,length(data) FROM slots').fetchall()
            require(len(slots)==2 and all(rev==1 and size>0 for rev,size in slots),
                    'expected only the two initial saves')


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
