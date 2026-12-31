/* Pocket Gravity / From pencil lead to the cosmic web.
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
    int waiting;
    uint color;
} Shard;
/* Capacity also covers a stress run that fractures every outdoor and
   cosmic target at once. Only live fragments touch the backing pages. */
#define MAX_SHARDS 196608
static Shard shards[MAX_SHARDS];
static int n,eaten,won,mute,started,paused,closest,nextBig,active,advance;
static double area,committed;
static float diam;
static float forecast(void){return __builtin_sqrtf((float)committed);}
static void release(void);
static const char *flowName;
static float combo;
static int musicOff,fxOff,session;
static void fxCrack(Item *o);
static void fxArrive(int count,float share);
static void geometry(void);
/* Count successful manual captures, never individual grains or the
   cutaway's automatic rooms. The best belongs to this page instance. */
static int chain,peak,record,newRecord;
static float grace,chainFlash;
/* Award each crossing here, even when several captures share a frame.
   Keep an in-flight award independent of changes to the live chain. */
static int prize,prizeQueue[8],prizeCount;
static float prizeAge;
static void prizeTone(int level);
static float prizeLife(void){return prize>=600?1.38f:1.18f;}
static void beginPrize(int value){
    prize=value;prizeAge=0;
    prizeTone(value/100);
}
static void chainBreak(void){
    if(home)return;
    chain=(n||grace>0)?chain+1:1;
    if(chain>peak)peak=chain;
    if(chain%100==0){
        if(!prize)beginPrize(chain);
        else if(prizeCount<8)prizeQueue[prizeCount++]=chain;
    }
    grace=stage>=4?2.7f:.62f;chainFlash=1;
}
static struct {V start;float w;} peel[5];
static float clock_s,play_s,finish_s,cam,pulse,chime,notice,burst,warning,spinTime;
static float zoom,arrival,previousGate;
static V player,vel,focus;
static float W,H,scale,focal;
static int touch;
static float worldMetres(void){return stage==0?.01f:stage==1?1:1000;}
static V aim;
static int assisting;
static float phase,tiltNow;
#include "beyond.h"
static int enough(Item *o){
    if(stage==5)return (o==items||(deep<3&&satellites[o-items].exo<0)?diam:min(forecast(),diam*1.55f))>=o->gate;
    if(stage==2&&o==&items[terrain[district]])return 1;
    return forecast()>=o->gate;
}
static float pull(void){
    if(stage==5)return (diam>=items[0].gate?.92f:.66f)*diam+.089f*min(forecast(),1.55f*diam);
    return stage==0?.91f*diam+1.19f:stage==1?(.86f+.34f*ease((diam-23)/40))*diam+.12f:stage==2?diam*1.1f:stage==3?.67f*diam:.74f*diam+.38f*forecast();
}
static float cutaway(void){
    return ease(houseClock/1.25f)*(1-ease((houseClock-3.6f)/1.83f));
}
static float cameraGoal(void){
    if(stage==5)return diam*(9.73f-1.70f*ease(diam/520));
    if(home){
        float t=ease(houseClock/1.31f),out=ease((houseClock-3.6f)/2);
        return (1-t)*(16+5.85f*diam+6/(diam+.4f))+t*(1405+112*out);
    }
    if(!stage)return 16+5.85f*diam+6/(diam+.4f);
    if(stage==1)return 5.4f+6.9f*diam;
    if(stage==2)return 6.9f*diam+.0054f+1.15f*(forecast()-diam);
    if(stage==3)return 17700+2.6f*diam;
    /* A head start on the zoom keeps fast-moving giants in view. Limit
       the last pullback so the sun does not shrink to a speck on impact. */
    float future=min(forecast(),max(320000,diam*2.6f));
    return 7.2f*diam+4.55f*(future-diam)+(future>240000?330000:0);
}
static int canTake(Item *o){return live((int)(o-items))&&enough(o);}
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
            *color=kind==1?oceanColor(local):planetColor(local,kind);
            if(kind==1)local=fromMap(local);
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
static void orbitPlane(Shard *s){
    V axis=unit(v(.17f+noise()*.08f,.86f+noise()*.09f,.43f+noise()*.10f));
    V origin=add(s->origin,s->kick);
    s->axial=mul(axis,dot(origin,axis));
    V plane=sub(origin,s->axial);
    s->radial=len(plane)<1e-6f?unit(cross(axis,v(1,0,0))):unit(plane);
    s->tangent=cross(axis,s->radial);
}
static void piece(Item *o,V where,uint color,float size){
    Shard *s=&shards[n++];
    s->waiting=0;s->pos=where;s->origin=sub(where,player);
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
    if(home){
        s->delay=.065f+.62f*rand01();
        s->duration=1.68f+noise()*.16f;
        s->kick=mul(s->kick,.56f);
        s->edge=min(s->edge,.104f*diam);
    }
    orbitPlane(s);
    s->ring=(1.7f+.12f*noise())*diam+r*.29f;
    if(!stage)s->ring=home?(1.19f+.17f*rand01())*diam:s->ring+1.85f;
}
static void shatter(int id){
    Item *o=&items[id];
    if(o->broken||n+o->pieces>MAX_SHARDS)return;
    committed+=(double)o->gain*o->gain;
    flowName=o->name;
    chainBreak();
    combo=sat(combo+((n||chain>1)?.32f:.1f));
    o->broken=1;burst=1;active=id;fxCrack(o);
    if(stage==5){
        if(id){sideTaken++;sideHere++;if(satellites[id].exo>=0)planetsTaken++;}
        for(int j=0;j<o->pieces;j++){
            uint c;
            V p=id?companionSample(o,satellites[id],j,&c):deepSample(o,beacon->kind,beacon->tint,beacon->accent,j,&c);
            piece(o,p,c,17+13*rand01());
            Shard *s=&shards[n-1];
            if(id){
                s->edge=o->radius*(.135f+.122f*rand01());
                s->ring=(.90f+.45f*rand01())*diam;
                s->kick=mul(s->kick,.61f);
                s->delay=.022f+.24f*rand01();
                s->duration=.77f+.18f*noise();
                continue;
            }
            s->edge=14+10*rand01();
            s->ring=320+115*rand01();
            float r=len(sub(p,player))/1600.f;
            s->delay=.06f+.72f*r+.39f*rand01();
            s->duration=2.26f+noise()*.19f;
        }
        if(!id&&deep==BEACONS-1){
            /* No next destination. Actual arrivals from the last structure
               drive the final expansion without extra travel or a bonus. */
            /* Count all earlier debris as already paid for this threshold.
               Thus at least 20% of Laniakea itself must have arrived. */
            finale=.001f;endGate=committed-.8*(double)o->gain*o->gain;
            vel=v(0,0,0);release();
        }
        return;
    }
    if(o->land){
        peel[id].start=toMap(unit(sub(nearest(o,player),globeCenter)));
        peel[id].w=0;
        for(int i=0;i<o->pieces;i++){
            V d;
            int tries=0;
            do{d=unit(randomBall());}while(earthId(d)!=o->land&&++tries<800);
            if(tries>=800)d=earthCenter(o->land);
            piece(o,add(globeCenter,mul(fromMap(d),6374)),planetColor(d,1),174);
            Shard *s=&shards[n-1];
            s->waiting=id+1;s->origin=d;
        }
        return;
    }
    /* Distribute the surface fragments by triangle area. Solids like
       houses on an island or a tree's trunk receive their own share. */
    int solids=o->pieces;
    if(firstFace[id]!=endFace[id]){
        float share=id==saturn?.64f:stage==1&&id<shore?.26f:.76f;
        solids=o->start==o->end?0:(int)(share*o->pieces);
        float areaSum=0;
        for(int j=firstFace[id];j<endFace[id];j++)areaSum+=facets[j].area;
        int j=firstFace[id];
        float cursor=facets[j].area;
        for(int k=0;k<o->pieces-solids;k++){
            float x=(k+rand01())*areaSum/(o->pieces-solids);
            while(cursor<x&&j+1<endFace[id])cursor+=facets[++j].area;
            Facet f=facets[j];
            float u=rand01(),b=rand01();
            if(u+b>1){u=1-u;b=1-b;}
            piece(o,add(mul(f.a,1-u-b),add(mul(f.b,u),mul(f.c,b))),f.color&0xffffff,
                __builtin_sqrtf(areaSum/o->pieces)*(.61f+.38f*rand01()));
        }
    }
    float sum=0;
    for(int j=o->start;j<o->end;j++)sum+=__builtin_sqrtf(parts[j].weight);
    int emitted=0;float share=0;
    for(int j=o->start;j<o->end;j++){
        Part *p=&parts[j];
        share+=__builtin_sqrtf(p->weight);
        int count=(j+1==o->end?solids:(int)(share*solids/sum+.5f))-emitted;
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
    double before=area;
    for(int i=0;i<n;){
        Shard *s=&shards[i];
        if(s->waiting){
            int k=s->waiting-1;
            if(len(sub(s->origin,peel[k].start))>peel[k].w){i++;continue;}
            V dir=fromMap(s->origin);
            s->pos=s->trail=add(globeCenter,mul(dir,6375));
            s->origin=sub(s->pos,player);
            s->kick=mul(dir,120+205*rand01());s->delay=.08f+rand01()*.16f;
            s->ring=diam*(1.32f+.66f*rand01());
            orbitPlane(s);s->waiting=0;
        }
        s->age+=dt;
        float flight=sat((s->age-s->delay)/s->duration);
        float radius=diam*.5f;
        V d=add(s->origin,mul(s->kick,ease(s->age/.2f)));
        if(flight>0){
            float t=flight;
            float theta=TAU*(.84f*s->duration+.014f*s->spin)*t*(.62f+.38f*t);
            float r=max(s->ring,diam*1.33f);
            /* Let the stream fan out across the newly visible sky.
               It still has to reach the actual, unscaled horizon. */
            if(stage==5)r=max(r,apparent()*(1.89f+.095f*s->spin));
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
        fxArrive(hits,(float)((area-before)/area));
        pulse=min(1,pulse+.13f*hits);
        if(chime<=0){
            sfx(1);
            chime=.048f;
        }

    }
}
static V controls(void);
static void geometry(void);
static void enter(int s){
    if(!s){
        player=focus=v(0,1,0);vel=v(0,0,0);tiltNow=.63f;
    }else if(s<=2){
        float k=s==1?.01f:.001f;
        V t=s==1?lot:v(0,0,0);
        player=add(mul(player,k),t);focus=add(mul(focus,k),t);
        vel=mul(vel,k);cam*=k;diam*=k;
        double k2=s==1?.0001:.000001;
        area*=k2;committed*=k2;
        for(int i=0;i<n;i++){
            Shard *a=&shards[i];
            a->pos=add(mul(a->pos,k),t);a->trail=add(mul(a->trail,k),t);
            a->origin=mul(a->origin,k);a->kick=mul(a->kick,k);
            a->axial=mul(a->axial,k);a->ring*=k;a->edge*=k;a->m*=k2;
        }
    }
    makeStage(s);
    if(s)remaining=surfaceCount();
    if(s!=4)for(int i=0;i<5;i++)peel[i].w=-1;
    geometry();
    assisting=advance=0;active=closest=nextBig=-1;
    if(s==4&&chain)grace=2.7f;
    zoom=phase=0;arrival=0;
    previousGate=diam;
    if(!s)cam=cameraGoal();
    notice=s?1.85f:0;
    if(s)sfx(2);
}
void restart(void){
    n=won=eaten=paused=started=0;
    deep=sideHere=sideTaken=deepOpen=0;kmUnit=1;finale=deepUnlockAge=blackTime=framing=0;planetsTaken=0;echoName=0;session++;
    chain=peak=newRecord=prizeCount=0;grace=chainFlash=0;beginPrize(0);
    spinTime=clock_s=play_s=finish_s=notice=pulse=burst=chime=warning=0;
    flowName=0;combo=0;committed=area=diam=1;
    seed=19761;release();sfx(4);enter(0);
    closest=0;aim=nearest(&items[0],player);
}
static void bounds(void){
    float x,z,lo,hi;
    if(stage==0){x=238;z=202;lo=-71;hi=146;}
    else if(stage==1){
        x=243;z=242;lo=.15f;hi=diam*2+5;
    }else if(stage==2){x=z=forecast()*9+1;lo=-.001f;hi=forecast()*3+.35f;}
    else if(stage==3){
        V d=sub(player,globeCenter);
        float size=len(d);
        float base=6371+.47f*diam*ease((diam-1100)/3800);
        if(!items[earth].broken&&(size<base||size>15800))player=add(globeCenter,mul(unit(d),clamp(size,base,15800)));
        return;
    }else if(stage==5){x=z=4400;lo=-4400;hi=4400;}else{x=z=forecast()*7+70000;lo=-x;hi=x;}
    player.x=clamp(player.x,-x,x);player.y=clamp(player.y,lo,hi);
    player.z=clamp(player.z,-z,stage==0?146:z);
}
/* Only assist a deliberate horizontal approach, never an idle stick or
   a vertical command. Screen overlap alone cannot trigger a fracture. */
static V approach(V wish){
    assisting=0;
    if(closest<0||!canTake(&items[closest])||wish.y!=0||len(wish)<.05f)return wish;
    V d=sub(aim,player),flat=v(d.x,0,d.z);
    float h=len(flat),dist=len(d),r=pull();
    if(stage==5){
        /* The HUD always points to the destination once it is unlocked.
           A deliberate drag across that bearing can still choose a
           side group, with height correction in either direction. */
        V drag=unit(wish),steer=d;
        float score=-1;
        for(int j=-1;j<total;j++){
            int i=j<0?closest:j;
            if(j>=0&&(i==closest||!canTake(items+i)))continue;
            V rel=sub(items[i].pos,player);
            float reach=len(rel);
            if(j>=0&&reach>diam*6.6f)continue;
            float c=__builtin_sqrtf(1-tiltNow*tiltNow);
            V front=v(0,tiltNow,c),down=v(0,-c,tiltNow);
            V eye=sub(player,focus);
            float slope=dot(rel,front)/max(.0001f,cam-dot(eye,front));
            V screen=v(rel.x+slope*eye.x,0,dot(add(rel,mul(eye,slope)),down));
            float towards=max(dot(drag,unit(screen)),dot(drag,unit(v(rel.x,0,rel.z))));
            if(j<0&&towards>.68f){score=1;steer=rel;break;}
            float preference=towards-(j<0?0:.22f+.025f*reach/diam);
            if(preference>score){steer=rel;score=preference;}
        }
        if(score<.24f)return wish;
        float a=.81f+.19f*ease((score-.24f)/.44f);
        assisting=1;
        return mul(unit(add(mul(unit(steer),a),mul(drag,1-a))),min(1,1.52f*len(wish)));
    }
    if(stage==4){
        /* Accept either a radar bearing or the visible screen direction.
           Steer through real space, including height. A vertical command
           bypasses this branch completely. */
        V screen=v(d.x,0,tiltNow*d.z-__builtin_sqrtf(1-tiltNow*tiltNow)*d.y);
        V drag=unit(wish);
        float facing=max(dot(unit(flat),drag),dot(unit(screen),drag));
        if(h>.48f*r&&facing<.24f)return wish;
        float assist=h<=.48f*r?1:.76f+.24f*ease((facing-.24f)/.5f);
        assisting=1;
        return mul(unit(add(mul(unit(d),assist),mul(drag,1-assist))),min(1,1.62f*len(wish)));
    }
    if(dist>r*(stage>=3?4.1f:2.65f)||ab(d.y)<r*.22f)return wish;
    float toward=dot(unit(flat),unit(wish));
    if(toward<.45f&&h>r*.19f)return wish;
    float a=sat(ab(d.y)/max(dist,.0001f)*1.18f);
    float mag=min(1,len(wish));
    if(h<.62f*r)wish=mul(wish,max(.10f,h/(.62f*r)));
    wish.y=(d.y>0?1:-1)*a*mag;
    assisting=1;return wish;
}
static int swept(V start,V end,Item *o){
    V step=sub(end,start);
    float k=sat(dot(sub(o->pos,start),step)/max(dot(step,step),1e-12f));
    return len(sub(o->pos,add(start,mul(step,k))))<=parts[o->start].half.x+pull();
}
static void step(float dt){
    if(paused)return;
    clock_s+=dt;spinTime+=dt*(1+.65f*pulse+.38f*combo+(n?.24f:0));
    if(stage==5)deepSky+=((finale?20:skyIndex())-deepSky)*dt*1.8f;
    if(finale>0)finale+=dt;
    if(won){cam+=(cameraGoal()-cam)*dt*3.15f;pulse=max(0,pulse-2*dt);return;}
    chainFlash=max(0,chainFlash-dt*2.35f);
    if(prize&&(prizeAge+=dt)>=prizeLife()){
        prize=0;
        if(prizeCount){
            beginPrize(prizeQueue[0]);
            prizeCount--;
            for(int i=0;i<prizeCount;i++)prizeQueue[i]=prizeQueue[i+1];
        }
    }
    if(!home&&!n&&grace>0){
        grace=max(0,grace-dt);
        if(!grace)chain=0;
    }
    phase+=dt;
    arrival=max(0,arrival-dt);combo=max(0,combo-dt*.17f);
    chime-=dt;notice-=dt;warning-=dt;
    pulse=max(0,pulse-3.5f*dt);burst=max(0,burst-2*dt);
    V wish=controls();
    if(len(wish)>.02f)started=1;
    if(started)play_s+=dt;
    V oldPos=player;
    if(home){
        houseClock+=dt;
        for(int i=0;i<street;i++){
            if(!items[i].broken&&houseClock>=(i<interior?.24f:falls[i]))shatter(i);
        }
    }else{
        float d=diam+.37f*(forecast()-diam);
        float speed=!stage?6.8f+1.93f*diam:stage==1?3+diam*1.97f:stage==2?d*2.75f+.1f:stage==3?d*1.7f:d*3.4f;
        if(stage==5)speed=finale>0?0:min(1590,2.48f*diam+.27f*min(diam*1.55f,forecast()));
        wish=approach(wish);
        wish=mul(wish,speed/max(1,len(wish)));
        vel=add(vel,mul(sub(wish,vel),min(1,dt*13)));
        player=add(player,mul(vel,dt));bounds();
    }
    if(stage==3){
        /* Keep the local horizontal controls tangent as we cross a pole
           or move to the far side. Texture, samples and guide rotate together. */
        if(!items[earth].broken){
            V d=sub(player,globeCenter);
            V up=toMap(unit(d));
            V right=unit(cross(up,atlasAxes[2]));
            atlasAxes[0]=right;atlasAxes[1]=unit(up);atlasAxes[2]=unit(cross(right,up));
            player=add(globeCenter,v(0,len(d),0));
            /* Move the local frame, not the player, on the first roll.
               Trail endpoints must cross the map origin with the hole. */
            V shift=sub(player,add(globeCenter,d));
            focus=add(focus,shift);
            for(int i=0;i<n;i++)if(!shards[i].waiting)
                shards[i].trail=add(shards[i].trail,shift);
        }
        for(int i=0;i<earth;i++){
            items[i].pos=add(globeCenter,mul(fromMap(earthCenter(1<<i)),6371));
        }
    }
    if(stage>=3){
        for(int i=0;i<5;i++){
            if(peel[i].w>=0){
                peel[i].w=min(2.05f,peel[i].w+dt*1.42f);
                if(peel[i].w>=2.02f)sunk|=1<<i;
            }
        }
    }
    /* A destination's real diameter gate is evaluated after this tick's
       impacts, before contact. Crossing its threshold incurs no extra wait. */
    int paid=stage==5;
    if(paid)stream(dt);
    if(stage==5&&deepOpen)deepUnlockAge+=dt;
    /* A newly fractured object can unlock another in this very tick.
       Re-scan on a change only; every repeat consumes a unique solid or
       advances the region. Streaming and input run once, outside the loop. */
    for(;;){
        if(stage==5&&!deepOpen&&diam>=items[0].gate){
            deepOpen=1;deepUnlockAge=0;sfx(5);
        }
        if(finale>0){closest=nextBig=-1;break;}
        int changed=0;
        float best=1e22f,g=1e22f,reach=pull();
        closest=nextBig=-1;
        /* At a destination, process any companions within reach before
           replacing the scene. Unreached bodies are not awarded. */
        for(int j=0;j<total;j++){
            int i=stage==5?(j+1==total?0:j+1):j;
            if(!live(i))continue;
            Item *o=&items[i];
            float dc=len(sub(o->pos,player));
            if(!enough(o)){
                if(g>o->gate){g=o->gate;nextBig=i;}
                continue;
            }
            if(!o->land&&dc-o->radius>best&&dc-o->radius>reach+len(sub(player,oldPos)))continue;
            V point=nearest(o,player);
            float dist=len(sub(point,player));
            if((dist<=reach||((i==earth||stage>=4)&&swept(oldPos,player,o)))&&n+o->pieces<=MAX_SHARDS){
                shatter(i);changed=1;continue;
            }
            if(stage==5&&deepOpen&&i>0)continue;
            if(dist<best){best=dist;closest=i;aim=point;}
        }
        if(!changed)break;
        if(stage!=5&&g<1e21f&&forecast()>=g){previousGate=g;sfx(2);}
        if(!stage){
            if(!home&&committed>=HOUSE_GATE*HOUSE_GATE){
                home=1;houseClock=0;vel=v(0,0,0);assisting=0;
                closest=nextBig=-1;release();break;
            }
        }else{
            remaining=surfaceCount();
            if(!remaining){
                if(stage==1){enter(2);oldPos=player;}
                else if(stage==2&&items[terrain[district]].broken){
                    if(district==5){enter(3);oldPos=player;}
                    else{district++;remaining=surfaceCount();previousGate=diam;}
                }else if(stage==3&&items[earth].broken){enter(4);oldPos=player;}
                else if(stage==4&&items[hub].broken){flyOut(0);oldPos=player;}
                else if(stage==5&&items[0].broken&&deep+1<BEACONS){flyOut(deep+1);oldPos=player;}
            }
        }
    }
    if(!paid)stream(dt);
    if(home&&!n&&houseClock>3.52f){
        int intact=0;
        for(int i=0;i<street;i++)intact+=!items[i].broken;
        if(!intact){release();enter(1);grace=3;return;}
    }
    if(finale>0&&area>=endGate){
        if(blackTime==0)sfx(3);
        blackTime+=dt;
    }
    if(blackTime>=4.21f&&!n&&!won){
        newRecord=peak>record;
        if(newRecord)record=peak;
        won=1;finish_s=play_s;
    }
    float rate=stage==3?.83f:stage==2?1.58f:3.3f;
    /* Crossing the last coast can now happen at a much smaller actual
       diameter. Bound the relative zoom speed, not the player's travel. */
    float zoomSpeed=(cameraGoal()-cam)*rate;
    if(stage==5){
        /* Keep the lens where the previous body was shattered. Let the
           growing horizon occupy more of the screen before following it. */
        float settle=ease((phase-.85f)/1.49f);
        float growth=ease((diam/entryDiameter-1.03f)/.95f);
        float open=ease((phase-.17f)/.92f)*growth;
        zoomSpeed=(cameraGoal()-cam)*(.15f+3.91f*settle+.42f*open);
        if(zoomSpeed<0)zoomSpeed*=ease(phase/1.17f);
    }
    cam+=(stage==3?min(2.25f*cam,zoomSpeed):zoomSpeed)*dt;
    if(stage==5)cam=max(cam,diam*(5.05f+2.33f*ease((phase-1.52f)/1.51f)));
    float angle=stage>=4?.48f:stage==3?.92f-.59f*ease((diam-1450)/4100):stage==2?.76f:stage==1?.63f+.13f*ease((diam-7)/35):.63f;
    if(home)angle-=.15f*cutaway();
    float side=stage==5&&sn(beacon->bearing)>0?1:-1;
    if(stage==5)angle=finale>0?tiltNow:deepPitch(cam,side);
    tiltNow+=(angle-tiltNow)*dt*(stage==5?(1.15f+3.6f*ease(phase/1.24f)):home?5:1.6f);
    V target=player;
    if(home)target=add(player,mul(sub(v(198,136,-26),player),cutaway()));
    if(stage==3&&!items[earth].broken)target=add(player,mul(sub(globeCenter,player),(.64f-.13f*ease((diam-1450)/4100))*ease(phase/3.4f)));
    if(stage==4&&closest>=0){
        V look=sub(aim,player);
        target=add(target,mul(unit(look),min(.085f*cam,.24f*len(look))));
    }
    if(stage==5){
        V down=v(0,-__builtin_sqrtf(1-tiltNow*tiltNow),tiltNow);
        framing+=((finale?0:side)-framing)*dt*(finale?3.2f:.84f+2.74f*ease(phase/1.12f));
        target=add(player,mul(down,framing*cam*.148f));
    }
    focus=add(focus,mul(sub(target,focus),dt*(stage>=4?11.5f:7.5f)));
}
#include "render.h"
#include "ui.h"
#include "audio.h"
void frame(float dt){
    dt=clamp(dt,0,.10f);
    while(dt>0){float h=min(dt,1.f/120);step(h);dt-=h;}
    render();hud();
}
