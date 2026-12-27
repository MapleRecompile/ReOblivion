import unittest
from copy import deepcopy

from tools.trace_amulet import assassination, last_words, gate_sequence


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
