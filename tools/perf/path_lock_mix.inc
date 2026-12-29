// Count only committed cache hits on the shared extra-data lock.
// Read the first tag as the continuation would, after mirror publication.
static volatile Counter GLOBAL mix_extra,mix_filter,mix_count,mix_third;
static volatile Counter GLOBAL mix_lookup,mix_empty,mix_first,mix_other;
EXPOSE(lockMix) Counter lockMix(U i) {
    Counter a=mix_extra,b=mix_filter,c=mix_count,d=mix_third;
    Counter e=mix_lookup,f=mix_empty,g=mix_first,h=mix_other;
    return i==0?a:i==1?b:i==2?c:i==3?d:i==4?e:i==5?f:i==6?g:h;
}

static inline U first_tag(U stack) {
    U obj=load(regs+12);
    if (obj<65536 || obj>bytes-8) return 0;
    U node=load(guest+obj+4);
    if (!node) return 1;
    if (node<65536 || node>bytes-5 || stack>bytes-21) return 0;
    return *(unsigned char*)(guest+node+4)==*(unsigned char*)(guest+stack+20) ? 2 : 3;
}

static __attribute__((noinline)) void observe_mix(U target,U stack) {
    mix_extra++;
    mix_filter+=target==0x41e5d2;
    mix_count+=target==0x41cb73;
    mix_third+=target==0x41e513;
    if (target==0x41cd8e) {
        mix_lookup++;
        U kind=first_tag(stack);
        mix_empty+=kind==1;
        mix_first+=kind==2;
        mix_other+=kind==3;
    }
}
