"""Validate the aligned heap adapter installed after the sky meshes load."""
from tools.analyze.pe import BASE, require
from tools.analyze.evidence import RDATA, inside, word


def aligned_heap(image,row,ins):
    site=int(row['sourceRva'],16)
    table=int(row['tableVA'],16)
    t=table-BASE
    require(t%4==0 and inside(RDATA,t,24) and
            ins(site-5)==('call','0x744db0') and ins(site)==('mov',f'dword ptr [esi], {table:#x}') and
            ins(site+6)==('jmp','0x6f5edb') and ins(0x2f5ee4)==('push','esi') and
            ins(0x2f5eed)==('call','0x78d310') and
            ins(0x38d323)==('mov','esi, dword ptr [esp + 8]') and
            ins(0x38d32f)==('push','esi') and ins(0x38d330)==('call','0x744e30') and
            ins(0x344e31)==('mov','esi, dword ptr [esp + 8]') and
            ins(0x344e5b)==('mov','dword ptr [0xb49468], esi'),'bad heap installation')
    require(ins(0x38d396)==('mov','ecx, dword ptr [0xb49468]') and
            ins(0x38d39c)==('mov','eax, dword ptr [ecx]') and
            ins(0x38d39e)==('push','0x15') and ins(0x38d3a0)==('push','8') and
            ins(0x38d3a2)==('call','dword ptr [eax + 0x10]'),'bad heap dispatch')
    # Three pairs. The first and last share the 16-byte allocator, but
    # their release methods pop a different number of arguments.
    slots=[word(image.data,t+4*i) for i in range(6)]
    require(slots==[0x6f4590,0x6f45f0,0x6f45c0,0x6f45f0,0x6f4590,0x6f4610],
            'bad heap slots')
    for start,end,allocate,pop in [(0x6f4590,0x6f45b8,True,'8'),(0x6f45c0,0x6f45ef,True,'0xc'),
                                   (0x6f45f0,0x6f460f,False,'4'),(0x6f4610,0x6f462c,False,'0xc')]:
        ops=[(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[start-BASE:end-BASE],start)]
        heap=ops.index(('mov','ecx, 0xaae940'))
        if allocate:
            require(ops[heap+1]==('call','0x401db0') and
                    ('mov','byte ptr [eax - 1], '+('cl' if pop=='8' else 'bl')) in ops and
                    (pop!='8' or (ops[2]==('add','eax, 0x10') and ops[6]==('mov','dl, al') and
                                  ops[7]==('and','dl, 0xf'))),'bad aligned allocation')
        else:
            require(ops[3:5]==[('movzx','ecx, byte ptr [eax - 1]'),('sub','eax, ecx')] and
                    ops[heap+1]==('jmp' if pop=='4' else 'call','0x401dd0'),'bad aligned free')
        require(ops[-1]==('ret',pop),'bad heap stack cleanup')
    return sorted({va-BASE for va in slots})
