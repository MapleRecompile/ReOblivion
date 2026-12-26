"""Check original script dispatch records for the locked English executable."""
import hashlib
from tools.analyze.evidence import DATA, RDATA, TEXT, inside, word
from tools.analyze.pe import BASE, require


def script_events(image,row,ins):
    # Opcode 0x10 uses a signed 16-bit event ID, not a console command.
    require(ins(0x10c288)==('cmp','ebx, 0x10') and ins(0x10c2ac)==('jne','0x50c40d') and
            ins(0x10c2b2)==('movsx','ecx, word ptr [edi + eax]') and
            ins(0x10c2b6)==('test','ecx, ecx') and ins(0x10c2bf)==('jl','0x50cbcf') and
            ins(0x10c2c5)==('cmp','ecx, 0x1f') and ins(0x10c2c8)==('jge','0x50cbcf') and
            ins(0x10c2d5)==('lea','eax, [ecx + ecx*4]') and ins(0x10c2d8)==('shl','eax, 3'),
            'bad event index or stride')
    site=int(row['sourceRva'],16)
    require(site==0x10c2e1 and ins(site)==('mov','ebx, dword ptr [eax + 0xab6a20]') and
            ins(0x10c2db)==('mov','ecx, dword ptr [eax + 0xab6a1c]') and
            ins(0x10c36d)==('test','ebx, ebx') and ins(0x10c36f)==('je','0x50c3e7') and
            ins(0x10c386)==('call','ebx') and ins(0x10c388)==('add','esp, 0x20'),'bad event call')
    names=('GameMode MenuMode OnActivate OnAdd OnEquip OnUnequip OnDrop OnYield_unused OnHit '
           'OnHitWith OnDeath OnMurder OnKnockout OnAlarm OnAlarmVictim OnPackageStart OnPackageDone '
           'ScriptEffectStart ScriptEffectFinish ScriptEffectUpdate OnPackageChange OnLoad '
           'OnMagicEffectHit OnSell OnTrigger OnStartCombat OnTriggerActor OnTriggerMob '
           'OnActorEquip OnActorUnequip OnReset').split()
    handlers=[0x4fab70,0x4fab10,0x4fd880,0x4fd600,0x4fd700,0x4fd780,0x4fd800,0x4fd900,
              0x4fd940,0x4fd9c0,0x4fda40,0x4fdb40,0x4fdbc0,0x4fdc00,0x505b70,0x4fdce0,
              0x4fdd60,0x4fab90,0x4fabc0,0x4fabf0,0x4fdde0,0x4fde60,0x4fdee0,0x4fd680,
              0x4fdf60,0x4fdac0,0x4fdfe0,0x4fe060,0x4fd700,0x4fd780,0x4fdea0]
    table=0x6b6a08
    require(len(names)==len(handlers)==31 and inside(DATA,table,40*31),'bad event table size')
    for i,name in enumerate(names):
        p=table+i*40
        start=word(image.data,p)-BASE
        label=name.encode('ascii')+b'\0'
        require(inside(RDATA,start,len(label)) and image.data[start:start+len(label)]==label and
                word(image.data,p+8)==i and word(image.data,p+24)==handlers[i] and
                word(image.data,p+28)==0x4f3d90,'bad script event '+name)
    return sorted({va-BASE for va in handlers})


def script_commands(image,row,ins):
    # This is the 0x1000 script family only. The comparison excludes the
    # sentinel at 0x116b and the separate console table at 0x100.
    site=int(row['sourceRva'],16)
    require(site==0xf2b0c and ins(0xf2af5)==('cmp','ecx, 0x1000') and
            ins(0xf2afb)==('jl','0x4f2b13') and ins(0xf2afd)==('cmp','ecx, 0x116b') and
            ins(0xf2b03)==('jge','0x4f2b13') and
            ins(0xf2b05)==('lea','eax, [ecx + ecx*4 - 0x5000]') and
            ins(site)==('lea','eax, [eax*8 + 0xab8380]'),'bad script command index')
    require(ins(0xf12b2)==('call','0x4f2ad0') and ins(0xf12ba)==('test','eax, eax') and
            ins(0xf12bc)==('je','0x4f1240') and ins(0xf132e)==('mov','eax, dword ptr [eax + 0x18]') and
            ins(0xf1331)==('test','eax, eax') and ins(0xf1333)==('je','0x4f1352') and
            ins(0xf1349)==('call','eax') and ins(0xf134b)==('add','esp, 0x20') and
            ins(0xf134e)==('test','al, al'),'bad script execute call')
    table,count=0x6b8380,0x16b
    data=image.data
    require(inside(DATA,table,40*count),'invalid command range')
    methods=set()
    for i in range(count):
        p=table+40*i
        label=word(data,p)-BASE
        flags=word(data,p+16)
        params=flags>>16
        args=word(data,p+20)
        target=word(data,p+24)
        require(inside(RDATA,label,32) and 0<data[label:label+32].find(b'\0')<32 and
                word(data,p+8)==0x1000+i and flags&65535 in (0,1) and params<=5 and
                (inside(DATA,args-BASE,12*params) if params else args==0),'bad script command row')
        if i in (25,26,53,79):
            require(target==0,'unexpected script execute slot')
            continue
        require(inside(TEXT,target-BASE) and not target%16,'invalid command target')
        methods.add(target-BASE)
    require(len(methods)==354 and hashlib.sha256(data[table:table+40*count]).hexdigest()==row['tableSha256'],
            'changed script commands')
    # The condition evaluator indexes the same rows by a zero-based ID.
    # Admit +32 only for the 363 independently verified records above.
    # In particular GetScriptVariable and GetQuestVariable have no +24.
    require(ins(0x15e7df)==('movzx','eax, word ptr [esi + 8]') and
            ins(0x15e7e3)==('lea','eax, [eax + eax*4]') and ins(0x15e7e6)==('shl','eax, 3') and
            ins(0x15e7e9)==('mov','ecx, dword ptr [eax + 0xab83a0]') and
            ins(0x15e7ef)==('test','ecx, ecx') and ins(0x15e7f1)==('je','0x55e87e') and
            ins(0x15e7f7)==('mov','dl, byte ptr [eax + 0xab8390]') and
            ins(0x15e808)==('lea','edx, [esp + 0x10]') and
            [ins(i) for i in range(0x15e80c,0x15e810)]==[('push',r) for r in ('edx','eax','ebx','ebp')] and
            ins(0x15e810)==('call','ecx') and ins(0x15e812)==('add','esp, 0x10') and
            ins(0x15e815)==('test','al, al'),'bad condition dispatch')
    slots=[word(data,table+40*i+32) for i in range(count)]
    conditions={va-BASE for va in slots if va}
    require(slots[53]==slots[79]==0x4eb1c0 and len(conditions)==165 and
            all(inside(TEXT,r) and not r%16 for r in conditions),'bad condition targets')
    return sorted(methods|conditions)


def expression_operators(image,graph,ins):
    from tools.analyze.cfg import TABLE
    require(ins(0xe99cb)==('mov','eax, dword ptr [esp + 0x3c]') and
            ins(0xe99cf)==('add','eax, -2') and ins(0xe99d2)==('cmp','eax, 0xc') and
            ins(0xe99d5)==('mov','dword ptr [esp + 0x44], edx') and
            ins(0xe99d9)==('mov','dword ptr [esp + 0x48], esi') and
            ins(0xe99dd)==('ja','0x4e9fef') and
            ins(0xe99e3)==('jmp','dword ptr [eax*4 + 0x4ea224]'),'bad script operator guard')
    table=0xea224
    arms=[0xe99ea,0xe9a73,0xe9c7f,0xe9bfe,0xe9b7d,0xe9afc,0xe9d00,
          0xe9d6b,0xe9dbe,0xe9e16,0xe9e6e,0xe9ec7,0xe9ec7]
    require(not any(graph.sizes[table:table+52]) and
            [word(image.data,table+4*i)-BASE for i in range(13)]==arms,'bad operator table')
    # The default cleans two stack arguments and zeros the result. Other
    # arms join after cleanup or after both stores to preserve their answer.
    start,end=0xe9ffe,0xea04a
    require(start in graph.known and not any(graph.leaders[start+1:end]) and
            ins(start)==('add','esp, 8') and
            ins(0xea001)==('mov','byte ptr [esp + 0x10], 0') and
            ins(0xea006)==('mov','dword ptr [esp + 0x18], 0') and
            ins(0xea00e)==('mov','ecx, dword ptr [esp + 0x24]') and
            ins(0xea045)==('jmp','0x4ea130'),'bad script operator join')
    graph.known.remove(start)
    graph.sizes[start:end]=bytes(end-start)
    graph.leaders[start]=0
    graph.add(start,'operator-default',0xe9ff9)
    graph.sizes[table:table+52]=bytes([TABLE])*52
    for r in dict.fromkeys(arms):
        graph.add(r,'script-operators',0xe99e3)


def operand_tags(image,graph,ins):
    from tools.analyze.cfg import TABLE
    require(ins(0xf10f7)==('mov','eax, dword ptr [esi]') and
            ins(0xf10f9)==('mov','bl, byte ptr [eax + ebp]') and ins(0xf10fc)==('movsx','ecx, bl') and
            ins(0xf10ff)==('inc','eax') and ins(0xf1100)==('add','ecx, -0x47') and
            ins(0xf1103)==('cmp','ecx, 0x33') and ins(0xf1106)==('mov','dword ptr [esi], eax') and
            ins(0xf1108)==('ja','0x4f129d') and
            ins(0xf110e)==('movzx','edx, byte ptr [ecx + 0x4f13bc]') and
            ins(0xf1115)==('jmp','dword ptr [edx*4 + 0x4f13ac]') and
            ins(0xf129d)==('cmp','bl, 0x58'),'bad operand tag guard')
    table,index,end=0xf13ac,0xf13bc,0xf13f0
    tags={ord('G'):0,ord('Z'):0,ord('r'):0,ord('n'):1,ord('z'):2}
    targets=[0xf111c,0xf1252,0xf1274,0xf129d]
    require(not any(graph.sizes[table:end]) and
            image.data[index:end]==bytes(tags.get(i,3) for i in range(0x47,0x7b)) and
            [word(image.data,i)-BASE for i in range(table,index,4)]==targets,'bad script operand tags')
    for r,length,op,arg in [(0xf1120,3,'add','eax, 2'),(0xf125d,3,'add','eax, 4'),
                            (0xf1284,3,'add','dword ptr [esi], 8')]:
        require(list(image.md.disasm_lite(image.data[r:r+length],BASE+r))==[(BASE+r,length,op,arg)],
                'bad operand width')
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for r in targets[:-1]:
        graph.add(r,'operand-tags',0xf1115)


def alarm_masks(image,graph,ins):
    from tools.analyze.cfg import TABLE
    # OnAlarm is event 13. MOV sets the fallback mask without changing
    # the flags from the unsigned comparison of (argument - 2) with 4.
    site,table=0xfdc65,0xfdcc4
    require(word(image.data,0x6b6a08+13*40+24)==0x4fdc00 and
            ins(0xfdc42)==('call','0x4f13f0') and ins(0xfdc4c)==('jne','0x4fdc54') and
            ins(0xfdc54)==('mov','ecx, dword ptr [esp + 8]') and
            ins(0xfdc58)==('add','ecx, -2') and ins(0xfdc5b)==('cmp','ecx, 4') and
            ins(0xfdc5e)==('mov','eax, 0x10000') and ins(0xfdc63)==('ja','0x4fdc8d') and
            ins(site)==('jmp','dword ptr [ecx*4 + 0x4fdcc4]') and
            not any(0xfdc5b<r<=site for r in graph.direct) and
            ins(0xfdca6)==('push','eax') and ins(0xfdcaa)==('call','0x4f1af0'),
            'bad OnAlarm mask guard')
    targets=[0xfdc6c+7*i for i in range(5)]
    require(not any(graph.sizes[table:table+20]) and not any(graph.leaders[table:table+20]) and
            [word(image.data,table+4*i)-BASE for i in range(5)]==targets,'bad OnAlarm mask table')
    for i,r in enumerate(targets):
        end=targets[i+1] if i<4 else 0xfdc8d
        expected=[('mov',f'eax, {1<<(17+i):#x}')]
        if i<4:
            expected.append(('jmp','0x4fdc8d'))
        require([op[2:] for op in image.md.disasm_lite(image.data[r:end],BASE+r)]==expected,
                'bad OnAlarm mask')
    graph.sizes[table:table+20]=bytes([TABLE])*20
    for r in targets:
        graph.add(r,'alarm-masks',site)


def procedure_results(image,graph,ins):
    import struct
    from tools.analyze.cfg import TABLE
    site,table,default=0xecbf2,0xecdb8,0xecd8c
    # GetCurrentAIProcedure uses an intermediate lookup. POP EBX changes
    # neither the EAX index nor the flags used by JA.
    require(ins(0xecbde)==('mov','ecx, dword ptr [edi*4 + 0xac03f8]') and
            ins(0xecbe5)==('mov','eax, dword ptr [ecx + eax*4]') and
            ins(0xecbe8)==('cmp','eax, 0x2c') and ins(0xecbeb)==('pop','ebx') and
            ins(0xecbec)==('ja','0x4ecd8c') and ins(site)==('jmp','dword ptr [eax*4 + 0x4ecdb8]') and
            not any(0xecbe8<r<=site for r in graph.direct) and
            ins(default)==('fld','qword ptr [0xa04bd8]') and
            ins(0xecd92)==('fstp','qword ptr [esi]'),'bad procedure result guard')
    results=[0,7,1,2,8,10,11,12,14,13,16,18,4,3,19,15,5,20,9,-1,6,-1,21,22,23,24,
             25,26,-1,27,28,29,30,31,32,33,34,35,36,37,38,39,40,-1,17]
    end=table+4*len(results)
    require(not any(graph.sizes[table:end]) and not any(graph.leaders[table:end]),
            'occupied procedure table')
    targets=[]
    for i,value in enumerate(results):
        r=word(image.data,table+4*i)-BASE
        require(0xecbf9<=r<=default and (r==default)==(value==-1),'bad procedure arm')
        literal=word(image.data,r+2)-BASE
        require(image.data[r:r+2]==b'\xdd\x05' and inside(RDATA,literal,8) and
                struct.unpack_from('<d',image.data,literal)[0]==value,'bad procedure constant')
        if r!=default:
            require(next(image.md.disasm_lite(image.data[r+6:r+11],BASE+r+6),())[2:]==
                    ('jmp','0x4ecd92'),'bad procedure return')
            targets.append(r)
    graph.sizes[table:end]=bytes([TABLE])*(end-table)
    for r in targets:
        graph.add(r,'procedure-results',site)
