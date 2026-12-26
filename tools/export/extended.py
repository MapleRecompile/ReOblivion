"""Additional forms observed by the full-block audit. Never rewrite the pinned Kit."""
from types import SimpleNamespace


def packed(kit, m, operands):
    """Return statements only for the tested 32-bit GPR and 128-bit XMM forms."""
    # Guest threads execute cooperatively. Non-temporal stores have no
    # separate cache policy in Wasm. Copy the four raw lanes without FP
    # conversion and preserve the preceding CMP flags across the store.
    if m=='MOVNTPS':
        if len(operands)!=2:
            return None
        dst,src=map(kit.parse_operand,operands)
        if dst.kind!='mem' or dst.size!=128 or src.kind!='xmm':
            return None
        return [f'uint32_t addr_ = {kit.addr_expr(dst)};', 'uint64_t raw_[2];',
                f'memcpy(raw_, c->xmm[{src.reg}], 16);',
                'wr64(addr_, raw_[0]);', 'wr64(addr_ + 8u, raw_[1]);']
    if m not in ('PSRLQ','PSLLQ','PSUBD','PSUBQ','PMAXSW','PEXTRW','PINSRW','PMOVMSKB',
                 'CVTDQ2PD','ADDPD','MULPD'):
        return None
    dst,src,*extra = (kit.parse_operand(o) for o in operands)
    a,b=dst.reg,src.reg
    xmm=dst.kind=='xmm'
    gpr=dst.kind=='reg' and dst.size==32
    if m in ('PEXTRW','PINSRW') and len(extra)==1 and extra[0].kind=='imm':
        shift=(extra[0].imm&1)*16
        index=(extra[0].imm&7)//2
        if m=='PEXTRW' and gpr and src.kind=='xmm':
            return [f'c->r[{a}] = (c->xmm[{b}][{index}] >> {shift}) & 0xffffu;']
        if m=='PINSRW' and xmm and src.kind=='reg' and src.size==32:
            lane=f'c->xmm[{a}][{index}]'
            return [f'{lane} = ({lane} & ~(0xffffu << {shift})) | ((c->r[{b}] & 0xffffu) << {shift});']
    if extra:
        return None
    if m=='PMOVMSKB' and gpr and src.kind=='xmm':
        return ['uint32_t mask_ = 0;',
                f'for (unsigned i_=0; i_<16; ++i_) mask_ |= ((c->xmm[{b}][i_/4] >> (8*(i_%4)+7)) & 1u) << i_;',
                f'c->r[{a}] = mask_;']
    if not xmm:
        return None
    if m in ('PSRLQ','PSLLQ') and src.kind in ('imm','xmm'):
        op='>>' if m=='PSRLQ' else '<<'
        count=f'{src.imm}u' if src.kind=='imm' else f'(uint64_t(c->xmm[{b}][1]) << 32) | c->xmm[{b}][0]'
        return [f'uint64_t n_ = {count}, q_[2];',f'memcpy(q_, c->xmm[{a}], 16);',
                f'for (auto &x_ : q_) x_ = n_ < 64 ? x_ {op} n_ : 0;',
                f'memcpy(c->xmm[{a}], q_, 16);']
    if m=='CVTDQ2PD' and src.kind=='xmm':
        return [f'double v_[2] = {{double(int32_t(c->xmm[{b}][0])), double(int32_t(c->xmm[{b}][1]))}};',
                f'memcpy(c->xmm[{a}], v_, 16);']
    operations={'PSUBD':('uint32_t',4,'x_[i_] - y_[i_]'),'PSUBQ':('uint64_t',2,'x_[i_] - y_[i_]'),
                'PMAXSW':('int16_t',8,'x_[i_] < y_[i_] ? y_[i_] : x_[i_]'),
                'ADDPD':('double',2,'x_[i_] + y_[i_]'),'MULPD':('double',2,'x_[i_] * y_[i_]')}
    if m not in operations:
        return None
    ty,n,expr=operations[m]
    lines=[f'{ty} x_[{n}], y_[{n}];',f'memcpy(x_, c->xmm[{a}], 16);']
    if src.kind=='xmm':
        lines.append(f'memcpy(y_, c->xmm[{b}], 16);')
    elif m=='ADDPD' and src.kind=='mem' and src.size==128:
        lines.extend([f'uint32_t addr_ = {kit.addr_expr(src)};',
                      'uint64_t raw_[2] = {rd64(addr_), rd64(addr_ + 8u)};',
                      'memcpy(y_, raw_, 16);'])
    else:
        return None
    return lines+[f'for (unsigned i_=0; i_<{n}; ++i_) x_[i_] = {expr};',
                  f'memcpy(c->xmm[{a}], x_, 16);']


def translator(kit, image):
    class Extended(kit.Translator):
        def _emit(self, fn, i, ins, m, nxt, live):
            if m=='XLATB' and image.data[ins.addr-image.base]==0xd7:
                return ['xlat(c);']
            if m=='FPREM' and image.data[ins.addr-image.base:ins.addr-image.base+2]==b'\xd9\xf8':
                # A - trunc(A/scale)*scale can lose low bits of the partial
                # remainder to a rounded product. Reduce exactly by the same
                # scaled divisor, keeping C2 set for the original retry loop.
                return ['const double a_ = ST(c, 0), b_ = ST(c, 1);',
                        'if (isfinite(a_) && isfinite(b_) && a_ != 0 && b_ != 0',
                        '    && ilogb(a_) - ilogb(b_) >= 64) {',
                        '    const int shift_ = ilogb(a_) - ilogb(b_) - 32;',
                        '    fset(c, 0, fmod(a_, scalbn(b_, shift_)));',
                        '    fprem_flags(c, 0, 1);',
                        '} else {',
                        '    fset(c, 0, fprem_common(c, a_, b_, 0));',
                        '}']
            body=packed(kit,m,ins.ops or ())
            if body is not None:
                return body
            return super()._emit(fn,i,ins,m,nxt,live)
    return Extended(image,set(),SimpleNamespace(eager_flags=True,x87_direct=True))
