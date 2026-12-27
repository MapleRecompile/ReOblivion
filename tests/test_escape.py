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

    def test_gate_save_precedes_review_and_follows_combat(self):
        from tools.trace_escape import gate_save
        from tools.passage_cache import dungeon_slot
        self.assertEqual(dungeon_slot(gate=True,sewer=True),('gate','escape',13))
        row=dict(id=0x272f2,back=0x28f3e,menus=[1004],key=dict(count=0),mq=84,cg=88,sign=0x1fd91,
                 profession=2098,next=20,active=0x1e724,completed=[10,20],amulet=dict(count=1),
                 items=[],stages=[84],kills=18,player=[3735,2048,6892])
        b=dict(passage=dict(samples=[dict(row,kills=17)]),saveStats=dict(writers=0),
               slots=[dict(quick=True,bytes=10),dict(quick=False,bytes=20)],
               escape=dict(door=dict(up=2050),exit=dict(down=3665),changes=[dict(kills=18)],
                           save=dict(down=3500,up=3502,samples=[dict(row,n=n) for n in (3500,3550,3650)])))
        self.assertEqual(gate_save(b)['bytes'],10)
        for k,v in [('kills',17),('player',[3735,2048,6542]),('menus',[1004,1001]),('mq',88)]:
            changed=deepcopy(b)
            changed['escape']['save']['samples'][2][k]=v
            with self.subTest(k=k),self.assertRaises(ValueError):
                gate_save(changed)
        b['escape']['exit']['down']=3650
        with self.assertRaises(ValueError):
            gate_save(b)

    def test_exit_click_requires_button_seven_and_menu_close(self):
        from tools.trace_exterior import selection
        _,leg=walk()
        for b in leg['message']['buttons']:
            b.update(hover=b['i']==7,focus=int(b['i']==7))
        leg['message']['cursor']=[320,240]
        leg.update(click=710,result=dict(n=740,button=255))
        leg['changes'].append(dict(leg['changes'][-1],n=740,menus=[1004]))
        self.assertEqual(selection(leg)['button'],7)
        leg['message']['cursor']=[320,200]
        with self.assertRaises(ValueError):
            selection(leg)
        leg['message']['cursor']=[320,240]
        leg['changes'].pop()
        with self.assertRaises(ValueError):
            selection(leg)

    def test_arrival_under_loading_screen_does_not_count_as_exterior_hud(self):
        from tools.trace_exterior import boundary
        _,leg=walk()
        for b in leg['message']['buttons']:
            b.update(hover=b['i']==7,focus=int(b['i']==7))
        leg['message']['cursor']=[320,240]
        leg.update(click=710,result=dict(n=740,button=255))
        row=dict(leg['changes'][-1],n=740,menus=[1004,1007],id=0x5e3d,mq=88,stages=[84,88],
                 x=47073.23,y=82958.086,z=301.77)
        leg['changes'].append(row)
        trace=dict(build=dict(escape=leg,wasmSha256='a'*64,saveProbe=dict(before=[4,13]),sceneSwaps=900,
                              pageReuse=dict(firstUse=dict(pending={}))),stop=dict(reason='unmapped'))
        self.assertEqual(boundary(trace)['arrived'],740)
        self.assertNotIn('exteriorHUD',boundary(trace))
        leg['changes'].append(dict(row,n=800,menus=[1004,1011]))
        self.assertNotIn('exteriorHUD',boundary(trace))
        leg['changes'].append(dict(row,n=810,menus=[1004]))
        self.assertEqual(boundary(trace)['exteriorHUD'],810)
        row['stages']=[84]
        with self.assertRaises(ValueError):
            boundary(trace)
