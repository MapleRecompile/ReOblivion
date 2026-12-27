"""Recover the bounded set of cell visitors passed by verified call sites."""
from tools.analyze.pe import BASE, require


def cell_visitors(image,row,ins):
    site=int(row['sourceRva'],16)
    # Two alternatives join before a common seven-argument call. The final
    # pair in argument order is (predicate, context).
    require(site==0x1d4e0f and ins(site)==('call','0x4431e0') and
            ins(0x1d4dc8)==ins(0x1d4ddb)==('push','esi') and
            ins(0x1d4dc9)==('push','0x6314c0') and ins(0x1d4dce)==('jmp','0x5d4de1') and
            ins(0x1d4ddc)==('push','0x631580') and
            ins(0x1d4de5)==ins(0x1d4df5)==('push','0x459c4000') and
            ins(0x1d4dea)==('call','dword ptr [edx + 0x174]') and
            ins(0x1d4dfa)==('call','dword ptr [eax + 0x174]') and
            ins(0x1d4df0)==ins(0x1d4e02)==ins(0x1d4e0e)==('push','eax') and
            ins(0x1d4e03)==('call','0x4a7af0'),'bad cell visitor selection')
    require(ins(0x431ea)==('mov','edi, dword ptr [esp + 0x20]') and
            ins(0x431ee)==('test','edi, edi') and ins(0x431f0)==('je','0x44324f') and
            ins(0x431fb)==('jne','0x44322e') and
            ins(0x4322e)==('mov','edx, dword ptr [esp + 0x24]') and
            [ins(r) for r in (0x4323a,0x4323f,0x43240,0x43245,0x43246,0x43247)]==
            [('push',reg) for reg in ('edx','edi','eax','ecx','edx','eax')] and
            ins(0x4324a)==('call','0x4c4040') and ins(0x43251)==('ret','0x1c'),
            'bad cell visitor forwarding')
    require(ins(0xc4041)==('mov','eax, dword ptr [esp + 0x18]') and
            ins(0xc4127)==('mov','eax, dword ptr [esp + 0x2c]') and
            ins(0xc412b)==('push','eax') and ins(0xc412c)==('push','esi') and
            ins(0xc412d)==('call','dword ptr [esp + 0x30]') and
            ins(0xc4131)==('add','esp, 8') and ins(0xc4134)==('test','al, al') and
            ins(0xc4136)==('jne','0x4c4159') and ins(0xc4156)==('ret','0x18'),
            'bad cell predicate call')
    targets=[]
    for pc,reg,fail in ((0x2314c0,'edi',0x231578),(0x231580,'ebx',0x23163a)):
        def decode(start,n):
            return [i[2:] for i in image.md.disasm_lite(image.data[start:start+n],BASE+start)]
        require(decode(pc,25)==[
            ('push',reg),('mov',reg+', dword ptr [esp + 0xc]'),('test',reg+', '+reg),
            ('je',hex(BASE+fail)),('mov','eax, dword ptr ['+reg+']'),('push','0'),
            ('mov','ecx, '+reg),('call','dword ptr [eax + 0x198]')] and
            decode(fail,4)==[('xor','al, al'),('pop',reg),('ret','')],
            'bad cell predicate context')
        targets.append(pc)
    return targets


def actor_pair_selector(image,row,ins):
    from tools.analyze.evidence import word
    require(int(row['sourceRva'],16)==0x6f98a and
            [ins(p) for p in (0x6f94b,0x6f952,0x6f956,0x6f964,0x6f966,0x6f968,0x6f96b,0x6f96d,
                              0x6f96f,0x6f976,0x6f979,0x6f980,0x6f984,0x6f98a,0x6f9a1)]==[
        ('mov','edi, 0x11'),('mov','dword ptr [esp + 0x24], edi'),
        ('mov','dword ptr [esp + 0x20], 1'),('cmp','eax, ebx'),('je','0x46f9a1'),
        ('mov','eax, dword ptr [eax + 8]'),('cmp','eax, ebx'),('je','0x46f9a1'),
        ('movsx','eax, byte ptr [eax + 0x90]'),('cmp','eax, 3'),
        ('mov','ecx, dword ptr [eax*4 + 0xab4258]'),('mov','dword ptr [esp + 0x1c], ecx'),
        ('ja','0x47015a'),('jmp','dword ptr [eax*4 + 0x470174]'),
        ('mov','ecx, dword ptr [0xad51d4]')],'bad actor selector')
    targets=[word(image.data,0x70174+i*4)-BASE for i in range(4)]
    require(targets==[0x6f991,0x6f991,0x6f998,0x6f998] and
            [word(image.data,0x6b4258+i*4) for i in range(4)]==[2,3,2,3] and
            [(m,s) for _,_,m,s in image.md.disasm_lite(image.data[0x6f991:0x6f9a1],0x46f991)]==[
        ('mov','edi, 0xe'),('jmp','0x46f99d'),('mov','edi, 0x10'),
        ('mov','dword ptr [esp + 0x20], edi')],'bad actor selector tables')
    return sorted(set(targets))


def save_file_mode(image,row,ins):
    from tools.analyze.evidence import word
    require(int(row['sourceRva'],16)==0x5c1aa and
            [ins(p) for p in (0x5bf2b,0x5bf5a,0x5bf5d,0x5bf63,0x5bfc3,0x5bfc5,
                              0x5c198,0x5c19f,0x5c1a6,0x5c1aa)]==[
        ('mov','ebp, dword ptr [esp + 0x644]'),('cmp','ebp, 3'),('ja','0x45c317'),
        ('jmp','0x45c1aa'),('test','ebp, ebp'),('jne','0x45bf5a'),
        ('mov','ebp, dword ptr [esp + 0x64c]'),('mov','ebx, dword ptr [esp + 0x644]'),
        ('mov','edi, dword ptr [esp + 0x10]'),('jmp','dword ptr [ebp*4 + 0x45c340]')],'bad save file selector')
    targets=[word(image.data,0x5c340+4*i)-BASE for i in range(4)]
    require(targets==[0x5c1b1,0x5c2b4,0x5c30c,0x5c317] and
            image.data[0x5f6b68:0x5f6b71]==b'autosave\0' and
            image.data[0x5f6b74:0x5f6b79]==b'.bak\0','bad save file table')
    def ops(a,b):
        return [(m,s) for _,_,m,s in image.md.disasm_lite(image.data[a:b],BASE+a)]
    for start,mode,reg in [(0x5c276,1,'edx'),(0x5c2b4,0,'ecx')]:
        require(ops(start,start+10)==[('push','0x154'),('call','0x401ea0')] and
                ops(start+32,start+56)==[('push','0'),('push','0x20000'),('push',str(mode)),
                  ('lea',reg+', [esp + 0x22c]'),('push',reg),('mov','ecx, eax'),
                  ('call','0x42f170')],'bad save stream mode')
    require(ops(0x5c30c,0x5c319)==[('mov','eax, dword ptr [ebx]'),('push','0'),('push','0'),
            ('mov','ecx, ebx'),('call','dword ptr [eax + 0x18]'),('mov','eax, ebx')],'bad existing save stream')
    return targets[:3]


def save_header(image,row,ins):
    from tools.analyze.evidence import word
    require(int(row['sourceRva'],16)==0x5fc10 and
            [ins(p) for p in (0x5fc00,0x5fc02,0x5fc07,0x5fc10,0x5fc13,
                              0x2f1ac,0x2f1b9,0x2eb3f,0x2eb44,0x2eb4b)]==[
        ('push','0xc'),('push','0x9f4bdc'),('push','edi'),('call','dword ptr [edi + 8]'),
        ('add','esp, 0x14'),('mov','dword ptr [esi], 0x9f216c'),
        ('mov','dword ptr [esi + 8], 0x42eb70'),('call','0x70a3e0'),
        ('add','dword ptr [esi + 0x148], eax'),('ret','8')] and
            image.data[0x5f4bdc:0x5f4be8]==b'TES4SAVEGAME' and
            word(image.data,0x5f21a8)==0x42eb30,'bad save header dispatch')
    require([(m,s) for _,_,m,s in image.md.disasm_lite(image.data[0x2eb70:0x2eb84],0x42eb70)]==[
        ('mov','edx, dword ptr [esp + 0xc]'),('mov','ecx, dword ptr [esp + 4]'),
        ('mov','eax, dword ptr [ecx]'),('push','edx'),('mov','edx, dword ptr [esp + 0xc]'),
        ('push','edx'),('call','dword ptr [eax + 0x3c]'),('ret','')],'bad save write callback')
    return [0x2eb70]
