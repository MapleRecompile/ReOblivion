import unittest
from copy import deepcopy
import json
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch
from tools.trace_passage import capture_unmapped, check_reopen, finish, page_demand, combat_summary, loot_summary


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
    def test_captain_requires_verified_deaths_and_a_later_container(self):
        route=dict(changes=[
            dict(n=70,states=[0,0],deadCount=0,kills=4,stages=[24],menus=[1004]),
            dict(n=93,states=[1,2],deadCount=2,kills=6,stages=[15,24,28],menus=[1004]),
            dict(n=165,states=[2,2],deadCount=2,kills=6,stages=[15,18,24,28],menus=[1004,1008])],
            prompt=dict(n=95,callback=0,arg=0),clicks=[[115,320,312]],closed=127,button=1,payloadMatches=True,
            activate=160,target='0x32a15')
        def check(sample):
            return loot_summary(dict(pitLoot=sample,pitCombat=dict(attacks=[80],completed=93)))
        self.assertEqual(check(route)['playerKillDelta'],2)
        for index,field,value in [(0,'states',[1,0]),(1,'states',[6,2]),(1,'deadCount',1),(1,'kills',5),
                                  (1,'stages',[24,28]),(2,'menus',[1004]),(2,'stages',[15,24,28])]:
            bad=deepcopy(route)
            bad['changes'][index][field]=value
            with self.assertRaises(ValueError):
                check(bad)
        for change in [dict(target='0x37e42'),dict(activate=166),dict(button=2),dict(payloadMatches=False)]:
            with self.assertRaises(ValueError):
                check(route|change)

    def test_combat_inputs_need_reply_turn_and_nearby_target(self):
        b=dict(quest=dict(controlsAt=120),
               pitCombat=dict(payloadMatches=True,button=1,opened=10,clicked=30,closed=35,ready=43,
                              turns=[[65,500,300],[85,30,99]],attacks=[85]),
               player=[dict(frame=n+120,menus=[1011] if n in (30,100) else [1004],yaw=yaw)
                       for n,yaw in [(30,0),(35,0),(43,0),(65,0),(85,1),(100,1)]],
               playerResult=dict(gate=dict(party=[dict(n=n,player=[2,0,0],rats=[[d,0,0],None])
                                                 for n,d in [(50,302),(75,101)]])))
        self.assertEqual(combat_summary(b)['nextNotification'],100)
        for path,value in [
            (('pitCombat','button'),2),(('pitCombat','payloadMatches'),False),
            (('player',4,'yaw'),2*3.141592653589793),(('player',4,'menus'),[1011]),
            (('pitCombat','attacks'),[65]),(('playerResult','gate','party',1,'rats'),[None,None])]:
            copy=deepcopy(b)
            row=copy
            for key in path[:-1]:
                row=row[key]
            row[path[-1]]=value
            with self.subTest(path=path),self.assertRaises(ValueError):
                combat_summary(copy)

    def test_demand_excludes_startup_and_tracks_overlapping_windows(self):
        b=dict(presents=160,startPresent=10,passage=dict(frames=[dict(n=4),dict(n=104)]),
               pageReuse=dict(pageBytes='0x10000',unique=234,firstUse=dict(
                   baseline=4,pending={},intervals=[200]+[0]*49+[1]+[0]*39+[10]+[0]*58+[19])))
        self.assertEqual(page_demand(b),dict(pageBytes=65536,processPages=234,samplePages=30,
            peakPages=19,peakAt=104,peak60Pages=29,peak60Start=45,zeroDemandIntervals=97))
        b['pageReuse']['firstUse']['pending']={'unflushed':1}
        with self.assertRaisesRegex(ValueError,'page trace'):
            page_demand(b)

    def test_pit_requires_motion_warning_and_stage_change(self):
        a,b=pair()
        build=b['build']
        build['passage']['frames'][-1]['n']=1550
        for t in [a,b]:
            t['build'].update(presents=2000,startPresent=100,pageReuse=dict(pageBytes=65536,
                unique=100,firstUse=dict(intervals=[0]*1900,baseline=100,pending={})))
        gate=build['playerResult']['gate']
        gate['stages'].extend([dict(n=1000,cg=28,mq=10),dict(n=1250,cg=29,mq=10),
                               dict(n=1300,cg=29,mq=24),dict(n=1350,cg=29,mq=28)])
        build['pitVoiceReads']=[dict(n=1080,name='Data/Oblivion - Voices2.bsa',offset=pos,size=size)
                                for pos,size in [(660958403,3584),(661531350,20992),(661552342,512)]]
        gate['party']=[dict(n=n,player=[10,y,-834],rats=[[n,0,0],[n,5,6]],positions=[None,None,[10,3260,-834],None])
                       for n,y in [(1025,2100),(1150,3100)]]
        build['passageWalk']['follow']=dict(turn=1000,down=1006,up=1150,polls=144,
            reached=[dict(n=1050),dict(n=1080),dict(n=1110),dict(n=1150,x=10,y=3100,z=-834)])
        gate['audio'].extend([dict(n=1100,type='play',id='a',volume=-1300,loop=False,
                                   channels=1,bits=16,rate=44100,frames=hex(117504),offset=0,
                                   active=hex(90244),peak=22556),
                              dict(n=1170,type='stop',id='a',remainingFrames=0)])
        with self.assertRaisesRegex(ValueError,'truncated'):
            finish(a,b)
        self.assertEqual(finish(a,b,True)['pit']['voice']['frames'],117504)
        for path,value in [
            (('stages',-3,'cg'),30),(('stages',-1,'mq'),25),(('party',-1,'positions',2),None),
            (('audio',-2,'frames'),117505),(('audio',-2,'offset'),5280),
            (('audio',-2,'active'),0),(('audio',-1,'remainingFrames'),400),
            (('audio',-1,'id'),'b'),(('audio',-1,'type'),'seek')]:
            row=gate
            for field in path[:-1]:
                row=row[field]
            old=row[path[-1]]
            row[path[-1]]=value
            with self.subTest(path=path),self.assertRaises(ValueError):
                finish(a,b,True)
            row[path[-1]]=old
        build['pitVoiceReads'][-1]['offset']+=1
        with self.assertRaisesRegex(ValueError,'resources'):
            finish(a,b,True)
        build['pitVoiceReads'][-1]['offset']-=1
        build['passageWalk']['follow']['reached'][-1]['z']=-642
        with self.assertRaisesRegex(ValueError,'landing'):
            finish(a,b,True)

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
