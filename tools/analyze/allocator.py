"""Validate the aligned heap adapter installed after the sky meshes load."""
from tools.analyze.pe import BASE, require
from tools.analyze.evidence import RDATA, inside, word, crt_seeds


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


# CRT initializer RVA, registration, output cell, factory, category, allocation size.
# Two distinct cells deliberately reuse the same factory.
REGISTRATIONS=(
    (0x5cc390,0xad0f80,0xb49788,0x74bcd0,0x32,24),
    (0x5d2d30,0xad14f8,0xb4b9f0,0x78cdc0,0x15,8),
    (0x5d9da0,0xad1948,0xb4d850,0x80eb30,0x15,20),
    (0x5dc190,0xad1e4c,0xb4ea08,0x817f40,0x15,28),
    (0x5dc270,0xad1e78,0xb4eaa8,0x8360b0,0x15,20),
    (0x5dc2c0,0xad1e84,0xb4ead4,0x838a90,0x15,8),
    (0x5dc2e0,0xad1e98,0xb4eaf4,0x83ab40,0x32,28),
    (0x5dc300,0xad1ec8,0xb4eaf8,0x83eaa0,0x15,20),
    (0x5dc320,0xad1ed4,0xb4eafc,0x83eaa0,0x15,20),
)


def heap_factories(image,row,ins):
    head='dword ptr [0xb4d0fc]'
    require(int(row['sourceRva'],16)==0x38ccdf and
            ins(0x38ccb5)==('mov','esi, '+head) and
            ins(0x38ccd8)==('mov','eax, dword ptr [esi + 8]') and
            ins(0x38ccdb)==('cmp','dword ptr [eax], ebp') and
            ins(0x38ccdd)==('jne','0x78ccee') and ins(0x38ccdf)==('call','dword ptr [esi]') and
            ins(0x38cce9)==('mov','ecx, dword ptr [esi + 8]') and
            ins(0x38ccec)==('mov','dword ptr [ecx], eax') and
            ins(0x38ccee)==('lea','edi, [esi + 4]') and ins(0x38ccf1)==('mov','esi, dword ptr [edi]') and
            ins(0x38ccf5)==('jne','0x78ccd8'),'bad factory traversal')
    roots={r for r,kind,_ in crt_seeds(image) if kind=='crt-cpp'}
    for r,node,cell,factory,category,size in REGISTRATIONS:
        require(r in roots and ins(r)==('mov','eax, '+head) and
                ins(r+5)==('mov',f'dword ptr [{node+4:#x}], eax') and
                ins(r+10)==('mov',f'{head}, {node:#x}') and ins(r+20)==('ret','') and
                [word(image.data,node-BASE+k) for k in (0,4,8)]==[factory,0,cell] and
                word(image.data,cell-BASE)==0,'bad heap factory registration')
        start=factory-BASE
        ops=[(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[start:start+24],factory)]
        amount=str(size) if size<10 else hex(size)
        header=6 if factory==0x817f40 else 5
        require(len(ops)>header and ops[:5]==[('mov','ecx, dword ptr [0xb49468]'),('mov','eax, dword ptr [ecx]'),
                         ('push',hex(category)),('push',amount),
                         ('call','dword ptr [eax + 0x10]')] and
                (header==5 or ops[5]==('xor','ecx, ecx')) and
                ops[header]==('mov',f'word ptr [eax + 4], {amount}'),'bad factory allocation')
    return sorted({entry[3]-BASE for entry in REGISTRATIONS})
