/* Pocket Gravity / From pencil lead to a sun.
   All simulation, mesh building, input interpretation, UI and PCM are C. */
#include "math3.h"
#if defined(__wasm__)
void *memset(void *dst,int value,__SIZE_TYPE__ size){
    unsigned char *p=dst;
    while(size--)*p++=(unsigned char)value;
    return dst;
}
#endif
#include "world.h"
typedef struct {
    V origin,kick,pos,trail;
    V radial,tangent,axial;
    float delay,duration,age,angle,spin,edge,m,ring;
    uint color;
} Shard;
#define MAX_SHARDS 19400
static Shard shards[MAX_SHARDS];
static int n,eaten,won,mute,started,paused,closest,nextBig,active,advance;
static double area;
static float clock_s,play_s,finish_s,diam,cam,pulse,chime,notice,burst,warning,spinTime;
static float zoom,arrival,previousGate;
static V player,vel,focus;
static float W,H,scale,focal;
static int touch;
static float worldMetres(void){return stage==0?.01f:stage==1?1:1000;}
static float pull(void){
    return stage==0?1.33f*diam+.98f:stage==3?1.21f*diam:1.12f*diam;
}
static float cameraGoal(void){
    if(stage==0)return 16+5.85f*diam+6/(diam+.4f);
    if(stage==1)return 5.4f+6.75f*diam;
    if(stage==2)return 4.9f*diam+.36f;
    if(stage==3)return 12900+3.55f*diam;
    return 7.2f*diam;
}
static int canTake(Item *o){
    if(o->gate>diam||!o->pieces||o->broken)return 0;
    if(o->land)return !items[earth].broken;
    return 1;
}
static V randomBall(void){
    V p;
    do{p=v(noise(),noise(),noise());}while(dot(p,p)>1);
    return p;
}
/* Sample each solid in its own local coordinates. The component's
   original pigment goes with it. Long, thin components use ordered
   slices so graphite, paint, wood and metal all remain recognizable. */
static V sample(Part *p,int j,int count,uint *color){
    *color=p->color&0xffffff;
    V h=p->half;
    if(p->shape==BALL){
        int kind=(int)(p->color>>24)-8;
        V local=randomBall();
        if(kind>0){
            local=unit(local);
            *color=(kind==1 && (sunk&earthId(local)))?oceanColor(local):planetColor(local,kind);
        }
        return add(p->p,v(local.x*h.x,local.y*h.y,local.z*h.z));
    }
    if(p->shape==ROD){
        float t=(j+rand01())/count;
        V d=sub(p->q,p->p),axis=unit(d);
        V right=unit(cross(axis,ab(axis.y)<.9f?v(0,1,0):v(0,0,1)));
        float r=(p->a*(1-t)+p->b*t)*__builtin_sqrtf(rand01()),a=TAU*rand01();
        return add(add(p->p,mul(d,t)),add(mul(right,r*sn(a)),mul(cross(right,axis),r*cs(a))));
    }
    float x=noise(),y=noise(),z=noise();
    if(p->shape==ROOF)x*=.5f*(1-y);
    return add(p->p,v(x*h.x,y*h.y,z*h.z));
}
static void piece(Item *o,V where,uint color,float size){
    Shard *s=&shards[n++];
    s->pos=where;s->origin=sub(where,player);
    s->trail=s->pos;
    V rel=sub(where,o->pos);
    float r=clamp(o->radius,.3f*diam,diam*4);
    s->kick=mul(add(mul(unit(rel),.56f),v(noise(),noise(),noise())),.16f*r+.15f*diam);
    s->angle=noise()*.25f;s->spin=noise()*4.5f;
    s->age=0;s->edge=clamp(size,diam*.046f,diam*.23f);
    s->m=o->gain*o->gain/o->pieces;
    s->color=color;
    float away=dot(rel,unit(sub(o->pos,player)))/max(o->radius,.001f);
    s->delay=.16f+1.25f*sat(.09f+.81f*rand01()+away*.24f);
    s->duration=2.10f+.08f*stage+noise()*.21f;
    V axis=unit(v(.17f+noise()*.08f,.86f+noise()*.09f,.43f+noise()*.10f));
    V origin=add(s->origin,s->kick);
    s->axial=mul(axis,dot(origin,axis));
    V plane=sub(origin,s->axial);
    s->radial=len(plane)<1e-6f?unit(cross(axis,v(1,0,0))):unit(plane);
    s->tangent=cross(axis,s->radial);
    s->ring=(1.7f+.12f*noise())*diam+r*.29f;
    if(stage==0)s->ring+=1.85f;
}
static void shatter(int id){
    Item *o=&items[id];
    if(n+o->pieces>MAX_SHARDS)return;
    o->broken=1;burst=1;active=id;sfx(0);
    if(o->land){
        sunk|=o->land;
        for(int i=0;i<o->pieces;i++){
            V d;
            int tries=0;
            do{d=unit(randomBall());}while(earthId(d)!=o->land&&++tries<800);
            if(tries>=800)d=earthCenter(o->land);
            piece(o,mul(d,6374),planetColor(d,1),165);
        }
        return;
    }
    float sum=0;
    for(int j=o->start;j<o->end;j++)sum+=__builtin_sqrtf(parts[j].weight);
    int emitted=0;float share=0;
    for(int j=o->start;j<o->end;j++){
        Part *p=&parts[j];
        share+=__builtin_sqrtf(p->weight);
        int count=(j+1==o->end?o->pieces:(int)(share*o->pieces/sum+.5f))-emitted;
        if(count<=0)continue;
        float edge=root3(p->weight/count)*.93f;
        for(int m=0;m<count;m++){
            uint c;
            V pos=sample(p,m,count,&c);
            piece(o,pos,c,edge*(.85f+.3f*rand01()));
        }
        emitted+=count;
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
            area+=s->m;diam=__builtin_sqrtf((float)area);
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

    }
}
static V controls(void);
static void release(void);
static void geometry(void);
static void enter(int s){
    makeStage(s);geometry();
    n=0;active=closest=nextBig=-1;
    advance=0;zoom=0;arrival=s?1:0;
    previousGate=diam;
    if(!s)player=v(0,1,0);
    else if(s==1)player=v(0,1.8f,0);
    else if(s==2)player=v(0,.10f,0);
    else if(s==3)player=v(0,4100,8530);
    else player=v(0,0,0);
    focus=player;vel=v(0,0,0);
    cam=cameraGoal()*(s?.85f:1);
    notice=s?2.2f:0;
    if(s)sfx(2);
}
void restart(void){
    n=won=eaten=paused=started=0;
    spinTime=clock_s=play_s=finish_s=notice=pulse=burst=chime=warning=0;
    area=diam=1;
    seed=19761;release();sfx(4);enter(0);
    closest=0;
}
static void bounds(void){
    float x,z,lo,hi;
    if(stage==0){x=238;z=202;lo=-71;hi=146;}
    else if(stage==1){x=70;z=76;lo=.12f;hi=90;}
    else if(stage==2){x=z=diam*9+1;lo=.002f;hi=diam*3+.35f;}
    else if(stage==3){x=z=12700;lo=-x;hi=x;}
    else{x=z=diam*7+70000;lo=-x;hi=x;}
    player.x=clamp(player.x,-x,x);player.y=clamp(player.y,lo,hi);
    player.z=clamp(player.z,-z,stage==0?146:z);
}
static void step(float dt){
    if(paused)return;
    clock_s+=dt;spinTime+=dt*(1+.65f*pulse+(n?.24f:0));
    float target=cameraGoal();
    if(won){cam+=(target-cam)*dt*3.15f;pulse=max(0,pulse-2*dt);return;}
    arrival=max(0,arrival-dt*.89f);
    chime-=dt;notice-=dt;warning-=dt;
    pulse=max(0,pulse-3.5f*dt);burst=max(0,burst-2*dt);
    V wish=controls();
    if(len(wish)>.02f)started=1;
    if(started)play_s+=dt;
    if(advance){
        zoom+=dt*.88f;
        if(zoom>=1){
            float stepScale=stage==0?.01f:stage==1?.001f:1;
            diam*=stepScale;area=(double)diam*diam;
            enter(stage+1);return;
        }
        cam=target*(1+.86f*ease(zoom));return;
    }
    float speed=stage==0?6.8f+1.93f*diam:stage==1?3+diam*1.97f:stage==2?diam*2.75f+.1f:stage==3?diam*1.7f:diam*2.4f;
    wish=mul(wish,speed/max(1,len(wish)));
    vel=add(vel,mul(sub(wish,vel),min(1,dt*13)));
    player=add(player,mul(vel,dt));bounds();
    float best=1e22f,g=1e22f;
    closest=nextBig=-1;
    int autoPull=arrival<.57f;
    for(int i=0;i<total;i++){
        Item *o=&items[i];
        if(o->broken||!o->pieces||(o->land&&items[earth].broken))continue;
        float dc=len(sub(o->pos,player));
        if(o->gate>diam){
            if(g>o->gate){g=o->gate;nextBig=i;}
            if(dc<.8f*diam+o->radius*.5f)warning=.3f;
            continue;
        }
        float dist=dc-o->radius;
        if(dist<=pull()*1.4f)dist=distanceTo(o,player);
        if(autoPull&&dist<=pull() && n+o->pieces<=MAX_SHARDS){shatter(i);continue;}
        float score=dist+.14f*dc;
        if(i==earth)score=-1;
        if(score<best){best=score;closest=i;}
    }
    float old=diam;
    stream(dt);
    if(old<g&&diam>=g){
        previousGate=g;
        if(stage<2)notice=1.15f;
        sfx(2);
    }
    if(!n&&arrival<=0){
        if(stage<2?(diam>=(stage==0?117.f:63.f)):items[hub].broken){
            if(stage==4){won=1;finish_s=play_s;sfx(3);}
            else advance=1;
        }
    }
    cam+=(cameraGoal()-cam)*dt*3.15f;
    focus=add(focus,mul(sub(player,focus),dt*7.5f));
}
#include "render.h"
#include "ui.h"
#include "audio.h"
void frame(float dt){
    dt=clamp(dt,0,.10f);
    while(dt>0){float h=min(dt,1.f/120);step(h);dt-=h;}
    render();hud();
}
