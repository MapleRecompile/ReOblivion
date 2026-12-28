from copy import deepcopy
import unittest

from tests.test_dungeon_save import checkpoint
from tools.trace_dungeon_restore import patrol_rotations
from tools.trace_tripwire import mechanisms,tripwire_end


class Tripwire(unittest.TestCase):
    def test_live_extension_requires_late_arrival_and_a_settled_tail(self):
        self.assertEqual(tripwire_end(dict(save={})),4500)
        leg=dict(liveEnd=5000,reached=[dict(node=11,n=4464)],trail=[dict(n=5000)])
        self.assertEqual(tripwire_end(leg),5000)
        for change in [dict(save={}),dict(liveEnd=5200),dict(trail=[dict(n=4990)]),
                       dict(reached=[dict(node=236,n=4464)]),dict(reached=[dict(node=11,n=4458)]),
                       dict(reached=[dict(node=11,n=4962)])]:
            with self.assertRaisesRegex(ValueError,'extended tripwire'):
                tripwire_end(dict(leg,**change))

    def test_zone_wire_and_maces_are_separate_events(self):
        rows=[]
        states=[0,0,[0,0],[0,0],[0,0]]
        for n,changes in [(1101,{}),(2090,{0:1}),(2190,{1:1,2:[1,20]}),
                          (2250,{2:[2,20],3:[1,20]}),(2310,{3:[2,20],4:[1,20]}),
                          (2370,{4:[2,20]}),(2550,{2:[3,5]}),(2610,{3:[3,5]}),(2670,{4:[3,5]})]:
            for i,value in changes.items():
                states[i]=value
            rows.append(dict(n=n,scripts=deepcopy(states),wire=9|(states[1]<<13)))
        self.assertEqual(mechanisms(rows)['maces'][1]['forward'],2310)
        for index,value in [(0,[2,20]),(1,[0,0]),(2,[1,5]),(3,[1,20]),(4,[3,20])]:
            altered=deepcopy(rows)
            altered[2]['scripts'][index]=value
            with self.subTest(index=index),self.assertRaises(ValueError):
                mechanisms(altered)
        rows[-1]['wire']=9
        with self.assertRaisesRegex(ValueError,'tripwire state'):
            mechanisms(rows)

    def test_sixth_quicksave_does_not_hide_an_incomplete_automatic_save(self):
        before,b=checkpoint()
        # Reuse the independent F5 fixture and prepend an automatic slot rotation.
        mid=deepcopy(before)
        mid['saveProbe']=dict(before=[2,5],after=[3,5],recovered=0)
        mid['saveDigests'].update({'autosave.bak':before['saveDigests']['autosave.ess'],'autosave.ess':'patrol'})
        b['saveDigests'].update({key:value for key,value in mid['saveDigests'].items() if key.startswith('auto')})
        next(row for row in mid['slots'] if not row['quick'])['bytes']=140
        next(row for row in b['slots'] if not row['quick'])['bytes']=140
        b['tripwire']=dict(beforeSave=mid,save=dict(down=4505,up=4507))
        for r in b['saveRotation']:
            r['swap']=4625
        b['saveRotation'][:0]=[dict(op='delete',swap=432,auto=False,quick=False,result=1),
                              dict(op='move',swap=432,auto=True,quick=False,backup=True,result=1)]
        b['saveOpens'][-1]['swap']=4625
        b['saveOpens'].insert(-1,dict(quick=False,swap=432,result=17))
        events=b['saveIO']['events']
        events[-3:-3]=[dict(e,quick=False,handle=17) for e in events[-3:]]
        b['saveIO']['writes']=4
        self.assertEqual(patrol_rotations(before,b,432),140)
        # Retail closes a probe handle before opening the quicksave writer.
        events.insert(-3,dict(op='CloseHandle',quick=True,handle=18,result=1))
        self.assertEqual(patrol_rotations(before,b,432),140)
        broken=deepcopy(b)
        del broken['saveIO']['events'][-5]
        with self.assertRaisesRegex(ValueError,'incomplete'):
            patrol_rotations(before,broken,432)
        for key in ('quicksave.bak','autosave.ess'):
            altered=deepcopy(b)
            altered['tripwire']['beforeSave']['saveDigests'][key]='different'
            with self.assertRaises(ValueError):
                patrol_rotations(before,altered,432)
        events[-7]['bytes']=5
        with self.assertRaisesRegex(ValueError,'incomplete'):
            patrol_rotations(before,b,432)

    def test_warning_during_mace_swing_requires_sample_exact_resume(self):
        from tools.trace_tripwire import trap_effect
        signature=(62876,62470,32767)
        play=dict(type='play',n=2553,id=15,channels=1,rate=44100,bits=16,volume=-300,
                  loop=False,offset=0,frames=62876,active=62470,peak=32767)
        audio=[play,dict(type='stop',n=2571,id=15,remainingFrames=11968),
               dict(play,n=2600,offset=50908),dict(type='ended',n=2608,id=15,remainingFrames=0)]
        def check(rows):
            return trap_effect(rows,2552,signature,dict(opened=2571,closed=2600))
        self.assertEqual(check(audio)['resumeOffset'],50908)
        for i,key,value in [(0,'offset',8),(2,'id',16),(2,'offset',0),(2,'offset',50907),
                            (2,'n',2650),(2,'active',62400),(3,'type','dispose')]:
            changed=deepcopy(audio)
            changed[i][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                check(changed)

    def test_health_notice_requires_new_completion_even_when_mq_stays_at_82(self):
        from tools.trace_tripwire import warning_summary
        leg=dict(changes=[dict(n=1101,mq=82,stages=[76,80,82],menus=[1004]),
                          dict(n=2500,mq=82,stages=[72,76,80,82],menus=[1004,1011]),
                          dict(n=2530,mq=82,stages=[72,76,80,82],menus=[1004])],
                 prompt=dict(n=2500,active=0x1e723,callback=0,arg=0,stages=[72,76,80,82]),
                 warning=2500,clicks=[[2520,320,298]],closed=2530,button=1,payloadMatches=True)
        self.assertEqual(warning_summary(leg)['stage'],72)
        leg['changes'][0]['stages'].append(72)
        with self.assertRaises(ValueError):
            warning_summary(leg)
