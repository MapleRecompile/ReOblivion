import unittest
from copy import deepcopy

from tools.trace_amulet import assassination, last_words, gate_sequence, profession, defence, phase_pages, farewell, key_save


def encounter():
    rows=[]
    stages={}
    for n,cg,dead in [(100,68,[0,0,0,0]),(500,70,[0,0,0,0]),(570,71,[0,0,0,0]),(710,72,[0,0,0,0]),
                      (950,73,[0,0,0,0]),(951,74,[1,0,5,0]),(2350,74,[2,0,1,0]),(2351,80,[2,0,1,0]),
                      (2380,80,[2,0,2,0]),(2400,80,[2,0,2,1]),(2420,80,[2,0,2,2]),
                      (2421,84,[2,0,2,2]),(2460,85,[2,0,2,2]),(2600,86,[2,0,2,2])]:
        stages.setdefault(cg,n)
        rows.append(dict(n=n,cg=cg,id=0x22282,mq=82,playerState=0,kills=17,dead=dead,menus=[1004],
                         open=n<500,assassin=[3104,10369,-1389],disabled=int(951<=n<=2350),
                         amulet=dict(id=0x250a0,count=int(n>=951),equipped=False)))
    leg=dict(changes=rows,down=950,up=952,trail=[dict(n=950,target=0x32a18)],
             events=[dict(n=951,type='menu',speaker=0x32a18),dict(n=2300,type='closed',cg=74)])
    audio=[]
    for n,frames in [(499,72721),(951,436608),(1400,255744),(1850,233856)]:
        audio.append(dict(n=n,type='play',id=n,frames=frames,active=72210,peak=32768,volume=-1000,
                          offset=0,rate=44100,bits=16,channels=1,loop=False))
        audio.append(dict(n=n+50,type='ended',id=n,remainingFrames=0))
    return leg,stages,audio


class Amulet(unittest.TestCase):
    def test_gate_needs_both_closed_bit_and_complete_effect(self):
        leg,stages,audio=encounter()
        self.assertEqual(gate_sequence(leg,500,audio)['stages'],stages)
        for field,value in [('open',True),('playerState',1),('mq',80)]:
            altered=deepcopy(leg)
            altered['changes'][1][field]=value
            with self.subTest(field=field),self.assertRaises(ValueError):
                gate_sequence(altered,500,audio)
        audio[1]['remainingFrames']=1
        with self.assertRaises(ValueError):
            gate_sequence(leg,500,audio)

    def test_amulet_transfer_requires_three_complete_lines_and_the_correct_speaker(self):
        leg,stages,audio=encounter()
        self.assertEqual(last_words(leg,stages,audio)['count'],1)
        for change in [('count',0),('id',0x250a1),('equipped',True)]:
            altered=deepcopy(leg)
            altered['changes'][5]['amulet'][change[0]]=change[1]
            with self.assertRaises(ValueError):
                last_words(altered,stages,audio)
        with self.assertRaises(ValueError):
            last_words(leg,stages,audio[:-1])
        leg['events'][0]['speaker']=0x32a17
        with self.assertRaises(ValueError):
            last_words(leg,stages,audio)

    def test_ambush_requires_assassin_relocation_and_both_death_states(self):
        leg,stages,_=encounter()
        self.assertEqual(assassination(leg,stages,2300)['assassin']['dead'],2420)
        for i,k,v in [(7,'disabled',1),(5,'assassin',[3355,10363,-1442]),(9,'dead',[2,0,2,0]),(13,'dead',[2,0,0,2])]:
            altered=deepcopy(leg)
            altered['changes'][i][k]=v
            with self.assertRaises(ValueError):
                assassination(altered,stages,2300)

    def test_profession_checks_the_tutorial_dialog_and_player_class(self):
        guard=dict(closed=101,tutorial=101)
        notice=dict(prompt=dict(n=101,stages=[82,84],active=0x1e723,callback=0,arg=0),
                    button=1,payloadMatches=True,clicks=[[121,320,298]],closed=126)
        record=dict(opened=101,notice=notice,initial=dict(n=136,id=0x23787,previous=0x910),
                    chosen=0x23787,callback='0x589b30',applied=dict(n=167,id=0x23787),
                    clicks=[dict(n=144,button=4,kind='done'),dict(n=164,button=5,kind='confirm')])
        leg=dict(profession=record,changes=[dict(n=101,menus=[1011,1030]),dict(n=126,menus=[1030]),
                                          dict(n=149,menus=[1001,1030]),dict(n=167,menus=[1004])])
        self.assertEqual(profession(leg,guard)['recommended'],0x23787)
        for path,k,v in [(('notice','prompt'),'active',0x123),(('notice',),'button',2),
                         (('initial',),'id',0x910),((),'callback',0),(('clicks',1),'button',4),
                         (('applied',),'id',0x910),(('applied',),'n',166)]:
            altered=deepcopy(leg)
            target=altered['profession']
            for item in path:
                target=target[item]
            target[k]=v
            with self.subTest(field=k),self.assertRaises(ValueError):
                profession(altered,guard)

    def test_defence_requires_target_lock_and_all_fourteen_lines_before_class(self):
        stages={84:101,85:102,86:103,87:900}
        ambush=dict(controlsRestored=50,assassin=dict(dying=96))
        attacks=[dict(n=n,id=0x1e703,range=105,target=0x1e703) for n in (60,85)]
        clicks=[dict(n=n,kind='reply',id=101,count=1) for n in (210,420,500,610,780)]
        guard=dict(opened=104,closed=925,events=[dict(speaker=0x32a17)],clicks=clicks)
        rows=[dict(n=901,mq=84,menus=[1009,1011,1030]),dict(n=925,mq=84,menus=[1011,1030]),
              dict(n=980,mq=84,menus=[1009])]
        leg=dict(attacks=attacks,guard=guard,changes=rows)
        audio=[]
        for n in (110,150,220,260,300,340,380,435,510,550,620,660,700,800):
            audio.append(dict(n=n,type='play',id=n,frames=11520,active=10000,peak=32768,volume=-100,
                              offset=0,rate=44100,bits=16,channels=1,loop=False))
            audio.append(dict(n=n+20,type='ended',id=n,remainingFrames=0))
        self.assertEqual(defence(leg,stages,ambush,audio)['naturalEnds'],14)
        with self.assertRaises(ValueError):
            defence(leg,stages,ambush,audio[:-1])
        attacks[0]['target']=0x32a18
        with self.assertRaises(ValueError):
            defence(leg,stages,ambush,audio)

    def test_page_intervals_exclude_boot_and_include_the_triggering_present_once(self):
        stages={70:2,74:3,80:5,84:6,87:9}
        samples=[999,1,4,1,0,1,1,0,0,2,7,0,1]
        rows=phase_pages(samples,12,stages,10)
        self.assertEqual([row['pages'] for row in rows.values()],[5,1,1,1,2,7,1])
        self.assertEqual(rows['approach']['peak'],4)
        with self.assertRaises(ValueError):
            phase_pages(samples,12,stages,8)

    def test_key_arrives_before_class_then_the_second_dialogue_advances_both_stages(self):
        def state(n,count,next_stage):
            return dict(n=n,key=dict(id=0x1e702,count=count,equipped=False),next=next_stage,
                        completed=[10,20] if next_stage else [],active=0x1e724 if next_stage else 0)
        rows=[state(100,0,0),state(149,1,0),state(500,1,20)]
        guard=dict(opened=200,closed=512,events=[dict(speaker=0x32a17)],
                   clicks=[dict(n=n,id=101,kind='reply',count=count) for n,count in [(250,1),(300,2),(350,1)]])
        leg=dict(changes=rows,guard=dict(clicks=[dict(n=n) for n in range(110,151,10)]),farewell=guard)
        selection=dict(applied=dict(n=190,id=0x832),dialogueResumed=200)
        audio=[]
        for n in (200,255,305,355,405):
            audio.append(dict(n=n,type='play',id=n,frames=11520,active=10000,peak=32768,volume=-100,
                              offset=0,rate=44100,bits=16,channels=1,loop=False))
            audio.append(dict(n=n+20,type='ended',id=n,remainingFrames=0))
        def check():
            return farewell(leg,{87:160,88:500},selection,audio)
        self.assertEqual(check()['received'],149)
        for row,k,v in [(rows[1],'n',151),(rows[-1],'completed',[20]),(rows[-1],'active',0x1e723),
                        (guard['events'][0],'speaker',0x32a18),(guard['clicks'][1],'count',1)]:
            old=row[k]
            row[k]=v
            with self.subTest(k=k),self.assertRaises(ValueError):
                check()
            row[k]=old
        audio.pop()
        with self.assertRaises(ValueError):
            check()
        rows[-1]['amulet']=dict(id=0x250a0,count=1,equipped=False)
        samples=[dict(rows[-1],n=n,cg=88,mq=84,stages=[84],id=0x22282,back=0x1cb91,sign=0x1fd91,
                      profession=0x832,menus=[1004],player=[2700,10230,-1442],items=[])
                 for n in range(600,751,50)]
        leg['save']=dict(down=600,up=602,samples=samples)
        self.assertEqual(key_save(leg,selection)['down'],600)
        samples[-1]['profession']=0x910
        with self.assertRaises(ValueError):
            key_save(leg,selection)
