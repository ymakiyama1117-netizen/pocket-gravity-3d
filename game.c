/* Pocket Gravity. All distances in centimetres. No C runtime required. */
#include "models.h"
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
static V unit(V a){return mul(a,1/(len(a)+.00001f));}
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
static V yaw(V d,float a){return v(cs(a)*d.x+sn(a)*d.z,d.y,cs(a)*d.z-sn(a)*d.x);}
void sfx(int type);
typedef struct { int kind; V pos; } Toy;
static const Toy toys[]={
    {0,{2.72f,.1f,.2f}}, {1,{-2.68f,.52f,-.93f}}, {0,{.2f,1.9f,-3.1f}},
    {0,{-1.92f,-1.4f,1.6f}}, {1,{3.65f,-1.82f,2.65f}},
    {0,{-5.25f,2.2f,1.6f}}, {1,{-5.6f,-2.5f,-.8f}}, {0,{2.1f,-2.95f,-2}},
    {2,{5.35f,2.35f,-1.8f}}, {3,{-5.65f,.9f,-5.1f}},
    {3,{1.15f,-1.9f,5.05f}}, {2,{-4.6f,-3.2f,4.6f}},
    {4,{7.9f,-4.3f,-3.1f}}, {4,{-8.4f,4.05f,2.1f}},
    {5,{1.85f,6.6f,-7.35f}}
};
#define COUNT ((int)(sizeof(toys)/sizeof(toys[0])))
static const float sizes[]={1.52f,1.63f,2.87f,2.92f,4.52f,8.65f};
static const float mass[]={.49f,.79f,2.25f,2.68f,5.35f,20.5f};
static const float gate[]={1,1,1.60f,1.60f,2.8f,4.2f};
static const float goals[]={1,1.6f,2.8f,4.2f};
static const char *names[]={"ほし","りんご","エイリアン","あひる","ロケット","土星"};
typedef struct {
    V origin,kick,pos,trail;
    V radial,tangent,axial;
    float delay,duration,age,angle,spin,edge,m,ring;
    uint color;
} Shard;
#define MAX_SHARDS 19400
static Shard shards[MAX_SHARDS];
static int n, broken[COUNT],eaten,level,won,mute,started,paused,closest;
static float clock_s,play_s,finish_s,diam,area,cam,pulse,chime,notice,burst,warning;
static V player,vel,focus;
static float W,H,scale,focal;
static int touch;
static float strength(int k){return diam*.61f+sizes[k]*.46f+.56f;}
static float turn(int i){return .43f*sn(i*3.9f+clock_s*.62f+.6f);}
static int available(int k){return diam>=gate[k];}
static void shatter(int i){
    int k=toys[i].kind, start=offsets[k],end=offsets[k+1];
    /* Split each voxel in two along each axis, preserving total mass. */
    int div=2, count=(end-start)*div*div*div;
    if(n+count>MAX_SHARDS)return;
    float edge=sizes[k]/spans[k],a=turn(i);
    broken[i]=1;burst=1;
    sfx(0);
    for(int j=start;j<end;j++){
        Cell c=cells[j];
        for(int t=0;t<div*div*div;t++){
            V local=mul(v(c.x,c.y,c.z),.5f);
            if(div==2)local=add(local,v((t&1)?.25f:-.25f,(t&2)?.25f:-.25f,(t&4)?.25f:-.25f));
            V rel=yaw(mul(local,edge),a);
            Shard *s=&shards[n++];
            s->pos=add(toys[i].pos,rel);
            s->origin=sub(s->pos,player);
            s->trail=s->pos;
            s->kick=mul(add(mul(unit(rel),.5f),v(noise(),noise(),noise())),.16f*sizes[k]+.14f);
            s->angle=a; s->spin=noise()*4.5f;
            s->age=0; s->edge=edge/div;
            s->m=mass[k]/count;
            s->color=palette[c.color];
            float away=dot(rel,unit(sub(toys[i].pos,player)))/sizes[k];
            s->delay=.18f+(1.16f+.10f*k)*sat(.08f+.84f*rand01()+away*.4f);
            s->duration=2.06f+.1f*k+noise()*.21f;
            /* Local inclined orbits, independent of approach direction.
               A separate tangent for every shard avoids a pole at +/-Y. */
            V axis=unit(v(.17f+noise()*.08f,.85f+noise()*.09f,.38f+noise()*.10f));
            V origin=add(s->origin,s->kick);
            s->axial=mul(axis,dot(origin,axis));
            V plane=sub(origin,s->axial);
            s->radial=len(plane)<.0001f?unit(cross(axis,v(1,0,0))):unit(plane);
            s->tangent=cross(axis,s->radial);
            s->ring=(1.77f+.14f*noise())*diam+sizes[k]*.19f;
        }
    }
}
/* Remain suspended for a staggered interval, then spiral into the moving
   sphere. A fragment only pays out when its centre crosses the horizon. */
static void stream(float dt){
    int hits=0;
    for(int i=0;i<n;){
        Shard *s=&shards[i];
        s->age+=dt;
        float flight=sat((s->age-s->delay)/s->duration);
        float radius=diam*.5f;
        V d=add(s->origin,mul(s->kick,ease(s->age/.2f)));
        if(flight>0){
            float t=flight;
            float theta=TAU*(.84f*s->duration+.014f*s->spin)*t*(.62f+.38f*t);
            float r=max(s->ring,diam*1.33f);
            r+=(.84f*radius-r)*t*(.64f+.36f*t);
            float entry=ease(t*6);
            r=dot(d,s->radial)*(1-entry)+r*entry;
            V orbit=add(mul(s->radial,cs(theta)),mul(s->tangent,sn(theta)));
            d=add(mul(orbit,r),mul(s->axial,1-ease(t*2.85f)));
        }
        /* Keep newly unlocked objects already overlapping the player
           just outside the event horizon as they spread out. */
        if(flight<.2f && len(d)<radius*1.06f)
            d=mul(len(d)>.001f?unit(d):s->radial,radius*1.06f);
        s->pos=add(player,d);
        s->trail=add(s->trail,mul(sub(s->pos,s->trail),dt*17));
        if(flight>0 && len(sub(s->pos,player))<=radius){
            area+=s->m;diam=__builtin_sqrtf(area);
            hits++;eaten++;
            shards[i]=shards[--n];
        }else i++;
    }
    if(hits){
        pulse=min(1,pulse+.13f*hits);
        if(chime<=0){
            sfx(1);
            chime=.048f;
        }
        if(level<3 && diam>=goals[level+1]){
            level++;notice=2.1f;
            sfx(2);
        }
        if(broken[COUNT-1] && !n && !won){
            won=1; finish_s=play_s;
            sfx(3);
        }
    }
}
static V controls(void);
static void release(void);
void restart(void){
    for(int i=0;i<COUNT;i++)broken[i]=0;
    n=level=won=eaten=paused=started=closest=0;
    clock_s=play_s=finish_s=notice=pulse=burst=chime=warning=0;
    player=vel=focus=v(0,0,0);
    area=diam=1;cam=11.4f;
    seed=19761;release();sfx(4);
}
static void step(float dt){
    if(paused)return;
    clock_s+=dt;
    if(won){
        cam+=(11.4f+(diam-1)*4.25f-cam)*dt*3.15f;
        pulse=max(0,pulse-2*dt);return;
    }
    chime-=dt;notice-=dt;warning-=dt;
    pulse=max(0,pulse-3.5f*dt);burst=max(0,burst-2*dt);
    V wish=controls();
    if(len(wish)>.02f)started=1;
    if(started)play_s+=dt;
    wish=mul(wish,(2.62f+.95f*diam)/max(1,len(wish)));
    vel=add(vel,mul(sub(wish,vel),min(1,dt*13)));
    player=add(player,mul(vel,dt));
    player.x=clamp(player.x,-12,12);
    player.z=clamp(player.z,-11,10);
    player.y=clamp(player.y,-7,9);
    float best=1000;closest=-1;
    for(int i=0;i<COUNT;i++){
        if(broken[i])continue;
        int k=toys[i].kind;
        float dist=len(sub(toys[i].pos,player));
        if(!available(k)){
            if(dist<strength(k))warning=.4f;
            continue;
        }
        if(dist<=strength(k)){shatter(i);continue;}
        float score=dist-strength(k);
        if(level==3 && k==5)score=-1;
        if(score<best){best=score;closest=i;}
    }
    stream(dt);
    /* Exponential lag per substep. Field of view stays unchanged. */
    float target=11.4f+(diam-1)*4.25f;
    cam+=(target-cam)*dt*3.15f;
    focus=add(focus,mul(sub(player,focus),dt*7.5f));
}
#include "render.h"
#include "ui.h"
#include "audio.h"
void frame(float dt){
    dt=clamp(dt,0,.10f);
    while(dt>0){
        float h=min(dt,1.f/120);step(h);dt-=h;
    }
    render();
    hud();
}
