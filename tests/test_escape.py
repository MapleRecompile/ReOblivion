import unittest
from copy import deepcopy

from tools.trace_escape import encounters, review, tunnel_walk


def walk():
    path=[[i,i*120,0,0] for i in range(61)]

    def door(n,ref):
        return dict(id=ref,down=n,up=n+2,space=[n,n+1],range=110)

    rows=[dict(n=n,open=n>=526,menus=[1001] if n>700 else [1004],
               playerState=0,id=0x272f2,cg=88,mq=84,passive=0,dead=[0]*4,
               amulet=dict(id=0x250a0,count=1),kills=17) for n in (100,526,701)]
    buttons=[dict(i=i,center=[320,100+i*20],hover=i==5,focus=int(i==5)) for i in range(4,8)]
    return path,dict(keys=[[101,True],[700,False]],polls=599,changes=rows,door=door(525,0x66686),
                     exit=door(700,0x4bed7),trail=[dict(n=n) for n in range(100,6501,10)],
                     reached=[dict(n=100+10*i,node=i,x=x,y=y,z=z) for i,x,y,z in path[:-1]],
                     message=dict(n=710,buttons=buttons,callback=0x4f6a10),attacks=[])


class Escape(unittest.TestCase):
    def test_requires_intermediate_door_and_path_order(self):
        path,leg=walk()
        self.assertEqual(tunnel_walk(leg,path)['door']['opened'],526)
        for key in ('door','exit'):
            changed=deepcopy(leg)
            changed[key]['space'].pop()
            with self.assertRaises(ValueError):
                tunnel_walk(changed,path)
        leg['reached'][22]['node']=23
        with self.assertRaises(ValueError):
            tunnel_walk(leg,path)

    def test_review_requires_four_buttons_and_script_callback(self):
        _,leg=walk()
        self.assertEqual(review(leg)['opened'],701)
        for key,value in [('callback',0x4ae820),('buttons',leg['message']['buttons'][:3])]:
            changed=deepcopy(leg)
            changed['message'][key]=value
            with self.assertRaises(ValueError):
                review(changed)
        leg['message']['buttons'][2]['center'][1]=0
        with self.assertRaises(ValueError):
            review(leg)

    def test_passive_rat_cannot_be_targeted_or_killed(self):
        _,leg=walk()
        self.assertEqual(encounters(dict(escape=leg))['killDelta'],0)
        leg['attacks'].append(dict(n=456,id=0x666da,range=70))
        with self.assertRaises(ValueError):
            encounters(dict(escape=leg))
        leg['attacks'].clear()
        leg['changes'][-1]['passive']=2
        with self.assertRaises(ValueError):
            encounters(dict(escape=leg))
