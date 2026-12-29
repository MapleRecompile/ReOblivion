"""Private three-block probe for two load-guarded TEST fallthroughs."""
import hashlib
from tools.analyze.pe import ROOT, require
from tools.build_client import region_source, sha

SOURCE=ROOT/'generated/post'
PCS=(0x933a40,0x933a4e,0x933a59)
DIGESTS=(
    '95afb0e4682906082bc4ddc101e848b1432db4dfd67dab75dff2705c934c76ce',
    '5055218ff0f280c168b16523c7543773968bf777b32ca714e01bfba689340e22',
    '181ace52ed0f5854597a7f410b080f04ed885ca5f3e7892c11ab793ee29762a9',
)


def sample():
    """Rebuild just the three relevant cases, with the game's region emitter."""
    require(sha(SOURCE/'include/x86.h')==
            'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'unexpected memory or flag helpers')
    mapping={}
    for pc,line,targets in zip(PCS,(1070,1084,1097),
                               ((0x933bf9,0x933a4e),(0x933c0e,0x933a59),(0x933a70,0x933a65))):
        mapping[f'0x{pc-0x400000:08X}']=dict(
            guestVA=f'0x{pc:08X}',entry=f'fn_{pc:08x}',line=line,unit='src/blocks_005337d0.cpp',
            targets=[f'0x{t-0x400000:08X}' for t in targets])
    return region_source(SOURCE,mapping,PCS,front=True)


def lower(code):
    """Use only with the pinned zone and a disjoint, fixed guest arena."""
    require(code.count('#define recomp_jump REOB_TRANSFER')==1 and
            code.count('#define REOB_TRANSFER(ctx, va) do { uint32_t next_ = (va); '
                       '(ctx)->eip = next_; return; } while (0)')==1,
            'unsupported jump helper')
    for pc,digest in zip(PCS,DIGESTS):
        start=f'void hot_{pc:08x}(X86 *RECOMP_CTX c) {{\n'
        label=f'    L_{pc:08x}:\n        hot_{pc:08x}(c);\n        prev={pc:#x}u;\n'
        require(code.count(start)==code.count(label)==1,'unexpected hot case')
        body=code.split(start)[1].split('\n}',1)[0]
        require(hashlib.sha256(body.encode()).hexdigest()==digest,'unexpected hot block')
    for pc,target,offset,width in ((PCS[0],PCS[1],8,1),(PCS[1],PCS[2],28,4)):
        call=f'hot_{pc:08x}(c);'
        edge=(call+f'\n        prev={pc:#x}u;\n'
              '        if (!left || reob_fault) return true;\n'
              f'        if (c->eip == {target:#x}u) {{ --left; goto L_{target:08x}; }}')
        require(code.count(call)==code.count(edge)==1,'missing immediate successor')
        start=f'void hot_{pc:08x}(X86 *RECOMP_CTX c) {{\n'
        at=code.index(start)
        # EAX has already been loaded. Never repeat a guest access. Both
        # successor instructions read before replacing CF, OF, ZF, SF, PF.
        # TEST leaves AF untouched. The existing zone charges the next block.
        skip=f'''        if (r_ && left && !reob_fault && !(g_watch_len|g_dirty_count|recomp_frame_watch)
            && g_mem==arena && c->r[0]>=GUEST_NULL_LIMIT
            && c->r[0]<=sizeof(arena)-{offset+width}u) {{
            recomp_jump(c, {target:#x}u);
        }}
'''
        pos=code.index('        c->eflags_cf = 0;',at)
        code=code[:pos]+skip+code[pos:]
        code=code.replace(start,start.replace(' c)',' c, uint32_t left)'))
        code=code.replace(call,f'hot_{pc:08x}(c,left);')
    return code


if __name__=='__main__':
    print(lower(sample()),end='')
