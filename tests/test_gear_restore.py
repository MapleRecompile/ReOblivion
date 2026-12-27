import unittest
from copy import deepcopy
from tools.trace_passage import gear_restore, check_reopen, check
from tests.test_trace_passage import pair


def rotation():
    first,second=pair()
    b=second['build']
    b['gearCheck']=dict(restore=False,down=900,up=902)
    b['pitGear']=dict(hud=880,clicks=[dict(kind='equip',form=0x47abf)])
    b['passage']['polls']=2
    b['saveProbe']['after']=[2,2]
    b['saveStats'].update(files=4,used=490)
    b['saveDigests'].update({'quicksave.bak':'quick','quicksave.ess':'gear'})
    b['slots'][1]['bytes']=140
    b['saveRotation'].append(dict(op='move',quick=True,auto=False,backup=True,result=1,swap=1022))
    # The original Continue opens the ESS before the first scene frame.
    del b['saveOpens'][0]['swap']
    b['saveOpens'].append(dict(quick=True,result=10,swap=1022))
    b['saveIO']['events'].extend([
        dict(quick=True,op='WriteFile',tes4Signature=True,handle=10,result=1,at=0,bytes=140,requested=140),
        dict(quick=True,op='CloseHandle',handle=10,result=1)])
    return first,second


def continuation():
    _,second=rotation()
    b=second['build']
    def state(n):
        return dict(n=n,cg=30,mq=28,stages=[15,18,20,22,24,28],menus=[1004],player=[1,2,3],
                    weapons=[dict(id=k,count=1,source=0,equipped=k==0x47abf) for k in (0x47abf,0x66c44)],
                    rats=dict(deadCount=2,kills=2,states=[2,2]))
    b['gearCheck']['samples']=[state(900),state(2250)]
    third=deepcopy(second)
    c=third['build']
    c.update(gearCheck=dict(restore=True,samples=[state(0),state(25),state(100)],
                           loading=[dict(swap=n,cg=30,mq=28) for n in (1,120)]),
             saveRotation=[],saveProbe=dict(before=[2,2],after=[2,2],recovered=0),
             saveIO=dict(writes=0,events=[dict(quick=True,op='ReadFile',handle=11,result=1,at=0,bytes=140),
                                          dict(quick=True,op='CloseHandle',handle=11,result=1)]),
             saveOpens=[dict(quick=True,swap=0,result=11)],presents=110,startPresent=10,
             pageReuse=dict(pageBytes=65536,unique=1,firstUse=dict(pending=0,baseline=1,intervals=[0]*100)))
    c['passage']['polls']=0
    c['passage']['frames'][-1]['n']=100
    return second,third


class RoundTrip(unittest.TestCase):
    def reject(self,verify,base,changes):
        for path,value in changes:
            copy=deepcopy(base)
            row=copy
            for key in path[:-1]:
                row=row[key]
            row[path[-1]]=value
            with self.subTest(path=path),self.assertRaises(ValueError):
                verify(copy)

    def test_rotation_is_a_second_successful_quicksave(self):
        first,second=rotation()
        verify=lambda b:check(first,dict(build=b),True)
        self.assertFalse(verify(second['build'])['quickUnchanged'])
        self.reject(verify,second['build'],[
            (('saveRotation',1,'quick'),False),(('saveRotation',1,'backup'),False),
            (('saveRotation',1,'swap'),999),(('saveDigests','quicksave.bak'),'gear'),
            (('saveDigests','quicksave.ess'),'quick'),(('saveIO','events',3,'bytes'),139),
            (('saveOpens',1,'result'),123),(('gearCheck','down'),879),(('passage','polls'),0),(('saveStats','files'),3)])

    def test_gear_continue_compares_all_frames_and_both_weapons(self):
        second,third=continuation()
        verify=lambda b:gear_restore(second,dict(build=b,stop=third['stop']))
        self.assertEqual(verify(third['build'])['equipped'],'0x00047ABF')
        sample=('gearCheck','samples')
        self.reject(verify,third['build'],[
            (sample+(0,'weapons',0,'equipped'),False),(sample+(1,'weapons',1,'equipped'),True),
            (sample+(2,'weapons',1,'source'),1),(sample+(1,'weapons',0,'count'),2),
            (sample+(0,'player'),[1,2,5]),(sample+(1,'rats','kills'),1),
            (sample+(2,'stages'),[28]),(sample+(0,'menus'),[1011]),
            (('wasmSha256',),'changed'),(('saveIO','events',0,'bytes'),138),
            (('saveIO','writes'),1),(('saveDigests','autosave.bak'),'bad'),
            (('saveProbe','recovered'),1),(('quest','activeForm'),123)])

    def test_tutorial_progression_is_anchored_to_first_world_swap(self):
        second,third=continuation()
        second['build']['gearCheck']['samples'][0]['cg']=29
        samples=third['build']['gearCheck']['samples']
        with self.assertRaisesRegex(ValueError,'tutorial'):
            gear_restore(second,third)
        loading=third['build']['gearCheck']['loading']
        loading[0]['cg']=29
        loading.insert(1,dict(swap=64,cg=30,mq=28))
        self.assertEqual(gear_restore(second,third)['restoredStages'],[30,30,30])
        self.reject(lambda b:gear_restore(second,dict(build=b,stop=third['stop'])),third['build'],[
            (('gearCheck','loading',0,'swap'),2),(('gearCheck','loading',1,'swap'),120),
            (('gearCheck','loading',2,'mq'),30),(('gearCheck','loading',2,'cg'),29)])
        samples[-1]['cg']=29
        with self.assertRaisesRegex(ValueError,'tutorial'):
            gear_restore(second,third)

    def test_reopen_includes_both_backups(self):
        _,second=rotation()
        b=second['build']
        stored=dict(visible=['autosave.ess','quicksave.ess'],probe=dict(before=[2,2],after=[2,2],recovered=0),
                    stats=b['saveStats'],digests=b['saveDigests'])
        self.assertEqual(check_reopen(b,stored)['verifiedFiles'],4)
        self.reject(lambda s:check_reopen(b,s),stored,[(('digests','quicksave.bak'),'changed'),
                                                       (('probe','before'),[1,2])])
