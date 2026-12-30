#if defined(__wasm__)
/* Freestanding struct copies for the active fragment list. */
void *memcpy(void *dst,const void *src,__SIZE_TYPE__ size){
    unsigned char *to=dst;
    const unsigned char *from=src;
    while(size--)*to++=*from++;
    return dst;
}
#endif
typedef unsigned int uint;
typedef struct { float x,y,z; } V;
static V v(float x,float y,float z){ V a={x,y,z};return a; }
static V add(V a,V b){ return v(a.x+b.x,a.y+b.y,a.z+b.z); }
static V sub(V a,V b){ return v(a.x-b.x,a.y-b.y,a.z-b.z); }
static V mul(V a,float t){ return v(a.x*t,a.y*t,a.z*t); }
static float dot(V a,V b){ return a.x*b.x+a.y*b.y+a.z*b.z; }
static V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static float len(V a){return __builtin_sqrtf(dot(a,a));}
static V unit(V a){return mul(a,1/(len(a)+.00000000001f));}
static float max(float a,float b){return a>b?a:b;}
static float min(float a,float b){return a<b?a:b;}
static float clamp(float x,float a,float b){return min(max(x,a),b);}
static float sat(float x){return clamp(x,0,1);}
static float ease(float x){x=sat(x);return x*x*(3-2*x);}
static float ab(float a){return __builtin_fabsf(a);}
#define PI 3.14159265f
#define TAU 6.28318531f
static float sn(float x){
    x-=TAU*__builtin_floorf(x/TAU+.5f);
    float a=1.273239545f*x-.405284735f*x*ab(x);
    return a*(.775f+.225f*ab(a));
}
static float cs(float x){return sn(x+PI/2);}
static uint seed;
static float rand01(void){
    seed^=seed<<13; seed^=seed>>17; seed^=seed<<5;
    return (seed>>8)*(1.f/16777216);
}
static float noise(void){return rand01()*2-1;}
void sfx(int type);
