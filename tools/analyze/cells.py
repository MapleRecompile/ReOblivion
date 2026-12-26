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
