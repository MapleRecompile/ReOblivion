"""Evidence for the 1.0.228 Havok world construction path."""
from tools.analyze.pe import BASE, require
from tools.analyze.evidence import DATA, TEXT, inside, word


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
