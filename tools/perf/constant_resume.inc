// Only for the pinned 1.0.228 unshared guest and real D3D9 slots.
// Resume immediately after a successful Set*ShaderConstantF callback.
// A miss MUST leave the original run(budget) able to replay the whole path.
static U GLOBAL resume_on;
static volatile U GLOBAL resumed, declined;
EXPOSE(resumeMode) void resumeMode(U on) { resume_on=on!=0; }
EXPOSE(resumeCount) U resumeCount(U i) { U a=resumed,b=declined; return i?b:a; }

static inline U away(U p,U n,U stack) {
    // Exclude the complete stack output interval, including unaligned aliases.
    return p>=65536 && p<=bytes-n && (p+n<=stack-20 || p>=stack+68);
}

static inline U next_constant(U budget,U stack,U from) {
    U hooks=guest+bytes;
    if (budget<11 || bytes!=0x40000000 || hooks!=1080994624 || regs!=1080994712 ||
        (load(hooks+4)|load(hooks+8)|load(hooks+12)) ||
        load(last)!=(from==0x933ae5?0x933ac4:0x933af8) ||
        load(regs)>>31 || stack<65556 || stack>bytes-68) return 0;

    U owner=load(regs+24);
    if (!away(owner,44,stack)) return 0;
    U index=load(guest+stack+16)+1;
    U count=load(guest+owner+20)>>16;
    if (!index || index>=count) return 0;
    U table=load(guest+owner+16),cell=table+index*4;
    if (table<65536 || cell<table || !away(cell,4,stack)) return 0;
    U item=load(guest+cell);
    if (!away(item,52,stack) || !(load(guest+item+8)&255) ||
        load(guest+item+20)>>28!=1) return 0;
    U stage=load(guest+item+24),slot=load(guest+item+28);
    // 10 or 11 translated blocks, plus one budget unit for NeedsHost.
    if ((stage!=1 && stage!=2) || slot==~0u || budget<10+stage) return 0;
    U device=load(guest+owner+40);
    if (!away(device,4,stack)) return 0;
    U vt=load(guest+device),offset=stage==1?0x178:0x1b4;
    U vertex=*(volatile U GLOBAL*)&vs,pixel=*(volatile U GLOBAL*)&ps;
    U stub=stage==1?vertex:pixel;
    if (!away(vt,offset+4,stack) || stub<0xce0000 || stub>=0xcf0000 ||
        (stub&15) || load(guest+vt+offset)!=stub) return 0;
    U data=load(guest+item+48),amount=load(guest+item+32);
    U esp=guest+stack;
    put(esp+16,index); put(esp+64,slot);
    put(esp-4,amount); put(esp+60,data);
    put(esp-8,data); put(esp-12,slot); put(esp-16,device);
    put(esp-20,stage==1?0x933ae5:0x933b19);
    put(regs,vt); put(regs+4,device); put(regs+8,slot);
    put(regs+16,stack-20); put(regs+32,stub);
    // Equal CMP, then MOV, PUSH and indirect CALL. Preserve DF and misc.
    put(regs+36,0); put(regs+40,1); put(regs+44,0);
    put(regs+48,0); put(regs+52,1); put(regs+56,0);
    put(last,stage==1?0x933ac4:0x933af8);
    return 1;
}
