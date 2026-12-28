"""Evidence for the 1.0.228 Havok world construction path."""
from tools.analyze.pe import BASE, require
from tools.analyze.renderer import verify_ni_type
from tools.analyze.evidence import DATA, RDATA, TEXT, inside, word


def code(image,begin,end):
    require(begin<end and inside(TEXT,begin-BASE,end-begin),'invalid Havok code span')
    ops=list(image.md.disasm_lite(image.data[begin-BASE:end-BASE],begin))
    require(ops and ops[-1][0]+ops[-1][1]==end,'incomplete Havok code span')
    return [(op,arg) for _,_,op,arg in ops]


def sweep_factory(image,row,ins):
    site=int(row['sourceRva'],16)
    slot=int(row['slotVA'],16)
    require(site==0x34debe and inside(DATA,slot-BASE,4) and
            word(image.data,slot-BASE)==0x7cd490 and
            ins(site-37)==('lea','eax, [esi + 0x280]') and
            ins(site-24)==('lea','ecx, [esi + 0x290]') and
            ins(site-6)==('mov','edx, dword ptr [edi + 0x64]') and
            [ins(site-i) for i in (3,2,1)]==[('push',reg) for reg in ('edx','ecx','eax')] and
            ins(site)==('call',f'dword ptr [{slot:#x}]') and
            ins(site+6)==('mov','dword ptr [esi + 0x64], eax') and
            ins(site+23)==('add','esp, 0xc'),'bad broadphase factory call')
    require(code(image,0x7cd490,0x7cd4bf)==[
        ('mov','ecx, dword ptr [0xb49468]'),('mov','eax, dword ptr [ecx]'),('push','0x1e'),
        ('push','0x80'),('call','dword ptr [eax + 0x10]'),('mov','ecx, dword ptr [esp + 0xc]'),
        ('mov','edx, dword ptr [esp + 8]'),('push','ecx'),('mov','ecx, dword ptr [esp + 8]'),
        ('push','edx'),('push','ecx'),('mov','ecx, eax'),('mov','word ptr [eax + 4], 0x80'),
        ('call','0x7ccba0'),('ret','')] and
        code(image,0x7ccba0,0x7ccbbb)[-3:]==[('mov','esi, ecx'),('mov','word ptr [esi + 6], 1'),
        ('mov','dword ptr [esi], 0xa4bab0')],'bad sweep allocation or constructor')
    return [0x3cd490]


def motion_size(image,row,ins):
    site=int(row['sourceRva'],16)
    require(ins(site)==('mov','dword ptr [esi], 0xa4bb80') and
            ins(0x5d7ee8)==('mov','eax, 0xa4bb80') and
            ins(0x3c6859)==('mov','dword ptr [eax], 0xa4b884') and
            ins(0x3c62c0)==('mov','ecx, dword ptr [ebx + 0x50]') and
            ins(0x3c62c3)==('mov','edx, dword ptr [ecx]') and
            ins(0x3c62c5)==('mov','esi, dword ptr [edi]') and
            ins(0x3c62c7)==('call','dword ptr [edx + 0x1c]') and
            ins(0x3c62ca)==('push','eax') and ins(0x3c62cb)==('mov','ecx, edi') and
            ins(0x3c62cd)==('call','dword ptr [esi + 0x14]'),'bad motion size dispatch')
    require(word(image.data,0x64bb98)==0x7d0ab0 and word(image.data,0x64bb9c)==0x7d14f0 and
            code(image,0x7d0ab0,0x7d0abc)==[('mov','eax, dword ptr [esp + 0xc]'),
                ('add','eax, 0x80'),('ret','0xc')] and
            code(image,0x7d14f0,0x7d14f6)==[('mov','eax, 0x80'),('ret','')] and
            word(image.data,0x64b898)==0x44cd90 and
            ins(0x4cd90)==('mov','edx, dword ptr [ecx + 0x14]') and
            ins(0x4cd97)==('add','edx, eax') and ins(0x4cd99)==('mov','dword ptr [ecx + 0x14], edx'),
            'bad motion size or island accumulator')
    return [0x3d14f0]


def world_times(image,row,ins):
    site=int(row['sourceRva'],16)
    require(ins(site-24)==('call','dword ptr [edx + 0x10]') and
            ins(site-19)==('mov','word ptr [eax + 4], 0x10') and
            ins(site-13)==('call','0x7c7060') and ins(site-8)==('mov','dword ptr [esi + 0x5c], eax') and
            ins(site-5)==('mov','edx, dword ptr [eax]') and ins(site-3)==('push','esi') and
            ins(site-2)==('mov','ecx, eax') and ins(site)==('call','dword ptr [edx + 8]') and
            ins(0x3c7068)==('mov','dword ptr [eax], 0xa4b8c4') and
            ins(0x3c706e)==('mov','dword ptr [eax + 8], 0x42040000') and
            ins(0x3c7075)==('mov','dword ptr [eax + 0xc], 0x427c0000') and
            word(image.data,0x64b8cc)==0x7c7040,'bad world time object')
    require(code(image,0x7c7040,0x7c705f)==[
        ('mov','edx, dword ptr [ecx + 8]'),('mov','eax, dword ptr [esp + 4]'),
        ('mov','dword ptr [eax + 0xc], edx'),('mov','edx, dword ptr [ecx + 8]'),
        ('mov','dword ptr [eax + 0x10], edx'),('mov','edx, dword ptr [ecx + 8]'),
        ('mov','dword ptr [eax + 0x14], edx'),('mov','ecx, dword ptr [ecx + 8]'),
        ('mov','dword ptr [eax + 0x18], ecx'),('ret','4')],'bad world time fields')
    return [0x3c7040]


def world_filter(image,row,ins):
    site=int(row['sourceRva'],16)
    require(ins(0x34dfe0)==('push','0x24') and ins(0x34dfe2)==('push','0x18') and
            ins(0x34dfe7)==('mov','word ptr [eax + 4], 0x18') and
            ins(0x34dfed)==('mov','word ptr [eax + 6], 1') and
            ins(site)==('mov','dword ptr [eax], 0xa4035c') and
            ins(site+34)==('mov','dword ptr [esi + 0x78], eax') and
            word(image.data,0x64035c)==0x74cb80,'bad default filter')
    require(ins(0x350b57)==('mov','ecx, dword ptr [edi + 0x78]') and
            ins(0x350b5a)==('cmp','word ptr [ecx + 4], 0') and
            ins(0x350b61)==('dec','word ptr [ecx + 6]') and
            ins(0x350b65)==('cmp','word ptr [ecx + 6], 0') and
            ins(0x350b6a)==('jne','0x750b72') and ins(0x350b6c)==('mov','edx, dword ptr [ecx]') and
            ins(0x350b6e)==('push','1') and ins(0x350b70)==('call','dword ptr [edx]') and
            ins(0x350b74)==('mov','dword ptr [edi + 0x78], esi'),'bad filter replacement')
    for i,((op,arg),offset) in enumerate(zip(code(image,0x7c3450,0x7c346c),('8','0xc','0x10','0x14'),strict=True)):
        require(op=='mov' and arg.startswith(f'dword ptr [ecx + {offset}], ') and
                ins(site+6+7*i)==(op,arg.replace('ecx','eax')),'filter interface mismatch')
    require(code(image,0x74cb80,0x74cba8)==[
        ('push','esi'),('mov','esi, ecx'),('call','0x7c3450'),('test','byte ptr [esp + 8], 1'),
        ('je','0x74cba2'),('movzx','edx, word ptr [esi + 4]'),('mov','ecx, dword ptr [0xb49468]'),
        ('mov','eax, dword ptr [ecx]'),('push','0x24'),('push','edx'),('push','esi'),
        ('call','dword ptr [eax + 0x14]'),('mov','eax, esi'),('pop','esi'),('ret','4')],
        'bad filter destructor')
    return [0x34cb80]


def sweep_methods(image,row,ins):
    site=int(row['sourceRva'],16)
    require(ins(site)==('mov','dword ptr [esi], 0xa4bab0') and
            ins(0x2f7442)==('mov','ecx, dword ptr [edi + 0x64]') and
            ins(0x2f7445)==('mov','edx, dword ptr [ecx]') and
            all(ins(a)==('push','eax') for a in (0x2f744b,0x2f7450,0x2f7455)) and
            ins(0x2f7456)==('call','dword ptr [edx + 0x34]'),'bad broadphase query')
    t=0x64bab0
    methods=[word(image.data,t+4*i)-BASE for i in range(18)]
    require(image.data[t-16:t-4]==b'3AxisSweep\0\0' and word(image.data,t-4)==0x41300000 and
            word(image.data,t+72)==0x34000000 and
            all(not r%16 and inside(TEXT,r) for r in methods) and
            methods[0]==0x3ce8d0 and methods[13]==0x3c9550,'bad sweep table or boundaries')
    require(code(image,0x7ce8d0,0x7ce8f8)==[
        ('push','esi'),('mov','esi, ecx'),('call','0x7cd4c0'),('test','byte ptr [esp + 8], 1'),
        ('je','0x7ce8f2'),('movzx','edx, word ptr [esi + 4]'),('mov','ecx, dword ptr [0xb49468]'),
        ('mov','eax, dword ptr [ecx]'),('push','0x1e'),('push','edx'),('push','esi'),
        ('call','dword ptr [eax + 0x14]'),('mov','eax, esi'),('pop','esi'),('ret','4')] and
        code(image,0x7cd4c0,0x7cd4d9)[-1]==('mov','dword ptr [esi], 0xa4bab0'),
        'bad sweep deleting destructor')
    return methods


def controller_shape(image,row,ins):
    site=int(row['sourceRva'],16)
    table=0x648540
    def slot(n):
        return word(image.data,table+4*n)-BASE
    require(ins(site)==('mov','dword ptr [esi], 0xa48540') and
            ins(site+6)==('call','0x7a6500') and slot(28)==0x3a6500 and
            verify_ni_type(image,'bhkCharControllerShape',ins,0x5d3440,slot(1))==0xb4bd1c,
            'bad character shape constructor')
    require(ins(0x3a6522)==('mov','ebx, ecx') and
            ins(0x3a657e)==('mov','dword ptr [esi], 0xa4850c') and
            ins(0x3a6597)==('call','dword ptr [edx + 0x4c]') and slot(19)==0x32ab90 and
            ins(0x3a65b4)==('mov','edx, dword ptr [ebx]') and ins(0x3a65b6)==('push','edi') and
            ins(0x3a65b7)==('mov','ecx, ebx') and ins(0x3a65b9)==('call','dword ptr [edx + 0x7c]') and
            slot(31)==0x32ab80 and ins(0x32ab80)==('mov','eax, dword ptr [ecx]') and
            ins(0x32ab82)==('mov','dword ptr [esp + 4], 1') and
            ins(0x32ab8a)==('jmp','dword ptr [eax + 0x64]'),'bad shape dispatch')
    require(slot(25)==0x399ff0 and code(image,0x799ff0,0x79a01f)==[
        ('mov','al, byte ptr [esp + 4]'),('test','al, al'),('push','edi'),('mov','edi, ecx'),
        ('je','0x79a01b'),('push','esi'),('mov','esi, dword ptr [edi + 0xc]'),('test','esi, esi'),
        ('je','0x79a013'),('mov','ecx, esi'),('call','0x799d40'),('push','esi'),('call','0x401ec0'),
        ('add','esp, 4'),('mov','dword ptr [edi + 0xc], 0'),('pop','esi'),('pop','edi'),('ret','4')],
        'bad character shape cleanup')
    return [slot(25)]


def motion_vectors(image,row,ins):
    site=int(row['sourceRva'],16)
    require(ins(0x351056)==('call','0x7d0b90') and
            ins(0x3d0b95)==('mov','esi, ecx') and ins(site)==('mov','dword ptr [esi], 0xa4bc00') and
            ins(site+6)==('mov','eax, esi') and ins(0x35190f)==('call','0x750ef0') and
            ins(0x35191e)==('mov','ebx, eax') and ins(0x35192a)==('mov','dword ptr [esi + 0x50], ebx'),
            'bad motion binding')
    methods=[]
    for call,slot,src,dst,target in [(0x351932,0x54,0x30,0xd0,0x72b1f0),
                                     (0x351945,0x58,0x40,0xe0,0x72b210)]:
        require(ins(call)==('mov','ecx, dword ptr [esi + 0x50]') and
                ins(call+3)==('mov','edx, dword ptr [ecx]') and
                ins(call+5)==('lea',f'eax, [edi + {src:#x}]') and ins(call+8)==('push','eax') and
                ins(call+9)==('call',f'dword ptr [edx + {slot:#x}]') and
                word(image.data,0x64bc00+slot)==target,'bad vector dispatch')
        require(code(image,target,target+17)==[('mov','eax, dword ptr [esp + 4]'),
                ('movaps','xmm0, xmmword ptr [eax]'),
                ('movaps',f'xmmword ptr [ecx + {dst:#x}], xmm0'),('ret','4')],'bad motion vector copy')
        methods.append(target-BASE)
    return methods


def box_bounds(image,row,ins):
    site=int(row['sourceRva'],16)
    t=0x645f80
    require(ins(0x39f3c4)==('mov','dword ptr [ecx + 0xc], eax') and
            ins(site)==('mov','dword ptr [ecx], 0xa45f80') and
            ins(0x39f3e2)==('lea','edx, [ecx + 0x10]') and
            image.data[t-12:t-3]==b'BoxShape\0' and word(image.data,t+4)==0x79f2c0 and
            code(image,0x79f2ca,0x79f2cf)==[('push','0xa45f74')],'bad box shape')
    require(ins(0x351239)==('mov','eax, dword ptr [ecx]') and
            ins(0x35123b)==('lea','edx, [esp + 0x20]') and
            ins(0x35123f)==('push','edx') and ins(0x351240)==('push','0') and
            ins(0x351242)==('push','0xad12e0') and ins(0x351247)==('call','dword ptr [eax + 0xc]') and
            word(image.data,t+12)==0x79f440,'bad bounds dispatch')
    require(code(image,0x79f440,0x79f464)==[
        ('mov','eax, dword ptr [esp + 0xc]'),('fld','dword ptr [esp + 8]'),
        ('fadd','dword ptr [ecx + 0xc]'),('push','eax'),('push','ecx'),('add','ecx, 0x10'),
        ('fstp','dword ptr [esp]'),('push','ecx'),('mov','ecx, dword ptr [esp + 0x10]'),
        ('push','ecx'),('call','0x79f310'),('add','esp, 0x10'),('ret','0xc')] and
        code(image,0x79f395,0x79f39c)==[('movaps','xmmword ptr [eax + 0x10], xmm0'),
                                        ('movaps','xmmword ptr [eax], xmm1')],'bad box bounds')
    # Convex pair creation reads the half extents, then queries a support
    # vertex and stores its three sign bits as the cached vertex identifier.
    import hashlib
    require([word(image.data,t+4*i) for i in (9,10,11,12)]==
            [0x79f470,0x79f4b0,0x79f430,0x5fcd30] and
            code(image,0x79f430,0x79f43e)==[
                ('mov','eax, dword ptr [esp + 4]'),('movaps','xmm0, xmmword ptr [ecx + 0x10]'),
                ('movaps','xmmword ptr [eax], xmm0'),('ret','4')] and
            hashlib.sha256(image.data[0x39f470:0x39f510]).hexdigest()==
            'dec04d8aa35a8a261b87cb16be55c498c822aca3669378bf1e0ee1f329bec9b4',
            'bad box support methods')
    # The same receiver supplies the scratch count and then fills that
    # scratch space with eight float4 collision spheres, radius in w.
    require(code(image,0x83110d,0x83111c)==[
        ('mov','edx, dword ptr [edi]'),('push','eax'),('mov','ecx, edi'),
        ('call','dword ptr [edx + 0x1c]'),('mov','eax, dword ptr [esp + 0xb0]')] and
        code(image,0x83116b,0x831173)==[
        ('mov','edx, dword ptr [edi]'),('push','eax'),('mov','ecx, edi'),
        ('call','dword ptr [edx + 0x20]')] and
        [word(image.data,t+4*i) for i in (7,8)]==[0x79f2f0,0x79f510] and
        code(image,0x79f2f0,0x79f301)==[
        ('mov','eax, dword ptr [esp + 4]'),('mov','dword ptr [eax], 8'),
        ('mov','byte ptr [eax + 4], 1'),('ret','4')] and
        hashlib.sha256(image.data[0x39f510:0x39f590]).hexdigest()==
        '64060271e23cfe078a08123a908901e7b82d34ba9996747bf1d7375086fc1c76' and
        all(word(image.data,0x645ef0+16*i+4*j)==(0xbf800000 if i & (1<<j) else 0x3f800000)
            for i in range(8) for j in range(4)), 'bad box collision spheres')
    return [0x1fcd30,0x39f2f0,0x39f430,0x39f440,0x39f470,0x39f4b0,0x39f510]


def avoid_box(image,row,ins):
    site=int(row['sourceRva'],16)
    def slot(offset):
        return word(image.data,0x63b2e0+offset)-BASE
    require(ins(site)==('mov','dword ptr [esi], 0xa3b2e0') and
            ins(site+6)==('call','0x705e80') and slot(0x70)==0x305e80 and
            verify_ni_type(image,'bhkAvoidBox',ins,0x5ca7b0,slot(4))==0xb484a0,
            'bad avoid box type')
    require(ins(0x31c73e)==('mov','edi, dword ptr [esi + 0x368]') and
            ins(0x31c756)==('mov','eax, dword ptr [eax + 0x2b0]') and
            ins(0x31c76b)==('xor','eax, eax') and
            all([ins(p),ins(call-3),ins(call-2),ins(call)]==[
                ('mov','edx, dword ptr [edi]'),('push','eax'),('mov','ecx, edi'),
                ('call','dword ptr [edx + 0x5c]')] for p,call in ((0x31c75c,0x31c761),(0x31c769,0x31c770))) and
            ins(0x31c77a)==('call','dword ptr [eax + 0x60]'),'bad avoid box caller')
    require([slot(i) for i in (0x58,0x5c,0x60)]==[0x32afb0,0x304e50,0x356580] and
            ins(0x356588)==('call','dword ptr [eax + 0x58]') and
            ins(0x35658f)==('mov','eax, dword ptr [eax + 0x2b0]') and
            code(image,0x704e53,0x704e5c)==[('mov','cl, byte ptr [esi + 0x68]'),('xor','al, al'),
                ('test','cl, cl'),('jne','0x704e90')] and
            code(image,0x704e62,0x704e6a)==[('push','edi'),('mov','ecx, esi'),('call','0x72deb0')] and
            code(image,0x72def3,0x72def6)==[('call','dword ptr [eax + 0x60]')],'bad avoid box methods')
    return [slot(0x5c)]


def motion_methods(image,row,ins):
    import hashlib
    require(int(row['sourceRva'],16)==0x351092 and
            [ins(a) for a in (0x351086,0x35108b,0x351092,0x35109e,0x3510aa,
                              0x3510b6,0x3510bf,0x3510c5)]==[
        ('cmp','ebx, 6'),('je','0x7510ad'),('call','dword ptr [eax + 0x30]'),
        ('call','dword ptr [edx + 0x40]'),('call','dword ptr [edx + 0x20]'),
        ('mov','word ptr [esi + 0xbe], 0x14'),('mov','dword ptr [esi + 0xb4], ecx'),
        ('mov','dword ptr [esi + 0xb8], edx')],'bad motion setup')
    entries=set()
    for call,ctor,store,table,mass,inertia,digest in (
        (0x35102b,0x750eb0,0x350ec4,0xa406b0,0x72b0b0,0x7cfd80,
         'f748c9f0b86c2adc7efe84819f6761c001f0adb9bc1c91d48bdc21b3c802951f'),
        (0x350f72,0x750ed0,0x350ee4,0xa40728,0x72b0b0,0x7cfd80,
         '5a841694d65c5d908d6774afbb0228ddd53eba360f9a36184978e9dc630547ac'),
        (0x351081,0x7d0a90,0x3d0aa4,0xa4bb80,0x465800,0x465800,
         '36e67c9d751856ee34198ee21252f78f7b374bdf42b83ec0ab0ac184d3aae07c'),
        (0x351056,0x7d0b90,0x3d0bb8,0xa4bc00,0x465800,0x465800,
         'a4ee98a135fb1e920af513d3adaa0455599a111faa12199e9f2edab8a0aee987'),
        (0x350fa0,0x7d1190,0x3d11a4,0xa4bcb0,0x7d14d0,0x7d17c0,
         '7f24950217c7752589de50add14b124d528f02b934ac63b14345232c05d96201'),
        (0x350f44,0x7d1770,0x3d1789,0xa4bd28,0x7d14d0,0x7d17c0,
         '3be1d0385d099a77c617e07b9440a8fde37d8c2c69038a8cf6ca89cda1e1a71a')):
        require(ins(call)==('call',hex(ctor)) and ins(store)==('mov',f'dword ptr [esi], {table:#x}'),
                'bad motion constructor')
        start=table-BASE
        slots=[word(image.data,start+4*i) for i in range(30)]
        require(hashlib.sha256(image.data[start:start+120]).hexdigest()==digest and
                [slots[i] for i in (8,12,16,21,22,29)]==[mass,inertia,0x72b130,0x72b1f0,0x72b210,0x72b610]
                and all(inside(TEXT,v-BASE) and v%16==0 for v in slots),'bad motion vtable')
        entries.update(v-BASE for v in slots)
    return sorted(entries)


def convex_methods(image,row,ins):
    require(int(row['sourceRva'],16)==0x351247 and
            [ins(a) for a in (0x351239,0x35123f,0x351240,0x351242,0x351247,
                              0x4093b0,0x4093b3,0x4093bc)]==[
        ('mov','eax, dword ptr [ecx]'),('push','edx'),('push','0'),('push','0xad12e0'),
        ('call','dword ptr [eax + 0xc]'),('mov','dword ptr [esi + 0xc], eax'),
        ('mov','word ptr [esi + 6], 1'),('mov','dword ptr [esi], 0xa4f134')],
        'bad convex bounds dispatch')
    slots=[word(image.data,0x64f134+4*i)-BASE for i in range(13)]
    require(slots==[0x409370,0x4092f0,0x402580,0x4092c0,0x406450,0x408be0,0x4064b0,
                    0x408830,0x409150,0x408880,0x408a50,0x408850,0x1fcd30] and
            image.data[0x64f170:0x64f179]==b'CvxVerts\0' and
            code(image,0x8092fd,0x809302)==[('push','0xa4f170')],'bad convex table')
    require(code(image,0x8092c0,0x8092e8)==[
        ('mov','eax, dword ptr [esp + 0xc]'),('fld','dword ptr [esp + 8]'),
        ('fadd','dword ptr [ecx + 0xc]'),('push','eax'),('mov','eax, dword ptr [esp + 8]'),
        ('push','ecx'),('lea','edx, [ecx + 0x20]'),('fstp','dword ptr [esp]'),
        ('push','edx'),('add','ecx, 0x10'),('push','ecx'),('push','eax'),
        ('call','0x7d6af0'),('add','esp, 0x14'),('ret','0xc')],'bad convex bounds parameters')
    require(code(image,0x808919,0x808940)==[
        ('cmpltps','xmm5, xmm0'),('movmskps','edx, xmm5'),('test','edx, edx'),
        ('movaps','xmmword ptr [esp + 0x10], xmm0'),('je','0x8089cc'),('cmp','edx, 0xe'),
        ('ja','0x808940'),('movzx','edx, byte ptr [edx + 0x808a34]'),
        ('jmp','dword ptr [edx*4 + 0x808a18]')] and
        image.data[0x408a34:0x408a43]==bytes([0,0,1,6,2,6,6,6,3,6,6,6,6,4,5]) and
        [word(image.data,0x408a18+4*i) for i in range(7)]==
        [0x80896d,0x808994,0x8089ac,0x8089b5,0x80894f,0x808976,0x808940],
        'bad convex support masks')
    return sorted(slots)


def game_filter(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x2f547a and ins(0x2f5450)==('mov','eax, ecx') and
            ins(site-6)==('mov','dword ptr [eax], 0xa39efc') and
            ins(site+28)==('ret',''),'bad game filter constructor')
    require([ins(a) for a in (0x3c1801,0x3c1821,0x3c1823,0x3c1824,0x3c1825,0x3c1829,
            0x3c182a,0x3c182c,0x3c182e)]==[
        ('mov','edi, dword ptr [esp + 0x1c]'),('mov','edx, dword ptr [edi]'),
        ('push','ecx'),('push','eax'),('lea','eax, [esp + 0x20]'),('push','eax'),
        ('mov','ecx, edi'),('call','dword ptr [edx]'),('cmp','byte ptr [eax], 0')],
        'bad pair filter dispatch')
    entries=[]
    for i,(table,method,call,cleanup) in enumerate((
            (0xa39ef8,0x74a3c0,0x74a3d0,'0xc'), (0xa39ef0,0x74a3f0,0x74a425,'0x18'),
            (0xa39ee8,0x74a440,0x74a457,'0x10'), (0xa39ee4,0x74a470,0x74a480,'0xc'))):
        require(ins(site+7*i)==('mov',f'dword ptr [eax + {hex(8+i*4) if i else 8}], {table:#x}') and
                word(image.data,table-BASE)==method and code(image,call,call+19)==[
                    ('call','0x74a2c0'),('mov','ecx, dword ptr [esp + 0xc]'),
                    ('mov','byte ptr [ecx], al'),('add','esp, 8'),('mov','eax, ecx'),
                    ('ret',cleanup)],'bad collision filter method')
        entries.append(method-BASE)
    return entries


def pair_listener(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3c8d4c and ins(site-12)==('mov','eax, ecx') and
            ins(site-10)==('mov','ecx, dword ptr [esp + 4]') and
            ins(site)==('mov','dword ptr [eax], 0xa4b9d8') and
            ins(site+6)==('mov','dword ptr [eax + 8], ecx') and ins(site+9)==('ret','4') and
            [word(image.data,0x64b9d8+i*4) for i in range(5)]==
            [0x7c8d60,0x465800,0x7c8d90,0x7c8df0,0x34000000],'bad pair listener')
    require([ins(a) for a in (0x3c182c,0x3c182e,0x3c1831,0x3c1835,0x3c183c,0x3c1840,
            0x3c1843,0x3c1846,0x3c1848,0x3c1849,0x3c184c)]==[
        ('call','dword ptr [edx]'),('cmp','byte ptr [eax], 0'),('je','0x7c184c'),
        ('movsx','eax, byte ptr [ecx + 4]'),('movsx','ecx, byte ptr [edx + 4]'),
        ('lea','eax, [ecx + eax*8]'),('mov','ecx, dword ptr [ebx + eax*4]'),
        ('mov','edx, dword ptr [ecx]'),('push','esi'),('call','dword ptr [edx + 8]'),
        ('add','esi, 8')],'bad filtered pair dispatch')
    require([ins(a) for a in (0x3c1878,0x3c187c,0x3c1880,0x3c1883,0x3c1886,0x3c1888,
            0x3c1889,0x3c188c)]==[
        ('movsx','eax, byte ptr [eax + 4]'),('movsx','ecx, byte ptr [ecx + 4]'),
        ('lea','edx, [ecx + eax*8]'),('mov','ecx, dword ptr [ebx + edx*4]'),
        ('mov','eax, dword ptr [ecx]'),('push','esi'),('call','dword ptr [eax + 0xc]'),
        ('add','esi, 8')],'bad removed pair dispatch')
    return [0x3c8d90,0x3c8df0]


def phantom_bounds(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3d3838 and ins(site-9)==('call','0x753690') and
            ins(site)==('mov','dword ptr [esi], 0xa4bdd8') and
            ins(site+8)==('mov','dword ptr [esi + 0x120], eax') and
            ins(site+20)==('mov','dword ptr [esi + 0x128], 0x80000000') and
            word(image.data,0x64bdd8+20)==0x753540,'bad phantom constructor')
    require([ins(a) for a in (0x39d8b8,0x39d8bb,0x39d8c1,0x39d8c5,0x39d8c6,0x39d8c8)]==[
        ('mov','esi, dword ptr [ebp + 0xc]'),('mov','edx, dword ptr [esi]'),
        ('lea','eax, [esp + 0x20]'),('push','eax'),('mov','ecx, esi'),
        ('call','dword ptr [edx + 0x14]')],'bad phantom bounds call')
    require(word(image.data,0x5eb534)==0x3f000000 and code(image,0x753540,0x75356b)==[
        ('push','esi'),('mov','esi, dword ptr [esp + 8]'),('mov','eax, ecx'),
        ('mov','ecx, dword ptr [eax + 0x14]'),('mov','edx, dword ptr [ecx]'),
        ('push','esi'),('mov','esi, dword ptr [eax + 8]'),('mov','esi, dword ptr [esi + 0x74]'),
        ('fld','dword ptr [esi + 8]'),('push','ecx'),('fmul','dword ptr [0x9eb534]'),
        ('add','eax, 0x70'),('fstp','dword ptr [esp]'),('push','eax'),
        ('call','dword ptr [edx + 0xc]'),('pop','esi'),('ret','4')],'bad phantom shape bounds')
    return [0x353540]


def transform_bounds(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3b621b and ins(site-16)==('mov','dword ptr [esi + 0xc], eax') and
            ins(site)==('mov','dword ptr [esi], 0xa4b138') and
            ins(site+9)==('lea','eax, [esi + 0x20]') and
            ins(site+39)==('movaps','xmmword ptr [eax + 0x30], xmm0') and
            image.data[0x64b128:0x64b135]==b'TransformShp\0' and
            word(image.data,0x64b144)==0x7b6260,'bad transform shape constructor')
    require(ins(0x353547)==('mov','ecx, dword ptr [eax + 0x14]') and
            ins(0x353564)==('call','dword ptr [edx + 0xc]') and
            code(image,0x7b6260,0x7b6299)==[
                ('push','ebp'),('mov','ebp, esp'),('and','esp, 0xfffffff0'),('sub','esp, 0x4c'),
                ('push','esi'),('mov','esi, ecx'),('mov','ecx, dword ptr [ebp + 8]'),
                ('lea','eax, [esi + 0x20]'),('push','eax'),('push','ecx'),
                ('lea','ecx, [esp + 0x18]'),('call','0x759760'),('mov','eax, dword ptr [ebp + 0x10]'),
                ('mov','ecx, dword ptr [esi + 0xc]'),('mov','edx, dword ptr [ecx]'),('push','eax'),
                ('mov','eax, dword ptr [ebp + 0xc]'),('push','eax'),('lea','eax, [esp + 0x18]'),
                ('push','eax'),('call','dword ptr [edx + 0xc]'),('pop','esi'),('mov','esp, ebp'),
                ('pop','ebp'),('ret','0xc')],'bad transform shape bounds')
    # The phantom base drops its +0x14 shape at the end of an overlap.
    require(word(image.data,0x64b138)==0x7b6190 and
            code(image,0x73ff84,0x73ffaa)==[
                ('mov','ecx, dword ptr [esi + 0x14]'),('test','ecx, ecx'),('push','edi'),
                ('mov','dword ptr [esi], 0xa3f314'),('je','0x73ffaa'),
                ('cmp','word ptr [ecx + 4], 0'),('je','0x73ffaa'),('dec','word ptr [ecx + 6]'),
                ('cmp','word ptr [ecx + 6], 0'),('jne','0x73ffaa'),('mov','eax, dword ptr [ecx]'),
                ('push','1'),('call','dword ptr [eax]')],'bad phantom shape release')
    require(code(image,0x7b6190,0x7b61da)==[
        ('push','esi'),('mov','esi, ecx'),('mov','ecx, dword ptr [esi + 0xc]'),
        ('mov','dword ptr [esi], 0xa4b138'),('cmp','word ptr [ecx + 4], 0'),
        ('je','0x7b61b4'),('dec','word ptr [ecx + 6]'),('cmp','word ptr [ecx + 6], 0'),
        ('jne','0x7b61b4'),('mov','eax, dword ptr [ecx]'),('push','1'),('call','dword ptr [eax]'),
        ('test','byte ptr [esp + 8], 1'),('mov','dword ptr [esi], 0xa01ce4'),('je','0x7b61d4'),
        ('movzx','eax, word ptr [esi + 4]'),('mov','ecx, dword ptr [0xb49468]'),
        ('mov','edx, dword ptr [ecx]'),('push','0x24'),('push','eax'),('push','esi'),
        ('call','dword ptr [edx + 0x14]'),('mov','eax, esi'),('pop','esi'),('ret','4')],
        'bad transform shape release')
    return [0x3b6260,0x3b6190]


def contact_factory(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3c4dfc and ins(site-12)==('mov','eax, ecx') and
            ins(site-10)==('mov','ecx, dword ptr [esp + 4]') and
            ins(site-6)==('mov','word ptr [eax + 6], 1') and
            ins(site)==('mov','dword ptr [eax], 0xa4b7c4') and
            ins(site+6)==('mov','dword ptr [eax + 8], ecx') and ins(site+9)==('ret','4') and
            [word(image.data,0x64b7c4+4*i) for i in range(4)]==
            [0x7c4e10,0x465800,0x7c50e0,0x746e6f43],'bad contact factory')
    require([ins(a) for a in (0x3cfc78,0x3cfc7c,0x3cfc80,0x3cfc84,0x3cfc87,0x3cfc89,
            0x3cfc8d,0x3cfc8f,0x3cfc90,0x3cfc91,0x3cfc92)]==[
        ('movsx','edx, byte ptr [esi + 0x58]'),('movsx','eax, byte ptr [edi + 0x58]'),
        ('mov','esi, dword ptr [esp + 0x20]'),('lea','ecx, [eax + edx*8]'),
        ('mov','edx, dword ptr [esi]'),('mov','ecx, dword ptr [edx + ecx*4 + 0xc]'),
        ('mov','eax, dword ptr [ecx]'),('push','esi'),('push','ebp'),('push','ebx'),
        ('call','dword ptr [eax + 8]')],'bad contact factory dispatch')
    require(code(image,0x7c50e0,0x7c5122)==[
        ('mov','eax, dword ptr [esp + 4]'),('push','ebx'),('push','esi'),
        ('mov','esi, dword ptr [eax + 0x10]'),('push','edi'),('add','esi, eax'),
        ('mov','eax, dword ptr [esp + 0x14]'),('mov','edi, dword ptr [eax + 0x10]'),
        ('mov','ebx, ecx'),('mov','ecx, dword ptr [0xb49468]'),('push','0x1f'),
        ('add','edi, eax'),('mov','eax, dword ptr [ecx]'),('push','0x9c'),
        ('call','dword ptr [eax + 0x10]'),('push','edi'),('mov','word ptr [eax + 4], 0x9c'),
        ('mov','ecx, dword ptr [ebx + 8]'),('push','esi'),('push','ecx'),('mov','ecx, eax'),
        ('call','0x7c4ff0'),('pop','edi'),('pop','esi'),('pop','ebx'),('ret','0xc')],
        'bad contact allocation or owner resolution')
    return [0x3c50e0]


def agent_bridge(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x3ceea1 and [ins(r) for r in (site-13,site-10,site-7,site-2,site-1,site)]==[
        ('movzx','eax, al'),('imul','eax, eax, 0x34'),('push','edx'),('push','esi'),
        ('push','edx'),('call','dword ptr [eax + ecx + 0x1694]')],'bad agent creation call')
    require(ins(0x3c3511)==('mov','dword ptr [esi + 0xe90], eax') and
            ins(0x3c357e)==('mov','dword ptr [esi + 0x990], 0x7c8d00') and
            ins(0x3c35b4)==('mov','dword ptr [esi + 0x1694], 0x7c34e0') and
            ins(0x3c3608)==('call','0x81d320') and ins(0x41d38b)==('call','0x7c4130') and
            ins(0x3c414e)==('mov','ecx, 0xc') and ins(0x3c416d)[0]=='rep movsd' and
            ins(0x3c4213)==('imul','edx, edx, 0x34') and
            ins(0x3c4218)==('lea','edi, [edx + ebp + 0x1694]') and
            ins(0x3c421f)==('mov','ecx, 0xd') and ins(0x3c4228)[0]=='rep movsd',
            'bad agent callback registration')
    # The adapter and the eight forwarding methods share a registration.
    # Slots 2 and 9 are zero. Do not walk into the two flag bytes.
    callbacks={0:0x41d2a0,1:0x41d1d0,3:0x41d240,4:0x41d260,5:0x41d280,
               6:0x41d1e0,7:0x41d200,8:0x41d220,10:0x41d1a0}
    stores={ins(r) for r in range(0x41d33e,0x41d386,8)}
    require(stores=={('mov',f'dword ptr [esp + {12+4*i:#x}], {BASE+p:#x}')
                     for i,p in callbacks.items()} and
            hashlib.sha256(image.data[0x41d1a0:0x41d320]).hexdigest()==
            'd05f133728e0f3e724a06122607c3197c9f4ae29eee27823e8277b32f0a589cb',
            'bad registered agent methods')
    require(code(image,0x7c8d00,0x7c8d06)==[('mov','eax, 0xad1610'),('ret','')] and
            code(image,0x7c34e0,0x7c34ec)==[('mov','eax, dword ptr [esp + 8]'),
                ('mov','byte ptr [eax], 0'),('mov','eax, dword ptr [esp + 0xc]'),('ret','')],
            'bad empty agent fallbacks')
    return sorted([0x3c34e0,0x3c8d00,*callbacks.values()])


# Original registration routines, ending immediately after the final submit.
AGENT_REGISTRATIONS=(
    (0x3e8f70,0x3e8fec),(0x3e9000,0x3e907c),(0x3e9090,0x3e910c),(0x3e9d40,0x3e9dbc),
    (0x3eaa70,0x3eaaec),(0x3ebe20,0x3ebe9c),(0x3ec700,0x3ec73f),(0x3ed400,0x3ed47c),
    (0x3edf10,0x3edf8c),(0x3eec70,0x3eecec),(0x3ef460,0x3ef49f),(0x3f0010,0x3f004f),
    (0x3f1a00,0x3f1a3f),(0x3f3860,0x3f38dc),(0x3f4790,0x3f480c),(0x3f5a80,0x3f5afc),
    (0x3f5cc0,0x3f5d12),(0x3f6b80,0x3f6bfc),(0x3f7bc0,0x3f7c3c),(0x3f7d80,0x3f7e36),
    (0x3f81f0,0x3f82a5),(0x3fb310,0x3fb3c5),(0x3fc540,0x3fc5bc),(0x3fd710,0x3fd78c),
)


def agent_records(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x41d307 and [ins(p) for p in (0x41d2c3,0x41d2cc,0x41d2da,0x41d2e2,
            0x41d2ec,0x41d2f1,0x41d2fb,0x41d2fe,site,0x41d313,0x41d31a)]==[
        ('call','dword ptr [eax + 8]'),('call','dword ptr [edx + 8]'),
        ('add','ecx, 0x590'),('add','ecx, 0x190'),('shl','esi, 5'),
        ('movzx','eax, byte ptr [esi + eax]'),('lea','eax, [eax + eax*4]'),
        ('mov','eax, dword ptr [ecx + eax*4 + 0x990]'),('call','eax'),
        ('mov','dword ptr [ecx + 4], eax'),('mov','byte ptr [ecx], 6')],'bad shape pair lookup')
    require([ins(p) for p in (0x3c4059,0x3c4063,0x3c4066,0x3c4071,0x3c4076,0x3c407c,
            0x3c4087,0x3c408f,0x3c40c1,0x3c40ca,0x3c40cf,0x3c4107,0x3c4110,0x3c411d)]==[
        ('mov','eax, dword ptr [esi + 0x18c]'),('lea','eax, [eax + eax*4]'),
        ('lea','ecx, [esi + eax*4 + 0x990]'),('mov','dword ptr [ecx], eax'),
        ('mov','dword ptr [ecx + 4], eax'),('mov','dword ptr [ecx + 8], eax'),
        ('mov','dword ptr [ecx + 0xc], eax'),('mov','dword ptr [ecx + 0x10], edx'),
        ('lea','ecx, [esi + 0x190]'),('call','0x7c3800'),('mov','al, byte ptr [ebp + 0x11]'),
        ('lea','eax, [esi + 0x590]'),('call','0x7c3800'),('mov','dword ptr [esi + 0x18c], eax')],
        'bad collision record copy or selection table')
    digest=hashlib.sha256()
    entries=set()
    submitted=0
    for start,end in AGENT_REGISTRATIONS:
        body=image.data[start:end]
        digest.update(body)
        fields=[]
        for va,_,op,arg in image.md.disasm_lite(body,BASE+start):
            if op=='mov' and arg.startswith('dword ptr [esp + ') and '], 0x' in arg:
                require(ins(va-BASE)==(op,arg),'unseen agent method')
                fields.append((int(arg.split(' + ')[1].split(']')[0],16),word(image.data,va-BASE+4)))
            if op=='call':
                require(ins(va-BASE)==('call','0x7c4050'),'bad agent registration')
                if va!=0x7f5d0d:  # The reversed wildcard reuses the preceding stack record.
                    require(len(fields)==4 and all(off==fields[0][0]+4*i and
                            inside(TEXT,p-BASE) and p%16==0 for i,(off,p) in enumerate(fields)),
                            'bad collision record layout')
                    entries.update(p-BASE for _,p in fields)
                    fields.clear()
                submitted+=1
        require(not fields,'incomplete agent registration')
    require(submitted==47 and digest.hexdigest()==
            'b3c5c4c5f61ef41dfc1e439e5162d369e8bd6f9c77c9c7e6618cbc228f2f5129',
            'changed collision registrations')
    return sorted(entries)


# Constructor store, receiver, table. Several tables are adjacent.
AGENT_TABLES=(
    (0x3e852e,'esi',0xa4d5f0),(0x3e8f63,'esi',0xa4d660),(0x3e96f8,'ebx',0xa4d6ac),
    (0x3e9d33,'esi',0xa4d6e0),(0x3e9e3c,'esi',0xa4d71c),(0x3e9ec0,'esi',0xa4d750),
    (0x3eb0da,'esi',0xa4d7d0),(0x3eb242,'esi',0xa4d804),(0x3ebf17,'eax',0xa4d85c),
    (0x3ec7a2,'eax',0xa4d8a4),(0x3ec7d8,'eax',0xa4d8d8),(0x3ed4b9,'esi',0xa4d920),
    (0x3ed527,'esi',0xa4d954),(0x3edfc2,'eax',0xa4d99c),(0x3edff8,'eax',0xa4d9d0),
    (0x3eed52,'eax',0xa4da14),(0x3ef8ae,'esi',0xa4da68),(0x3f19c6,'esi',0xa4db0c),
    (0x3f3489,'ebp',0xa4dbf4),(0x3f3853,'esi',0xa4dc28),(0x3f3e5f,'esi',0xa4dcac),
    (0x3f475b,'esi',0xa4dd1c),(0x3f55aa,'edi',0xa4dd8c),(0x3f5a73,'esi',0xa4ddc0),
    (0x3f5ba4,'esi',0xa4ddf4),(0x3f5e55,'esi',0xa4de30),(0x3f6b6a,'esi',0xa4de70),
    (0x3f779c,'edi',0xa4debc),(0x3f7bb3,'esi',0xa4def0),(0x3f8537,'eax',0xa4df34),
    (0x3f8773,'eax',0xa4df90),(0x3fc028,'ecx',0xa4dff4),(0x3fc533,'esi',0xa4e028),
    (0x3fc6ed,'esi',0xa4e060),(0x3fd703,'esi',0xa4e0bc),(0x42c279,'esi',0xa54120),
)


def agent_methods(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x41d1d9 and ins(site-5)==('mov','ecx, dword ptr [eax + 4]') and
            ins(site-2)==('mov','edx, dword ptr [ecx]'),'bad agent cleanup receiver')
    for slot,pc in enumerate((0x41d1be,site,0x41d1f8,0x41d20e,0x41d238,0x41d24e,
                              0x41d26e,0x41d28e),5):
        require(ins(pc)==('jmp' if pc==site else 'call',f'dword ptr [edx + {slot*4:#x}]'),
                'bad agent forwarding method')
    digest=hashlib.sha256()
    methods=set()
    for store,reg,table in AGENT_TABLES:
        t=table-BASE
        require(ins(store)==('mov',f'dword ptr [{reg}], {table:#x}') and
                t%4==0 and inside(RDATA,t,52),'bad collision agent table')
        digest.update(image.data[t:t+52])
        for i in range(13):
            p=word(image.data,t+i*4)-BASE
            require(inside(TEXT,p) and p%16==0,'invalid collision agent method')
            methods.add(p)
    require(digest.hexdigest()=='08978eb3ce269c7054f4cfc87ee26fd7fd9400df2ea3bfa372412452306fed47',
            'unexpected collision agent methods')
    return sorted(methods)


def agent_heap(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x42717e and [ins(a) for a in (site-12,site-6,site-4,site-2,site)]==[
        ('mov','ecx, dword ptr [0xb49468]'),('mov','eax, dword ptr [ecx]'),
        ('push','0x1c'),('push','0xc'),('call','dword ptr [eax + 0x18]')],
        'bad collision size class request')
    require(ins(0x2f5ed1)==('mov','dword ptr [esi], 0xa39ea0') and
            ins(0x344e5b)==('mov','dword ptr [0xb49468], esi') and
            [word(image.data,0x639eb0+4*i) for i in range(4)]==
            [0x6f4590,0x6f4610,0x744e70,0x744eb0],'bad heap size class slots')
    for start in (0x744e70,0x744eb0):
        require(code(image,start,start+30)==[
            ('mov','eax, dword ptr [0xb54440]'),('mov','edx, dword ptr fs:[0x2c]'),
            ('mov','eax, dword ptr [edx + eax*4]'),('mov','eax, dword ptr [eax + 0x19c]'),
            ('test','eax, eax'),('jne',hex(start+30)),('mov','eax, dword ptr [0xb4946c]')],
            'bad thread size class lookup')
    require(code(image,0x744e8e,0x744ea9)==[
        ('mov','edx, dword ptr [esp + 4]'),('mov','eax, dword ptr [eax + edx*4 + 0xbc]'),
        ('mov','edx, dword ptr [ecx]'),('push','esi'),('mov','esi, dword ptr [esp + 0xc]'),
        ('push','esi'),('push','eax'),('call','dword ptr [edx + 0x10]'),('pop','esi'),('ret','8')]
        and code(image,0x744ece,0x744eee)==[
        ('mov','edx, dword ptr [ecx]'),('push','esi'),('mov','esi, dword ptr [esp + 0x10]'),
        ('push','esi'),('mov','esi, dword ptr [esp + 0x10]'),
        ('mov','eax, dword ptr [eax + esi*4 + 0xbc]'),('push','eax'),
        ('mov','eax, dword ptr [esp + 0x10]'),('push','eax'),('call','dword ptr [edx + 0x14]'),
        ('pop','esi'),('ret','0xc')],'bad size class dispatch')
    return [0x344e70,0x344eb0]


def constraint_data(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x410c57 and [ins(p) for p in (site-14,site-11,site-7,site-6,site)]==[
        ('mov','edx, dword ptr [ebp]'),('lea','eax, [esp + 0x20]'),('push','eax'),
        ('mov','ecx, ebp'),('call','dword ptr [edx + 0x20]')],'bad constraint info query')
    methods=set()
    digest=hashlib.sha256()
    for store,addr,name,size,schema,count in (
            (0x359b7b,0xa40bb4,'LimitedHinge',272,68,7),
            (0x402bbb,0xa4ed4c,'StiffSpring',48,28,1),
            (0x402dbe,0xa4ed98,'Ragdoll',336,108,9),
            (0x40356b,0xa4eddc,'Prismatic',288,84,7),
            (0x40569b,0xa4ee88,'Hinge',208,44,5)):
        t=addr-BASE
        label=('hk'+name+'ConstraintData').encode()+b'\0'
        require(ins(store)==('mov',f'dword ptr [eax], {addr:#x}') and inside(RDATA,t,36+len(label))
                and image.data[t+36:t+36+len(label)]==label,'bad constraint data table '+name)
        digest.update(image.data[t:t+36])
        slots=[word(image.data,t+4*i) for i in range(9)]
        require(all(inside(TEXT,m-BASE) and m%16==0 for m in slots) and
                code(image,slots[8],slots[8]+34)==[
                    ('mov','eax, dword ptr [esp + 4]'),('mov','dword ptr [eax], 0'),
                    ('mov',f'dword ptr [eax + 8], {schema:#x}'),
                    ('mov',f'dword ptr [eax + 4], {size:#x}'),
                    ('mov',f'dword ptr [eax + 0xc], {count}'),('ret','4')],
                'bad constraint info '+name)
        methods.update(m-BASE for m in slots)
    require(digest.hexdigest()=='5e5ddfd757d9b585e41aad17c09799f5462c9a027fb70c9a90f59b3ce156498b',
            'changed constraint methods')
    return sorted(methods)


def island_methods(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x410c65 and [ins(p) for p in (site-14,site-11,site-8,site-6,site-2,site-1,site)]==[
        ('call','dword ptr [edx + 0x20]'),('mov','ecx, dword ptr [ebx + 8]'),
        ('mov','edx, dword ptr [ecx]'),('lea','eax, [esp + 0x20]'),('push','eax'),
        ('push','ebx'),('call','dword ptr [edx + 0xc]')],'bad island constraint handoff')
    require(ins(0x3c6856)==('mov','dword ptr [eax + 0x1c], edx') and
            ins(0x3c6859)==('mov','dword ptr [eax], 0xa4b884') and
            ins(0x3c6865)==('xor','ecx, ecx') and
            all(ins(0x3c6867+3*i)==('mov',f'dword ptr [eax + {off}], ecx')
                for i,off in enumerate(('8','0xc','0x10','0x14','0x18'))),
            'bad island statistics constructor')
    methods=[word(image.data,0x64b884+4*i) for i in range(7)]
    require(methods==[0x7c6900,0x7c62e0,0x7c5fc0,0x7c6020,0x7c5fe0,0x44cd90,0x7c6010] and
            word(image.data,0x64b8a0)==0x6e616850,'bad island methods')
    for slot,size,digest in (
            (3,68,'157cb36eabbf89c20536805d4e05fbf4607d56232b17eb245d962c19c43228cc'),
            (4,37,'580df7d317e4d21f182b1639801126bc102bfe897078a02f87ef8491243c52a1')):
        start=methods[slot]-BASE
        require(hashlib.sha256(image.data[start:start+size]).hexdigest()==digest,
                'bad constraint total update')
    return sorted(p-BASE for p in methods)


def narrow_phase(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x35163b and [ins(p) for p in (site-13,site-10,site-8,site-7,site-5,site-1,site)]==[
        ('mov','ecx, dword ptr [esi + 8]'),('mov','edx, dword ptr [ecx]'),
        ('push','esi'),('push','1'),('lea','eax, [esp + 0x10]'),('push','eax'),
        ('call','dword ptr [edx + 0x1c]')],'bad narrow phase dispatch')
    require(ins(0x3bc7be)==('mov','dword ptr [esi], 0xa4b41c') and
            ins(0x3bc7cc)==('mov','dword ptr [esi + 0x1c], 0x80000000') and
            ins(0x3bc7d6)==('mov','dword ptr [esi + 0xc], eax') and
            image.data[0x64b44c:0x64b45a]==b'TtNarrowPhase\0','bad simulation constructor')
    methods=[word(image.data,0x64b41c+4*i) for i in range(12)]
    require(methods==[0x7bd6b0,0x465800,0x7bfb70,0x7bffb0,0x463110,0x7bedf0,
                      0x7c1330,0x7bd6e0,0x7bc290,0x463110,0x463110,0x7bf330],
            'bad simulation methods')
    require(code(image,methods[7],0x7bd708)==[
        ('mov','eax, dword ptr [esp + 0xc]'),('push','ebx'),('mov','ebx, dword ptr [esp + 8]'),
        ('push','esi'),('push','edi'),('mov','edi, dword ptr [esp + 0x14]'),
        ('push','eax'),('push','edi'),('push','ebx'),('mov','esi, ecx'),('call','0x7c0860'),
        ('push','edi'),('push','ebx'),('mov','ecx, esi'),('call','0x7bcb10'),
        ('pop','edi'),('pop','esi'),('pop','ebx'),('ret','0xc')],'bad narrow phase handoff')
    require(code(image,0x7c0860,0x7c087f)==[
        ('mov','eax, dword ptr [esp + 0xc]'),('mov','edx, dword ptr [eax + 0x74]'),
        ('mov','eax, dword ptr [esp + 8]'),('push','0x7c02a0'),('push','edx'),
        ('mov','edx, dword ptr [esp + 0xc]'),('push','eax'),('push','edx'),
        ('call','0x7c0770'),('ret','0xc')] and
        code(image,0x7c0818,0x7c081b)==[('call','dword ptr [ebp + 0x14]')] and
        code(image,0x7c02aa,0x7c02b5)==[('call','0x7cea20'),('add','esp, 8'),('ret','0xc')],
        'bad pair walker callback')
    for push,call,callback in ((0x7bef31,0x7bef39,0x7bd950),(0x7c13a4,0x7c13ae,0x7c0200)):
        ops=code(image,push,call+5)
        require(ops[0]==('push',hex(callback)) and ops[-1]==('call','0x7c0770') and
                sum(op=='push' for op,_ in ops)==4,'bad alternate pair walker callback')
    return sorted({m-BASE for m in methods+[0x7c02a0,0x7bd950,0x7c0200]})


# Agent sector walkers use the same seven byte tags but different handlers.
# Four dispatches insert a flag-preserving MOV between CMP and JA.
AGENT_SWITCHES=(
    (0x426cf0,'ecx','esi','eax, esi',0x426d41,0x426d70,
     (0x426d3b,0x426d69,0x426d01,0x426d01,0x426d28,0x426d28,0x426d01)),
    (0x426dc0,'eax','esi','ecx, esi',0x426e29,0x426e50,
     (0x426e23,0x426e48,0x426dd1,0x426dd1,0x426dfe,0x426dfe,0x426dd1)),
    (0x426fd0,'ecx','esi','eax, esi',0x427017,0x427100,
     (0x427011,0x427078,0x426fe1,0x426fe1,0x42700c,0x42700c,0x426fe1)),
    (0x427967,'eax','esi','ebx, 0x10',0x427a06,0x427c28,
     (0x4279df,0x427a03,0x4279c6,0x427984,0x4279c1,0x42797f,0x4279c6)),
    (0x428048,'eax','ebx',None,0x42808b,0x428a44,
     (0x428088,0x428088,0x4280ca,0x42811c,0x42856d,0x42823f,0x428057)))


def agent_switches(image,graph,ins):
    from tools.analyze.cfg import TABLE
    from tools.analyze.evidence import switch
    rows=[]
    for start,reg,source,move,default,table,targets in AGENT_SWITCHES:
        guard=start+3
        branch=guard+3
        require(ins(start)==('movzx',f'{reg}, byte ptr [{source}]') and
                ins(guard)==('cmp',f'{reg}, 6'),'bad agent tag')
        if move:
            require(ins(branch)==('mov',move),'bad agent guard move')
            branch+=5 if move=='ebx, 0x10' else 2
        site=branch+(6 if move=='ebx, 0x10' else 2)
        row=switch(image.data,[(p,*ins(p)) for p in (guard,branch,site)],graph.direct.__contains__)
        require(row and row['count']==7 and row['default']==default and row['table']==table and
                tuple(row['targets'])==targets and not any(guard<r<=site for r in graph.direct)
                and site in graph.switch_sites and site in graph.indirect and
                not any(graph.sizes[table:table+28]) and not any(graph.leaders[table:table+28]),
                'bad agent jump table or guard')
        rows.append(row)
    for row in rows:
        site,table=row['site'],row['table']
        targets=tuple(sorted(set(row['targets'])))
        graph.sizes[table:table+28]=bytes([TABLE])*28
        graph.switches[site]=row
        graph.indirect.pop(site)
        graph.edges[site]=('switch',targets)
        for target in targets:
            graph.add(target,'agent-sector',site)
    graph.walk()
    require(not any(row['guard']<r<=row['site'] for row in rows for r in graph.direct),
            'agent sector guard bypass')


def specialized_agents(image,row,ins):
    import hashlib
    require(int(row['sourceRva'],16)==0x3f197d and
            ins(0x3ceea1)==('call','dword ptr [eax + ecx + 0x1694]') and
            ins(0x3c4213)==('imul','edx, edx, 0x34') and
            ins(0x3c4218)==('lea','edi, [edx + ebp + 0x1694]') and
            ins(0x3c421f)==('mov','ecx, 0xd') and ins(0x3c4228)[0]=='rep movsd',
            'bad specialized agent dispatch')
    # Start, end, first immediate store, ESP-relative record, callback slots.
    shared={0,1,2,3,4,5,9,10}
    digest=hashlib.sha256()
    entries=set()
    for start,end,first,offset,slots in (
            (0x3eb030,0x3eb09b,0x3eb056,12,shared),
            (0x3ef7a0,0x3ef807,0x3ef7ca,12,shared-{9}),
            (0x3f0db0,0x3f0e30,0x3f0dd1,16,shared),
            (0x3f1910,0x3f1982,0x3f1938,12,shared)):
        digest.update(image.data[start:end])
        seen=set()
        for va,_,op,arg in image.md.disasm_lite(image.data[first:end],BASE+first):
            if op=='call':
                require(ins(va-BASE)==('call','0x7c4130') and seen==slots,
                        'incomplete specialized agent registration')
            elif op=='mov' and arg.startswith('dword ptr [esp + ') and '], 0x' in arg:
                target=word(image.data,va-BASE+4)
                field=int(arg.split(' + ')[1].split(']')[0],16)-offset
                require(field%4==0 and field//4 in slots-seen and ins(va-BASE)==(op,arg)
                        and inside(TEXT,target-BASE) and target%16==0,'bad agent callback')
                seen.add(field//4)
                entries.add(target-BASE)
    require(len(entries)==24 and digest.hexdigest()==
            '6b41ad5a6d7e7e3e0f99743f3ffe1a65f5cb3551d592631a024950b6a49c58d4',
            'changed specialized agent registration')
    return sorted(entries)


def sphere_methods(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3d3c86 and [ins(p) for p in (site-22,site-20,site-16,site-10,site-3,site,site+6)]==[
        ('mov','eax, ecx'),('mov','ecx, dword ptr [esp + 4]'),('mov','word ptr [eax + 6], 1'),
        ('mov','dword ptr [eax + 8], 0'),('mov','dword ptr [eax + 0xc], ecx'),
        ('mov','dword ptr [eax], 0xa4be54'),('ret','4')],'bad sphere constructor')
    t=0x64be54
    slots=[word(image.data,t+4*i)-BASE for i in range(13)]
    require(image.data[t-12:t]==b'SphereShape\0' and
            image.data[t+52:t+63]==b'TtrcSphere\0' and
            slots==[0x4427e0,0x3d3c30,0x4a6780,0x3d3d00,0x406450,0x3d3d40,0x4064b0,
                    0x3d3c10,0x3d4010,0x3d3c90,0x3d3cb0,0x3d3ce0,0x23a1d0],
            'bad sphere table')
    require(ins(0x351247)==('call','dword ptr [eax + 0xc]') and
            code(image,0x7d3d09,0x7d3d3e)==[
        ('fld','dword ptr [ebp + 0xc]'),('mov','eax, dword ptr [ebp + 8]'),
        ('fadd','dword ptr [ecx + 0xc]'),('movaps','xmm1, xmmword ptr [eax + 0x30]'),
        ('mov','ecx, dword ptr [ebp + 0x10]'),('fstp','dword ptr [esp + 0xc]'),
        ('movss','xmm0, dword ptr [esp + 0xc]'),('shufps','xmm0, xmm0, 0'),
        ('subps','xmm1, xmm0'),('movaps','xmmword ptr [ecx], xmm1'),
        ('movaps','xmm1, xmmword ptr [eax + 0x30]'),('addps','xmm1, xmm0'),
        ('movaps','xmmword ptr [ecx + 0x10], xmm1'),('mov','esp, ebp'),('pop','ebp'),
        ('ret','0xc')],'bad sphere bounds')
    return sorted(slots)


def constraint_release(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x32ad59 and [ins(p) for p in
            (0x32acff,0x32ad01,0x32ad03,0x32ad20,0x32ad3d,0x32ad44,0x32ad48,
             0x32ad4d,0x32ad4f,0x32ad51,site)]==[
        ('mov','eax, dword ptr [esi]'),('push','0'),('call','dword ptr [eax + 0x50]'),
        ('mov','ecx, dword ptr [ecx + 8]'),('cmp','word ptr [ecx + 4], 0'),
        ('dec','word ptr [ecx + 6]'),('cmp','word ptr [ecx + 6], 0'),
        ('jne','0x72ad3a'),('mov','eax, dword ptr [ecx]'),
        ('mov','dword ptr [esp + 4], 1'),('jmp','dword ptr [eax]')],
        'bad constraint reference dispatch')
    require(ins(0x3b539e)==ins(0x3b52c8)==('mov','dword ptr [esi], 0xa4ac08') and
            word(image.data,0x64ac08)==0x7b5310 and
            image.data[0x64ac1c:0x64ac31]==b'hkConstraintInstance\0' and
            all(image.data[0x3b52c0+a:0x3b52c0+b]==image.data[0x3b5310+a:0x3b5310+b]
                for a,b in ((0,0x10),(0x15,0x1c),(0x21,0x40))) and
            code(image,0x7b5320,0x7b5325)==code(image,0x7b532c,0x7b5331)==[('call','0x78dfc0')] and
            ins(0x3b52d0)==ins(0x3b52dc)==('call','0x78dfc0') and
            ins(0x3b52fe)==('call','dword ptr [eax]'),'bad constraint instance destructor')
    require(code(image,0x7b5350,0x7b5376)==[
        ('test','byte ptr [esp + 8], 1'),('mov','dword ptr [esi], 0xa01ce4'),
        ('je','0x7b5370'),('movzx','eax, word ptr [esi + 4]'),
        ('mov','ecx, dword ptr [0xb49468]'),('mov','edx, dword ptr [ecx]'),
        ('push','0x29'),('push','eax'),('push','esi'),('call','dword ptr [edx + 0x14]'),
        ('mov','eax, esi'),('pop','esi'),('ret','4')],'bad constraint deallocation')
    # Removing an entity can invoke the constraint's listener before the
    # wrapper releases its reference. The loop re-reads the listener count.
    require(int(row['listenerCallRva'],16)==0x3bbfd8 and
            code(image,0x7bbfd0,0x7bbfe2)==[
        ('mov','eax, dword ptr [esi + 0x68]'),('mov','ecx, dword ptr [eax]'),
        ('mov','edx, dword ptr [ecx]'),('push','esi'),('call','dword ptr [edx + 0xc]'),
        ('mov','eax, dword ptr [esi + 0x6c]'),('test','eax, eax'),('jne','0x7bbfd0')] and
            word(image.data,0x64ac08+12)==0x7b5410 and
            code(image,0x7b5410,0x7b542d)==[
        ('mov','eax, dword ptr [ecx + 8]'),('test','eax, eax'),('je','0x7b542a'),
        ('mov','eax, dword ptr [esp + 4]'),('push','1'),('push','ecx'),
        ('mov','ecx, dword ptr [eax + 8]'),('push','ecx'),('call','0x79c3d0'),
        ('add','esp, 0xc'),('ret','4')],'bad constraint listener dispatch')
    return [0x3b5310,0x3b5410]


def rigid_release(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x32ad59 and [ins(p) for p in (0x32ad20,0x32ad3d,0x32ad44,0x32ad48,
            0x32ad4d,0x32ad4f,0x32ad51,site,0x35182a,0x35183a,0x351843)]==[
        ('mov','ecx, dword ptr [ecx + 8]'),('cmp','word ptr [ecx + 4], 0'),
        ('dec','word ptr [ecx + 6]'),('cmp','word ptr [ecx + 6], 0'),
        ('jne','0x72ad3a'),('mov','eax, dword ptr [ecx]'),
        ('mov','dword ptr [esp + 4], 1'),('jmp','dword ptr [eax]'),
        ('mov','dword ptr [esi], 0xa407a0'),('mov','word ptr [esi + 0x8e], dx'),
        ('mov','dword ptr [esi + 0x30], eax')],'bad rigid body destructor dispatch')
    require(word(image.data,0x6407a0)==0x7511d0 and
            hashlib.sha256(image.data[0x3510f0:0x351180]+image.data[0x3511d0:0x3511f8]).hexdigest()==
            '3ca3e570e4aaefcaeb8b63a03231ec1c53eb262ee3a71864646598e734081d7c',
            'changed rigid body destructor chain')
    return [0x3511d0]


def spatial_deactivator(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x340211 and [ins(a) for a in (0x3401f1,0x3401fb,0x340202,0x340206,0x34020b,
            0x34020d,0x34020f,site,0x3b675b,0x3b6761,0x5d7af8)]==[
        ('mov','ecx, dword ptr [esi + 0x64]'),('cmp','word ptr [ecx + 4], 0'),
        ('dec','word ptr [ecx + 6]'),('cmp','word ptr [ecx + 6], 0'),
        ('jne','0x740213'),('mov','eax, dword ptr [ecx]'),('push','1'),
        ('call','dword ptr [eax]'),('mov','word ptr [eax + 6], 1'),
        ('mov','dword ptr [eax], 0xa4b17c'),('mov','eax, 0xa4b17c')],
        'bad entity deactivator release')
    slots=[word(image.data,0x64b17c+4*i)-BASE for i in range(5)]
    name=b'hkSpatialRigidBodyDeactivator\0'
    require(slots==[0x3d0a40,0x65800,0x3b67d0,0x3b68a0,0x400fa0] and
            image.data[0x64b190:0x64b190+len(name)]==name and
            code(image,0x7d0a40,0x7d0a69)==[
        ('test','byte ptr [esp + 4], 1'),('push','esi'),('mov','esi, ecx'),
        ('mov','dword ptr [esi], 0xa01ce4'),('je','0x7d0a63'),
        ('movzx','edx, word ptr [esi + 4]'),('mov','ecx, dword ptr [0xb49468]'),
        ('mov','eax, dword ptr [ecx]'),('push','0x28'),('push','edx'),('push','esi'),
        ('call','dword ptr [eax + 0x14]'),('mov','eax, esi'),('pop','esi'),('ret','4')],
        'bad spatial deactivator table or allocator')
    return sorted(slots)


def component_widths(image,graph,ins,mapping):
    # The byte selector is already in EDX when the two stack arguments
    # overwrite EAX and ECX. Only elide those loads for this checked site.
    from tools.analyze.cfg import TABLE
    from tools.analyze.evidence import switch
    site,guard,table,end=0x34547e,0x345466,0x345524,0x345574
    require([ins(pc) for pc in (0x345460,0x345463,0x345476,0x34547a)]==[
        ('mov','ecx, dword ptr [ecx + 4]'),('lea','eax, [ecx - 1]'),
        ('mov','eax, dword ptr [esp + 8]'),('mov','ecx, dword ptr [esp + 4]')],
        'bad component arguments')
    row=switch(image.data,[(pc,*ins(pc)) for pc in (guard,0x345469,0x34546f,site)],
               graph.direct.__contains__)
    require(row and row['count']==32 and row['default']==0x34551f and row['table']==table
            and row['byteMap']==0x345554 and image.data[0x345554:end]==
            bytes([0,1,2,3]*3+[4,5,6,7]*2+[8,9,10,11]*3) and row['targets']==[
                0x3454ae,0x3454a3,0x345498,0x345485,0x3454e5,0x3454da,
                0x3454cf,0x3454bc,0x345514,0x345509,0x3454fe,0x3454f3] and
            mapping['0x0034546F']['exit']=='indirect-jump' and
            [src for src,block in mapping.items() if '0x0034546F' in block['targets']]==['0x00345460'] and
            not any(graph.sizes[table:end]) and not any(graph.leaders[table:end]) and
            not any(guard<pc<=site for pc in graph.direct),'bad component selector')
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for target in row['targets']:
        graph.add(target,'component-widths',site)


def malleable_methods(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x390331 and ins(site)==ins(0x3903cc)==('mov','dword ptr [eax], 0xa4495c')
            and ins(0x390325)==ins(0x3903b9)==('mov','word ptr [eax + 4], 0x18')
            and ins(0x3903c5)==('mov','dword ptr [eax + 0xc], 0')
            and ins(0x410c57)==('call','dword ptr [edx + 0x20]'),
            'bad malleable allocation or query')
    require(code(image,0x790610,0x790618)[-1]==('call','0x790640')
            and code(image,0x790640,0x790645)==[('jmp','0x802300')]
            and code(image,0x802303,0x80230c)==[
                ('mov','ecx, dword ptr [esi + 0xc]'),('mov','dword ptr [esi], 0xa44938')],
            'bad malleable base destructor')
    common=(0x465800,0x8022b0,0x8022d0,0x802250,0x846440,0x7d78b0,0x802260,0x802220)
    methods=set()
    for table,dtor in [(0xa44938,0x790280),(0xa4495c,0x790610)]:
        t=table-BASE
        slots=(dtor,*common)
        require(inside(RDATA,t,36) and all(inside(TEXT,m-BASE) and word(image.data,t+i*4)==m
                for i,m in enumerate(slots)),'bad malleable constraint slots')
        methods.update(m-BASE for m in slots)
    child=[('mov','ecx, dword ptr [ecx + 0xc]'),('mov','eax, dword ptr [ecx]')]
    require(code(image,0x802250,0x802258)==child+[('jmp','dword ptr [eax + 0x10]')]
            and code(image,0x802220,0x802244)==child+[
                ('push','esi'),('mov','esi, dword ptr [esp + 8]'),('push','esi'),
                ('call','dword ptr [eax + 0x20]'),('mov','ecx, dword ptr [esi + 8]'),
                ('mov','eax, dword ptr [esi + 0xc]'),('add','ecx, 0x40'),('add','eax, 2'),
                ('mov','dword ptr [esi + 8], ecx'),('mov','dword ptr [esi + 0xc], eax'),
                ('pop','esi'),('ret','4')],'bad malleable child layout')
    return sorted(methods)


def simple_phantom(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x31a648 and ins(0x3d3838)==('mov','dword ptr [esi], 0xa4bdd8') and
            [ins(r) for r in (site-5,site-3,site-2,site)]==[
                ('mov','edx, dword ptr [esi]'),('push','eax'),('mov','ecx, esi'),
                ('call','dword ptr [edx + 8]')],'bad phantom shape dispatch')
    t=0x64bdd8
    slots=(0x7d3b90,0x7d3ab0,0x753570,0x753440,0x63a1d0,0x753540,0x7d3a60,0x7d3750,
           0x7d3790,0x7d38c0,0x463110,0x7d3b10,0x7d34c0,0x7d3630,0x7d36c0)
    require(inside(RDATA,t,109) and all(inside(TEXT,m-BASE) and word(image.data,t+4*i)==m
            for i,m in enumerate(slots)) and all(image.data.startswith(s+b'\0',t+k)
            for k,s in [(60,b'OverlapPtr'),(72,b'SimplePhantm'),(88,b'hkSimpleShapePhantom')]),
            'bad simple phantom methods or names')
    require(code(image,0x7535e1,0x7535f3)==[
                ('mov','eax, dword ptr [esp + 0x14]'),('mov','dword ptr [esi + 0x14], eax'),
                ('cmp','word ptr [eax + 4], 0'),('je','0x7535f3'),('inc','word ptr [eax + 6]')]
            and code(image,0x753604,0x75360b)==[('mov','ecx, esi'),('call','0x7c6a50')]
            and code(image,0x753647,0x753653)==[
                ('mov','eax, 1'),('pop','esi'),('add','esp, 0xc'),('ret','4')],
            'bad phantom shape replacement')
    return sorted(m-BASE for m in slots)


def phantom_listener(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x34df1d and [ins(a) for a in (site-12,site-6,site,site+6)]==[
        ('mov','word ptr [eax + 4], 8'),('mov','word ptr [eax + 6], 1'),
        ('mov','dword ptr [eax], 0xa40288'),('mov','dword ptr [esi + 0x6c], eax')],
        'bad phantom listener allocation')
    require(ins(0x3c1849)==('call','dword ptr [edx + 8]') and
            ins(0x3c1889)==('call','dword ptr [eax + 0xc]') and
            [word(image.data,0x640288+4*i) for i in range(5)]==
            [0x7c8d60,0x465800,0x7c2930,0x7c2990,0x7c4e10],'bad phantom pair dispatch')
    add=image.data[0x3c2930:0x3c2984]
    remove=image.data[0x3c2990:0x3c29e4]
    require(hashlib.sha256(add).hexdigest()=='1ab8ba5d8d641c709322e6a979243143a80c6e56f9ee167726f05535041c7aa8'
            and len(remove)==len(add) and [(i,a,b) for i,(a,b) in enumerate(zip(add,remove)) if a!=b]
            ==[(39,24,32),(79,24,32)],'bad phantom pair symmetry')
    for pc,slot in [(0x7c2930,0x18),(0x7c2990,0x20)]:
        ops=code(image,pc,pc+84)
        require(ops.count(('cmp','byte ptr [ecx + 4], 2'))==2 and
                ('call',f'dword ptr [eax + {slot:#x}]') in ops and
                ops[-3:]==[('jmp',f'dword ptr [edx + {slot:#x}]'),('pop','esi'),('ret','4')],
                'bad phantom pair callbacks')
    return [0x3c2930,0x3c2990]


def avoid_box_phantom(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x305d41 and ins(site-7)==('call','0x79f090')
            and ins(site)==('mov','dword ptr [esi], 0xa3b380')
            and ins(0x39f0c3)==('mov','dword ptr [esi], 0xa45e14')
            and ins(0x39f0de)==('movaps','xmmword ptr [esi + 0x70], xmm0')
            and ins(0x39d8c8)==('call','dword ptr [edx + 0x14]'),'bad avoid box construction or query')
    base=(0x79f010,0x79ef30,0x758ec0,0x818730,0x818730,0x79ed90,0x79eee0,0x79edd0,
          0x79ee10,0x79f100,0x463110,0x79ef90)
    derived=(0x705da0,*base[1:6],0x7058f0,base[7],0x705350,*base[9:],
             0x7053f0,0x7059d0,0x705420,0x705710)
    for t,slots,label in [(0x645e14,base,b'OvrlpCollPtr'),(0x63b380,derived,b'bhkAvoidBox')]:
        require(inside(RDATA,t,4*len(slots)+len(label)+1) and
                image.data.startswith(label+b'\0',t+4*len(slots)) and
                all(inside(TEXT,p-BASE) and word(image.data,t+4*i)==p for i,p in enumerate(slots)),
                'bad avoid box table')
    require(image.data.startswith(b'AabbPhantom\0',0x645e54) and code(image,0x79ed90,0x79eda9)==[
        ('movaps','xmm0, xmmword ptr [ecx + 0x70]'),('mov','eax, dword ptr [esp + 4]'),
        ('movaps','xmmword ptr [eax], xmm0'),('movaps','xmm0, xmmword ptr [ecx + 0x80]'),
        ('movaps','xmmword ptr [eax + 0x10], xmm0'),('ret','4')],'bad AABB copy')
    return sorted({p-BASE for p in (*base,*derived)})


# Opcode load, index register, bytecode register, optional stack store,
# default edge, 32-entry table followed by 108 map bytes, payload SHA-256.
MOPP_QUERIES=(
    (0x432a12,'ecx','esi',0x24,0x433632,0x4337ac,'6baa14ca4388354430de5e7e34b547e6ff7dbecd773e84a26a14773498d149ec'),
    (0x4367d4,'eax','ebx',None,0x436c36,0x436d18,'c5e94ec02efb13a7abe680ffcbe6d62adc89bcfdd2c38b59a91bd718d700bf89'),
    (0x436f30,'ecx','ebx',None,0x437445,0x437528,'b6188072e115a06e30d1d5d79ba1b793408c286d56adde4c66171425556dfe0c'),
    (0x437990,'ecx','esi',0x28,0x4384b0,0x438624,'78bcfebd09271bbb7cd94cad594fc7a51374b3559b950c70a5064e90db4f5786'),
)


def mopp_query(image,row,ins):
    import hashlib
    require(int(row['sourceRva'],16)==0x432a2d,'bad MOPP source')
    for pc,index,source,store,default,table,digest in MOPP_QUERIES:
        branch=pc+6
        require(ins(pc)==('movzx',f'{index}, byte ptr [{source}]') and
                ins(pc+3)==('cmp',f'{index}, 0x6b'),'bad MOPP opcode guard')
        if store:
            require(ins(branch)==('mov',f'dword ptr [esp + {store:#x}], 0x3e7'),
                    'bad intervening MOPP store')
            branch+=8
        reg='eax' if index=='ecx' else 'ecx'
        require(ins(branch)==('ja',hex(BASE+default)) and
                ins(branch+6)==('movzx',f'{reg}, byte ptr [{index} + {BASE+table+128:#x}]') and
                ins(branch+13)==('jmp',f'dword ptr [{reg}*4 + {BASE+table:#x}]') and
                hashlib.sha256(image.data[table:table+236]).hexdigest()==digest,
                'changed MOPP opcode map or targets')
    return []


def mopp_dispatch(image,graph,ins):
    from tools.analyze.cfg import TABLE
    from tools.analyze.evidence import switch
    rows=[]
    for pc,_,_,store,default,start,_ in MOPP_QUERIES:
        guard,branch,end=pc+3,pc+(14 if store else 6),start+236
        site=branch+13
        # mopp_query checks that intervening stores preserve the index and flags.
        row=switch(image.data,[(p,*ins(p)) for p in (guard,branch,branch+6,site)],
                   graph.direct.__contains__)
        require(row and row['count']==108 and row['default']==default and
                row['table']==start and row['byteMap']==start+128 and len(row['targets'])==32 and
                site in graph.switch_sites and site in graph.indirect and
                not any(graph.sizes[start:end]) and not any(graph.leaders[start:end]) and
                not any(guard<r<=site for r in graph.direct) and
                all(graph.sizes[r]<TABLE and not any(q[5]<=r<q[5]+236 for q in MOPP_QUERIES)
                    for r in row['targets']),'invalid MOPP query switch')
        rows.append(row)
    for row in rows:
        start,site=row['table'],row['site']
        graph.sizes[start:start+236]=bytes([TABLE])*236
        graph.switches[site]=row
        graph.indirect.pop(site)
        targets=tuple(sorted(set(row['targets'])))
        graph.edges[site]=('switch',targets)
        for target in targets:
            graph.add(target,'mopp-query',site)
    graph.walk()
    require(not any(row['guard']<r<=row['site'] for row in rows for r in graph.direct),
            'MOPP guard bypass')


def convex_transform_shape(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3b5ea1 and [ins(a) for a in (site-13,site-8,site-6,site-5,site-1,site)]==[
        ('mov','ecx, dword ptr [eax]'),('mov','edx, dword ptr [ecx]'),
        ('push','esi'),('push','eax'),('push','eax'),('call','dword ptr [edx + 0xc]')],
        'bad convex transform bounds caller')
    require(ins(0x409629)==('mov','dword ptr [eax + 0x10], ecx') and
            ins(0x409640)==('mov','dword ptr [eax], 0xa4f1b0') and
            all(ins(p)==('movaps',f'xmmword ptr [eax + {32+i*16:#x}], xmm0')
                for i,p in enumerate((0x409649,0x409651,0x409659,0x409661))),
            'bad convex transform constructor')
    slots=(0x8095b0,0x809570,0x809560,0x809680,0x8096c0,0x8097c0,0x8064b0,
           0x8171a0,0x809b80,0x8099a0,0x809a80,0x809b10,0x5fcd30)
    t=0x64f1b0
    require(inside(RDATA,t-16,108) and image.data.startswith(b'CvxTransform\0',t-16) and
            image.data.startswith(b'TtrcConvTransl\0',t+4*len(slots)) and
            image.data.startswith(b'hkConvexTransformShape\0',t+68) and
            all(inside(TEXT,m-BASE) and word(image.data,t+4*i)==m for i,m in enumerate(slots)),
            'bad convex transform table')
    require(code(image,slots[3]+15,0x8096b2)==[
        ('lea','eax, [esi + 0x20]'),('push','eax'),('push','ecx'),('lea','ecx, [esp + 0x18]'),
        ('call','0x759760'),('mov','eax, dword ptr [ebp + 0x10]'),
        ('mov','ecx, dword ptr [esi + 0x10]'),('mov','edx, dword ptr [ecx]'),('push','eax'),
        ('mov','eax, dword ptr [ebp + 0xc]'),('push','eax'),('lea','eax, [esp + 0x18]'),
        ('push','eax'),('call','dword ptr [edx + 0xc]')],'bad convex transform delegation')
    return sorted(m-BASE for m in slots)


def contact_methods(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3cfd39 and ins(0x3c5005)==('mov','dword ptr [esi], 0xa4b7f0') and
            [ins(r) for r in (0x3cfd21,0x3cfd2a,0x3cfd2f,0x3cfd35,site)]==[
                ('mov','esi, dword ptr [ebx + 0x10]'),('call','0x7ceec0'),
                ('mov','eax, dword ptr [esi]'),('mov','ecx, esi'),('jmp','dword ptr [eax + 0x18]')],
            'bad contact removal dispatch')
    slots=(0x7c5130,0x7c4ea0,0x7c4930,0x7c47e0,0x7c4b70,0x7c4cb0,
           0x7c5070,0x7c4820,0x7c4c90,0x7c4c70,0x7c4e90,0x818730)
    t=0x64b7f0
    require(inside(RDATA,t,56) and word(image.data,t+48)==word(image.data,t+52)==0x7f7fffff
            and all(inside(TEXT,m-BASE) and word(image.data,t+4*i)==m for i,m in enumerate(slots)),
            'bad contact manager methods')
    require(code(image,slots[6],0x7c507b)==[
                ('test','ecx, ecx'),('je','0x7c507a'),('mov','eax, dword ptr [ecx]'),
                ('push','1'),('call','dword ptr [eax]'),('ret','')]
            and code(image,slots[0],0x7c513d)[2:]==[
                ('call','0x7c5080'),('test','byte ptr [esp + 8], 1')]
            and code(image,0x7c514b,0x7c5152)==[
                ('push','0x1f'),('push','edx'),('push','esi'),('call','dword ptr [eax + 0x14]')],
            'bad contact manager deallocation')
    return sorted(m-BASE for m in slots)


def character_proxy(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x354ad1 and [ins(a) for a in (0x354a9e,0x354aa4,0x354aae,0x354aaf,site)]==[
        ('mov','eax, dword ptr [esi]'),('push','ecx'),('push','ebx'),('mov','ecx, esi'),
        ('call','dword ptr [eax + 8]')],'bad proxy collector dispatch')
    methods=set()
    for store,offset,table,slots in (
            (0x36f3aa,0,0xa41cc8,(0x76f400,0x754940,0x754b30,0x7537e0)),
            (0x36f3b0,8,0xa41cb4,(0x76f3e0,0x465800,0x754780,0x4c05c0,0x465800)),
            (0x36f3b7,12,0xa41ca0,(0x76f3f0,0x465800,0x754860,0x4c05c0,0x465800))):
        displacement={0:'',8:'8',12:'0xc'}[offset]
        receiver=f'esi + {displacement}' if offset else 'esi'
        require(ins(store)==('mov',f'dword ptr [{receiver}], {table:#x}') and
                inside(RDATA,table-BASE,4*len(slots)) and all(inside(TEXT,p-BASE) and
                word(image.data,table-BASE+4*i)==p for i,p in enumerate(slots)),
                'bad character proxy subobject')
        if offset:
            require(code(image,slots[0],slots[0]+8)==[
                ('sub',f'ecx, {displacement}'),('jmp','0x76f400')],
                'bad proxy listener adjustment')
        methods.update(p-BASE for p in slots)
    require(image.data.startswith(b'Vel\0Pos\0bhkCharacterProxy\0',0x641cd8)
            and code(image,0x754b45,0x754b48)==[('lea','ebx, [esi + 8]')]
            and code(image,0x754b7c,0x754b7f)==[('lea','ebx, [esi + 0xc]')]
            and code(image,0x7551ab,0x7551ae)==[('ret','8')],'bad proxy listener layout')
    return sorted(methods)


def proxy_contacts(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x354e7c and [ins(a) for a in (0x354e67,0x354e70,0x354e76,0x354e79,0x354e7b,site)]==[
        ('mov','ebx, dword ptr [esi + 0x84]'),('mov','ecx, dword ptr [esi + 0x80]'),
        ('mov','ecx, dword ptr [ecx + ebx*4]'),('mov','edx, dword ptr [ecx]'),
        ('push','ebp'),('call','dword ptr [edx + 8]')],'bad proxy contact dispatch')
    require(ins(0x321109)==('mov','dword ptr [esi + 0x1f0], 0xa3d0fc') and
            ins(0x31cfdc)==('lea','ebp, [esi + 0x1f0]') and
            ins(0x31cff7)==('mov','dword ptr [ebp], 0xa3d0fc') and
            ins(0x3210ff)==('mov','dword ptr [esi + 0x1e0], 0xa3d114'),
            'bad proxy contact listener layout')
    slots=(0x71d150,0x71da40,0x719f50,0x719f90,0x71c790,0x71c490)
    table=0x63d0fc
    require(inside(RDATA,table,24) and all(inside(TEXT,p-BASE) and
            word(image.data,table+4*i)==p for i,p in enumerate(slots)) and
            code(image,slots[0],0x71d15b)==[('sub','ecx, 0x1f0'),('jmp','0x71e8b0')],
            'bad proxy contact listener methods')
    for entry in slots[2:4]:
        require(code(image,entry,entry+15)==[
            ('mov','eax, dword ptr [esp + 4]'),('mov','edx, dword ptr [eax + 0x28]'),
            ('mov','eax, dword ptr [edx + 0x1c]'),('and','eax, 0x3f'),('cmp','al, 0x14')],
            'bad proxy contact filter')
    return sorted(p-BASE for p in slots)


def controller_state(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x32083c and [ins(a) for a in (
            0x320825,0x32082b,0x320831,0x320832,0x320837,0x320839,0x32083a,site)]==[
        ('mov','eax, dword ptr [esi + 0x1ec]'),('mov','ecx, dword ptr [esi + 0x1e8]'),
        ('push','eax'),('call','0x772180'),('mov','edx, dword ptr [eax]'),
        ('push','esi'),('mov','ecx, eax'),('call','dword ptr [edx + 0x18]')]
        and code(image,0x772180,0x77218b)==[
            ('mov','eax, dword ptr [esp + 4]'),('mov','eax, dword ptr [ecx + eax*4 + 8]'),
            ('ret','4')],'bad controller state lookup')
    require([ins(a) for a in (0x3a4000,0x3a4002,0x3a4007,0x3a400b,0x3a4011)]==[
        ('mov','eax, ecx'),('mov','ecx, 1'),('mov','word ptr [eax + 6], cx'),
        ('mov','dword ptr [eax], 0xa484c4'),('mov','byte ptr [eax + 8], cl')],
        'bad controller state constructor')
    slots=(0x71ab30,0x465800,0x818730,0x7c8d20,0x7c8d20,0x7c8d10,0x7a4030)
    table=0x6484c4
    require(inside(RDATA,table,32) and word(image.data,table+28)==0x34000000 and
            all(inside(TEXT,p-BASE) and word(image.data,table+4*i)==p for i,p in enumerate(slots)),
            'bad controller state methods')
    return sorted({p-BASE for p in slots})


def controller_states(image,row,ins):
    require(int(row['sourceRva'],16)==0x32083c and
            ins(0x32083c)==('call','dword ptr [edx + 0x18]'),'bad state dispatcher')
    methods=set()
    for index,store,push,register,table,getter,update in (
            (1,0x3a3a58,0x31ad56,0x31ad5d,0xa48470,0x63a1d0,0x7a3a60),
            (2,0x3a36e8,0x31ada7,0x31adae,0xa48448,0x800fa0,0x7a3700),
            (4,0x31ade7,0x31addb,0x31adf4,0xa3d0d8,0x8a6780,0x7a3220),
            (5,0x3a3c28,0x31ad08,0x31ad0f,0xa48498,0x7a3c10,0x7a3c30),
            (6,0x3a3408,0x31ae3b,0x31ae42,0xa4841c,0x803500,0x7a3410)):
        obj='edi' if index==4 else 'eax'
        if index!=4:
            require(ins(push-13)==('call',hex(BASE+store-8)),'bad registered constructor')
        require(ins(store)==('mov',f'dword ptr [{obj}], {table:#x}') and
                ins(push)==('push',str(index)) and ins(register)==('call','0x7701f0') and
                code(image,getter,getter+6)==[('mov',f'eax, {index}'),('ret','')],
                'bad controller state registration')
        slots=(0x71ab30,0x465800,getter,0x7c8d20,0x7c8d20,0x7c8d10,update)
        require(inside(RDATA,table-BASE,28) and all(inside(TEXT,p-BASE) and
                word(image.data,table-BASE+i*4)==p for i,p in enumerate(slots)),
                'bad registered state methods')
        methods.update(p-BASE for p in slots)
    return sorted(methods)


def closest_point(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3eb879 and [ins(a) for a in (
            0x3eb86a,0x3eb86d,0x3eb86f,0x3eb873,0x3eb874,site)]==[
        ('mov','ecx, dword ptr [ebp + 0x14]'),('mov','edx, dword ptr [ecx]'),
        ('lea','eax, [esp + 0x30]'),('push','eax'),
        ('movaps','xmmword ptr [esp + 0x44], xmm0'),('call','dword ptr [edx + 4]')],
        'bad closest point dispatch')
    for ctor,offset in ((0x3fca3a,0x40),(0x428bab,0x30)):
        for delta,field,size,value in ((0,0,'dword',0xa4dc70),(8,8,'byte',0),
                                       (13,44,'dword',0x7f7fffff),(21,4,'dword',0x7f7fffff)):
            literal=hex(value) if value else '0'
            require(ins(ctor+delta)==('mov',f'{size} ptr [esp + {offset+field:#x}], {literal}'),
                    'bad closest point collector initialization')
    table=0x64dc70
    slots=(0x526d50,0x8329b0)
    require(inside(RDATA,table,8) and all(inside(TEXT,p-BASE) and
            word(image.data,table+4*i)==p for i,p in enumerate(slots)) and
            code(image,0x8329db,0x8329e4)==[
                ('mov','eax, dword ptr [edx + 0x1c]'),('mov','dword ptr [ecx + 4], eax'),('ret','4')],
            'bad closest point methods')
    return [p-BASE for p in slots]


def body_contacts(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x428c57 and [ins(a) for a in (
            0x428c49,0x428c4c,0x428c4e,0x428c50,0x428c52,0x428c56,site)]==[
        ('mov','ecx, dword ptr [ebp + 0x18]'),('test','ecx, ecx'),('je','0x828c5f'),
        ('mov','edx, dword ptr [ecx]'),('lea','eax, [esp + 0x60]'),('push','eax'),
        ('call','dword ptr [edx + 4]')],'bad expanded contact dispatch')
    require(ins(0x3a28f8)==('mov','dword ptr [eax], 0xa483c4') and
            ins(0x3a2970)==('mov','dword ptr [esi], 0xa483c4') and
            ins(0x3a2904)==('mov','dword ptr [eax + 0x1a8], ecx') and
            code(image,0x7a2f73,0x7a2f78)==[('call','0x7a2950')] and
            code(image,0x7a25d0,0x7a25de)==[
                ('mov','eax, dword ptr [esi + 0x1a4]'),('mov','ecx, dword ptr [eax + edi*4]'),
                ('call','0x78dfc0')],'bad body list lifetime')
    table=0x6483c4
    slots=(0x7a2f70,0x7a2ba0,0x7a25c0)
    require(inside(RDATA,table,16) and word(image.data,table+12)==0xaaaaaaab and
            all(inside(TEXT,p-BASE) and word(image.data,table+i*4)==p for i,p in enumerate(slots)),
            'bad body contact methods')
    return sorted(p-BASE for p in slots)


def world_timer(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3bfd11 and [ins(a) for a in (
            0x3bfd06,0x3bfd09,0x3bfd0b,0x3bfd0f,0x3bfd10,site)]==[
        ('mov','ecx, dword ptr [esi + 0x5c]'),('mov','edx, dword ptr [ecx]'),
        ('lea','eax, [esp + 0x24]'),('push','eax'),('push','esi'),('call','dword ptr [edx + 0xc]')],
        'bad world timer dispatch')
    require(ins(0x3c7068)==('mov','dword ptr [eax], 0xa4b8c4') and
            ins(0x3c706e)==('mov','dword ptr [eax + 8], 0x42040000') and
            ins(0x3c7075)==('mov','dword ptr [eax + 0xc], 0x427c0000') and
            code(image,0x7c7245,0x7c7248)==[('fcomp','dword ptr [ebp + 0xc]')],
            'bad world timer thresholds')
    table=0x64b8c4
    slots=(0x7c8cd0,0x465800,0x7c7040,0x7c71e0)
    require(inside(RDATA,table,16) and image.data.startswith(b'StCheckDeact\0',table+16)
            and all(inside(TEXT,p-BASE) and word(image.data,table+i*4)==p for i,p in enumerate(slots)),
            'bad world timer methods')
    return sorted(p-BASE for p in slots)


def triangle_ray(image,row,ins):
    require(int(row['sourceRva'],16)==0x4064d4 and
            [ins(r) for r in (0x395daa,0x4064b9,0x4064ca,0x4064ce,0x4064d3,0x4064d4,0x4064d7)]==[
        ('mov','dword ptr [edx], 0xa45504'),('mov','edx, dword ptr [ecx]'),('push','eax'),
        ('push','eax'),('push','eax'),('call','dword ptr [edx + 0x14]'),('cmp','byte ptr [eax], 0')]
        and [word(image.data,p) for p in (0x645518,0x64551c,0x660f94)]==[0x8071c0,0x8064b0,0],
        'bad triangle ray dispatch')
    require(code(image,0x8071c9,0x8071d6)==[
        ('mov','edx, dword ptr [ebp + 0xc]'),('movaps','xmm0, xmmword ptr [edx]'),
        ('movaps','xmm1, xmmword ptr [edx + 0x10]'),('subps','xmm1, xmm0')] and
        code(image,0x807240,0x80724a)==[('movaps','xmm0, xmmword ptr [ecx + 0x40]'),
        ('mulps','xmm2, xmm1'),('mulps','xmm0, xmm2')] and
        code(image,0x80726c,0x807279)==[('fcomp','dword ptr [0xa60f94]'),('fnstsw','ax'),
        ('test','ah, 5'),('jnp','0x807286')] and
        code(image,0x807290,0x807295)==[('call','0x8066c0')] and
        code(image,0x8072a4,0x8072a7)==[('ret','0xc')],'bad triangle ray normal test')
    return [0x4071c0]


def simplex_pairs(image,row,ins):
    require(int(row['sourceRva'],16)==0x42f617 and
            [ins(p) for p in (0x42f5da,0x42f5e3,0x42f5e9,0x42f5ec,0x42f5ef,0x42f5f1,0x42f5f4,
                              0x42f5f7,0x42f5fb,0x42f605,0x42f60b,0x42f610,0x42f617,0x42f9ca,0x42f9cf)]==[
        ('mov','ecx, dword ptr [edi]'),('mov','eax, dword ptr [esi]'),('lea','edx, [eax + ecx]'),
        ('shl','eax, 3'),('or','eax, ecx'),('sub','eax, 9'),('cmp','eax, 0x18'),
        ('mov','dword ptr [esp + 0x14], edx'),('mov','dword ptr [esi + 0x170], 0'),
        ('ja','0x82f9ca'),('jmp','0x82f610'),('movzx','eax, byte ptr [eax + 0x83032c]'),
        ('jmp','dword ptr [eax*4 + 0x830300]'),('mov','eax, 1'),
        ('movaps','xmm0, xmmword ptr [esi + 0x120]')],'bad simplex selector')
    targets=[word(image.data,0x430300+4*i)-BASE for i in range(11)]
    require(targets==[0x42fe80,0x42fc90,0x42f761,0x42f71c,0x42fda1,0x42f66f,0x42f61e,
                      0x42f8c5,0x42f63d,0x42f894,0x42f9ca] and
            image.data[0x43032c:0x430345]==bytes([0,1,2,3]+[10]*4+[4,5,6]+[10]*5+[7,8]+[10]*6+[9]),
            'bad simplex tables')
    return targets[:-1]


def probe_origins(image,row,ins):
    require(int(row['sourceRva'],16)==0x270f55 and
            [ins(p) for p in (0x270f33,0x270f35,0x270f38,0x270f3b,0x270f3d,0x270f40,
                              0x270f43,0x270f47,0x270f4b,0x270f4f,0x270f55,
                              0x271144,0x27114e,0x271154,0x271157,0x271277,0x271278,0x27127b)]==[
        ('xor','edi, edi'),('cmp','edi, 5'),('mov','edx, dword ptr [ebp + 0xc]'),
        ('mov','eax, dword ptr [edx]'),('mov','ecx, dword ptr [edx + 4]'),
        ('mov','edx, dword ptr [edx + 8]'),('mov','dword ptr [esp + 0x1c], eax'),
        ('mov','dword ptr [esp + 0x20], ecx'),('mov','dword ptr [esp + 0x24], edx'),
        ('ja','0x671144'),('jmp','dword ptr [edi*4 + 0x6715f4]'),
        ('fld','dword ptr [esp + 0x1c]'),('fmul','dword ptr [0x9f4c34]'),
        ('lea','eax, [edi + edi*2]'),('shl','eax, 4'),('inc','edi'),('cmp','edi, 6'),
        ('jl','0x670f35')],'bad origin selector')
    targets=[word(image.data,0x2715f4+4*i)-BASE for i in range(6)]
    require(targets==[0x270f5c,0x270f6d,0x270f84,0x270ff3,0x271062,0x2710ce] and
            word(image.data,0x5eb534)==0x3f000000,'bad origin table')
    return targets


def controller_bounds(image,row,ins):
    require(int(row['sourceRva'],16)==0x353564 and
            ins(0x3a657e)==('mov','dword ptr [esi], 0xa4850c') and
            word(image.data,0x648518)==0x7a6400 and
            [ins(p) for p in (0x353541,0x353545,0x353547,0x35354a,0x35354c,0x35354d,
                              0x353550,0x353553,0x353556,0x353557,0x35355d,0x353560,
                              0x353563,0x353564,0x353567,0x353568)]==[
        ('mov','esi, dword ptr [esp + 8]'),('mov','eax, ecx'),('mov','ecx, dword ptr [eax + 0x14]'),
        ('mov','edx, dword ptr [ecx]'),('push','esi'),('mov','esi, dword ptr [eax + 8]'),
        ('mov','esi, dword ptr [esi + 0x74]'),('fld','dword ptr [esi + 8]'),('push','ecx'),
        ('fmul','dword ptr [0x9eb534]'),('add','eax, 0x70'),('fstp','dword ptr [esp]'),
        ('push','eax'),('call','dword ptr [edx + 0xc]'),('pop','esi'),('ret','4')] and
            word(image.data,0x5eb534)==0x3f000000,'bad controller bounds call')
    require(code(image,0x7a6409,0x7a6448)==[
        ('movaps','xmm2, xmmword ptr [ecx + 0x10]'),('movaps','xmm0, xmmword ptr [ecx + 0x20]'),
        ('mov','eax, dword ptr [ebp + 8]'),('movaps','xmm1, xmmword ptr [eax + 0x30]'),
        ('mov','ecx, dword ptr [ebp + 0xc]'),('mov','eax, dword ptr [ebp + 0x10]'),
        ('addps','xmm0, xmm1'),('mov','dword ptr [esp + 0xc], ecx'),
        ('movss','xmm1, dword ptr [esp + 0xc]'),('shufps','xmm1, xmm1, 0'),
        ('addps','xmm1, xmm2'),('movaps','xmm2, xmm0'),('subps','xmm2, xmm1'),
        ('addps','xmm0, xmm1'),('movaps','xmmword ptr [eax], xmm2'),
        ('movaps','xmmword ptr [eax + 0x10], xmm0'),('mov','esp, ebp'),
        ('pop','ebp'),('ret','0xc')],'bad controller bounds')
    return [0x3a6400]


def triangle_support(image,row,ins):
    require(int(row['sourceRva'],16)==0x42ff34 and
            [ins(p) for p in (0x395daa,0x42ff21,0x42ff2e,0x42ff2f,0x42ff34,0x42ff37)]==[
        ('mov','dword ptr [edx], 0xa45504'),('lea','edx, [esp + 0x74]'),('push','edx'),
        ('movaps','xmmword ptr [esp + 0x78], xmm0'),('call','dword ptr [eax + 0x24]'),
        ('mov','ecx, dword ptr [edi]')] and
            [word(image.data,0x645528+i*4) for i in range(2)]==[0x806b00,0x8065a0],
            'bad triangle support dispatch')
    require(code(image,0x806b09,0x806b1b)==[
        ('movaps','xmm3, xmmword ptr [ecx + 0x30]'),('movaps','xmm2, xmmword ptr [ecx + 0x10]'),
        ('movaps','xmm5, xmmword ptr [ecx + 0x20]'),('mov','eax, dword ptr [ebp + 8]'),
        ('movaps','xmm1, xmmword ptr [eax]')] and
            code(image,0x806b61,0x806bb8)==[
        ('addps','xmm0, xmm5'),('addps','xmm0, xmm2'),('movaps','xmmword ptr [esp], xmm0'),
        ('fld','dword ptr [esp + 8]'),('fcomp','dword ptr [esp + 4]'),('fnstsw','ax'),
        ('test','ah, 0x41'),('jne','0x806b85'),('fld','dword ptr [esp + 8]'),
        ('mov','edx, 0x20'),('jmp','0x806b8e'),('fld','dword ptr [esp + 4]'),
        ('mov','edx, 0x10'),('fld','dword ptr [esp]'),('fcomp','st(1)'),('fnstsw','ax'),
        ('fstp','st(0)'),('test','ah, 0x41'),('jne','0x806b9e'),('xor','edx, edx'),
        ('movaps','xmm0, xmmword ptr [edx + ecx + 0x10]'),('mov','eax, dword ptr [ebp + 0xc]'),
        ('or','edx, 0x3f000000'),('movaps','xmmword ptr [eax], xmm0'),
        ('mov','dword ptr [eax + 0xc], edx'),('mov','esp, ebp'),('pop','ebp'),('ret','8')],
        'bad triangle support selection')
    return [0x406b00]


def box_ray(image,row,ins):
    require(int(row['sourceRva'],16)==0x4064d4 and
            ins(0x39f3d9)==('mov','dword ptr [ecx], 0xa45f80') and
            ins(0x4064d4)==('call','dword ptr [edx + 0x14]') and
            ins(0x4064d7)==('cmp','byte ptr [eax], 0') and
            word(image.data,0x645f94)==0x79f590 and word(image.data,0x645f98)==0x8064b0,
            'bad box ray dispatch')
    require(code(image,0x79f5de,0x79f600)==[
        ('mov','edx, dword ptr [ecx + 0xc]'),('movaps','xmm0, xmmword ptr [ecx + 0x10]'),
        ('movaps','xmm2, xmmword ptr [0xa3cf00]'),('mov','esi, dword ptr [ebp + 0xc]'),
        ('mov','dword ptr [esp + 0x1c], edx'),('movss','xmm1, dword ptr [esp + 0x1c]'),
        ('shufps','xmm1, xmm1, 0'),('addps','xmm0, xmm1')] and
            code(image,0x79f643,0x79f65b)==[
        ('jne','0x79f7dc'),('test','ebx, edx'),('jne','0x79f7dc'),('mov','edx, ebx'),
        ('or','edx, ecx'),('je','0x79f7dc')] and
            code(image,0x79f747,0x79f75b)==[
        ('mov','dword ptr [eax + 0x14], ecx'),('mov','ecx, dword ptr fs:[0x2c]'),
        ('movaps','xmmword ptr [eax], xmm0'),('mov','dword ptr [eax + 0x10], 0xffffffff')] and
            code(image,0x79f793,0x79f796)==[('mov','byte ptr [eax], 1')] and
            code(image,0x79f81c,0x79f81f)==[('mov','byte ptr [eax], 0')] and
            all(code(image,p,p+3)==[('ret','0xc')] for p in (0x79f79c,0x79f823)),
            'bad inflated box ray test')
    return [0x39f590]


def contact_directions(image,row,ins):
    require(int(row['sourceRva'],16)==0x31e4d1 and
            [ins(p) for p in (0x31e4be,0x31e4c1,0x31e4c4,0x31e4ca,0x31e4d1,0x31e379)]==[
        ('add','eax, -0xc'),('cmp','eax, 8'),('ja','0x71e379'),
        ('movzx','ecx, byte ptr [eax + 0x71e8a0]'),('jmp','dword ptr [ecx*4 + 0x71e890]'),
        ('fld','dword ptr [esp + 0x2c]')],'bad contact direction selector')
    targets=[word(image.data,0x31e890+4*i)-BASE for i in range(4)]
    require(targets==[0x31e4e2,0x31e4d8,0x31e4f3,0x31e379] and
            image.data[0x31e8a0:0x31e8a9]==bytes([0,3,1,3,0,3,3,3,2]) and
            code(image,0x71e4d8,0x71e4fd)==[
        ('test','byte ptr [ebx + 6], 1'),('je','0x71e379'),
        ('movaps','xmm0, xmmword ptr [esp + 0xe0]'),('movaps','xmmword ptr [edi + 0x10], xmm0'),
        ('jmp','0x71e379'),('mov','dword ptr [edi + 8], 0'),('movaps','xmm1, xmmword ptr [edi]')]
            and code(image,0x71e521,0x71e525)==[('rsqrtss','xmm2, xmm0')]
            and code(image,0x71e573,0x71e57e)==[
        ('mulps','xmm2, xmm1'),('movaps','xmmword ptr [edi], xmm2'),('jmp','0x71e77a')],
            'bad contact direction paths')
    return sorted(targets[:3])


def simplex_size(image,row,ins):
    require(int(row['sourceRva'],16)==0x445392 and
            [ins(p) for p in (0x44537b,0x44537d,0x445380,0x445382,0x445383,0x445386,0x445389,
                              0x44538f,0x445392,0x4458b6,0x4458bb,0x4458c1,0x4458ca)]==[
        ('mov','esi, ecx'),('mov','eax, dword ptr [esi + 0x6c]'),('mov','eax, dword ptr [eax]'),
        ('push','edi'),('or','edi, 0xffffffff'),('cmp','eax, 4'),('ja','0x8458b6'),
        ('mov','ebx, dword ptr [ebp + 8]'),('jmp','dword ptr [eax*4 + 0x8458d0]'),
        ('mov','edx, dword ptr [ebp + 0xc]'),('mov','dword ptr [edx], 3'),
        ('mov','eax, 1'),('ret','8')],'bad simplex size dispatch')
    targets=[word(image.data,0x4458d0+4*i)-BASE for i in range(5)]
    require(targets==[0x44556e,0x44552c,0x4454e2,0x445457,0x445399] and
            code(image,0x845399,0x8453a7)==[
        ('mov','eax, dword ptr [esi + 0x68]'),('movaps','xmm1, xmmword ptr [eax + 0x10]'),
        ('movaps','xmm0, xmmword ptr [eax]'),('movaps','xmm2, xmmword ptr [eax + 0x20]')] and
            code(image,0x845435,0x845457)==[
        ('fld','dword ptr [esp + 0x18]'),('fmul','dword ptr [esi + 0x50]'),('fcompp',''),
        ('fnstsw','ax'),('test','ah, 1'),('jne','0x8458a2'),('cmp','edi, 3'),
        ('jge','0x84588b'),('mov','eax, dword ptr [esi + 0x6c]'),('dec','dword ptr [eax]')],
        'bad simplex size table or plane test')
    return sorted(targets)


def restored_constraints(image,row,ins):
    """The Continue path requests the same four-word layout as a new game."""
    import hashlib
    require(int(row['sourceRva'],16)==0x410c57 and
            [ins(p) for p in (0x410c49,0x410c4c,0x410c50,0x410c51,0x410c57)]==[
                ('mov','edx, dword ptr [ebp]'),('lea','eax, [esp + 0x20]'),('push','eax'),
                ('mov','ecx, ebp'),('call','dword ptr [edx + 0x20]')],'bad restored constraint query')
    methods=set()
    digest=hashlib.sha256()
    for source,table,n in ((0x390bb6,0xa44a68,8),(0x40259d,0xa4ed10,34),
            (0x404f48,0xa4ee48,45),(0x405a0b,0xa4eec4,34),(0x4125fa,0xa5011c,34),
            (0x415112,0xa53ab0,34),(0x41da38,0xa53f7c,91)):
        reg='esi' if table==0xa5011c else 'eax'
        require(ins(source)==('mov',f'dword ptr [{reg}], {table:#x}'),'bad restored constraint store')
        t=table-BASE
        slots=[word(image.data,t+4*i) for i in range(9)]
        require(slots[1]==0x465800 and slots[6]==0x7d78b0 and
                all(inside(TEXT,x-BASE) and x%16==0 for x in slots),'bad constraint family')
        pc=slots[8]
        ops=code(image,pc,pc+n)
        if n==8:
            require(ops==[('mov','ecx, dword ptr [ecx + 0xc]'),('mov','eax, dword ptr [ecx]'),
                          ('jmp','dword ptr [eax + 0x20]')],'bad forwarded constraint query')
        else:
            require(ops[0]==('mov','eax, dword ptr [esp + 4]') and ops[-1]==('ret','4') and
                    all(any(m=='mov' and arg.startswith('dword ptr [eax'+offset+'],') for m,arg in ops)
                        for offset in ('',' + 4',' + 8',' + 0xc')),'bad four-word layout')
        methods.update(x-BASE for x in slots)
        digest.update(image.data[t:t+36])
        digest.update(image.data[pc-BASE:pc-BASE+n])
    require(digest.hexdigest()=='c033ba1f059d55facab346e9239d94c50a12524a282cb218a295332a31bcbabf',
            'changed restored constraints')
    return sorted(methods)


def simulation_scratch(image,row,ins):
    import hashlib
    require(int(row['sourceRva'],16)==0x3bf3af and
            [ins(p) for p in (0x3bf3a8,0x3bf3aa,0x3bf3af,0x3bf3b2)]==[
                ('mov','eax, dword ptr [ecx]'),('push','edi'),
                ('call','dword ptr [eax + 0xc]'),('cmp','eax, 1')],'bad simulation scratch request')
    require(ins(0x418748)==('mov','dword ptr [eax], 0xa53d44') and
            ins(0x41874e)==('mov','dword ptr [eax + 8], 0x20000') and
            [word(image.data,0x653d44+4*i) for i in range(7)]==[
                0x7c8cd0,0x465800,0x463110,0x818760,0x818730,0x63a1d0,0x8187d0],
            'bad simulation scratch table')
    require(hashlib.sha256(image.data[0x418740:0x4187fe]).hexdigest()==
            '62eae20b3dabafc659dc1dc68c3e30e741c1e06b412b39e27a9244f704eef086',
            'changed simulation scratch methods')
    return [0x418760,0x4187d0]


def ray_visitor(image,row,ins):
    """The stack visitor receives a broad-phase handle and a ray index."""
    import hashlib
    require(int(row['sourceRva'],16)==0x3caeae and
            [ins(p) for p in (0x34c6f4,0x34c6f8,0x34c700,0x3caea4,0x3caea8,
                              0x3caeaa,0x3caeac,0x3caead,0x3caeae,0x3caeb1)]==[
                ('lea','ecx, [esp + 0x14]'),('mov','dword ptr [esp + 0x14], 0xa402b8'),
                ('call','0x7c29f0'),('mov','ecx, dword ptr [esp + 0x14]'),
                ('mov','edx, dword ptr [edx]'),('mov','eax, dword ptr [ecx]'),
                ('push','edi'),('push','edx'),('call','dword ptr [eax + 4]'),
                ('fld','dword ptr [ebx + edi*4]')] and
            [word(image.data,t) for t in (0x6402b8,0x6402bc)]==[0x66d960,0x7c2b00],
            'changed ray visitor dispatch')
    require(hashlib.sha256(image.data[0x3c2b00:0x3c2cb7]).hexdigest()==
            '28a32dc24c754612741036b42f84965c46ad553bf47bf6e45f2290c222cbae98' and
            code(image,0x7c2c44,0x7c2c4a)==[('call','dword ptr [eax + 0x14]'),('cmp','byte ptr [eax], 0')] and
            all(code(image,p,p+3)==[('ret','8')] for p in (0x7c2c96,0x7c2ca5,0x7c2cb4)),
            'changed ray visitor')
    # Independently check two still-missing shape slot 5 methods. One
    # transforms and delegates to its child, the other returns a miss.
    require(ins(0x3b6196)==('mov','dword ptr [esi], 0xa4b138') and
            ins(0x3f3e1d)==('mov','dword ptr [esp + 0x20], 0xa4dc78') and
            [word(image.data,t+20) for t in (0x64b138,0x64dc78)]==[0x7b63a0,0x7f3ad0] and
            hashlib.sha256(image.data[0x3b63a0:0x3b657f]).hexdigest()==
            '0d02211eaae57c4c1bfe49b254e6cb0cb35d25018672005da482fba3522863f7' and
            code(image,0x7b64e4,0x7b64e7)==[('call','dword ptr [edx + 0x14]')] and
            code(image,0x7f3ad0,0x7f3ada)==[('mov','eax, dword ptr [esp + 4]'),
                ('mov','byte ptr [eax], 0'),('ret','0xc')],'changed shape ray methods')
    return [0x3c2b00,0x3b63a0,0x3f3ad0]


def force_controller(image,row,ins):
    import hashlib
    require(int(row['sourceRva'],16)==0x755c9 and
            [ins(r) for r in (0x755c4,0x755c6,0x755c7,0x755c9,0x755cc,0x755d1)]==[
                ('mov','edx, dword ptr [esi]'),('push','ebx'),('mov','ecx, esi'),
                ('call','dword ptr [edx + 0x54]'),('mov','esi, dword ptr [esi + 0x34]'),
                ('jne','0x4755c4')],'bad force update loop')
    table=0x641a58
    require(all(ins(p)==('mov','dword ptr [ebx], 0xa41a58') and
                ins(p-5)==('call','0x7250b0') for p in (0x36c4ad,0x36c606)) and
            [word(image.data,table+i*4) for i in (0,1,21,25)]==
            [0x76c370,0x76c360,0x76c770,0x724ce0],'bad force controller table')
    verify_ni_type(image,'bhkForceController',ins,0x5cda10,0x36c360)
    require(hashlib.sha256(image.data[0x36c370:0x36c3a5]).hexdigest()==
            '8eeebe3cff6c14bbbd986ec165a6ba7cb0835d8da22fc458510692d9b79429bd' and
            code(image,0x76c3a0,0x76c3a5)==[('jmp','0x725190')] and
            hashlib.sha256(image.data[0x36c770:0x36c7e9]).hexdigest()==
            '1c6ea573db7b67f79a5809b986623fcc054d52f8c1261ecfa3ca8887429604d4' and
            code(image,0x76c7c3,0x76c7c6)==[('call','dword ptr [edx + 0x64]')] and
            code(image,0x76c7e5,0x76c7e9)==[('pop','esi'),('ret','4')],
            'changed force controller methods')
    return [0x36c370,0x36c360,0x36c770]


def mesh_sections(image,row,ins):
    """Mesh sections use a 12-bit section and a 20-bit local triangle key."""
    from hashlib import sha256
    require(int(row['sourceRva'],16)==0x351247 and
            [ins(i) for i in (0x351239,0x35123b,0x35123f,0x351240,0x351242,0x351247,0x407e91)]==[
                ('mov','eax, dword ptr [ecx]'),('lea','edx, [esp + 0x20]'),('push','edx'),
                ('push','0'),('push','0xad12e0'),('call','dword ptr [eax + 0xc]'),
                ('mov','dword ptr [ebx], 0xa4f0dc')],'wrong mesh bounds receiver')
    slots=[word(image.data,0x64f0dc+4*i) for i in range(13)]
    require(slots==[0x807f60,0x8073a0,0x807960,0x807c90,0x8076d0,0x8073e0,0x8077e0,
                    0x807370,0x818730,0x807970,0x807a00,0x807c70,0x40490fdb],'wrong mesh table')
    require(code(image,0x8079c4,0x8079cb)==[('push','eax'),('push','esi'),('mov','ecx, edi'),
                ('call','dword ptr [edx + 0x28]')] and
            code(image,0x807c70,0x807c81)==[('mov','eax, dword ptr [esp + 4]'),
                ('mov','ecx, dword ptr [ecx + 0x28]'),('shr','eax, 0x14'),
                ('mov','eax, dword ptr [ecx + eax*8 + 4]'),('ret','4')] and
            code(image,0x807d74,0x807d79)==[('call','0x718d20')] and
            code(image,0x807de2,0x807de5)==[('ret','0xc')] and
            sha256(image.data[0x407970:0x407de5]).hexdigest()==
            'e643d84f44ed42ac14c2bdd9d49889daa6ce34b68616add069e4893c0b1c2ef8',
            'changed mesh section traversal')
    return sorted(slots[i]-BASE for i in (3,9,10,11))


def compound_support(image,row,ins):
    """Temporary collection used by the cavern load, plus triangle sphere delegates."""
    from hashlib import sha256
    require(int(row['sourceRva'],16)==0x431d19 and
            [ins(p) for p in (0x3f3e1d,0x431d10,0x431d16,0x431d17,0x431d19,0x431d4e)]==[
                ('mov','dword ptr [esp + 0x20], 0xa4dc78'),('mov','edx, dword ptr [ebx]'),
                ('push','eax'),('mov','ecx, ebx'),('call','dword ptr [edx + 0x2c]'),
                ('call','dword ptr [eax + 0x24]')],'invalid compound support calls')
    slots=[word(image.data,0x64dc78+4*i) for i in range(7,12)]
    require(slots==[0x7f3b60,0x7f3900,0x7f3d20,0x7f3ae0,0x7f38f0] and
            code(image,0x7f38f0,0x7f38fa)==[('mov','eax, dword ptr [ecx + 0x10]'),
            ('mov','ecx, dword ptr [eax]'),('mov','edx, dword ptr [ecx]'),
            ('jmp','dword ptr [edx + 0x2c]')],'invalid first child forwarding')
    digest=sha256()
    for a,b in [(0x3f38f0,0x3f3951),(0x3f3ae0,0x3f3b53),(0x3f3b60,0x3f3bab),(0x3f3d20,0x3f3dd5)]:
        digest.update(image.data[a:b])
    require(digest.hexdigest()=='e58919fbfa570b18d91283dc60b0cc819f45782bc42dd45266947e5b3faa2e6f',
            'changed compound methods')
    require(ins(0x407ae8)==('mov','dword ptr [ebx], 0xa45504') and
            [word(image.data,0x645504+4*i) for i in (7,8)]==[0x806540,0x806680] and
            code(image,0x806540,0x806551)==[('mov','eax, dword ptr [esp + 4]'),
            ('mov','dword ptr [eax], 3'),('mov','byte ptr [eax + 4], 1'),('ret','4')] and
            [op for op in code(image,0x806680,0x8066b7) if op[0]=='movaps' and op[1].startswith('xmm0,')]==[
                ('movaps',f'xmm0, xmmword ptr [ecx + {off:#x}]') for off in (16,32,48)],
            'invalid triangle sphere delegate')
    return sorted([s-BASE for s in slots]+[0x406540,0x406680])


def trap_contacts(image,row,ins):
    # Contact records at +1bc have a parallel event vector (+1b0). Both
    # branches pass the record address followed by the event kind to cdecl.
    require(int(row['sourceRva'],16)==0x3a27e4 and
            ins(0x12c5f0)==('mov','dword ptr [0xb4889c], 0x52c570') and
            ins(0x12c5fa)==('ret','') and ins(0x3a2782)==ins(0x3a279d)==('mov','ecx, dword ptr [0xb4889c]') and
            [ins(a) for a in (0x3a278b,0x3a27af,0x3a27b2,0x3a27b7,0x3a27bc,0x3a27c9,0x3a27cf,0x3a27d0,
                              0x3a27d2,0x3a27d5,0x3a27da,0x3a27db,0x3a27e1,0x3a27e3,0x3a27e4,0x3a27e6,0x3a27f0)]==[
                ('je','0x7a27f7'),('and','eax, 0x3f'),('cmp','eax, 0xe'),('cmp','eax, 0x10'),
                ('mov','eax, dword ptr [esi + 0x1b0]'),('mov','edx, dword ptr [esi + 0x1bc]'),
                ('push','eax'),('add','edx, ebx'),('push','edx'),('cmp','eax, 1'),('push','eax'),
                ('mov','eax, dword ptr [esi + 0x1bc]'),('add','eax, ebx'),('push','eax'),('call','ecx'),
                ('add','esp, 8'),('add','ebx, 0x30')],'bad trap contact dispatch')
    require(code(image,0x52c572,0x52c58e)==[
        ('mov','ebp, dword ptr [esp + 0xc]'),('mov','eax, dword ptr [ebp + 0x28]'),
        ('push','esi'),('push','edi'),('push','eax'),('xor','bl, bl'),('call','0x52b280'),
        ('mov','ecx, dword ptr [ebp + 0x20]'),('push','ecx'),('mov','esi, eax'),('call','0x52b280')] and
        code(image,0x52c5b8,0x52c5ca)==[('mov','eax, dword ptr [esp + 0x18]'),('test','eax, eax'),
        ('jne','0x52c5d4'),('push','0'),('push','edi'),('push','esi'),('push','ebp'),('call','0x52bbc0')] and
        code(image,0x52c5d4,0x52c5de)==[('mov','eax, dword ptr [ebp + 0x28]'),('push','edi'),
        ('push','eax'),('call','0x52c010')] and all(code(image,p,p+1)==[('ret','')]
        for p in (0x52c5d3,0x52c5e4,0x52c5eb)),'bad trap callback')
    return [0x12c570]


def heightfield_collection(image,row,ins):
    """Sewer exit terrain, with two triangles per sampled grid square."""
    from hashlib import sha256
    require(int(row['sourceRva'],16)==0x351247 and
            ins(0x351247)==('call','dword ptr [eax + 0xc]') and
            code(image,0x7d7656,0x7d765c)==[('mov','dword ptr [esi], 0xa4bf84')],
            'wrong exterior heightfield receiver')
    table=[word(image.data,0x64bf84+4*i) for i in range(12)]
    require(table==[0x7d7650,0x8073a0,0x800fa0,0x7d7530,0x8076d0,0x8073e0,
                    0x8077e0,0x807370,0x818730,0x7d7560,0x7d76a0,0x7b5df0],
            'changed heightfield collection table')
    require(code(image,0x7d754d,0x7d7554)==[('call','dword ptr [edx + 0xc]'),('pop','esi'),('ret','0xc')] and
            code(image,0x7d7564,0x7d756e)==[('test','al, 1'),('jne','0x7d756e'),('or','eax, 1'),('ret','4')] and
            [arg for op,arg in code(image,0x7d76a0,0x7d783e) if op=='call']==[
                'dword ptr [eax + 0x24]','dword ptr [edx + 0x24]','dword ptr [eax + 0x24]',
                'dword ptr [edx + 0x24]','dword ptr [edx + 0x28]'] and
            sha256(image.data[0x3d7530:0x3d78a9]).hexdigest()==
            'a61efcc86699c89bfead5a55654abce2c8abf13d3478612c645719a4fee5e77a',
            'changed heightfield traversal')
    # The collection delegates bounds to this concrete field, not to
    # the abstract table whose last two slots are pure virtual.
    field=[word(image.data,0x640af4+4*i) for i in range(11)]
    require(code(image,0x75803e,0x75804a)==[('mov','dword ptr [esi], 0xa40af4'),
                ('mov','ecx, dword ptr [edi + 0x20]'),('mov','dword ptr [esi + 0x60], ecx')] and
            field==[0x795ae0,0x465800,0x8abfc0,0x7d6cb0,0x7d6e40,0x7d4210,0x7d4250,0x758160,
                    0x7d55d0,0x7584a0,0x757e00] and
            code(image,0x7d6cc4,0x7d6cc7)==[('call','dword ptr [eax + 0x24]')] and
            code(image,0x7d423c,0x7d423f)==[('call','dword ptr [edx + 0x18]')] and
            sha256(image.data[0x3d4210:0x3d6e00]).hexdigest()==
            'f42680d6f88b9dfe92dcba72b470d62895ca81071b842842de3d9c346b31adb9',
            'changed terrain heightfield delegate')
    require([arg for op,arg in code(image,0x758160,0x7583ca) if op=='call']==
            ['0x7584a0']*4+['0x960cdf'] and
            code(image,0x7584bd,0x7584cb)==[('mov','ecx, dword ptr [esi + 0x60]'),
                ('lea','eax, [eax + eax*2]'),('pop','esi'),('fld','dword ptr [ecx + eax*4 + 8]'),('ret','8')] and
            sha256(image.data[0x358160:0x3584cb]).hexdigest()==
            '51da981c9a2b0a2bc8e303297e860b89be872cd736a0acd2e3b5d56f4fb14277',
            'changed terrain sample stride')
    require(code(image,0x7d422f,0x7d4237)==[('mov','dword ptr [esp + 0xc], 0xa4bebc')] and
            code(image,0x7d5005,0x7d5007)==[('call','dword ptr [edx]')] and
            word(image.data,0x64bebc)==0x7d6e00 and
            sha256(image.data[0x3d6e00:0x3d6e35]).hexdigest()==
            '2641328c928d4f3a59d31c9ee8f625036ce4069899f6915505cb869d47acb513',
            'changed terrain closest hit collector')
    return sorted([0x3d6e00]+[table[i]-BASE for i in (3,9,10)]+[field[i]-BASE for i in (3,5,6,7,8,9)])


def heightfield_tree(image,row,ins):
    """Check the terrain BV tree and all three paths into its AABB query."""
    from hashlib import sha256
    require(int(row['sourceRva'],16)==0x3fa925 and
            [ins(p) for p in (0x3fa920,0x3fa922,0x3fa923,0x3fa925)]==[
                ('mov','edx, dword ptr [ebx]'),('push','ecx'),('mov','ecx, ebx'),
                ('call','dword ptr [edx + 0x24]')],'changed exterior BV query')
    table=[word(image.data,0x64bf34+4*i) for i in range(10)]
    require(table==[0x7d70d0,0x81e3f0,0x632e30,0x817cd0,0x7d6e40,0x7d6f10,
                    0x7d6f40,0x7d6fe0,0x7d7040,0x7d7100] and
            code(image,0x7d6fcb,0x7d6fd1)==[('mov','dword ptr [eax], 0xa4bf34')] and
            code(image,0x7d702e,0x7d7031)==[('call','dword ptr [eax + 0x24]')] and
            code(image,0x7d7072,0x7d7075)==[('call','dword ptr [edx + 0x24]')] and
            sha256(image.data[0x3d6f10:0x3d7530]).hexdigest()==
            '321d8833ccb0f36dca708af4dd3b1505065f4c127ef184c4458623f37d6b12de',
            'changed sampled terrain BV tree')
    return [q-BASE for q in table[5:]]
