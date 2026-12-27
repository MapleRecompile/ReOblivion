import unittest
from copy import deepcopy
import json
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch
from tools.trace_passage import capture_unmapped, check_reopen, finish


def pair():
    def build(resume):
        start=0 if resume else 2500
        frames=[dict(n=start+(0 if resume else 4),cg=19,mq=10,open=False,menus=[1004],
                     ms=5,player=[780,0,-110]),dict(n=start+1100,ms=60005)]
        stages=[dict(n=i*100,cg=cg,mq=10) for i,cg in enumerate([19,20,22,23,24] if resume else [19,20])]
        audio=[dict(type='play',n=start+1,volume=-400,active=40)]
        if resume:
            audio.append(dict(type='play',n=301,volume=-400,active=40,loop=False))
        gate=dict(stages=stages,audio=audio,party=[dict(positions=[[20,2100,-640]]*4)])
        slots=[dict(quick=False,bytes=130 if resume else 100),dict(quick=True,bytes=120)]
        hashes={'autosave.ess':'new' if resume else 'old','quicksave.ess':'quick'}
        if resume:
            hashes['autosave.bak']='old'
        events=[dict(quick=not resume,op='WriteFile',tes4Signature=True)]
        if resume:
            events[:0]=[dict(quick=True,op='ReadFile',handle=9,result=1,at=0,bytes=120),
                        dict(quick=True,op='CloseHandle',handle=9,result=1)]
        b=dict(wasmSha256='same',sceneSwaps=1220 if resume else 3770,
               playerResult=dict(gate=gate),passage=dict(start=start,frames=frames,polls=0 if resume else 2),
               music=dict(packets=3),newGame=dict(resume=resume),
               quest=dict(controlsAt=120,selected=not resume,resumedHUD=resume,activeForm='0x1e723'),
               slots=slots,saveDigests=hashes,saveIO=dict(events=events),
               saveStats=dict(writers=0,files=3 if resume else 2,used=350 if resume else 220),
               saveProbe=dict(before=[1,1] if resume else [],after=[1,2] if resume else [1,1],recovered=0),
               saveOpens=[dict(quick=True,swap=2624,result=9)],
               saveRotation=[dict(op='move',auto=True,backup=True,result=1,swap=760)],
               passageWalk=dict(turn=80,down=86,up=710,polls=624,
                                reached=[dict(n=170+i*60) for i in range(10)],
                                trail=[[300,650,1200,-450,0],[660,300,1660,-640,4.71]]))
        return dict(build=b,stop=dict(reason='player route collected'))
    return build(False),build(True)


class Passage(unittest.TestCase):
    def test_reopen_requires_identical_bytes_and_only_two_visible_slots(self):
        _,second=pair()
        b=second['build']
        stored=dict(digests=b['saveDigests'],stats=b['saveStats'],
                    visible=['autosave.ess','quicksave.ess'],
                    probe=dict(before=[2,1],after=[2,1],recovered=0))
        self.assertEqual(check_reopen(b,stored)['verifiedFiles'],3)
        for key,field,value in [('probe','recovered',1),('probe','after',[1,1]),
                                ('stats','files',2),('stats','used',349),('stats','writers',1),
                                ('visible',1,'autosave.bak'),
                                *(('digests',leaf,'different') for leaf in b['saveDigests'])]:
            current=deepcopy(stored)
            current[key][field]=value
            with self.subTest(field=field), self.assertRaises(ValueError):
                check_reopen(b,current)

    def test_unmapped_summary_survives_a_failed_walk(self):
        a,b=pair()
        b['build']['wasmSha256']='a'*64
        b.update(stop=dict(reason='unmapped',pc='0x77c4e0',private='not for reports'),
                 stack=[1,2,3,4,5])
        with TemporaryDirectory() as tmp, patch('builtins.print'):
            self.assertIsNone(capture_unmapped(a,False,Path(tmp)))
            record=capture_unmapped(b,True,Path(tmp))
            self.assertEqual(record['stack'],[1,2,3,4])
            self.assertEqual(record['stop'],dict(reason='unmapped',pc='0x77c4e0'))
            self.assertNotIn('saveDigests',record)
            path=Path(tmp)/'passage-0077c4e0-aaaaaaaaaaaa-continue-stop-local.json'
            b['stack']=[9]
            capture_unmapped(b,True,Path(tmp))
            self.assertEqual(record,json.loads(path.read_text()))
            b['build']['wasmSha256']='b'*64
            capture_unmapped(b,True,Path(tmp))
            self.assertEqual(len(list(Path(tmp).glob('*-stop-local.json'))),2)
            b['build']['wasmSha256']='../unexpected'
            with self.assertRaisesRegex(ValueError,'invalid Wasm'):
                capture_unmapped(b,True,Path(tmp))
            self.assertFalse((Path(tmp)/'passage-local.json').exists())
            with self.assertRaisesRegex(ValueError,'walk stopped'):
                finish(a,b)

    def test_resume_and_rotation_are_both_required(self):
        a,b=pair()
        self.assertEqual(finish(a,b)['quicksaveReadBytes'],120)
        for path,value in [
                (('saveIO','events',0,'bytes'),119),(('saveIO','events',0,'at'),1),
                (('saveDigests','autosave.bak'),'other'),(('saveDigests','quicksave.ess'),'changed'),
                (('saveStats','used'),220),(('saveRotation',0,'result'),0),
                (('passage','frames',0,'open'),True),(('passage','frames',0,'cg'),6),
                (('passage','frames',1,'n'),1099),
                (('passage','frames',0,'player'),[700,0,-110]),(('passage','polls'),2),
                (('passageWalk','up'),702),(('passageWalk','polls'),0),
                (('playerResult','gate','audio',1,'skippedActive'),40),
                (('playerResult','gate','audio',1,'volume'),-10000),
                (('playerResult','gate','audio',1,'loop'),True),
                (('playerResult','gate','audio',1,'n'),299),
                (('playerResult','gate','stages',3,'cg'),22),
                (('playerResult','gate','stages',4,'cg'),23),(('wasmSha256',),'other')]:
            copy=deepcopy(b)
            row=copy['build']
            for key in path[:-1]:
                row=row[key]
            row[path[-1]]=value
            with self.subTest(path=path),self.assertRaises(ValueError):
                finish(a,copy)
        b['stop']['reason']='unmapped'
        with self.assertRaisesRegex(ValueError,'stopped'):
            finish(a,b)
