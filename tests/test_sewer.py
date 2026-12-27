import unittest
from copy import deepcopy

from tools.trace_sewer import exit_door, transition


def route():
    def action(n,id):
        return dict(down=n,up=n+2,id=id,space=[n,n+1],range=100)
    door=action(110,'0x2282e')
    door.update(click=135,message=dict(n=135,buttons=[4],callback='0x4ae820',ref='0x2282e',hover=True,focus=1))
    rows=[]
    for n,menus in [(100,[1004]),(111,[1001]),(145,[1004]),(220,[1007]),(225,[1007]),(230,[1004])]:
        rows.append(dict(n=n,cg=88,mq=84,next=20,completed=[10,20],kills=17,menus=menus,id=0x22282 if n<225 else 0x272f2,
                         key=dict(id=0x1e702,count=int(n<111),equipped=False),open=145<=n<220,
                         amulet=dict(id=0x250a0,count=1,equipped=False),playerState=0,
                         ladder=0x28f3e if n==230 else 0,x=-2596,y=1077,z=6877))
    return dict(firstFog=226,fogClears=10,door=door,hatch=action(219,0x270e2),changes=rows,trail=[dict(id=0x272f2)]*6)


class Sewer(unittest.TestCase):
    def test_key_consumed_before_original_one_button_reactivation(self):
        leg=route()
        self.assertEqual(exit_door(leg)['confirmed'],135)
        for k,v in [('ref',0x248b2),('callback',0),('buttons',[4,5]),('hover',False),('n',150)]:
            changed=deepcopy(leg)
            changed['door']['message'][k]=v
            with self.subTest(k=k),self.assertRaises(ValueError):
                exit_door(changed)
        leg['changes'][-1]['key']['count']=1
        with self.assertRaises(ValueError):
            exit_door(leg)

    def test_hatch_requires_ladder_amulet_and_correct_cell(self):
        leg=route()
        door=exit_door(leg)
        self.assertEqual(transition(leg,door)['hud'],230)
        for k,v in [('ladder',0),('playerState',1),('id',0x22282),('menus',[1007])]:
            changed=deepcopy(leg)
            changed['changes'][-1][k]=v
            with self.subTest(k=k),self.assertRaises(ValueError):
                transition(changed,door)
        leg['changes'][-1]['amulet']['count']=0
        with self.assertRaises(ValueError):
            transition(leg,door)

    def test_cell_can_change_one_frame_before_loading_but_hud_must_return(self):
        leg=route()
        door=exit_door(leg)
        leg['changes'][3:5]=[dict(leg['changes'][4],n=221,menus=[1004]),
                             dict(leg['changes'][4],n=222)]
        self.assertEqual(transition(leg,door)['hud'],230)
        leg['firstFog']=231
        with self.assertRaises(ValueError):
            transition(leg,door)
