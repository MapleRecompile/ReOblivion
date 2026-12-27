"""Verify the reviewed 1.0.228 renderer entry points before extending the graph."""
from bisect import bisect_right
import re

from tools.analyze import pe
from tools.analyze.pe import BASE, require
from tools.analyze.evidence import TEXT, RDATA, DATA, inside, word, crt_seeds
from tools.analyze.cfg import TABLE, INTERIOR


def original_instructions(image,starts,mapping):
    def ins(r):
        i=bisect_right(starts,r)-1
        require(i>=0,'unseen source site')
        start=starts[i]
        end=int(mapping[pe.hx(start)]['endRva'],16)
        require(start<=r<end,'unseen source site')
        for va,_,op,arg in image.md.disasm_lite(image.data[start:end],BASE+start):
            if va==BASE+r:
                return op,arg
        raise ValueError('not an instruction boundary')
    return ins


def ni_table(image,row,starts,mapping):
    """Bound a reviewed Gamebryo table by its CRT type, destructor and data fences."""
    ins=original_instructions(image,starts,mapping)
    addr=int(row['tableVA'],16)
    t=addr-BASE
    n=row['entries']
    source=int(row['sourceRva'],16)
    init=int(row['crtRva'],16)
    receiver=row.get('receiver','esi')
    camera=row['class']=='NiCamera'
    require(2<=n<=256 and t%4==0 and inside(RDATA,t-4,4*n+8) and
            receiver in ('esi','ebp','ebx') and ins(source)==('mov',f'dword ptr [{receiver}], {addr:#x}') and
            image.data[t-4:t]==(b'_g\0\0' if camera else bytes(4)) and
            not inside(TEXT,word(image.data,t+4*n)-BASE),
            'unbounded Ni table')
    targets=[word(image.data,t+i*4)-BASE for i in range(n)]
    require(all(inside(TEXT,r) and r%16==0 for r in targets),'invalid Ni method')
    if camera:
        require(n==33 and targets[29:31]==[0x307d90,0x307610] and
                ins(0x2fd3a7)==('mov','edx, dword ptr [esi]') and
                ins(0x2fd3a9)==ins(0x2fd3b0)==('mov','ecx, esi') and
                ins(0x2fd3ab)==('call','dword ptr [edx + 0x74]') and
                ins(0x2fd3ae)==('mov','eax, dword ptr [esi]') and
                ins(0x2fd3b2)==('call','dword ptr [eax + 0x78]'),'bad camera dispatch')
    slot=row.get('typeSlot',1)
    if slot==4:
        require(n>4 and ins(init)==('push','0xae7098') and
                ins(0x90762)==('call','dword ptr [edx + 0x10]') and
                ins(0x90770)==('cmp','eax, 0xae7098'),'bad onscreen buffer type test')
    else:
        require(slot==1,'unsupported NiRTTI slot')
    verify_ni_type(image,row['class'],ins,init,targets[slot])
    if row['class']=='bhkWorld':
        require(n==39 and ins(init)==('push','0xb48d80') and
                ins(0x2f4a5a)==('mov','edx, dword ptr [edi]') and
                ins(0x2f4a5c)==('push','esi') and ins(0x2f4a5d)==('mov','ecx, edi') and
                ins(0x2f4a5f)==('call','dword ptr [edx + 0x4c]') and
                targets[19]==0x2f49a0,'bad bhkWorld binding')
    verify_destructor(image,targets[0],addr,aligned=row['class']=='bhkWorld')
    return targets


def verify_ni_type(image,name_text,ins,init,getter):
    def decode(r,length):
        require(inside(TEXT,r,length),'Ni code outside text')
        return [(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[r:r+length],BASE+r)]
    # The type accessor returns this class's NiRTTI. Its address must match the receiver
    # of the static initializer, independently rooted by the PE's CRT loop.
    require(any(r==init and k=='crt-cpp' for r,k,_ in crt_seeds(image)),'missing NiRTTI initializer')
    name=word(image.data,init+6)
    desc=word(image.data,init+11)
    label=name_text.encode('ascii')+b'\0'
    require(inside(RDATA,name-BASE,len(label)) and image.data[name-BASE:name-BASE+len(label)]==label and
            inside((DATA[1],0x755d28),desc-BASE,8) and
            ins(init+5)==('push',hex(name)) and ins(init+10)==('mov',f'ecx, {desc:#x}') and
            ins(init+15)==('call','0x708b40') and
            decode(getter,6)==[('mov',f'eax, {desc:#x}'),('ret','')],'mismatched NiRTTI')
    return desc


def shader_tables(image,row,starts,mapping):
    # Two tables are contiguous. Independently root both class descriptors,
    # then check that the derived registration names the base as its parent.
    ins=original_instructions(image,starts,mapping)
    addr=int(row['tableVA'],16)
    base=int(row['baseVA'],16)
    require(addr%4==0 and inside(RDATA,addr-BASE-4,276) and word(image.data,addr-BASE-4)==0 and
            base==addr+34*4 and ins(0x2d1c83)==('call','0x6d1bd0') and
            ins(0x2d1c93)==('mov',f'dword ptr [esi], {addr:#x}') and
            ins(0x2d1bdc)==('mov',f'dword ptr [esi], {base:#x}'),'bad shader constructors')
    methods=[word(image.data,addr-BASE+i*4)-BASE for i in range(67)]
    require(all(inside(TEXT,r) and r%16==0 for r in methods) and methods[9]==0x2d1410 and
            methods[43]==0x2de550,'bad shader targets')
    desc=verify_ni_type(image,'NiD3DShader',ins,0x5c81b0,methods[35])
    verify_ni_type(image,'NiD3DDefaultShader',ins,0x5c7fd0,methods[1])
    require(ins(0x5c7fd0)==('push',hex(desc)) and ins(0x5c7fd5)==('push',hex(base+33*4)),
            'wrong shader inheritance or trailing data')
    verify_destructor(image,methods[34],base)
    r=methods[0]
    code=[(m,x) for _,_,m,x in image.md.disasm_lite(image.data[r:r+50],BASE+r)]
    require(code[:9]==[('push','esi'),('mov','esi, ecx'),('mov','eax, dword ptr [esi + 0x64]'),
            ('push','eax'),('mov',f'dword ptr [esi], {addr:#x}'),('call','0x401ec0'),
            ('add','esp, 4'),('mov','ecx, esi'),('call','0x6df8c0')] and code[-1]==('ret','4'),
            'bad derived shader destructor')
    return methods


def deleting_destructor(image,entry,*,aligned=False):
    def decode(r,length):
        require(inside(TEXT,r,length),'destructor outside text')
        return [(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[r:r+length],BASE+r)]
    if aligned:
        require(decode(0x36c340,26)==[('mov','eax, dword ptr [esp + 4]'),('test','eax, eax'),
                ('je','0x76c359'),('movzx','ecx, byte ptr [eax - 1]'),('sub','eax, ecx'),
                ('push','eax'),('mov','ecx, 0xaae940'),('call','0x401dd0'),('ret','')],
                'bad aligned deallocation')
    # Return the actual destructor called by the scalar deleting wrapper.
    dtor=entry+8+int.from_bytes(image.data[entry+4:entry+8],'little',signed=True)
    require(decode(entry,30)==[('push','esi'),('mov','esi, ecx'),('call',hex(BASE+dtor)),
            ('test','byte ptr [esp + 8], 1'),('je',hex(BASE+entry+24)),('push','esi'),
            ('call','0x76c340' if aligned else '0x401ec0'),('add','esp, 4'),
            ('mov','eax, esi'),('pop','esi'),('ret','4')],
            'bad scalar deleting destructor')
    require(inside(TEXT,dtor,64),'destructor outside text')
    return dtor


def verify_destructor(image,entry,addr,*,aligned=False):
    dtor=deleting_destructor(image,entry,aligned=aligned)
    prologue=[(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[dtor:dtor+64],BASE+dtor)]
    for op,args in prologue:
        if op in ('ret','call','int3') or op.startswith('j'):
            break
        if op=='mov' and re.fullmatch(rf'dword ptr \[e[a-z]{{2}}\], {addr:#x}',args):
            return
    raise ValueError('destructor does not restore table')


def shader_entries(image,m):
    t,n=int(m['tableVA'],16)-BASE,m['entries']
    require(42<=n<=55 and t%4==0 and inside(RDATA,t-4,4*n+8) and
            word(image.data,t-4)==int(m['before'],16) and
            word(image.data,t+4*n)==int(m['after'],16) and
            not inside(TEXT,word(image.data,t+4*n)-BASE),'unbounded shader table')
    entries=[word(image.data,t+4*i)-BASE for i in range(n)]
    require(entries[9]==0x2d1410 and all(inside(TEXT,r) and r%16==0 for r in entries),
            'bad shader entries')
    return entries


def default_effects(image,row,starts,mapping):
    ins=original_instructions(image,starts,mapping)
    require(ins(0x490dba)==('mov','eax, dword ptr [esi]') and
            ins(0x490dbc)==ins(0x490dc6)==('mov','ecx, esi') and
            ins(0x490dbe)==('call','dword ptr [eax + 0xb0]') and
            ins(0x490dc4)==('mov','edx, dword ptr [esi]') and
            ins(0x490dc8)==('call','dword ptr [edx + 0xb4]'),'bad effect dispatch')
    verify_ni_type(image,'NiD3DDefaultShader',ins,0x5c7fd0,0x2d1400)
    seen=set()
    result=[]
    for m in row['members']:
        addr,site=int(m['tableVA'],16),int(m['sourceRva'],16)
        entries=shader_entries(image,m)
        require(addr not in seen and ins(site)==('mov',f'dword ptr [esi], {addr:#x}') and
                entries[1]==0x2d1400 and entries[12:17]==[0x2df030,0x2de580,0x2df060,0x2df170,0x2ddda0]
                and entries[37:41]==[0x4b0930,0x375f20,0x4b0890,0x375f20],'bad inherited shader')
        seen.add(addr)
        if addr==0xa5b360:
            require(entries[44:]==[0x490340,0x4906b0] and
                    image.data[0x65b418:0x65b422]==b'blurParams','bad blur slots')
        verify_destructor(image,entries[0],addr)
        result.extend((r,site) for r in entries)
    require(0xa5b360 in seen,'missing blur table')
    return result


def shader_family(image,row,starts,mapping):
    ins=original_instructions(image,starts,mapping)
    require(ins(0x48f809)==('mov','edx, dword ptr [edi]') and
            ins(0x48f80b)==ins(0x48f815)==('mov','ecx, edi') and
            ins(0x48f80d)==('call','dword ptr [edx + 0xa8]') and
            ins(0x48f813)==('mov','eax, dword ptr [edi]') and
            ins(0x48f817)==('call','dword ptr [eax + 0xac]'),'wrong grass shader dispatch')
    parents={'default':verify_ni_type(image,'NiD3DDefaultShader',ins,0x5c7fd0,0x2d1400),
             'shadow':verify_ni_type(image,'ShadowLightShader',ins,0x5dcdc0,0x470df0)}
    result=[]
    seen=set()
    for m in row['members']:
        name=m['name']
        addr,site,init=[int(m[k],16) for k in ('tableVA','sourceRva','crtRva')]
        require(name not in seen and m['parent'] in parents and
                ins(init)==('push',hex(parents[m['parent']])) and
                ins(site)==('mov',f'dword ptr [esi], {addr:#x}'),'bad shader class')
        seen.add(name)
        entries=shader_entries(image,m)
        if name=='TallGrassShader':
            require(entries[42:]==[0x48c8a0,0x48f870],'bad grass shader slots')
        verify_ni_type(image,name,ins,init,entries[1])
        verify_destructor(image,entries[0],addr)
        result.extend((r,site) for r in entries)
    require('TallGrassShader' in seen,'missing grass shader')
    return result


def target_sizes(image,g):
    # MOV saves width * height between CMP and JA without changing EFLAGS.
    site=0x2c61c9
    code=[(m,x) for _,_,m,x in image.md.disasm_lite(image.data[0x2c61b0:site+7],0x6c61b0)]
    require(site in g.switch_sites and not any(0x2c61ba<t<=site for t in g.direct) and code==[
            ('mov','eax, dword ptr [ebp + 0x58]'),('imul','eax, dword ptr [ebp + 0x54]'),
            ('add','esi, -0x14'),('cmp','esi, 0x60'),('mov','dword ptr [ebp + 0x60], eax'),
            ('ja','0x6c61fb'),('movzx','ecx, byte ptr [esi + 0x6c6250]'),
            ('jmp','dword ptr [ecx*4 + 0x6c6238]')],'bad render target size guard')
    table,end=0x2c6238,0x2c62b1
    targets=[word(image.data,table+4*i)-BASE for i in range(6)]
    groups={20:0,21:1,22:1,23:2,24:2,25:2,26:2,36:3,81:2,113:3,114:1,116:4}
    require(targets==[0x2c61d8,0x2c61dd,0x2c61d0,0x2c61e9,0x2c61f5,0x2c61fb] and
            image.data[table+24:end]==bytes(groups.get(f,5) for f in range(20,117)) and
            not any(g.sizes[table:end]),'bad render target size table')
    g.sizes[table:end]=bytes([TABLE])*(end-table)
    for t in targets:
        g.add(t,'target-size',site)


def geometry_manager(image,row,ins):
    t=int(row['tableVA'],16)-BASE
    source=int(row['sourceRva'],16)
    call=int(row['callRva'],16)
    d=image.data
    def code(r,n):
        require(inside(TEXT,r,n),'geometry method outside text')
        return [(m,a) for _,_,m,a in image.md.disasm_lite(d[r:r+n],BASE+r)]
    require(t%4==0 and inside(RDATA,t,44) and ins(source)==('mov',f'dword ptr [esi], {BASE+t:#x}') and
            ins(source+13)==('mov','dword ptr [esi + 0xc], 0xa38bdc') and
            ins(source+20)==('mov','dword ptr [esi + 0x10], 0x25'),'bad geometry manager')
    methods=[word(d,t+4*i)-BASE for i in range(10)]
    require(all(inside(TEXT,r) and r%16==0 for r in methods) and
            code(word(d,t+40)-BASE,14)==[('test','byte ptr [esp + 4], 1'),('push','esi'),
                ('mov','esi, ecx'),('mov',f'dword ptr [esi], {BASE+t+40:#x}')],'bad geometry table end')
    verify_destructor(image,methods[9],BASE+t)
    require(ins(call-10)==('mov','ecx, dword ptr [esp + 8]') and
            ins(call-6)==('mov','edx, dword ptr [ecx]') and ins(call-4)==('push','0') and
            ins(call-2)==('push','ebp') and ins(call-1)==('push','eax') and
            ins(call)==('call','dword ptr [edx + 8]') and methods[2]==0x2e3270 and
            code(0x2e3368,7)==[('pop','edi'),('pop','esi'),('pop','ebp'),('pop','ebx'),('ret','0xc')],
            'geometry packing dispatch')
    getter=word(d,0x63f03c)-BASE
    require(ins(0x33d7dc)==('mov','dword ptr [esi], 0xa3f038') and
            code(0x2e32f6,16)==[('mov','edx, dword ptr [esi]'),('mov','ecx, esi'),
                ('call','dword ptr [edx + 4]'),('test','eax, eax'),('je','0x6e330f'),
                ('cmp','eax, 0xb49324')] and
            verify_ni_type(image,'NiTriShapeData',ins,0x5cbe50,getter)==0xb49324,'geometry type query')
    return methods+[getter]


def render_pass(image,row,ins):
    table=int(row['tableVA'],16)
    t=table-BASE
    source=int(row['sourceRva'],16)
    call=int(row['callRva'],16)
    def code(a,b):
        return [(m,x) for _,_,m,x in image.md.disasm_lite(image.data[a:b],BASE+a)]
    require(t%4==0 and inside(RDATA,t,20) and
            ins(source)==('mov',f'dword ptr [esi], {table:#x}') and
            ins(source+0x3d)==('mov','dword ptr [esi + 0x58], ebx') and
            ins(source+0x40)==('mov','byte ptr [esi + 0x5c], bl'),'bad pass constructor')
    methods=[word(image.data,t+4*i)-BASE for i in range(4)]
    require(methods==[0x2c4d10,0x2c4490,0x2c4660,0x2c4260] and word(image.data,t+16)==0 and
            code(0x2c4d56,0x2c4d5d)==[('mov','ecx, edi'),('call','0x6c4b10')] and
            code(0x2c4b1a,0x2c4b20)==[ins(source)],'bad pass table or destructor')
    require(ins(call-42)==('mov','edx, dword ptr [esp + 0x1c]') and
            code(call-38,call)==[('mov','ecx, dword ptr [ecx + 0x3c]'),('mov','eax, dword ptr [ecx]'),
                ('push','0'),('push','edx')]+[('mov','edx, dword ptr [esp + 0x20]'),('push','edx')]*6 and
            ins(call)==('call','dword ptr [eax + 8]') and
            code(0x2c4663,0x2c4668)==[('mov','edi, ecx'),('mov','ecx, dword ptr [edi + 0x58]')] and
            code(0x2c4693,0x2c4697)==[('mov','dl, byte ptr [edi + 0x5c]'),('push','edx')] and
            code(0x2c46e2,0x2c46e5)==[('ret','0x20')],'pass dispatch or argument mismatch')
    return methods


def singleton_geometry(image,row,ins):
    """The second geometry packer shares the original three-argument dispatch."""
    source=int(row['sourceRva'],16)
    t=int(row['tableVA'],16)-BASE
    call=int(row['callRva'],16)
    def code(a,b):
        return [(m,x) for _,_,m,x in image.md.disasm_lite(image.data[a:b],BASE+a)]
    require(t%4==0 and inside(RDATA,t,44) and
            ins(source)==('mov',f'dword ptr [esi], {BASE+t:#x}') and
            ins(source-2)==('mov','eax, esi') and
            ins(source+6)==('mov','dword ptr [0xae7240], eax'),'bad singleton construction')
    methods=[word(image.data,t+4*i)-BASE for i in range(10)]
    require(methods==[0x63110,0x2e2c00,0x2e2890,0x2e2c50,0x2e2bd0,0x2e2d00,
                      0x2e2d30,0x2e2dd0,0x2e2710,0x2e2c80] and word(image.data,t+40)==0x6e3600 and
            code(0x2e2c80,0x2e2ca2)==[('push','esi'),('mov','esi, ecx'),ins(source),
                ('cmp','esi, dword ptr [0xae7240]'),('jne','0x6e2c9b'),
                ('mov','dword ptr [0xae7240], 0'),('mov','ecx, esi'),('call','0x6e77d0')],
            'bad singleton table or cleanup')
    require(ins(call-10)==('mov','ecx, dword ptr [esp + 8]') and
            code(call-6,call)==[('mov','edx, dword ptr [ecx]'),('push','0'),('push','ebp'),('push','eax')] and
            ins(call)==('call','dword ptr [edx + 8]') and
            code(0x2e2902,0x2e2909)==[('mov','edx, dword ptr [edi]'),('mov','ecx, edi'),
                ('call','dword ptr [edx + 4]')] and code(0x2e2910,0x2e2917)==[
                ('cmp','eax, 0xb49324'),('je','0x6e2978')] and
            code(0x2e2975,0x2e2981)==[('ret','0xc'),('mov','dword ptr [esi + 0x38], 4'),
                ('jmp','0x6e2937')],'bad singleton geometry dispatch')
    return methods


def texture_resolver(image,row,ins):
    t=int(row['tableVA'],16)-BASE
    source=int(row['sourceRva'],16)
    call=int(row['callRva'],16)
    def code(a,b):
        return [(m,x) for _,_,m,x in image.md.disasm_lite(image.data[a:b],BASE+a)]
    require(t%4==0 and inside(RDATA,t,24) and word(image.data,t+20)==0 and
            ins(source)==('mov',f'dword ptr [esi], {BASE+t:#x}') and
            ins(source+9)==('mov','eax, dword ptr [eax + 0x280]') and
            ins(source+15)==('mov','dword ptr [esi + 8], eax') and
            ins(source+21)==('call','dword ptr [ecx + 4]'),'texture resolver device reference')
    methods=[word(image.data,t+4*i)-BASE for i in range(5)]
    require(methods==[0x2dfaa0,0x2dfa90,0x2dfae0,0x2dfc50,0x2dfd20] and
            code(0x2dfaa3,0x2dfab2)==[('mov','eax, dword ptr [esi + 8]'),ins(source),
                ('mov','ecx, dword ptr [eax]'),('push','eax'),('call','dword ptr [ecx + 8]')],
            'texture resolver destructor')
    require(ins(call-24)==('mov','ecx, dword ptr [ecx + 0x8b8]') and
            code(call-18,call)==[('mov','edx, dword ptr [ecx]'),('lea','edi, [esp + 0x10]'),
                ('push','edi'),('lea','edi, [esp + 0xf]'),('push','edi'),('lea','edi, [esp + 0x12]'),
                ('push','edi'),('push','eax')] and ins(call)==('call','dword ptr [edx + 8]') and
            code(0x2dfaf6,0x2dfaff)==[('mov',f'byte ptr [{reg}], 0') for reg in ('eax','ecx','edx')] and
            code(0x2dfb05,0x2dfb08)==[('ret','0x10')],'texture resolver status outputs')
    return methods


def pp_lighting_property(image,row,ins):
    source=int(row['sourceRva'],16)
    table=int(row['tableVA'],16)
    call=int(row['callRva'],16)
    init=int(row['crtRva'],16)
    t=table-BASE
    require(t%4==0 and inside(RDATA,t-4,181) and word(image.data,t-4)==0 and
            image.data[t+164:t+177]==b'Edge Falloff\0' and
            ins(source-7)==('call','0x880400') and ins(source)==('mov',f'dword ptr [esi], {table:#x}') and
            ins(source+6)==('mov','dword ptr [esi + 0x28c], ebx'),'bad PP lighting table')
    methods=[word(image.data,t+4*i)-BASE for i in range(41)]
    verify_destructor(image,methods[0],table)
    require(all(inside(TEXT,m) and m%16==0 for m in methods) and
            ins(init)==('push','0xb52288') and
            verify_ni_type(image,'BSShaderPPLightingProperty',ins,init,methods[1])==0xb52130 and
            ins(call-5)==('mov','eax, dword ptr [esi]') and ins(call-3)==('push','edi') and
            ins(call-2)==('mov','ecx, esi') and ins(call)==('call','dword ptr [eax + 0x58]') and
            ins(call+3)==('test','al, al') and ins(call+5)==('jne','0x87a93a') and methods[22]==0x47e0e0,
            'bad PP lighting dispatch')
    return methods


def sky_property(image,row,ins):
    source=int(row['sourceRva'],16)
    table=int(row['tableVA'],16)
    call=int(row['callRva'],16)
    init=int(row['crtRva'],16)
    t=table-BASE
    require(t%4==0 and inside(RDATA,t,118) and image.data[t+104:t+118]==b'Blend Texture\0' and
            ins(source)==('mov',f'dword ptr [esi], {table:#x}') and
            all(ins(source+6+6*i)==('mov',f'dword ptr [esi + {0x200+4*i:#x}], ebx') for i in range(4)),
            'bad sky property table')
    methods=[word(image.data,t+4*i)-BASE for i in range(26)]
    verify_destructor(image,methods[0],table)
    require(all(inside(TEXT,m) and m%16==0 for m in methods) and
            ins(init)==('push','0xb52914') and
            verify_ni_type(image,'SkyShaderProperty',ins,init,methods[1])==0xb4f5e0 and
            ins(call-5)==('mov','edx, dword ptr [esi]') and ins(call-3)==('push','edi') and
            ins(call-2)==('mov','ecx, esi') and ins(call)==('call','dword ptr [edx + 0x58]') and
            ins(call+3)==('test','al, al') and methods[22]==0x463cd0 and
            image.data[0x463d53:0x463d58]==b'\xb0\x01\xc2\x04\x00','bad sky property dispatch')
    return methods


def implicit_depth(image,row,ins):
    table=int(row['tableVA'],16)
    source=int(row['sourceRva'],16)
    init=int(row['crtRva'],16)
    t=table-BASE
    require(inside(RDATA,t,64) and t%4==0 and
            ins(source-6)==('mov','dword ptr [esi + 0xc], ebp') and
            ins(source)==('mov',f'dword ptr [esi], {table:#x}') and
            ins(init)==('push','0xae6fa4'),'bad depth constructor')
    getter=word(image.data,t+16)-BASE
    verify_ni_type(image,'NiDX9ImplicitDepthStencilBufferData',ins,init,getter)
    require(ins(0x2c94d3)==('mov','edx, dword ptr [esi]') and
            ins(0x2c94d5)==('mov','ecx, esi') and ins(0x2c94d7)==('call','dword ptr [edx + 0x10]') and
            ins(0x2c94e0)==('cmp','eax, 0xae6fa4') and ins(0x2c94eb)==('mov','eax, dword ptr [eax + 4]') and
            ins(0x2c9500)==('mov','ecx, dword ptr [ebp + 0x280]') and
            ins(0x2c9506)==('mov','edx, dword ptr [eax]') and ins(0x2c9508)==('push','ecx') and
            ins(0x2c9509)==('mov','ecx, eax') and ins(0x2c950b)==('call','dword ptr [edx + 0x38]'),
            'bad depth dispatch')
    bind=word(image.data,t+56)-BASE
    require(bind==0x2d20b0 and [(m,a) for _,_,m,a in image.md.disasm_lite(
            image.data[bind:bind+56],BASE+bind)]==[
            ('push','esi'),('mov','esi, ecx'),('mov','eax, dword ptr [esi + 0xc]'),('test','eax, eax'),
            ('je','0x6d20d4'),('cmp','eax, dword ptr [0xae6f90]'),('je','0x6d20e2'),
            ('mov','ecx, dword ptr [esp + 8]'),('mov','edx, dword ptr [ecx]'),('push','eax'),('push','ecx'),
            ('call','dword ptr [edx + 0x9c]'),('test','eax, eax'),('jge','0x6d20da'),
            ('xor','al, al'),('pop','esi'),('ret','4'),('mov','eax, dword ptr [esi + 0xc]'),
            ('mov','dword ptr [0xae6f90], eax'),('mov','al, 1'),('pop','esi'),('ret','4')],
            'bad depth surface bind')
    return getter,bind


def rendered_texture(image,g,row,original):
    """Tie the dimensions to the NiRenderedTexture buffer, not its neighbor."""
    ins=extended_instructions(image,g,original)
    addr=int(row['tableVA'],16)
    t=addr-BASE
    require(inside(RDATA,t,106) and t%4==0 and
            ins(int(row['sourceRva'],16))==('mov',f'dword ptr [esi], {addr:#x}') and
            ins(0x34bd63)==('mov','dword ptr [esi + 0x180], 0') and
            ins(0x5cc3b5)==('push',hex(addr+22*4)),'bad rendered texture registration')
    verify_ni_type(image,'NiRenderedTexture',ins,0x5cc3b0,word(image.data,t+4)-BASE)
    require(ins(0x2c60c9)==('mov','eax, dword ptr [ebx]') and
            ins(0x2c60cd)==ins(0x2c60d7)==('mov','ecx, ebx') and
            ins(0x2c60cf)==('call','dword ptr [eax + 0x4c]') and
            ins(0x2c60d2)==('mov','dword ptr [ebp + 0x54], eax') and
            ins(0x2c60d5)==('mov','edx, dword ptr [ebx]') and
            ins(0x2c60d9)==('call','dword ptr [edx + 0x50]') and
            ins(0x2c60dc)==('mov','dword ptr [ebp + 0x58], eax'),'bad rendered texture dispatch')
    methods=[]
    for slot,field in [(19,'8'),(20,'0xc')]:
        r=word(image.data,t+4*slot)-BASE
        require(inside(TEXT,r,17) and r%16==0 and
                [(m,x) for _,_,m,x in image.md.disasm_lite(image.data[r:r+17],BASE+r)]==[
                    ('mov','eax, dword ptr [ecx + 0x180]'),('test','eax, eax'),('je',hex(BASE+r+14)),
                    ('mov',f'eax, dword ptr [eax + {field}]'),('ret',''),('xor','eax, eax'),('ret','')],
                'bad render buffer dimension')
        methods.append(r)
    buffer=word(image.data,t+84)-BASE
    require(ins(0x2c632a)==('mov','eax, dword ptr [ebx]') and
            ins(0x2c632c)==('mov','ecx, ebx') and ins(0x2c632e)==('call','dword ptr [eax + 0x54]') and
            ins(0x2c633b)==('mov','dword ptr [esp + 0x18], eax') and
            inside(TEXT,buffer,7) and buffer%16==0 and
            [(m,x) for _,_,m,x in image.md.disasm_lite(image.data[buffer:buffer+7],BASE+buffer)]==
            [('mov','eax, dword ptr [ecx + 0x180]'),('ret','')],'bad render buffer accessor')
    require(ins(0x47ac1a)==('mov','edx, dword ptr [esi]') and ins(0x47ac1c)==('mov','ecx, esi') and
            ins(0x47ac1e)==('call','dword ptr [edx + 4]'),'unverified texture type query')
    # This deleting destructor calls the NiTexture base after dropping the
    # very same +180 buffer. It does not restore the derived vptr.
    targets=[word(image.data,t+4*i)-BASE for i in range(22)]
    require(all(inside(TEXT,r) and r%16==0 for r in targets) and
            targets[0]==0x34bf20 and targets[19:]==methods+[buffer],'bad rendered texture table')
    def decode(a,b):
        return [(m,o) for _,_,m,o in image.md.disasm_lite(image.data[a:b],BASE+a)]
    dtor=decode(targets[0],0x34bf3e)
    require(dtor[:4]==[('push','esi'),('mov','esi, ecx'),('call','0x74bf40'),
            ('test','byte ptr [esp + 8], 1')] and dtor[-1]==('ret','4') and
            decode(0x34bf5e,0x34bf66)==[('mov','esi, dword ptr [edi + 0x180]'),('test','esi, esi')] and
            decode(0x34bf74,0x34bf7e)==[('call','dword ptr [0x9eb07c]'),('test','eax, eax'),
            ('jne','0x74bf8a')] and decode(0x34bf88,0x34bf8a)==[('call','dword ptr [edx]')] and
            decode(0x34bf94,0x34bf99)==[('call','0x6de4e0')],'bad rendered texture destruction')
    return targets


def shader_objects(image,g,row,original):
    """Distinguish the two adjacent objects at the TallGrassShader release."""
    ins=extended_instructions(image,g,original)
    a,b=(int(t,16) for t in row['tables'])
    require(inside(RDATA,a-BASE-4,176) and a%4==0 and b==a+18*4 and
            word(image.data,a-BASE-4)==0 and
            ins(0x2e5bb8)==ins(0x2e5d88)==('call','0x6e7e20') and
            ins(0x2e5bbd)==('mov',f'dword ptr [esi], {a:#x}') and
            ins(0x2e5d9b)==('mov',f'dword ptr [esi], {b:#x}'),'invalid program constructors')
    require(ins(0x48dd0e)==('lea','edx, [edi + 4]') and ins(0x48dd11)==('push','edx') and
            ins(0x48dd12)==('call','dword ptr [0x9eb07c]') and
            ins(0x48dd18)==('test','eax, eax') and ins(0x48dd1a)==('jne','0x88dd28') and
            ins(0x48dd20)==('mov','eax, dword ptr [edi]') and ins(0x48dd22)==('push','1') and
            ins(0x48dd24)==('mov','ecx, edi') and ins(0x48dd26)==('call','dword ptr [eax]'),
            'invalid program release')
    methods=[word(image.data,a-BASE+i*4)-BASE for i in range(43)]
    require(all(r%16==0 and inside(TEXT,r) for r in methods) and
            methods[1:10]==methods[19:28] and methods[10:12]==methods[30:32],
            'bad program slots')
    # The next deleting destructor is a fence, never an extra method.
    for index,addr in ((0,a),(18,b),(42,b+24*4)):
        verify_destructor(image,methods[index],addr)
    return [(r,0x2e5bbd if i<18 else 0x2e5d9b) for i,r in enumerate(methods[:-1])]


def constant_maps(image,g,row,original):
    ins=extended_instructions(image,g,original)
    require(row['entries']==28 and ins(0x474638)==('call','0x8b5ec0') and
            ins(0x47467b)==('mov','ecx, dword ptr [esi]') and
            ins(0x47467d)==('mov','edx, dword ptr [ecx]') and
            ins(0x47468b)==('push','0xa58168') and
            image.data[0x658168:0x65817f]==b'WorldViewProjTranspose\0' and
            ins(0x474690)==('call','dword ptr [edx + 0x1c]') and
            ins(0x4746cf)==('call','dword ptr [edx + 0x18]'),'wrong constant registration')
    tables=[]
    for name,site,init in [('Vertex',0x4b5ecd,0x5dd4f0),('Pixel',0x4b7b3d,0x5dd510)]:
        addr=int(row[name+'VA'],16)
        t=addr-BASE
        require(t%4==0 and inside(RDATA,t-4,132) and
                (word(image.data,t-4),word(image.data,t+112))==(
                    (0xc9800000,0x4040) if name=='Vertex' else (0,0x3344694e)) and
                ins(site-5)==('call','0x8b5e10') and
                ins(site)==('mov',f'dword ptr [esi], {addr:#x}') and
                ins(init)==('push','0xb53d00'),'bad constant map bounds')
        targets=[word(image.data,t+i*4)-BASE for i in range(28)]
        require(all(r%16==0 and inside(TEXT,r) for r in targets),'bad constant method')
        verify_ni_type(image,'NiD3DSCM_'+name,ins,init,targets[1])
        d=targets[0]
        code=[(m,o) for _,_,m,o in image.md.disasm_lite(image.data[d:d+36],BASE+d)]
        require(code[:4]==[('push','esi'),('mov','esi, ecx'),('mov',f'dword ptr [esi], {addr:#x}'),
                ('call','0x934540')] and code[-1]==('ret','4'),'bad constant destructor')
        tables.append((targets,site))
    require(tables[0][0][2:20]==tables[1][0][2:20] and tables[0][0][6:8]==[0x5332c0,0x533450],
            'inconsistent constant registration')
    return [(r,site) for targets,site in tables for r in targets]


def vertex_declaration(image,row,starts,mapping):
    """Bound the declaration builder from the allocator to the D3D9 call."""
    ins=original_instructions(image,starts,mapping)
    addr=int(row['tableVA'],16)
    t=addr-BASE
    require(row['entries']==30 and t%4==0 and inside(RDATA,t-4,133) and
            word(image.data,t-4)==0 and image.data[t+120:t+129]==b'UNKNOWN!\0' and
            ins(int(row['sourceRva'],16))==('mov',f'dword ptr [esi], {addr:#x}') and
            ins(0x2d5e50)==('mov','dword ptr [esi + 0x2c], 0') and
            ins(0x2d5e57)==('mov','dword ptr [esi + 0x30], 0'),'bad declaration vtable')
    require(ins(0x474258)==('mov','ecx, dword ptr [ebp]') and
            ins(0x474268)==('mov','eax, dword ptr [ecx]') and
            ins(0x47426c)==('call','dword ptr [eax + 0x50]') and
            ins(0x47427e)==('call','dword ptr [edx + 0x50]'),'bad declaration dispatch')
    methods=[word(image.data,t+4*i)-BASE for i in range(30)]
    require(all(inside(TEXT,r) and r%16==0 for r in methods) and methods[0]==0x2d5e80 and
            methods[19:21]==[0x2d48f0,0x2d47e0] and methods[29]==0x2d5ed0,
            'wrong declaration method')
    def decode(a,b):
        return [(m,x) for _,_,m,x in image.md.disasm_lite(image.data[a:b],BASE+a)]
    dtor=decode(methods[0],0x2d5ec6)
    require(dtor[2:6]==[('mov','eax, dword ptr [esi + 0x2c]'),('push','eax'),
            ('mov',f'dword ptr [esi], {addr:#x}'),('call','0x401ec0')] and
            dtor[-1]==('ret','4'),'bad declaration destructor')
    require(decode(0x2d6058,0x2d606c)==[('mov','edx, dword ptr [esi + 0x2c]'),
            ('mov','eax, dword ptr [esi + 0x10]'),('mov','ecx, dword ptr [eax]'),
            ('lea','edi, [esi + 0x30]'),('push','edi'),('push','edx'),('push','eax'),
            ('call','dword ptr [ecx + 0x158]')],'wrong declaration device slot')
    return methods


def program_factory(image,row,starts,mapping):
    ins=original_instructions(image,starts,mapping)
    t=int(row['tableVA'],16)
    require(inside(RDATA,t-BASE,36) and t%4==0 and
            ins(int(row['sourceRva'],16))==('mov',f'dword ptr [esi], {t:#x}') and
            ins(0x2ddcb7)==ins(0x2ddcc7)==('push',hex(t+32)) and
            not inside(TEXT,word(image.data,t-BASE+32)-BASE) and
            ins(0x2cf4af)==('push','1') and ins(0x2cf4b1)==('call','dword ptr [eax + 4]') and
            ins(0x2cf4c2)==('push','2') and ins(0x2cf4c4)==('call','dword ptr [edx + 4]'),
            'bad program factory evidence')
    targets=[word(image.data,t-BASE+4*i)-BASE for i in range(8)]
    require(targets[1]==0x2ddb80 and all(inside(TEXT,r) and r%16==0 for r in targets),
            'invalid program factory targets')
    verify_destructor(image,targets[0],t)
    return targets


def pixel_formats(image,g,row,original):
    """After source format dispatch the converter may use its derived table."""
    addr=int(row['tableVA'],16)
    t=addr-BASE
    n=row['entries']
    source=int(row['sourceRva'],16)
    site=int(row['callRva'],16)
    require(addr==0xa3eff0 and n==18 and site==0x2d8b7d and
            original(source)==('mov',f'dword ptr [esi], {addr:#x}') and
            original(0x33d351)==('mov',f'dword ptr [ebp], {addr:#x}') and
            original(0x33d7dc)==original(0x33d81a)==('mov',f'dword ptr [esi], {addr+4*n:#x}'),
            'invalid derived converter bounds')
    a=site-6
    code=image.md.disasm_lite(image.data[a:site+3],BASE+a)
    require([(g.sizes[va-BASE],op,arg) for va,_,op,arg in code]==[
            (2,'mov','edx, dword ptr [esi]'),(1,'push','ebp'),(1,'push','edi'),
            (2,'mov','ecx, esi'),(3,'call','dword ptr [edx + 0xc]')],
            'missing derived converter dispatch')
    targets=[word(image.data,t+4*i)-BASE for i in range(n)]
    require(targets[3]==0x339460 and all(inside(TEXT,r) and r%16==0 for r in targets),
            'bad converter method')
    verify_destructor(image,targets[0],addr)
    verify_destructor(image,word(image.data,t+4*n)-BASE,addr+4*n)
    return targets


def pixel_loops(image,g):
    """Collect only reachable immediate writes to the converter's callback slot."""
    start,join,call=0x33c976,0x33cfeb,0x33d05e
    def read(r):
        size=g.sizes[r]
        require(1<=size<=15,'missing converter instruction')
        code=list(image.md.disasm_lite(image.data[r:r+size],BASE+r))
        require(len(code)==1 and code[0][1]==size,'invalid converter instruction')
        return code[0][2:]
    callbacks=[]
    for r in range(start,join):
        if g.sizes[r]!=8:
            continue
        op,arg=read(r)
        match=re.fullmatch(r'dword ptr \[esp \+ 0x60\], (0x[0-9a-f]+)',arg)
        if op!='mov' or not match:
            continue
        target=int(match[1],16)-BASE
        require(0x33a310<=target<0x33bfe0 and target%16==0 and
                (r+8==join or read(r+8)==('jmp',hex(BASE+join))),'bad pixel callback')
        callbacks.append((target,r))
    require(len(callbacks)==30 and len({t for t,_ in callbacks})==28 and
            (0x33b660,0x33cdc0) in callbacks,'unexpected pixel callbacks')
    # Both thiscall helpers pop two arguments. Eight words remain on the
    # stack, shifting the slot from [esp+60h] to [esp+80h].
    require(read(join)==('mov','eax, dword ptr [esp + 0x5c]') and
            list(image.md.disasm_lite(image.data[0x111b0:0x111b3],0x4111b0))==
            [(0x4111b0,3,'ret','8')],'bad pixel helper cleanup')
    r=0x33d010
    pushed=helpers=0
    while r<call:
        op,arg=read(r)
        if op=='push':
            pushed+=4
        elif op=='call' and arg=='0x411190':
            pushed-=8
            helpers+=1
        else:
            dest=arg.split(',')[0]
            require((op=='mov' and dest=='dword ptr [esp + 0x20]' and pushed==8) or
                    (op in ('mov','lea','sub') and dest in ('eax','ecx','edx')),
                    'unexpected pixel stack adjustment')
        r+=g.sizes[r]
    require(r==call and pushed==32 and helpers==2 and
            read(call)==('call','dword ptr [esp + 0x80]') and read(call+7)==('add','esp, 0x20'),
            'bad pixel loop call')
    return callbacks


def extended_instructions(image,g,original):
    # This constructor is itself reachable only after lifting the renderer.
    # Verify instructions in the extended graph, not by decoding arbitrary bytes.
    def ins(r):
        n=g.sizes[r]
        if n==INTERIOR:
            return original(r)
        require(1<=n<=15,'missing graph instruction')
        run=list(image.md.disasm_lite(image.data[r:r+n],BASE+r))
        require(len(run)==1 and run[0][1]==n,'bad graph instruction')
        return run[0][2:]
    return ins


# Call site, constructor, vptr store, receiver, table and first compared suffix.
READERS = (
    (0x33d62d,0x7b7140,0x3b718c,'esi',0xa4b2c4,0x7b7120,b'.nif'),
    (0x33d5d7,0x7b8220,0x3b8268,'ebp',0xa4b2d8,0x7b81e0,b'.tga'),
    (0x33d581,0x7b90e0,0x3b9128,'ebp',0xa4b318,0x7b9070,b'.sgi'),
    (0x33d52b,0x7b9a90,0x3b9ad6,'ebx',0xa4b328,0x7b99d0,b'.dds'),
    (0x33d4d5,0x7baf00,0x3baf48,'ebp',0xa4b338,0x7baee0,b'.bmp'),
)


def image_readers(image,g,original):
    """Verify the five recognizers, their deleting destructors and DDS loading."""
    ins=extended_instructions(image,g,original)
    require(ins(0x33c298)==('mov','edi, dword ptr [ebx + 8]') and
            ins(0x33c29e)==('mov','eax, dword ptr [edi]') and
            ins(0x33c2a2)==('lea','ecx, [esp + 0x217]') and ins(0x33c2a9)==('push','ecx') and
            ins(0x33c2aa)==('mov','ecx, edi') and ins(0x33c2ac)==('call','dword ptr [eax + 4]') and
            ins(0x33c2af)==('test','al, al') and ins(0x33c2b1)==('je','0x73c2ef') and
            ins(0x33c2d8)==('mov','edx, dword ptr [edi]') and ins(0x33c2da)==('push','ebp') and
            ins(0x33c2db)==('push','esi') and ins(0x33c2dc)==('mov','ecx, edi') and
            ins(0x33c2de)==('call','dword ptr [edx + 8]'),'invalid reader dispatch')
    require([ins(p) for p in (0x33d39d,0x33d39f,0x33d3a1,0x33d3a3)]==[
        ('mov','eax, dword ptr [edi]'),('push','1'),('mov','ecx, edi'),('call','dword ptr [eax]')],
        'bad reader cleanup')
    methods=[]
    for site,ctor,store,reg,table,match,ext in READERS:
        require(ins(site)==('call',hex(ctor)) and
                ins(store)==('mov',f'dword ptr [{reg}], {table:#x}') and
                word(image.data,table-BASE+4)==match,'invalid reader registration')
        r=match-BASE
        run=[(m,o) for _,_,m,o in image.md.disasm_lite(image.data[r:r+16],match)]
        multi=ext in (b'.sgi',b'.tga')
        if multi:
            require(run[:1]==[('push','esi')],'missing suffix save')
            run=run[1:]
        arg='esi' if multi else 'eax'
        require(len(run)>=4 and run[0]==('mov',f'{arg}, dword ptr [esp + {8 if multi else 4}]')
                and run[1][0]=='push' and run[1][1].startswith('0x') and
                run[2:4]==[('push',arg),('call','0x7718b0')],'invalid suffix comparison')
        p=int(run[1][1],16)-BASE
        require(inside(RDATA,p,5) and image.data[p:p+5]==ext+b'\0','wrong reader suffix')
        entry,body={b'.nif':(0x7b71b0,0x7b70c0),b'.tga':(0x7b8350,0x7b7f10)}.get(ext,(0x7bafa0,0x7baec0))
        dtor=entry-BASE
        ops=[(m,o) for _,_,m,o in image.md.disasm_lite(image.data[dtor:dtor+30],entry)]
        require(word(image.data,table-BASE)==entry and ops==[
            ('push','esi'),('mov','esi, ecx'),('call',hex(body)),
            ('test','byte ptr [esp + 8], 1'),('je',hex(entry+24)),('push','esi'),
            ('call','0x401ec0'),('add','esp, 4'),('mov','eax, esi'),('pop','esi'),('ret','4')],
            'bad reader deleting destructor')
        methods.extend([(dtor,store),(r,store)])
        if ext==b'.dds':
            loader=word(image.data,table-BASE+8)-BASE
            require(loader==0x3baad0,'unexpected DDS reader')
            methods.append((loader,store))
    return methods


def dds_header(image,g,original):
    ins=extended_instructions(image,g,original)
    require(ins(0x3baaeb)==('mov','ebp, ecx') and
            ins(0x3bab38)==('mov','eax, dword ptr [ebp]') and ins(0x3bab3b)==('push','edx') and
            ins(0x3bab3c)==('mov','ecx, ebp') and ins(0x3bab45)==('call','dword ptr [eax + 0xc]') and
            ins(0x3bab48)==('test','al, al'),'invalid DDS header dispatch')
    target=word(image.data,0x64b334)-BASE
    require(target==0x3b9b10 and image.data[target+0x55:target+0x5a]==b'\x3dDDS ',
            'unexpected DDS signature test')
    return target


def source_texture_data(image,g,row,original):
    ins=extended_instructions(image,g,original)
    addr=int(row['tableVA'],16)
    t=addr-BASE
    n=row['entries']
    require(n==12 and inside(RDATA,t-4,80) and t%4==0 and
            image.data[t-4:t]==b'%s\0\0' and
            image.data[t+48:t+76].startswith(b'NiDX9SourceTextureData::') and
            ins(int(row['sourceRva'],16))==('mov',f'dword ptr [esi], {addr:#x}') and
            ins(0x2c5c3c)==('mov',f'dword ptr [ebx], {addr:#x}'),'bad source texture bounds')
    require(ins(0x2c5aca)==('mov','edi, dword ptr [esp + 0x48]') and
            ins(0x2c5ace)==('mov','eax, dword ptr [edi]') and ins(0x2c5ad0)==('push','esi') and
            ins(0x2c5ad1)==('mov','ecx, edi') and ins(0x2c5ad3)==('call','dword ptr [eax + 0x24]'),
            'bad source texture dispatch')
    targets=[word(image.data,t+i*4)-BASE for i in range(n)]
    require(targets[9]==0x2c52f0 and all(inside(TEXT,r) and r%16==0 for r in targets),
            'unexpected source texture methods')
    verify_destructor(image,targets[0],addr)
    return targets


def shader_factory(image,g,row,original):
    ins=extended_instructions(image,g,original)
    addr=int(row['tableVA'],16)
    t=addr-BASE
    require(inside(RDATA,t-4,128) and t%4==0 and word(image.data,t-4)==0 and
            ins(int(row['sourceRva'],16))==('mov',f'dword ptr [esi], {addr:#x}') and
            ins(0x2e1f69)==('call','0x6e1d40') and
            ins(0x2e1f72)==('mov','dword ptr [0xae7238], eax') and
            ins(0x2e1f85)==('push',hex(addr+120)) and
            not inside(TEXT,word(image.data,t+120)-BASE),'bad factory bounds')
    require(ins(0x2e0ea0)==('mov','eax, dword ptr [0xae7238]') and
            ins(0x2ddc7d)==('call','0x6e0ea0') and
            ins(0x2ddc86)==('mov','edx, dword ptr [eax]') and
            ins(0x2ddc8b)==('call','dword ptr [edx + 0x6c]'),'bad factory dispatch')
    targets=[word(image.data,t+i*4)-BASE for i in range(30)]
    require(targets[27]==0x2e0d20 and all(inside(TEXT,r) and r%16==0 for r in targets),
            'bad shader factory method')
    verify_destructor(image,targets[0],addr)
    return targets


def render_states(image,row,starts,mapping):
    ins=original_instructions(image,starts,mapping)
    slot=int(row['tableVA'],16)
    source=int(row['sourceRva'],16)
    base=0xa38e18
    require(ins(source)==('mov',f'dword ptr [ebx], {slot:#x}') and
            ins(0x2e088e)==('call','0x6e5320') and
            ins(0x2e533d)==('mov',f'dword ptr [esi], {base:#x}') and
            ins(0x2e0897)==('mov','ecx, 0x4c') and
            ins(0x2e089c)==('lea','edi, [ebx + 0x1018]') and
            ins(0x2e08bc)==('call','dword ptr [edx + 0x108]') and
            ins(0x2e5a73)==('mov',f'dword ptr [esi], {base+67*4:#x}'),'bad state constructor')
    # Both tables have 67 entries. The next class has a distinct destructor
    # that resets its own vptr, even though its code address looks like slot 67.
    def writes(r,reg,addr):
        return list(image.md.disasm_lite(image.data[r:r+6],BASE+r))==[
            (BASE+r,6,'mov',f'dword ptr [{reg}], {addr:#x}')]
    targets=[word(image.data,slot-BASE+i*4) for i in range(67)]
    require(all(inside(TEXT,v-BASE) and v%16==0 for v in targets) and
            targets[0]==0x6e0840 and writes(0x2e0843,'esi',slot) and
            targets[66]==0x6e0770 and word(image.data,slot-BASE+268)==0x6e0ac0 and
            writes(0x2e0ac8,'esi',slot+268) and
            sum(v==word(image.data,base-BASE+i*4) for i,v in enumerate(targets))==44,
            'invalid state table boundaries')
    return [v-BASE for v in targets]


def renderer_maps(image,row,starts,mapping):
    # These five adjacent map vtables have no RTTI or padding between them.
    # Pair each constructor write with that table's own destructor write.
    ins=original_instructions(image,starts,mapping)
    addr=int(row['tableVA'],16)
    base=addr-BASE
    require(len(row['members'])==5 and addr%4==0 and inside(RDATA,base,144) and
            word(image.data,base+140)==0,'unbounded renderer maps')
    for i,member in enumerate(row['members']):
        table=addr+i*28
        source=int(member['sourceRva'],16)
        field=int(member['field'],16)
        require(ins(source)==('mov',f'dword ptr [esi + {field:#x}], {table:#x}'),
                'invalid map member store')
        entries=[word(image.data,table-BASE+4*k) for k in range(7)]
        require(entries[1:]==[0x552c70,0x552c80,0x6e1510 if i==1 else 0x42f720,
                              0x465800,0x4f1fe0,0x43f580 if i==1 else 0x6cd480],
                'unexpected map method')
        first=entries[0]-BASE
        require(inside(TEXT,first,14) and
                [(op,arg) for _,_,op,arg in image.md.disasm_lite(
                    image.data[first:first+14],entries[0])]==[
                    ('push','esi'),('mov','esi, ecx'),('mov',f'dword ptr [esi], {table:#x}'),
                    ('call','0x860ee0')],'bad map destructor')
        for va in entries:
            yield va-BASE,source


def source_formats(image,graph,ins):
    # MOV EBX,[ESP+24] restores a caller pointer after the byte lookup.
    # It cannot change EDX, which indexes the second table.
    def code(a,b):
        return [(op,x) for _,_,op,x in image.md.disasm_lite(image.data[a:b],BASE+a)]
    site=0x2d8abc
    require(site in graph.switch_sites and code(0x2d8aa8,site+7)==[
            ('cmp','ebx, 0xe'),('ja','0x6d9050'),('movzx','edx, byte ptr [ebx + 0x6d9080]'),
            ('mov','ebx, dword ptr [esp + 0x24]'),('jmp','dword ptr [edx*4 + 0x6d905c]')] and
            not any(a in graph.direct for a in (0x2d8aab,0x2d8ab1,0x2d8ab8,site)),
            'unverified source format dispatch')
    table=0x2d905c
    targets=[word(image.data,table+i*4)-BASE for i in range(9)]
    require(set(image.data[0x2d9080:0x2d908f])==set(range(9)) and
            all(site+7<=t<=0x2d9050 for t in targets) and len(set(targets))==9 and
            targets[-1]==0x2d9050 and not any(graph.sizes[table:table+51]),
            'invalid format fallback table')
    # Confirm the returned singleton and the argument order of its matcher.
    require(ins(0x338cd3)==('mov','dword ptr [esi], 0xa3efc4') and
            ins(0x339110)==('mov','eax, dword ptr [0xb49318]') and
            word(image.data,0x63efc4+12)==0x738ef0 and
            code(0x2d89ed,0x2d89f4)==[('call','0x739110'),('mov','esi, eax')] and
            code(0x2d8a2b,0x2d8a34)==[('mov','eax, dword ptr [esi]'),('push','ebx'),('push','edi'),
                    ('mov','ecx, esi'),('call','dword ptr [eax + 0xc]')] and
            code(0x338ef0,0x338f01)==[('mov','eax, dword ptr [esp + 8]'),
                    ('mov','ecx, dword ptr [esp + 4]'),('push','eax'),('call','0x738c00'),
                    ('ret','8')],'invalid source format matcher')
    graph.sizes[table:table+51]=bytes([TABLE])*51
    for t in targets:
        graph.add(t,'source-format',site)
    graph.add(0x338ef0,'format-matcher',0x2d8a31)


def texture_formats(image,graph):
    # There are two predecessors. Eager validation includes the final alias
    # at index 22 allowed by JA, even though the back edge uses JB (0..21).
    def code(a,b):
        return [(op,x) for _,_,op,x in image.md.disasm_lite(image.data[a:b],BASE+a)]
    pc,table=0x2c8371,0x2c88ec
    require(pc in graph.known and code(0x2c8362,pc+7)==[
                ('xor','ebx, ebx'),('cmp','ebx, 0x16'),('mov','dword ptr [esp + 0x10], ecx'),
                ('ja','0x6c8880'),('jmp','dword ptr [ebx*4 + 0x6c88ec]')] and
            code(0x2c88d6,0x2c88e0)==[('inc','ebx'),('cmp','ebx, 0x16'),('jb','0x6c8371')],
            'unverified texture format loop')
    targets=[word(image.data,table+i*4)-BASE for i in range(23)]
    require(not any(graph.sizes[table:table+92]) and
            all(0x2c8378<=r<0x2c8880 for r in targets) and targets[2]==targets[22] and
            targets[6]==targets[7] and len(set(targets))==21,'bad texture format table')
    graph.sizes[table:table+92]=bytes([TABLE])*92
    for r in sorted(set(targets)):
        graph.add(r,'texture-format',pc)


def texture_buffer(image,row,ins):
    site=int(row['sourceRva'],16)
    table=0x637610
    require(site==0x2c9477 and inside(RDATA,table,64) and
            ins(0x2d24e6)==ins(0x2d25d5)==('mov','dword ptr [esi], 0xa37610') and
            ins(0x5c8010)==('push','0xae6fbc') and
            verify_ni_type(image,'NiDX9TextureBufferData',ins,0x5c8010,word(image.data,table+16)-BASE)==0xae7088,
            'bad DX9 texture buffer registration')
    require(ins(0x5c7ff0)==('push','0') and ins(0x5c7ff2)==('push','0xa377d4') and
            ins(0x5c7ff7)==('mov','ecx, 0xae6fbc') and ins(0x5c7ffc)==('call','0x708b40') and
            image.data.startswith(b'NiDX92DBufferData\0',0x6377d4),'bad DX9 buffer parent')
    require([ins(r) for r in (0x2c9473,0x2c9475,site,0x2c9480,0x2c9485,0x2c948b,
                              0x2c949c,0x2c94a2,0x2c94a4,0x2c94a5,0x2c94a6,0x2c94a8)]==[
        ('mov','eax, dword ptr [esi]'),('mov','ecx, esi'),('call','dword ptr [eax + 0x10]'),
        ('cmp','eax, 0xae6fbc'),('je','0x6c9548'),('mov','eax, dword ptr [eax + 4]'),
        ('mov','ecx, dword ptr [ebp + 0x280]'),('mov','edx, dword ptr [eax]'),
        ('push','ebx'),('push','ecx'),('mov','ecx, eax'),('call','dword ptr [edx + 0x34]')],
        'bad DX9 color buffer dispatch')
    require(word(image.data,table+52)==0x6d2000 and
            ins(0x2d2032)==('call','dword ptr [edx + 0x94]') and
            ins(0x2d203f)==('mov','dword ptr [esi*4 + 0xae6f80], eax'),'bad color surface bind')
    return [word(image.data,table+16)-BASE]


def shader_accumulator(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x308a65 and [ins(r) for r in (
            0x308a60,0x308a62,0x308a63,site,0x308a6d,0x308a72,0x308a74,
            0x308a76,0x308a78,0x308a7a)]==[
        ('mov','eax, dword ptr [edi]'),('push','ebx'),('mov','ecx, edi'),
        ('call','dword ptr [eax + 0x4c]'),('call','0x6fd080'),('test','edi, edi'),
        ('je','0x708a7d'),('mov','edx, dword ptr [edi]'),('mov','ecx, edi'),
        ('call','dword ptr [edx + 0x50]')],'bad accumulator traversal')
    table=0x6585e0
    require(inside(RDATA,table,100) and ins(0x45afd9)==('mov','dword ptr [esi], 0xa585e0')
            and ins(0x5dcb10)==('push','0xb4930c') and ins(0x5dcb15)==('push','0xa58644')
            and verify_ni_type(image,'BSShaderAccumulator',ins,0x5dcb10,0x45b430)==0xb4f538,
            'bad shader accumulator RTTI')
    methods=(0x85cb00,0x85b430,0x818730,0x818730,0x818730,0x818730,0x7389c0,0x7387f0,
             0x75e970,0x75f5c0,0x75e970,0x738800,0x6f1410,0x465800,0x6f11f0,0x465800,
             0x818730,0x818730,0x465800,0x8580f0,0x85bdf0,0x738a50,0x85cb20,0x738840,0x859af0)
    require(all(inside(TEXT,p-BASE) and word(image.data,table+4*i)==p for i,p in enumerate(methods))
            and image.data[0x4580f0:0x4580f6]==bytes.fromhex('8a81b41b0000')
            and image.data[0x45be0b:0x45be11]==bytes.fromhex('8a86b41b0000'),
            'bad shader accumulator methods')
    return sorted(set(p-BASE for p in methods))


def visible_nodes(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x308969 and [ins(r) for r in (
            0x30895f,0x308962,0x308964,0x308966,0x308967,site)]==[
        ('cmp','ecx, 6'),('jne','0x70896c'),('mov','edx, dword ptr [ebx]'),
        ('push','esi'),('mov','ecx, ebx'),('call','dword ptr [edx + 0x7c]')],
        'bad visibility dispatch')
    for store,table,target in [(0x465c9a,0xa58cc0,0x866700),(0x302636,0xa3af90,0x701340),
                               (0x32c02b,0xa3e100,0x7415d0),(0x3315eb,0xa3e830,0x7415d0)]:
        require(ins(store)==('mov',f'dword ptr [esi], {table:#x}') and
                word(image.data,table-BASE+124)==target,'bad visible node method')
    require(ins(0x5dcc00)==('push','0xb48418') and
            verify_ni_type(image,'ShadowSceneNode',ins,0x5dcc00,word(image.data,0x658cc4)-BASE)==0xb4f604 and
            verify_ni_type(image,'NiNode',ins,0x5ca5f0,word(image.data,0x63af94)-BASE)==0xb48418,
            'bad shadow node type chain')
    table=0x63ef50
    require(ins(0x338748)==('mov','dword ptr [esi], 0xa3ef50') and
            verify_ni_type(image,'NiAlphaAccumulator',ins,0x5cbe20,word(image.data,table+4)-BASE)==0xb4930c
            and [word(image.data,table+i) for i in (76,80,88,92)]==[0x668b30,0x7b6b90,0x738b50,0x738840],
            'bad alpha accumulator methods')
    require([(m,op) for a,n,m,op in image.md.disasm_lite(
            image.data[0x4668d4:0x4668f5],0x8668d4)]==[
        ('mov','eax, dword ptr [esp + 0x18]'),('mov','edx, dword ptr [esi]'),('push','eax'),
        ('mov','ecx, esi'),('call','dword ptr [edx + 0x4c]'),('mov','ecx, dword ptr [esp + 0x50]'),
        ('push','ecx'),('mov','ecx, dword ptr [esp + 0x14]'),('call','0x701340'),
        ('mov','edx, dword ptr [esi]'),('mov','ecx, esi'),('call','dword ptr [edx + 0x50]')],
        'bad alpha traversal')
    return [0x268b30,0x301340,0x338760,0x338840,0x338b50,0x3415d0,0x3b6b90,0x465e70,0x466700]


def scene_delta(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x46b761 and [ins(r) for r in (
        0xe4c2,0x46b756,0x46b75b,0x46b75d,0x46b75f,site,0x46b767,
        0x46b76a,0x46b76c,0x46b772,0x46b778)]==[
        ('mov','dword ptr [0xb4f1a4], 0x404a90'),('mov','eax, dword ptr [0xb4f1a4]'),
        ('test','eax, eax'),('je','0x86b76c'),('push','1'),('call','dword ptr [0xb4f1a4]'),
        ('add','esp, 4'),('jmp','0x86b772'),('fld','dword ptr [0xa60f94]'),
        ('fadd','dword ptr [ebp + 0xe0]'),('fst','dword ptr [ebp + 0xe0]')],
        'bad scene time dispatch')
    require([(m,op) for a,n,m,op in image.md.disasm_lite(image.data[0x4a90:0x4ac0],0x404a90)]==[
        ('mov','al, byte ptr [esp + 4]'),('test','al, al'),('je','0x404aaf'),
        ('call','0x56c2e0'),('test','al, al'),('jne','0x404aa8'),
        ('fld','dword ptr [0xad7ee4]'),('ret',''),('fld','dword ptr [0xa60f94]'),('ret',''),
        ('mov','ecx, 0xad5064'),('call','0x4029e0'),('fmul','dword ptr [0x9eb734]'),('ret','')],
        'bad scene time callback')
    return [0x4a90]


def vertex_channels(image,g,ins):
    """Follow the dirty mask, attribute source and two skin weight counts."""
    site=0x2d4c6e
    require(g.switches.get(site)==dict(site=site,guard=0x2d4c62,default=0x2d4cd7,
            count=15,byteMap=0x2d4d98,table=0x2d4d7c,
            targets=[0x2d4c75,0x2d4c8a,0x2d4cc9,0x2d4cd0,0x2d4cb4,0x2d4c9f,0x2d4cd7]) and
            image.data[0x2d4d98:0x2d4da7]==bytes([0,6,6,1,2]+[3]*8+[4,5]) and
            ins(0x2d4cf3)==('call','0x6d4240'),'bad vertex channel mask')
    g.walk()

    # PUSH and MOV do not change the flags from CMP. EDX+1 maps the
    # unsigned sentinel to zero. Selectors 5..12 share the UV reader.
    require([ins(r) for r in (0x2d4294,0x2d429f,0x2d42a2,0x2d42a5,0x2d42a6,0x2d42aa,0x2d42b0)]==[
        ('mov','edx, dword ptr [ebx + 8]'),('lea','esi, [edx + 1]'),('cmp','esi, 0xf'),
        ('push','edi'),('mov','edi, dword ptr [esp + 0x48]'),('ja','0x6d4495'),
        ('jmp','dword ptr [esi*4 + 0x6d454c]')],'bad vertex source guard')
    def resolve(jump,table,targets):
        end=table+4*len(targets)
        require(not any(g.sizes[table:end]) and not any(g.leaders[table:end]) and
                [word(image.data,p)-BASE for p in range(table,end,4)]==targets,
                'bad vertex source table')
        g.sizes[table:end]=bytes([TABLE])*(end-table)
        for r in sorted(set(targets)):
            g.add(r,'vertex-channel',jump)
    resolve(0x2d42b0,0x2d454c,[0x2d42b7,0x2d42c3,0x2d42f5,0x2d438d,0x2d42dc,
                              0x2d4428]+[0x2d4441]*8+[0x2d4475,0x2d4466])
    g.walk()
    guards=[(0x2d4c62,site),(0x2d429f,0x2d42b0)]
    for start,default,table,targets in [
            (0x2d42f9,0x6d4381,0x2d458c,[0x2d430e,0x2d432f,0x2d4350,0x2d436d]),
            (0x2d43a0,0x6d441f,0x2d459c,[0x2d43b5,0x2d43d3,0x2d43f1,0x2d440a])]:
        require([ins(start+i) for i in (0,4,5,10,12,14)]==[
            ('movzx','eax, word ptr [edi + 0x24]'),('dec','eax'),('mov','edx, 3'),
            ('cmp','eax, edx'),('ja',hex(default)),('jmp',f'dword ptr [eax*4 + {table+BASE:#x}]')],
            'bad vertex influence count')
        resolve(start+14,table,targets)
        guards.append((start,start+14))
    g.walk()
    require(not any(lo<pc<=hi for lo,hi in guards for pc in g.direct),'vertex channel guard bypass')


def vertex_converters(g,ins):
    # 006D6090 selects a destination row, then 0070D8E0 writes the
    # conversion function at the source-format index. 006D4240 consumes
    # those same two indices and calls it with one caller-popped pointer.
    require([ins(r) for r in (0x2d6090,0x2d6095,0x2d60a3,0x2d6257,0x2d625d,0x2d6261,
                              0x2d6262,0x2d6263,0x2d6266,0x30d901,0x30d904,0x30d906)]==[
        ('mov','eax, dword ptr [0xae70a0]'),('mov','ecx, dword ptr [eax + 4]'),
        ('mov','esi, dword ptr [ecx + eax*4]'),('mov','dword ptr [esp + 0xc], eax'),
        ('lea','eax, [esp + 0xc]'),('push','eax'),('push','edx'),('lea','ecx, [esi + 4]'),
        ('call','0x70d8e0'),('mov','ecx, dword ptr [ecx + 4]'),('mov','edx, dword ptr [edx]'),
        ('mov','dword ptr [ecx + eax*4], edx')],'bad vertex converter registry')
    require([ins(r) for r in (0x2d4275,0x2d427f,0x2d4283,0x2d44e3,0x2d44ea,
                              0x2d452c,0x2d4530,0x2d4531,0x2d4533)]==[
        ('mov','edx, dword ptr [0xae70a0]'),('mov','ecx, dword ptr [edx + 4]'),
        ('mov','ebp, dword ptr [ecx + eax*4]'),('mov','eax, dword ptr [ebp + 8]'),
        ('mov','ecx, dword ptr [eax + edx*4]'),('lea','edx, [esp + 0x10]'),
        ('push','edx'),('call','ecx'),('add','esp, 4')],'bad vertex converter call')
    rows=[(0x60ea,6,[0x3300]),(0x60f6,10,[0x30d0,0x3510,0x3620,0x3720,0x3840,
           0x3960,0x3a80,0x3180]),(0x6165,10,[0x3d80,0x3d80,0x3dc0,0x3e70,
           0x3f50,0x4060,0x3ba0]),(0x61d8,7,[0x5670,0x57a0,0x58b0,0x59c0,
           0x5ad0,0x5be0,0x5cf0]),(0x621f,7,[0x4e70,0x4fb0,0x50d0,0x51f0,
           0x5310,0x5430,0x5550])]
    targets={}
    for start,stride,group in rows:
        for i,offset in enumerate(group):
            pc=0x2d0000+start+i*stride
            r=0x2d0000+offset
            require(ins(pc)==('mov',f'eax, {BASE+r:#x}') and ins(pc+5)==('jmp','0x6d6255'),
                    'bad vertex converter registration')
            targets[r]=pc
    for r,pc in targets.items():
        g.add(r,'vertex-converter',pc)


def shader_parameters(image,g,ins):
    # The saves, receiver copy and local initialization between CMP and JA
    # leave the integer condition flags intact. Only the MOVZX writes ECX.
    require([ins(r) for r in (0x4b2bd0,0x4b2bd3,0x4b2bd6,0x4b2bd9,0x4b2bda,0x4b2bdb,
                              0x4b2bdd,0x4b2be5,0x4b2beb,0x4b2bf2,0x4b36e2)]==[
        ('mov','ebx, dword ptr [eax + 0x10]'),('lea','eax, [ebx - 1]'),('cmp','eax, 0x57'),
        ('push','esi'),('push','edi'),('mov','edx, ecx'),('mov','dword ptr [esp + 0x14], 0'),
        ('ja','0x8b36d8'),('movzx','ecx, byte ptr [eax + 0x8b3750]'),
        ('jmp','dword ptr [ecx*4 + 0x8b36e8]'),('ret','0x2c')],'bad shader parameter guard')
    table,remap,end=0x4b36e8,0x4b3750,0x4b37a8
    entries=[0x2bf9,0x2c5f,0x2cd8,0x2d12,0x2db4,0x2e7e,0x2f8e,0x3052,0x312c,
             0x315c,0x31b3,0x320d,0x3267,0x32c1,0x3308,0x3389,0x3402,0x348a,
             0x34b9,0x34e5,0x3511,0x353d,0x357d,0x3592,0x3635,0x36d8]
    mapping=[i//2 for i in range(12)]*2+[6+i//4 for i in range(44)]+[25]*4+[
             17,18,19,20,21,25,25,22,22,23,23,23,23,23,24,6]
    require(not any(g.sizes[table:end]) and not any(g.leaders[table:end]) and
            image.data[remap:end]==bytes(mapping) and
            [word(image.data,r)-0x8b0000 for r in range(table,remap,4)]==entries,
            'bad shader parameter tables')
    g.sizes[table:end]=bytes([TABLE])*(end-table)
    for offset in entries:
        g.add(0x4b0000+offset,'shader-parameter',0x4b2bf2)
    g.walk()
    require(not any(0x4b2bd6<r<=0x4b2bf2 for r in g.direct),'shader parameter guard bypass')

def alpha_compare(image,g,ins):
    # Both alpha-test paths extract a 3-bit comparison. Selector seven
    # takes the default NEVER branch without touching either jump table.
    tables=((0x4737d7,0x4737ef,0x474150),(0x473896,0x4738aa,0x47416c))
    entries=[0x4737f6,0x4738b1,0x473800,0x47380a,0x473814,0x47381e,0x473828]
    for start,site,table in tables:
        require([ins(r) for r in (start,start+2,start+9,start+12,start+15,start+18,site)]==[
            ('xor','eax, eax'),('mov','ax, word ptr [esi + 0x100]'),('shr','eax, 0xa'),
            ('and','eax, 7'),('cmp','eax, 6'),('ja','0x8738b8'),
            ('jmp',f'dword ptr [eax*4 + {BASE+table:#x}]')],'bad alpha compare guard')
        end=table+4*len(entries)
        require(not any(g.sizes[table:end]) and not any(g.leaders[table:end]) and
                [word(image.data,r)-BASE for r in range(table,end,4)]==entries,
                'bad alpha compare table')
        g.sizes[table:end]=bytes([TABLE])*(end-table)
        for entry in entries:
            g.add(entry,'alpha-compare',site)
    g.walk()
    require(not any(start+15<r<=site for r in g.direct for start,site,_ in tables),
            'alpha compare guard bypass')


def rendered_cube(image,row,ins):
    site=int(row['sourceRva'],16)
    table=0xa41f40
    slot=lambda i:word(image.data,table-BASE+i*4)-BASE
    require(site==0x2ddeee and ins(0x371cfc)==('push','6') and ins(0x371cfe)==('push','4') and
            ins(0x371d00)==('lea','eax, [esi + 0x204]') and ins(0x371d0f)==('mov','dword ptr [esi], 0xa41f40') and
            ins(0x371d15)==('call','0x962f5b') and ins(0x5cdc85)==('push','0xa41f98') and
            ins(0x5cdc80)==('push','0xb49790'),'bad cube reference array')
    verify_ni_type(image,'NiRenderedCubeMap',ins,0x5cdc80,slot(1))
    require(ins(site-5)==('mov','eax, dword ptr [edi]') and ins(site-2)==('mov','ecx, edi') and
            ins(site)==('call','dword ptr [eax + 0x4c]') and
            ins(site+3)==('mov','dword ptr [esi + 0x58], eax') and
            ins(site+6)==('mov','dword ptr [esi + 0x54], eax') and
            ins(0x2ddf56)==('mov','ecx, dword ptr [esi + 0x54]') and
            ins(0x2ddf5d)==('push','ecx') and ins(0x2ddf69)==('call','dword ptr [edx + 0x64]') and
            ins(0x2c60cf)==('call','dword ptr [eax + 0x4c]') and
            ins(0x2c60d9)==('call','dword ptr [edx + 0x50]'),'bad cube size dispatch')
    require([slot(i) for i in (0,1,19,20)]==[0x371d50,0x371d40,0x371cb0,0x371cc0],
            'bad rendered cube slots')
    for i,field in [(19,'8'),(20,'0xc')]:
        r=slot(i)
        require([(m,o) for _,_,m,o in image.md.disasm_lite(image.data[r:r+10],BASE+r)]==[
            ('mov','eax, dword ptr [ecx + 0x204]'),('mov',f'eax, dword ptr [eax + {field}]'),
            ('ret','')],'bad cube face dimension')
    require(deleting_destructor(image,slot(0))==0x371d70 and
            [(m,o) for _,_,m,o in image.md.disasm_lite(image.data[0x371d8d:0x371dac],0x771d8d)]==[
            ('push','0x6d1500'),('push','6'),('push','4'),('lea','eax, [esi + 0x204]'),
            ('push','eax'),('mov','dword ptr [esp + 0x20], 0'),('call','0x960a9e'),('mov','ecx, esi')],
            'bad cube destructor')
    return sorted(slot(i) for i in (0,1,19,20))


def cube_pixels(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3b7cfd and
            [ins(p) for p in (0x3b7ce1,0x3b7ce3,0x3b7ceb,0x3b7cf1,0x3b7cf2,
                              0x3b7cf4,0x3b7cf6,0x3b7cfa,0x3b7cfb,site,0x3b7d00)]==[
                ('mov','eax, dword ptr [ebx]'),('test','eax, eax'),('je','0x7b7cf6'),
                ('push','ecx'),('mov','ecx, ebx'),('call','eax'),('lea','edx, [esp + 0x44]'),
                ('push','edx'),('mov','ecx, ebx'),('call','dword ptr [ebx + 4]'),
                ('mov','dword ptr [esp + 0x14], 4')],'bad block decoder calls')
    for p,a,b in [(0x3b7bab,'0x7b7460','0x7b7720'),(0x3b7bba,'0x7b7340','0x7b7720'),
                  (0x3b7bc9,'0','0x7b78d0')]:
        require(ins(p)==('mov','dword ptr [ebx], '+a) and
                ins(p+6)==('mov','dword ptr [ebx + 4], '+b),'bad decoder pair')
    return [0x3b7340,0x3b7460,0x3b7720,0x3b78d0]


def d3d_errors(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x2d8599 and
            [ins(p) for p in (0x2d854f,0x2d8554,0x2d8557,0x2d855d,
                              0x2d8588,0x2d858d,0x2d8590,0x2d8592,site)]==[
        ('add','eax, 0x7789f7e6'),('cmp','eax, 4'),('ja','0x6d85e2'),
        ('jmp','dword ptr [eax*4 + 0x6d85e8]'),('add','eax, 0x7789f7df'),
        ('cmp','eax, 0x4b'),('ja','0x6d85e2'),('movzx','eax, byte ptr [eax + 0x6d862c]'),
        ('jmp','dword ptr [eax*4 + 0x6d85fc]')],'bad HRESULT selector')
    slots=[word(image.data,0x2d85e8+4*i)-BASE for i in range(17)]
    require(slots==[0x2d857c,0x2d8576,0x2d8570,0x2d856a,0x2d8564,
                    0x2d85a0,0x2d85dc,0x2d85a6,0x2d85b8,0x2d85d6,0x2d85ca,
                    0x2d85ac,0x2d85b2,0x2d85d0,0x2d85c4,0x2d85be,0x2d85e2] and
            image.data[0x2d862c:0x2d8678]==bytes([0,1,11,11,11,2,3]+[11]*62+list(range(4,11))),
            'bad HRESULT table')
    return sorted(slots[:-1])


def cube_camera(image,row,ins):
    require(int(row['sourceRva'],16)==0x464e06 and
            [ins(r) for r in (0x464df7,0x464dfd,0x464e03,0x464e05,0x464e06,
                              0x4bd3b0,0x4bd3bf,0x4bd3c5)]==[
        ('mov','ecx, dword ptr [esi + 0x2c8]'),('mov','eax, dword ptr [esi + 0x2cc]'),
        ('mov','edx, dword ptr [ecx]'),('push','eax'),('call','dword ptr [edx + 0x84]'),
        ('mov','dword ptr [ebp], 0xa5e2a8'),('lea','edi, [ebp + 0x284]'),('mov','ebx, 6')]
        and word(image.data,0x65e32c)==0x8be510 and word(image.data,0x65e2ac)==0x8bd4e0,
        'bad cube camera dispatch')
    verify_ni_type(image,'BSCubeMapCamera',ins,0x5dd530,0x4bd4e0)
    require([ins(r) for r in (0x2ddfd9,0x2ddfec,0x2ddff1,0x2ddff7,0x2ddff9,0x2ddffb,
                              0x2ddffd,0x2ddfff)]==[
        ('mov','dword ptr [esi], 0xa384f0'),('call','0x6dded0'),('cmp','eax, edi'),
        ('jne','0x6de00a'),('mov','edx, dword ptr [esi]'),('push','1'),('mov','ecx, esi'),
        ('call','dword ptr [edx]')] and word(image.data,0x6384f0)==0x6de0f0,
        'bad failed cube release')
    return [0x2de0f0,0x4bd4e0,0x4be510]


def cube_camera_modes(image,ins):
    require([ins(r) for r in (0x4be555,0x4be55b,0x4be55e,0x4be560,0x4be5a6,0x4be5ac,0x4be5d7,
                              0x2de0f6,0x2de132,0x2de137,0x2de13f,0x2de14a)]==[
        ('mov','eax, dword ptr [esi + 0x280]'),('cmp','eax, 3'),('ja','0x8be57c'),
        ('jmp','dword ptr [eax*4 + 0x8be5e0]'),('lea','edi, [esi + 0x284]'),
        ('mov','ebx, 6'),('jne','0x8be5b1'),('mov','dword ptr [esi], 0xa384f0'),
        ('call','0x6c6060'),('test','byte ptr [esp + 8], 1'),('call','0x401ec0'),('ret','4')]
        and [word(image.data,0x4be5e0+4*i) for i in range(4)]==[0x8be567,0x8be57c,0x8be57c,0x8be570],
        'bad cube camera switch or destructor')
    return [0x4be567,0x4be570]


def buffer_release(image,row,ins):
    # This table immediately follows another one. Bound only the deleting
    # destructor reached from the shared NiPointer release path.
    require(int(row['sourceRva'],16)==0x2d151f and
            [ins(r) for r in (0x2d1501,0x2d1507,0x2d150b,0x2d1511,0x2d1513,0x2d1519,
                              0x2d151b,0x2d151d,0x2d151f,0x372ba0,0x372ba6)]==[
        ('mov','esi, dword ptr [ecx]'),('lea','eax, [esi + 4]'),('call','dword ptr [0x9eb07c]'),
        ('test','eax, eax'),('jne','0x6d1521'),('mov','edx, dword ptr [esi]'),('push','1'),
        ('mov','ecx, esi'),('call','dword ptr [edx]'),('mov','dword ptr [esi], 0xa42050'),
        ('mov','dword ptr [esi + 0x10], eax')] and
        [word(image.data,p) for p in (0x642050,0x642054)]==[0x772e50,0x772bb0],
        'bad Ni2DBuffer release')
    verify_ni_type(image,'Ni2DBuffer',ins,0x5cdd40,0x372bb0)
    verify_destructor(image,0x372e50,0xa42050)
    return [0x372e50,0x372bb0]


def cube_faces(image,row,ins):
    require(int(row['sourceRva'],16)==0x4bdd7b and
            [ins(r) for r in (0x4bdd69,0x4bdd70,0x4bdd72,0x4bdd75,0x4bdd7b,0x4bddfe,
                              0x4bdf8d,0x4bdf90,0x4bdf96)]==[
        ('mov','esi, dword ptr [esp + 0x18]'),('xor','eax, eax'),('cmp','esi, 5'),
        ('ja','0x8bddfe'),('jmp','dword ptr [esi*4 + 0x8be324]'),('and','eax, dword ptr [esp + 0x2c]'),
        ('cmp','esi, 4'),('ja','0x8be2ae'),('jmp','dword ptr [esi*4 + 0x8be33c]')],
        'bad cube face guards')
    require([word(image.data,0x4be324+i*4) for i in range(11)]==[
        0x8bdd9a,0x8bdd82,0x8bddc9,0x8bddb2,0x8bdde8,0x8bdde1,
        0x8be07e,0x8bdfdb,0x8be1dc,0x8be139,0x8be294],'bad cube face tables')
    return []


def render_warning(image,row,ins):
    require(int(row['sourceRva'],16)==0x46c3c6 and
            [ins(r) for r in (0xe4b8,0x46c3b7,0x46c3bc,0x46c3be,0x46c3c0,0x46c3c1,0x46c3c6,
                              0x46c3c8)]==[
        ('mov','dword ptr [0xb4f170], 0x404960'),('mov','eax, dword ptr [0xb4f170]'),
        ('test','eax, eax'),('je','0x86c3cb'),('push','ebx'),('push','0xa58e24'),
        ('call','eax'),('add','esp, 8')] and
        image.data.startswith(b'Unable to create rendered texture\0',0x658e24),
        'bad renderer warning callback')
    return [0x4960]


def billboard_modes(image,row,ins):
    # The constant matrix copy between CMP and JA preserves EFLAGS.
    require(int(row['sourceRva'],16)==0x340b48 and
            [ins(r) for r in (0x340b15,0x340b17,0x340b2c,0x340b2f,0x340b32,0x340b37,0x340b3c,
                              0x340b40,0x340b42,0x340b48)]==[
        ('xor','eax, eax'),('mov','al, byte ptr [ebp + 0x280]'),('and','eax, 7'),('cmp','eax, 5'),
        ('mov','ecx, 9'),('mov','esi, 0xad0b10'),('lea','edi, [esp + 0x38]'),
        ('rep movsd','dword ptr es:[edi], dword ptr [esi]'),('ja','0x740d4d'),
        ('jmp','dword ptr [eax*4 + 0x7411c0]')],'bad billboard mode guard')
    entries=[word(image.data,0x3411c0+4*i)-BASE for i in range(6)]
    require(entries==[0x340b4f,0x340e32,0x340f27,0x340b4f,0x340f27,0x3410a9],
            'bad billboard orientation table')
    return sorted(set(entries))


def cube_shader_modes(image,row,ins):
    require(int(row['sourceRva'],16)==0x4a0950 and word(image.data,0x65c8c8+44)==0x8a08f0 and
            [ins(r) for r in (0x4a090b,0x4a0928,0x4a0938,0x4a093a,0x4a093d,0x4a0943,
                              0x4a0946,0x4a094a,0x4a0950)]==[
        ('mov','ebx, ecx'),('mov','eax, dword ptr [ebx + 0x70]'),('mov','ebp, eax'),
        ('inc','dword ptr [ebp + 0x60]'),('mov','eax, dword ptr [ebx + 0xa4]'),
        ('cmp','eax, 4'),('mov','dword ptr [esp + 0x18], ebp'),('ja','0x8a0bf4'),
        ('jmp','dword ptr [eax*4 + 0x8a0c60]')],'bad cube shader selector')
    entries=[word(image.data,0x4a0c60+4*i)-BASE for i in range(5)]
    require(entries==[0x4a0957,0x4a0988,0x4a09b6,0x4a09fe,0x4a0af8],
            'bad cube shader targets')
    return entries


def exterior_entry(image,row,ins):
    """Assign a key and a counted reference, consuming the caller's temporary."""
    from hashlib import sha256
    require(int(row['sourceRva'],16)==0x4560b4 and
            [ins(i) for i in (0x4560a8,0x4560ae,0x4560b0,0x4560b1,0x4560b2,0x4560b4)]==[
                ('call','dword ptr [0x9eb078]'),('mov','edx, dword ptr [esi]'),('push','ebp'),
                ('push','edi'),('mov','ecx, esi'),('call','dword ptr [edx + 0xc]')],
            'changed exterior assignment call')
    require(word(image.data,0x6583d0)==word(image.data,0x658484)==0x8564a0 and
            word(image.data,0x45655f)==word(image.data,0x4579e2)==0xa58478 and
            sha256(image.data[0x4564a0:0x45653b]).hexdigest()==
            'aa3023b08ff8f9d28344515a5fbf7fe56a807325969048b7bd578d2a37d40507',
            'changed exterior assignment lifetime')
    return [0x4564a0]


def exterior_bounds(image,row,ins):
    """The terrain scene object keeps a second sphere outside the base node."""
    from hashlib import sha256
    require(int(row['sourceRva'],16)==0x4b7e52 and
            [ins(i) for i in (0x4b7e3e,0x4b7e40,0x4b7e4d,0x4b7e50,0x4b7e52)]==[
                ('mov','eax, dword ptr [esi]'),('sub','esp, 0x10'),('mov','dword ptr [ecx + 0xc], edx'),
                ('mov','ecx, esi'),('call','dword ptr [eax + 0x9c]')],
            'changed exterior bound call')
    slots={6:0x9349e0,12:0x934a10,30:0x934930,33:0x934960,34:0x9349a0,
           39:0x9348f0,40:0x934950,41:0x934780}
    require(word(image.data,0x5348cf)==0xa5f540 and
            all(word(image.data,0x65f540+4*i)==pc for i,pc in slots.items()) and
            all(word(image.data,0x65f468+4*i)==slots[i] for i in (30,39,40,41)) and
            sha256(image.data[0x534780:0x534b00]).hexdigest()==
            'faf44863f89279e7a1924527ce474db379d03c1c4e0d1e952ebcb9ce8b3b1e83',
            'changed exterior bound table')
    return sorted(pc-BASE for pc in slots.values())


def exterior_stream(image,row,ins):
    """Streamed scene object's counted owner and neighboring attribute methods."""
    from hashlib import sha256
    require(int(row['sourceRva'],16)==0x155f92 and
            [ins(p) for p in (0x155f8f,0x155f91,0x155f92)]==[
                ('mov','edx, dword ptr [ecx]'),('push','eax'),('call','dword ptr [edx + 0x7c]')],
            'wrong exterior stream owner call')
    slots={6:0x895f00,12:0x895a20,23:0x895f90,27:0x895b70,28:0x895b90,29:0x895bb0,
           31:0x895be0,32:0x895b20,33:0x895b30,34:0x896160,35:0x896180,36:0x895db0,
           37:0x895e60,38:0x895b50,39:0x895c20,40:0x896280,41:0x895c30}
    require(word(image.data,0x495a7b)==word(image.data,0x495c71)==0xa5b980 and
            all(word(image.data,0x65b980+4*i)==pc for i,pc in slots.items()) and
            word(image.data,0x65b980+4*30)==0x895bd0 and
            word(image.data,0x65bb00+4*31)==0x895be0 and
            sha256(image.data[0x495a20:0x496480]).hexdigest()==
            '82b00d478dad6fbc72a4e250ea84e272599777fb72c228c40dce1d2bc280161e',
            'changed exterior stream table')
    return sorted(pc-BASE for pc in slots.values())


def exterior_indexed_stream(image,row,ins):
    """The indexed variant checks the required count via its slot 42."""
    from hashlib import sha256
    require(int(row['sourceRva'],16)==0x47e9d2 and
            [ins(p) for p in (0x47e9cd,0x47e9cf,0x47e9d0,0x47e9d2)]==[
                ('mov','eax, dword ptr [esi]'),('push','edi'),('mov','ecx, esi'),
                ('call','dword ptr [eax + 0x68]')],'changed indexed stream call')
    slots={6:0x896690,12:0x8965f0,26:0x896710,42:0x8962a0,43:0x8962c0,44:0x896600}
    require(all(word(image.data,p)==0xa5bbd8 for p in (0x4965bf,0x4965e2,0x49664b,0x4966dd)) and
            all(word(image.data,0x65bbd8+4*i)==pc for i,pc in slots.items()) and
            sha256(image.data[0x4962a0:0x496980]).hexdigest()==
            '99c94af0830da61d597c915a8271998a85dca4cfcdc9d0b84e186e944556a5d2',
            'changed indexed stream methods')
    return sorted(pc-BASE for pc in slots.values())


def exterior_string_entry(image,row,ins):
    """Recover the string-keyed map assignment and its deleting destructor."""
    from hashlib import sha256
    require(int(row['sourceRva'],16)==0x460fc4 and
            [ins(i) for i in (0x460fb8,0x460fbe,0x460fc0,0x460fc1,0x460fc2,0x460fc4)]==[
                ('call','dword ptr [0x9eb078]'),('mov','edx, dword ptr [esi]'),('push','ebp'),
                ('push','edi'),('mov','ecx, esi'),('call','dword ptr [edx + 0xc]')],
            'changed exterior string assignment call')
    require(word(image.data,0x658bc8)==0x863620 and
            word(image.data,0x658bd4)==word(image.data,0x658ba0)==0x8618a0 and
            word(image.data,0x463616)==0xa58bc8 and
            sha256(image.data[0x463600:0x463640]).hexdigest()==
            '661ca4e247c9f703791c1fdb43db50524b1cd551f85a96d3982a5ab2ddc12a57' and
            sha256(image.data[0x4618a0:0x461990]).hexdigest()==
            '5200ea14d10540f1d533777b5e4ff3e14c1ee798a46ee1481c4857199694eb53',
            'changed exterior string ownership')
    return [0x4618a0,0x463620]
