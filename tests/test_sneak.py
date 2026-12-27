from copy import deepcopy
import unittest

from tests.test_dungeon_save import checkpoint
from tools.trace_passage import verify_rotation
from tools.trace_sneak import approach


def patrol():
    def popup(n,stage):
        return dict(prompt=dict(n=n,active=0x1e723,stages=[stage],arg=0,callback=0),clicks=[[n+20,320,298]],
                    button=1,payloadMatches=True,closed=n+30)
    rows=[dict(n=n,id=0x380bd,playerState=0,patrolState=0,cg=30,mq=mq,stages=[mq],
               menus=[1004,1011] if opened else [1004],kills=13)
          for n,mq,opened in [(100,76,False),(313,80,True),(343,80,False),(379,82,True),(409,82,False)]]
    path=[[i,0,i*100,0] for i in range(10)]
    leg=dict(changes=rows,sneak=popup(313,80),eye=popup(379,82),down=353,up=355,crouchPolls=2,
             keys=[[111,True],[313,False]],polls=202,
             reached=[dict(node=i,n=110+i*30,x=x,y=y,z=z) for i,x,y,z in path[1:6]],
             trail=[dict(n=100,patrol=[147,883,-287]),dict(n=1100,x=750,y=280,z=-292,patrol=[-361,662,-275])])
    return leg,path


class Patrol(unittest.TestCase):
    def test_only_the_scripted_slot_may_rotate(self):
        a,b=checkpoint()
        b['saveDigests']={**a['saveDigests'],'autosave.bak':a['saveDigests']['autosave.ess'],
                          'autosave.ess':'patrol'}
        next(slot for slot in b['slots'] if not slot['quick'])['bytes']=140
        b['saveRotation'][1].update(quick=False,auto=True)
        b['saveOpens'][-1]['quick']=False
        for event in b['saveIO']['events'][-3:]:
            event['quick']=False
        self.assertEqual(verify_rotation(a,b,1320,quick=False),140)
        with self.assertRaises(ValueError):
            verify_rotation(a,b,1321,quick=False)
        b['saveDigests']['quicksave.bak']='changed'
        with self.assertRaises(ValueError):
            verify_rotation(a,b,1320,quick=False)

    def test_both_tutorials_need_real_movement_and_separate_input_acknowledgement(self):
        leg,path=patrol()
        self.assertEqual(approach(leg,path)['tutorials'][1]['stage'],82)
        for keys,value in [(('reached',1,'node'),50),(('keys',1,0),314),(('crouchPolls',),1),
                           (('sneak','button'),0),(('eye','closed'),408),(('up',),360),
                           (('changes',2,'playerState'),1),(('changes',3,'mq'),80),
                           (('trail',1,'patrol'),[147,883,-287]),(('eye','prompt','active'),0x2466e)]:
            copy=deepcopy(leg)
            node=copy
            for key in keys[:-1]:
                node=node[key]
            node[keys[-1]]=value
            with self.subTest(keys=keys),self.assertRaises(ValueError):
                approach(copy,path)
