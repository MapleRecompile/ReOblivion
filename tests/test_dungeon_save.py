import unittest
from copy import deepcopy

from tests.test_gear_restore import continuation
from tools.trace_passage import dungeon_rotation


def checkpoint():
    a,b=(t['build'] for t in continuation())
    b.update(dungeon=dict(save=dict(down=1200,up=1202)),saveRotation=[
        dict(op='delete',auto=False,quick=False,result=1,swap=1320),
        dict(op='move',auto=False,quick=True,result=1,swap=1320,backup=True)])
    b['passage']['polls']=2
    b['saveProbe']['after']=[2,3]
    b['saveDigests'].update({'quicksave.bak':'gear','quicksave.ess':'dungeon'})
    b['saveOpens'].append(dict(quick=True,swap=1320,result=12))
    b['saveIO']['writes']=2
    b['saveIO']['events'].extend([
        dict(quick=True,op='WriteFile',tes4Signature=True,handle=12,result=1,at=0,bytes=90,requested=90),
        dict(quick=True,op='WriteFile',handle=12,result=1,at=90,bytes=50,requested=50),
        dict(quick=True,op='CloseHandle',handle=12,result=1)])
    return a,b


class DungeonSave(unittest.TestCase):
    def test_third_quicksave_requires_previous_read_ordered_rotation_and_complete_write(self):
        previous,valid=checkpoint()
        self.assertEqual(dungeon_rotation(previous,valid),140)
        for path,value in [(('saveDigests','autosave.bak'),'other'),(('saveDigests','quicksave.bak'),'quick'),
                           (('saveDigests','quicksave.ess'),'gear'),(('saveRotation',0,'swap'),1321),
                           (('saveRotation',1,'backup'),False),(('saveProbe','after'),[2,2]),
                           (('saveIO','events',0,'bytes'),139),(('saveIO','events',2,'requested'),92),
                           (('saveIO','events',3,'at'),91),(('saveIO','events',4,'result'),0),
                           (('dungeon','save','up'),1204),(('saveOpens',1,'result'),15)]:
            altered=deepcopy(valid)
            node=altered
            for part in path[:-1]:
                node=node[part]
            node[path[-1]]=value
            with self.subTest(path=path),self.assertRaises(ValueError):
                dungeon_rotation(previous,altered)

    def test_dungeon_continue_rechecks_all_samples_across_aot_builds(self):
        from tools.trace_dungeon_restore import dungeon_restore
        previous,current=continuation()
        before,b=previous['build'],current['build']
        state=dict(n=1200,id='0x22ff6',back='0x2485c',cg=30,mq=52,stages=[28,34,52],
                   kills=3,items=[dict(id='0x159826',count=1,equipped=False)],player=[14,383,130],menus=[1004])
        before['dungeon']=dict(save=dict(samples=[state]))
        b['wasmSha256']='next'
        b['saveProbe']=dict(before=[2,3],after=[2,3],recovered=0)
        b['passage']['samples']=[dict(deepcopy(state),n=n) for n in (0,25,100)]
        b['playerResult']=dict(gate=dict(stages=[dict(n=0,cg=30,mq=52)],audio=[
            dict(n=0,type='play',loop=True,active=80,volume=-500)]))
        self.assertEqual(dungeon_restore(previous,current)['quicksaveReadBytes'],140)
        for field,value in [('id','0x1fbb9'),('back',0),('items',[]),('kills',2),('mq',28),
                            ('stages',[28,52]),('player',[14,383,132]),('menus',[1004,1011])]:
            copy=deepcopy(current)
            copy['build']['passage']['samples'][1][field]=value
            with self.subTest(field=field),self.assertRaises(ValueError):
                dungeon_restore(previous,copy)
        b['playerResult']['gate']['audio'][0]['skippedActive']=80
        with self.assertRaisesRegex(ValueError,'ambience'):
            dungeon_restore(previous,current)

    def test_west_landing_requires_fourth_f5_and_stationary_player(self):
        from tools.trace_dungeon_restore import hall_save_summary
        previous,b=checkpoint()
        b['zombie']=b.pop('dungeon')
        b['saveProbe'].update(before=[2,3],after=[2,4])
        self.assertEqual(dungeon_rotation(previous,b,hall=True),140)
        b['saveProbe']['before']=[2,2]
        with self.assertRaisesRegex(ValueError,'F5'):
            dungeon_rotation(previous,b,hall=True)
        final=dict(cg=30,mq=72,stages=[28,34,52,72],kills=10)
        b['zombie']['changes']=[dict(final,dead=[2]*9+[0])]
        rows=[dict(final,dead=[2]*5+[0],n=n,id=0x22ff6,back=0x2485c,player=[-2400,4030,-389],
                   menus=[1004],items=[{'id':1}]) for n in (4205,4350)]
        b['zombie']['save'].update(down=4205,up=4207,samples=rows)
        self.assertEqual(hall_save_summary(b)['bytes'],140)
        for field,value in [('id',0),('kills',9),('mq',52),('player',[-2410,4030,-389]),
                            ('menus',[1004,1011]),('items',[])]:
            changed=deepcopy(b)
            changed['zombie']['save']['samples'][1][field]=value
            with self.subTest(field=field),self.assertRaises(ValueError):
                hall_save_summary(changed)
        b['zombie']['changes'][0]['dead'][-1]=1
        with self.assertRaises(ValueError):
            hall_save_summary(b)

    def test_hall_continue_requires_old_casualties_and_matching_stage(self):
        from tools.trace_dungeon_restore import dungeon_restore
        previous,current=continuation()
        before,b=previous['build'],current['build']
        state=dict(n=4205,dead=[2]*5+[0],id=0x22ff6,back=0x2485c,cg=30,mq=72,stages=[28,34,52,72],
                   kills=9,items=[dict(id=0x47abf,count=1,equipped=True)],player=[-2403,4071,-388],menus=[1004])
        before['zombie']=dict(save=dict(samples=[state]))
        b['saveProbe']=dict(before=[2,4],after=[2,4],recovered=0)
        b['passage']['samples']=[dict(deepcopy(state),n=n) for n in (0,25,100)]
        b['playerResult']=dict(gate=dict(stages=[dict(n=0,cg=30,mq=72)],audio=[
            dict(n=0,type='play',loop=True,active=80,volume=-500)]))
        self.assertEqual(dungeon_restore(previous,current,from_hall=True)['unchangedFiles'],4)
        b['passage']['samples'][0]['dead'][2]=0
        with self.assertRaisesRegex(ValueError,'west landing'):
            dungeon_restore(previous,current,from_hall=True)
