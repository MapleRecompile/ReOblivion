"""Check the isolated lookup path without requiring a local game build."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from tools.perf.lookup_match import CALL, FAST, ROUTER, transform


class LookupMatch(unittest.TestCase):
    def test_only_active_route_changes(self):
        prefix = 'case 29u: ' + CALL + '\n'
        driver = prefix + ROUTER + '...) {\n' + prefix + '}\n'
        code = transform(driver)
        self.assertTrue(code.startswith(prefix))
        self.assertEqual(code.count(CALL), 2)
        self.assertEqual(code.count('va==0x41cd8eu && lookup_match'), 1)
        for invalid in (code, driver * 2, driver.replace(prefix, ''), driver.replace(prefix, prefix * 2)):
            with self.assertRaises(ValueError):
                transform(invalid)

    @unittest.skipUnless(shutil.which('clang++'), 'needs clang++')
    def test_preflight_and_commit(self):
        code = r"""
#include <cassert>
#include <cstdint>
#include <cstring>
#include <initializer_list>
struct X86 {
    uint32_t r[8], eflags_df, eflags_cf, eflags_of, eflags_sf, eflags_zf, eflags_pf, eflags_af, eip;
};
constexpr unsigned GUEST_NULL_LIMIT=65536, GUEST_SIZE=131072;
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,reob_fault;
uint8_t arena[GUEST_SIZE],saved[GUEST_SIZE],*g_mem=arena;
unsigned rd8(unsigned a) {
    assert(a>=GUEST_NULL_LIMIT && a<GUEST_SIZE);
    return arena[a];
}
unsigned rd32(unsigned a) {
    assert(a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-4);
    unsigned v;
    memcpy(&v,arena+a,4);
    return v;
}
void put(unsigned a,unsigned v) { memcpy(arena+a,&v,4); }
""" + FAST + r"""
int main() {
    constexpr unsigned sp=0x10001,obj=0x11001,tls=0x12001,n=0x13001;
    X86 c{};
    c.r[0]=0x12345678; c.r[3]=obj; c.r[4]=sp; c.r[6]=tls; c.r[7]=0x99;
    c.eip=0x41cd8e;
    const X86 initial=c;
    memset(arena+tls,0xee,1041);
    put(obj+4,n); put(n+8,n+12);
    arena[sp+20]=arena[n+16]=32;
    auto reject=[&](unsigned budget=200){
        unsigned left=budget,prev=c.eip;
        X86 before=c;
        memcpy(saved,arena,sizeof arena);
        assert(!lookup_match(&c,left,prev));
        assert(left==budget && prev==before.eip && !memcmp(&before,&c,sizeof c));
        assert(!memcmp(saved,arena,sizeof arena));
    };
    for (unsigned i=0;i<9;i++) reject(i);
    for (auto p:{&c.r[5],&c.eflags_df,&g_watch_len,&g_dirty_count,&recomp_frame_watch,&reob_fault}) {
        *p=1; reject(); *p=0;
    }
    g_mem=nullptr; reject(); g_mem=arena;
    for (unsigned bad:{0u,65535u,GUEST_SIZE-3,~0u}) {
        for (auto i:{3,4,6}) { c.r[i]=bad; reject(); c=initial; }
        put(n+8,bad); reject();
    }
    put(n+8,n); reject();
    put(n+8,n+12);
    unsigned left=9,prev=c.eip;
    assert(lookup_match(&c,left,prev));
    assert(!left && prev==0x41cdbf && c.eip==0x41cdcc);
    assert(c.r[0]==0 && c.r[7]==tls+388 && c.r[1]==32 && c.r[2]==n+12 && c.r[5]==n+12);
    assert(c.eflags_af && c.eflags_pf && c.eflags_zf && rd32(tls+12)==obj);
    for(unsigned i=0;i<93;i++) assert(rd32(tls+16+i*4)==(i==32?n+12:0));
    assert(arena[tls+388]==0xee);
    c=initial; left=8;
    put(tls+24,0xdd);
    assert(lookup_match(&c,left,prev));
    assert(!left && c.r[0]==0x12345620 && c.r[7]==0x99 && !c.eflags_af && rd32(tls+24)==0xdd);
    c=initial; left=6;
    put(obj+4,tls+20); put(tls+12,0); arena[tls+24]=32;
    assert(lookup_match(&c,left,prev));
    assert(!left && !c.r[1] && rd32(tls+16)==tls+20 && !rd32(tls+16+4*32));
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'lookup'
            subprocess.run(['clang++', '-std=c++17', '-O2', '-x', 'c++', '-', '-o', exe],
                           check=True, input=code, text=True)
            subprocess.run([exe], check=True)

    def test_measured_wasm(self):
        import json
        from tools.analyze.pe import REPORT
        from tools.perf.cold_spike import COLD
        data = json.loads((REPORT / 'lookup-match-checks-local.json').read_bytes())
        target = data['lookup']
        self.assertEqual(target['baseline'], COLD)
        self.assertFalse(target['self'])
        self.assertEqual((target['cases'], target['checks'], target['traps']), (16916, 33534, 18))
        self.assertEqual([(r['found'], r['same']) for r in target['threadCpu']],
                         [(n, same) for n in (0, 1, 7) for same in (False, True)])
        self.assertEqual({r['candidate'] for r in data.values()},
                         {'fea6f670d31fc1f1c2e8e67ff56ffae7ec05de7f61ed307ffb1700df8cf636bc'})
        self.assertEqual(data['hot']['layout'], data['hot']['candidateLayout'])
        self.assertEqual(sum(r['checks'] for r in data['hot']['results']), 100360)
        self.assertTrue(all(not r['mismatches'] for r in data['hot']['results']))
        self.assertEqual((data['cold']['checks'], data['cold']['mismatches']), (18681, []))
        for key in ('hot', 'cold'):
            self.assertEqual(data[key]['finalGuestFirstDiffPerPage'], [])
        self.assertEqual(data['spike']['two']['totalCovered'], 214)
        self.assertEqual(data['traps']['checks'], 128)

    def test_lookup_match_release(self):
        import json
        from tools.analyze.pe import REPORT
        from tools import accept_exterior as exterior
        from tools.perf import camera_match,frame_budget,lock_cache,opt_soak,stability
        data=json.loads((REPORT/'lookup-match-distance-120s-1920x1080-fea6f670d31f-local.json').read_bytes())
        game=data['reload']
        ref=json.loads((REPORT/'resident-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        self.assertEqual(game['wasmSha256'],'fea6f670d31fc1f1c2e8e67ff56ffae7ec05de7f61ed307ffb1700df8cf636bc')
        self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
        self.assertEqual(data['soakSeconds'],120)
        exterior.check_audio(game,restart=True)
        rows=game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        self.assertTrue(camera_match.compare(ref,data)['comparable'])
        self.assertFalse(any('probes' in w or 'paired' in w for w in rows))
        measured=opt_soak.verify(data,'distance')['all']
        budget=frame_budget.budget(rows)
        metrics=stability.analyze(data)['metrics']
        self.assertEqual((measured['intervals'], measured['longestMs']), (5771, 286.5))
        self.assertEqual(budget['received'], 14221312)
        self.assertLess(metrics['fps'][1], 49)
        self.assertEqual(max(max(w['locks']) for w in rows[1:]), 194766)
