"""Evidence for indirect calls in the statically linked math runtime."""
from tools.analyze.pe import BASE, require
from tools.analyze.evidence import word


def fmod_handlers(image,row,ins):
    # FXAM status bits of ST(0) and ST(1) index the same byte map.
    # XLAT returns byte offsets. AH contributes the row and AL the column.
    site=int(row['sourceRva'],16)
    require(site==0x569d91 and [ins(a) for a in (0x56133a,0x56133f,0x569a3b,0x569a47,
            0x569d2f,0x569d34,0x569d3d,0x569d4a,0x569d4c,0x569d52,0x569d55,0x569d5b,
            0x569d5d)]==[
        ('mov','edx, 0xad3430'),('jmp','0x969a20'),('call','0x969d07'),('call','0x969aea'),
        ('mov','ebx, 0xad3cac'),('fxam',''),('fnstsw','word ptr [ebp - 0xa0]'),
        ('fxch','st(1)'),('mov','cl, byte ptr [ebp - 0x9f]'),('fxam',''),
        ('fnstsw','word ptr [ebp - 0xa0]'),('fxch','st(1)'),
        ('mov','ch, byte ptr [ebp - 0x9f]')],'bad fmod descriptor or classification')
    require([ins(a) for a in (0x569d63,0x569d65,0x569d67,0x569d69,0x569d6b,0x569d6d,
            0x569d6e,0x569d70,0x569d72,0x569d74,0x569d76,0x569d78,0x569d7a,0x569d7b,
            0x569d7d,0x569d7f,0x569d81,0x569d84,0x569d8a,0x569d8c,0x569d8e,site)]==[
        ('shl','ch, 1'),('sar','ch, 1'),('rol','ch, 1'),('mov','al, ch'),('and','al, 0xf'),
        ('xlatb',''),('mov','ah, al'),('shl','cl, 1'),('sar','cl, 1'),('rol','cl, 1'),
        ('mov','al, cl'),('and','al, 0xf'),('xlatb',''),('shl','ah, 1'),('shl','ah, 1'),
        ('or','al, ah'),('movsx','eax, al'),('and','ecx, 0x404'),('mov','ebx, edx'),
        ('add','ebx, eax'),('add','ebx, 0x10'),('jmp','dword ptr [ebx]')],'bad fmod table selector')
    data=image.data
    require(data[0x6d3430:0x6d3436]==b'\x04fmod\0' and
            data[0x6d3cac:0x6d3cbc]==bytes([8,4,8,8,8,4,8,8,0,4,12,8,0,4,12,8]),
            'bad fmod name or FXAM byte map')
    targets=[word(data,0x6d3440+4*i)-BASE for i in range(16)]
    require(targets==[0x561344,0x569e46,0x569ddf,0x569e46,
                      0x569da4,0x569e46,0x569ddf,0x569e46,
                      0x569ddd,0x569ddd,0x569e07,0x569ddd,
                      0x569e46,0x569e46,0x569ddf,0x569e46],'bad fmod class table')
    return sorted(set(targets))
