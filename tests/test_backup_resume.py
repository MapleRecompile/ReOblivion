from copy import deepcopy
import unittest

from tools.accept_backup_resume import restore_state, validate_preparation
from tools.accept_exterior import check_rotation


class BackupResume(unittest.TestCase):
    def test_target_must_match_private_files_and_current_namespace(self):
        nonce='0'*16
        name='target-'+nonce
        profile=dict(id=name,saveNamespace=name,packagesLowToHigh=['mod-check'],
                     pluginsEarlyToLate=['Oblivion.esm','Check.esp'])
        files={'quicksave.ess':dict(sha256='q',size=101,modifiedMs=45),
               'autosave.ess':dict(sha256='a',size=144,modifiedMs=44)}
        trial=dict(packet=dict(profile=profile,fingerprint='a'*64),expected=files)
        source=dict(slots=[dict(bytes='0x65',quick=True),dict(bytes=144,quick=False)],
                    saveDigests={'quicksave.ess':'q','autosave.ess':'a'})
        validate_preparation(trial,source,nonce)
        for key,value in [('sha256','x'),('size',100),('modifiedMs',44)]:
            invalid=deepcopy(trial)
            invalid['expected']['quicksave.ess'][key]=value
            with self.assertRaises(ValueError):
                validate_preparation(invalid,source,nonce)
        with self.assertRaises(ValueError):
            validate_preparation(trial,source,'1'*16)

    def test_restored_player_sample_cannot_skip_load_or_lose_items(self):
        expected=dict(id='0x272f2',back='0x28f3e',mq=84,cg=88,active='0x1e724',next=20,
                      amulet=dict(count=1),kills=18,completed=[10,20],stages=[82,84],
                      items=[dict(id='0x47abf',equipped=True)],key=dict(count=0),profession=2098,
                      player=[0,1,2],sign='0x1fd91',menus=[1004])
        checkpoint=dict(escape=dict(save=dict(samples=[expected])))
        rows=[dict(expected,n=n,id=0x272f2,back=0x28f3e,active=0x1e724,sign=0x1fd91,
                   items=[dict(id=0x47abf,equipped=True)],player=[1,1,2]) for n in [0,25,100]]
        result=restore_state(dict(restoredSamples=rows),checkpoint)
        self.assertEqual(result['maxPositionError'],1)
        for change in (dict(items=[]),dict(player=[2,1,2]),dict(menus=[1004,1007]),dict(n=55),
                       dict(mq=86),dict(kills=19),dict(amulet=dict(count=0)),dict(sign=1)):
            with self.subTest(change=change),self.assertRaises(ValueError):
                restore_state(dict(restoredSamples=[rows[0],dict(rows[1],**change),rows[2]]),checkpoint)

    def test_quick_backup_is_optional_only_for_new_restored_slots(self):
        original={'autosave.ess':'auto','autosave.bak':'older','quicksave.ess':'quick','quicksave.bak':'old'}
        checkpoint=dict(saveDigests=original)
        write=dict(op='WriteFile',at=0,handle=1,bytes=5,requested=5,result=1,quick=False,tes4Signature=True)
        events=[write,dict(op='CloseHandle',handle=1,result=1)]
        data=dict(digests={'autosave.ess':'new','autosave.bak':'auto','quicksave.ess':'quick'},
                  sizes={'autosave.ess':5},saveIO=dict(writes=1,events=events))
        check_rotation(data,checkpoint,restored_ess=True)
        with self.assertRaises(ValueError):
            check_rotation(data,checkpoint)
        for name in ['autosave.bak','quicksave.ess','quicksave.bak']:
            invalid=deepcopy(data)
            invalid['digests'][name]='other'
            with self.assertRaises(ValueError):
                check_rotation(invalid,checkpoint,restored_ess=True)
        data['digests']['quicksave.bak']='old'
        check_rotation(data,checkpoint)
