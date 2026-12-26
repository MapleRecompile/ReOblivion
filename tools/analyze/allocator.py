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


def havok_registries(image,row,ins):
    """Bind the three registry insertions in the 008360B0 factory."""
    require(int(row['sourceRva'],16)==0x435f43 and
            ins(0x4360c7)==('jmp','0x835f10') and
            ins(0x435f1f)==('mov','dword ptr [edi], 0xa54b20'),'bad registry factory')
    # hkClass, hkTypeInfo, then the paired table. Their source arrays are
    # NOT the same length. The last loop stops at the shorter terminator.
    for base,count in [(0xa4aed0,94),(0xa4ad98,76)]:
        refs=[word(image.data,base-BASE+4*i) for i in range(count+1)]
        require(refs[-1]==0 and len(set(refs[:-1]))==count and
                all(p%4==0 and 0xad0000<=p<0xb50000 for p in refs[:-1]),'bad Havok registry list')
    require(word(image.data,0x64ad98)==0xad152c and word(image.data,0x6d152c)==0xa45fbc and
            image.data[0x645fbc:0x645fc7]==b'hkBoxShape\0','bad Havok type info')
    targets=[]
    for store,table,call,method in [(0x435f43,0xa54af0,0x435f67,0x835dc0),
                                    (0x435f92,0xa54b00,0x435fb5,0x835e10),
                                    (0x435fe0,0xa54b10,0x4475b6,0x835e60)]:
        require(ins(store)==('mov',f'dword ptr [esi], {table:#x}') and
                ins(call)==('call','dword ptr [edx + 8]') and
                word(image.data,table-BASE+8)==method,'bad registry insertion')
        targets.append(method-BASE)
    for load,start,base,args in [(0x435f51,0x435f60,0xa4aed0,7),(0x435fa0,0x435fb0,0xa4ad98,5)]:
        require(ins(load)==('mov',f'eax, dword ptr [{base:#x}]') and
                ins(load+7)==('mov',f'ebx, {base:#x}') and
                ins(start)==('mov','edx, dword ptr [esi]') and
                (args==5 or ins(start+2)==('push','0')) and
                ins(start+args-3)==('push','eax') and ins(start+args-2)==('mov','ecx, esi') and
                ins(start+args+3)==('mov','eax, dword ptr [ebx + 4]') and
                ins(start+args+11)==('jne',hex(BASE+start)),'bad registry loop')
    require(ins(0x435feb)==('push','0xa4aed0') and ins(0x435ff0)==('push','0xa4ad98') and
            ins(0x435ff5)==('mov','ecx, esi') and ins(0x435ffa)==('call','0x847590') and
            ins(0x4475a4)==('mov','eax, dword ptr [ebx + esi]') and
            ins(0x4475ab)==('mov','edx, dword ptr [edi]') and
            ins(0x4475b0)==('mov','ecx, dword ptr [eax + 8]') and
            ins(0x4475b4)==('mov','ecx, edi') and ins(0x4475c1)==('jne','0x8475a4'),
            'bad paired registry loop')
    return targets


def thread_arena(image,row,ins):
    site=int(row['sourceRva'],16)
    table=int(row['tableVA'],16)
    require(table==0xa3f884 and ins(site)==('mov',f'dword ptr [edi], {table:#x}') and
            ins(site+15)==('mov','dword ptr [edi + 0x20], esi') and
            ins(site+28)==('mov','dword ptr [edi + 0x2c], esi') and
            ins(0x38d356)==('call','0x744fe0') and ins(0x38d35f)==('push','eax') and
            ins(0x38d360)==('call','0x744fa0') and
            ins(0x344fa2)==('mov','edi, dword ptr [esp + 0xc]') and
            ins(0x344fd2)==('mov','dword ptr [esi + 0x19c], edi') and
            ins(0x38d380)==('call','0x744fe0') and
            ins(0x38d385)==('mov','dword ptr [0xb4946c], eax'),'bad thread arena constructor')
    require(ins(0x2f5f07)==('mov','esi, 0xae8080') and
            ins(0x2f5f11)==('mov','edx, 0x60000') and
            ins(0x2f5f36)==('mov','ecx, dword ptr [ecx + 0x19c]') and
            ins(0x2f5f3e)==('jne','0x6f5f46') and ins(0x2f5f40)==('mov','ecx, dword ptr [0xb4946c]') and
            ins(0x2f5f46)==('mov','eax, dword ptr [ecx]') and
            ins(0x2f5f48)==('push','edx') and ins(0x2f5f49)==('push','esi') and
            ins(0x2f5f4a)==('call','dword ptr [eax]'),'bad thread arena setup')
    entry=word(image.data,table-BASE)-BASE
    require(entry==0x344f60 and
            [(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[entry+40:entry+55],BASE+entry+40)]==
            [('mov','edx, dword ptr [esp + 8]'),('mov','dword ptr [ecx + 0x20], eax'),
             ('add','eax, edx'),('mov','dword ptr [ecx + 0x2c], eax'),('ret','8')],
            'bad thread arena bounds')
    return [entry]


def havok_releases(image,row,ins):
    """The game replaces two startup objects after registering its own providers."""
    require(int(row['sourceRva'],16)==0x38cdfc and
            ins(0x38d3a5)==('push','eax') and
            ins(0x38d3a6)==('mov','word ptr [eax + 4], 8') and
            ins(0x38d3b2)==('mov','dword ptr [eax], 0xa44460') and
            ins(0x38d3b8)==('call','0x529020') and
            ins(0x38d3db)==('mov','word ptr [eax + 4], 0x28') and
            ins(0x38d3e1)==('call','0x78cdf0') and ins(0x38d3e6)==('push','eax') and
            ins(0x38d3e7)==('call','0x528fd0') and
            ins(0x38cdfc)==('mov','dword ptr [esi], 0xa444e0'),'bad Havok startup objects')
    targets=[]
    for cell,setter,load,call,table,entry,release in [
        (0xb49820,0x128fd0,0x12a0de,0x12a10b,0xa444e0,0x38d100,0x38d10f),
        (0xb49824,0x129020,0x12a136,0x12a158,0xa44460,0x438a60,0x438a70)]:
        mem=f'dword ptr [{cell:#x}]'
        require(ins(setter)==('mov','eax, '+mem) and
                ins(setter+47)==('mov','edx, dword ptr [esp + 4]') and
                ins(setter+51)==('mov',mem+', edx') and ins(load)==('mov','eax, '+mem) and
                ins(call-25)==('cmp','word ptr [eax + 4], 0') and
                ins(call-20)==('mov','ecx, eax') and ins(call-18)==('je',hex(BASE+call+2)) and
                ins(call-16)==('add','eax, 6') and
                ins(call-13)==('dec','word ptr [eax]') and ins(call-10)==('cmp','word ptr [eax], 0') and
                ins(call-6)==('jne',hex(BASE+call+2)) and
                ins(call-4)==('mov','edx, dword ptr [ecx]') and
                ins(call-2)==('push','1') and ins(call)==('call','dword ptr [edx]'),
                'bad Havok release guard')
        require(word(image.data,table-BASE)==BASE+entry and
                [(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[release:release+25],BASE+release)]==
                [('movzx','edx, word ptr [esi + 4]'),('mov','ecx, dword ptr [0xb49468]'),
                 ('mov','eax, dword ptr [ecx]'),('push','0x15'),('push','edx'),('push','esi'),
                 ('call','dword ptr [eax + 0x14]'),('mov','eax, esi'),('pop','esi'),('ret','4')],
                'bad Havok heap release')
        targets.append(entry)
    return targets
