import unittest
from copy import deepcopy

from tools.trace_dungeon_restore import magic_summary


class MagicWalk(unittest.TestCase):
    def test_spell_requires_control_polls_target_kill_and_complete_sound(self):
        trail=[dict(n=100,x=14,target=0),dict(n=310,x=635,target=0x38819),dict(n=650,x=680,y=250,z=134,target=0)]
        rows=[dict(n=100,dead=0,kills=3,stages=[34,52],mq=52),dict(n=370,dead=1,kills=4),
              dict(n=425,dead=2,kills=4)]
        route=dict(keys=[[111,True],[300,False]],polls=189,casts=[250],castPolls=3,attacks=[315,339],
                   changes=rows,trail=trail)
        audio=[dict(n=250,id=1,type='play',frames=0x22c72,active=0x224fe,peak=31270,
                    loop=False,volume=-1000,offset=0,rate=44100,bits=16,channels=1),
               dict(n=335,type='dispose',id=1,remainingFrames=0)]
        valid=dict(magic=route,playerResult=dict(gate=dict(audio=audio)))
        self.assertEqual(magic_summary(valid)['kills'],4)
        late=deepcopy(valid)
        late['magic']['changes'][-1]['n']=689
        with self.assertRaisesRegex(ValueError,'late rat death'):
            magic_summary(late)
        late['zombie']={}
        self.assertEqual(magic_summary(late)['dead'],689)
        late['magic']['changes'][-1]['n']=801
        with self.assertRaisesRegex(ValueError,'late rat death'):
            magic_summary(late)
        for path,bad in [(('polls',),0),(('castPolls',),4),(('casts',),[250,335]),
                         (('trail',1,'target'),0),(('changes',1,'n'),338),(('changes',2,'dead'),1)]:
            altered=deepcopy(valid)
            row=altered['magic']
            for part in path[:-1]:
                row=row[part]
            row[path[-1]]=bad
            with self.subTest(path=path),self.assertRaises(ValueError):
                magic_summary(altered)
        live=deepcopy(valid)
        live['magic']['trail']=[dict(n=100,x=14,y=383,z=131,target=0),
            dict(n=320,x=365,y=263,z=121,rat=[440,260,120],target=0x38819),
            dict(n=650,x=365,y=263,z=121,rat=[440,260,120],target=0)]
        self.assertEqual(magic_summary(live,live=True)['kills'],4)
        chase=deepcopy(live)
        chase['zombie']={}
        fight=chase['magic']
        fight.update(limit=1250,handoff=830,attacks=[735,753])
        fight['trail'][1]['n']=740
        fight['trail'][2]['n']=830
        fight['changes'][1]['n']=775
        fight['changes'][2]['n']=820
        self.assertEqual(magic_summary(chase,live=True)['handoff'],830)
        for bad in (810,820,840,1260):
            fight['handoff']=fight['trail'][-1]['n']=bad
            with self.assertRaisesRegex(ValueError,'handoff'):
                magic_summary(chase,live=True)
        with self.assertRaisesRegex(ValueError,'spell approach'):
            magic_summary(live)
        live['magic']['trail'][1]['rat']=[900,260,120]
        with self.assertRaisesRegex(ValueError,'melee range'):
            magic_summary(live,live=True)
        audio[-1]['type']='ended'
        self.assertTrue(magic_summary(valid)['effect']['naturalEnd'])
        audio[-1]['remainingFrames']=1
        with self.assertRaisesRegex(ValueError,'interrupted'):
            magic_summary(valid)
