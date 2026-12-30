import json
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf.uniform_profile import GPU, SOAK, instrument, summary


class UniformProfile(unittest.TestCase):
    def test_count_changed_and_equal_snapshots_across_windows(self):
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in (GPU,SOAK)}
        instrument(routes)
        subprocess.run(['node','--input-type=module','--check'],input=routes[SOAK][1](),check=True)
        with TemporaryDirectory() as tmp:
            folder=Path(tmp)
            shutil.copytree(ROOT/'web/gpu',folder/'web/gpu')
            (folder/GPU[1:]).write_bytes(routes[GPU][1]())
            js="""
import {prepareProgram} from './tools/perf/program_fixture.mjs';
import {pathToFileURL} from 'node:url';
const dir=process.argv[2];
const {nextUniformWindow}=await import(pathToFileURL(dir+'/web/gpu/programmable.mjs'));
const f=await prepareProgram(dir,[0],[0],10);
f.begin();f.select(0);
const d={register:1,values:[1,2,3,4]};
f.packet.vs.result.reflection.floatDefaults=[d];
nextUniformWindow();
f.draw();f.draw();
const a=nextUniformWindow();
f.packet.constants.vs.F[10*4]=1;
f.packet.constants.vs.F[82*4]=1;
f.packet.constants.ps.F[191]=1;
f.draw();f.draw();
const b=nextUniformWindow();
f.close();
console.log(JSON.stringify([a,b]));
"""
            first,second=json.loads(subprocess.check_output(['node','--input-type=module','-',tmp],
                                                           input=js,text=True,cwd=ROOT))
        data=[dict(frame=0),dict(frame=1,drawn=2,uniforms=first),dict(frame=2,drawn=4,uniforms=second)]
        a,b=summary(data)
        self.assertEqual(a['vs']['plain'],2)
        self.assertEqual(a['vs']['changedLength'],1)
        self.assertEqual(b['vs']['compared'],11+196)
        self.assertEqual(b['ps']['compared'],48*2)
        self.assertEqual(b['ps']['equal'],1)
        data[2]['drawn']=5
        with self.assertRaisesRegex(ValueError,'stage'):
            summary(data)
        data[2]['drawn']=4
        next(iter(second[0].values()))['first']={'196':1}
        with self.assertRaisesRegex(ValueError,'uniform counts'):
            summary(data)
