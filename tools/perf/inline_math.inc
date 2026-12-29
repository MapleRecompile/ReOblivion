// Inputs are validated guest offsets. Keep all reads ahead of the first
// store so arbitrary partial overlaps and retries both preserve source data.
// Match d3dx_math.mjs: f64 for arithmetic, one f32 rounding at publication.
static inline double mathRead(U p) {
    return (double)__builtin_bit_cast(float,load(p));
}
static inline void mathWrite(U p,double v) {
    put(p,__builtin_bit_cast(U,(float)v));
}

static inline U inlineMath(U op,U out,U a,U b) {
#pragma clang fp contract(off)
    if (op<1 || op>6) return 0;
    out+=guest;
    a+=guest;
    b+=guest;
    if (op==3) {
        // Transpose raw words, including sign bits and signaling NaNs.
#define READ_ROW(i) const U t##i##0=load(a+16*i),t##i##1=load(a+16*i+4), \
                            t##i##2=load(a+16*i+8),t##i##3=load(a+16*i+12)
        READ_ROW(0); READ_ROW(1); READ_ROW(2); READ_ROW(3);
#undef READ_ROW
#define COLUMN(i) put(out+16*i,t0##i); put(out+16*i+4,t1##i); \
                  put(out+16*i+8,t2##i); put(out+16*i+12,t3##i)
        COLUMN(0); COLUMN(1); COLUMN(2); COLUMN(3);
#undef COLUMN
        return 1;
    }
    if (op<=2) {
        // A homogeneous vector multiplies only the first row. Keep the
        // four independent dot products left associative, without FMA.
#define DOT(i,j) (mathRead(a+16*i)*mathRead(b+4*j) + \
                  mathRead(a+16*i+4)*mathRead(b+16+4*j) + \
                  mathRead(a+16*i+8)*mathRead(b+32+4*j) + \
                  mathRead(a+16*i+12)*mathRead(b+48+4*j))
#define ROW(i) const double r##i##0=DOT(i,0),r##i##1=DOT(i,1), \
                            r##i##2=DOT(i,2),r##i##3=DOT(i,3); \
               if (!__builtin_isfinite(r##i##0) || !__builtin_isfinite(r##i##1) || \
                   !__builtin_isfinite(r##i##2) || !__builtin_isfinite(r##i##3)) return 0
#define STORE(i) mathWrite(out+16*i,r##i##0); mathWrite(out+16*i+4,r##i##1); \
                 mathWrite(out+16*i+8,r##i##2); mathWrite(out+16*i+12,r##i##3)
        ROW(0);
        if (op==1) {
            ROW(1); ROW(2); ROW(3);
            STORE(1); STORE(2); STORE(3);
        }
        STORE(0);
#undef STORE
#undef ROW
#undef DOT
        return 1;
    }
    const double x=mathRead(a),y=mathRead(a+4),z=mathRead(a+8);
    double u,v,w;
    if (op==6) {
        const double length=__builtin_sqrt(x*x+y*y+z*z);
        const double scale=length==0?0:1/length;
        u=x*scale; v=y*scale; w=z*scale;
    } else {
#define XYZ(i) (x*mathRead(b+4*i)+y*mathRead(b+16+4*i)+z*mathRead(b+32+4*i))
        u=XYZ(0); v=XYZ(1); w=XYZ(2);
        if (op==5) {
            const double h=XYZ(3)+mathRead(b+60);
            if (!__builtin_isfinite(h) || h==0) return 0;
            u=(u+mathRead(b+48))/h;
            v=(v+mathRead(b+52))/h;
            w=(w+mathRead(b+56))/h;
        }
#undef XYZ
    }
    if (!__builtin_isfinite(u) || !__builtin_isfinite(v) || !__builtin_isfinite(w)) return 0;
    mathWrite(out,u); mathWrite(out+4,v); mathWrite(out+8,w);
    return 1;
}
