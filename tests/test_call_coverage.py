import unittest

from tools.perf.call_coverage import Site,compact,pools,scan,sizes,summarize


def row(kind,*targets):
    return dict(exit=kind,targets=[hex(t-0x400000) for t in targets])


P,T=0x401000,0x402000


class Coverage(unittest.TestCase):
    def test_stop_at_nested_call_even_if_continuation_returns(self):
        rows={P:row('call',T,P+5),P+5:row('return'),T:row('branch',T+1,T+2),
              T+1:row('call',P,T+3),T+2:row('return'),T+3:row('return')}
        sites=scan(rows,[[P,10,11]])
        self.assertEqual(sites,[Site(P,T,P+5,3,True,(T+2,),10,11)])
        opts=pools(rows,sites)
        self.assertFalse(opts['original'])
        self.assertEqual(opts['nested8'],sites)
        rows[T+2]=row('indirect-call',T+3)
        opts=pools(rows,scan(rows,[[P,10,11]]))
        self.assertFalse(opts['paired'])
        self.assertEqual(len(opts['local']),1)

    def test_short_limit_same_zone_and_holdout_exclusion(self):
        rows={P:row('call',T,P+5),P+5:row('return'),P+9:row('call',T,P+5),
              P+14:row('call',T,P+0x200),P+19:row('call',P,P+5)}
        rows.update({T+i:row('jump',T+i+1) for i in range(8)})
        rows[T+8]=row('return')
        sites=scan(rows,[[P,2,1],[P+9,0,500],[P+14,5,1],[P+19,9,2]])
        opts=pools(rows,sites)
        self.assertEqual(len(sites),3)
        self.assertFalse(opts['original'])
        self.assertEqual([s.pc for s in opts['unbounded']],[P])
        self.assertEqual([s.pc for s in opts['direct']],[P+14,P])

    def test_density_cost_and_overlap_count_once(self):
        a=Site(P,T,P+5,1,False,(T,),3,1)
        b=Site(P+6,T,P+11,1,False,(T,),4,1)
        c=Site(T,P,T+5,1,False,(P,),8,500)
        cost={P:4,T:5}
        self.assertEqual(compact([a,b,c],cost,5),[a,b])
        self.assertEqual(summarize([a,b,c],cost),
                         dict(sites=3,train=15,held=502,sources=2,sourceBytes=9,
                              retained=2,retainedBytes=9))

    def test_zone_byte_proxy(self):
        name=b'stack_zone_00401000(X86*)'
        names=b'\x01\x00'+bytes([len(name)])+name
        custom=b'\x04name\x01'+bytes([len(names)])+names
        module=b'\0asm\1\0\0\0\x0a\x04\x01\x02\x00\x0b\x00'+bytes([len(custom)])+custom
        self.assertEqual(sizes(module),{P:2})
