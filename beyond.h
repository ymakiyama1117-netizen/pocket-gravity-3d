/* One local length unit = 1/1000 of this object's physical span.
   Keep km in double precision, transform *all* active orbits together.
   Scale sources and conventions are listed in SCALES.md. */
#define LY 9460730472580.
#define SOL 1392680.
typedef struct {
    const char *name;
    double km;
    int kind;
    uint tint,accent;
    float bearing;
} Beacon;
static const Beacon skyway[]={
    {"シリウスA",SOL*1.71,0,0x80baff,0xe4faff,-.91f},
    {"アークトゥルス",SOL*25,0,0xfe742b,0xffdb67,2.03f},
    {"ベテルギウス",SOL*800,0,0xe74b0e,0xffb840,-2.1f},
    {"スピログラフ星雲",LY*.1,1,0xff5a48,0x78e0ff,2.4f},
    {"環状星雲",LY,2,0xff9550,0x40e5ee,1.1f},
    {"かに星雲",LY*10,3,0xff7d37,0x5ebaff,-.53f},
    {"干潟星雲",LY*100,4,0xff497b,0x84e5ff,-1.96f},
    {"タランチュラ星雲",LY*650,3,0xfa5f97,0x718cff,2.55f},
    {"NGC 1705",LY*2000,5,0x64ceff,0xffbf82,1.28f},
    {"小マゼラン雲",LY*18000,5,0x918aff,0xff9bd7,-.67f},
    {"大マゼラン雲",LY*32000,5,0x69bdff,0xf7e084,-2.4f},
    {"天の川銀河",LY*100000,6,0x639bff,0xffdb9c,2.18f},
    {"アンドロメダ銀河",LY*200000,7,0x81c3fc,0xffb468,.81f},
    {"NGC 6872",LY*522000,8,0x947bff,0xffbb95,-.93f},
    {"局所銀河群",LY*1e7,9,0x7edaff,0xffbf71,-2.63f},
    {"かみのけ座銀河団",LY*2e7,9,0xc87ffe,0xffd17c,2.13f},
    {"ラニアケア超銀河団",LY*5.2e8,10,0xffab48,0x588dff,.64f}
};
enum { BEACONS=sizeof(skyway)/sizeof(*skyway) };
#include "planets.h"
static int deep,planetsTaken;
static float framing,entryDiameter,blackTime;
static double endGate;
static const char *echoName;
static int skyIndex(void){return deep<3?deep*2+(deep==2):deep+3;}
static double kmUnit;
static const Beacon *beacon;
static float finale,deepSky,deepUnlockAge;
static int sideTaken,sideHere,deepOpen;
typedef struct {uint tint,accent;int type,exo;} Companion;
static Companion satellites[MAX_ITEMS];
static V deepSample(Item*,int,uint,uint,int,uint*);
static V companionSample(Item*,Companion,int,uint*);
static float apparent(void){return diam;}
/* The next destination is live from the first physics tick. Its distant
   silhouette opens up more slowly than the nearby, steerable bodies.
   A close approach always wins over the animation. */
static float emerge(int i){
    float near=1-ease((len(sub(items[i].pos,player))-items[i].radius)/diam-1.02f);
    float a=i?ease((phase-.03f-.025f*(i%5))/.57f):ease((phase-.22f)/1.16f);
    return max(near,a)*(1-ease((finale-.44f)/1.91f));
}
/* A local camera frame. The route extends into the scene so the next
   destination is visible beyond the intervening, much smaller objects. */
static V deepPath(float right,float down,float away){
    return v(right,-.8772685f*down-.48f*away,.48f*down-.8772685f*away);
}
/* Frame the whole route with a continuous pitch change. Looking down
   the route makes a distant target visible at a huge scale jump. As the
   lens pulls back, turn towards a side view to keep the silhouettes apart. */
static float deepPitch(float distance,float side){
    V v0=sub(items[0].pos,player);
    float lo=0,hi=side>0?1.48f:.98f;
    for(int i=0;i<9;i++){
        float delta=(lo+hi)*.5f,a=.50065f-side*delta,s=sn(a),c=cs(a);
        float y=(s*v0.z-c*v0.y)*side;
        float depth=distance-(s*v0.y+c*v0.z);
        if(y-.148f*distance<.241f*depth)lo=delta;
        else hi=delta;
    }
    return sn(.50065f-side*lo);
}
static void companion(V p,float r,int serial){
    static const uint stars[]={0xb7dbff,0xff9544,0x72aaff,0xffda79,0xff6843,0x7efffa,0xe8ceff};
    static const char *names[]={"恒星","星団","ガス星雲","伴銀河","小銀河群"};
    int key=serial+skyIndex()*13,style=0;
    double span=kmUnit*r*2/LY;
    if(span>.05)style=span>2.e6?4:span>250?3:(key%3?1:2);
    else if(span>.004&&key%3==1)style=1;
    uint c=stars[(key*5+2)%7],h=stars[(key*3+1)%7];
    if(style==2){c=key%2?0xff5281:0x41dce8;h=0x8866fa;}
    if(style>=3){c=key%2?0x679eff:0xb98bff;h=0xffbd71;}
    satellites[total]=(Companion){c,h,style,-1};
    /* The gate is one half of the object's model diameter. As for a
       destination, shattering only reserves the gain for future grains. */
    item(names[style],p.x,p.y,p.z,r,r*1.68f,(style?98:62)+key%27);
    items[total-1].sound=style==0?FX_STAR:style<=2?FX_NEBULA:FX_GALAXY;
    ball(0,0,0,2*r,2*r,2*r,c);
    items[total-1].radius=r;
}
/* Planet diameters in the archive describe the real objects. Their
   playable models are magnified on graduated orbits. Size order is
   preserved within a group. Gain is a game reward, not physical mass. */
static float modelRatio(const Exoplanet *p){
    float root=__builtin_sqrtf(p->km/12742.f);
    return .015f+.069f*root*(.65f+.35f*__builtin_sqrtf(root));
}
/* Distinct orbits, chosen once per system. Prefer separation in 3D
   and in the initial camera plane, especially for similar neighbours. */
static V openOrbit(float angle,float span,float z,float r,int kind){
    float best=-1e6f;
    V choice=v(0,0,0);
    for(int j=0;j<15;j++){
        float turn=angle+2.39996f*j;
        float reach=span*(1+.127f*sn(1.81f*j));
        V p=deepPath(cs(turn)*reach,sn(turn)*reach,z+span*.33f*sn(3.97f*j));
        float value=2.28f;
        for(int i=0;i<total;i++){
            V d=sub(p,items[i].pos);
            float sum=r+items[i].radius;
            float range=len(d)/sum;
            if(range<1.16f){value=range-12;break;}
            float a=.48f*d.z-.87727f*d.y;
            float gap=__builtin_sqrtf(d.x*d.x+a*a)/sum;
            if(i&&satellites[i].type==kind)gap*=.63f;
            value=min(value,min(range,gap+.046f*range));
        }
        value-=j*.018f;
        if(value>best){best=value;choice=p;}
    }
    return choice;
}
static void exoSystem(void){
    int first=deep?deep==1?52:106:0;
    int count=deep?54:52,slot=0;
    float base=min(242,diam*.95f);
    float a=beacon->bearing;
    for(int tier=0;tier<5;tier++){
        float turn=a+1.98f+.81f*sn(deep*2.1f+tier)+tier*2.39996f;
        for(int j=0;j<9;j++){
            int id=first+slot++;
            const Exoplanet *p=exoplanets+id;
            float angle=turn+TAU*j/9+.15f*cs(id*1.58f);
            float len=base*(1.48f+.88f*sat(j*.18f)+.31f*cs(id*2.92f));
            float z=j==6?-.74f:j%3==0?.55f:1.55f+1.18f*sn(id*3.81f);
            float k=__builtin_sqrtf(__builtin_sqrtf(p->km/12742.f));
            float radius=base*modelRatio(p);
            V at=openOrbit(angle,len,base*z,radius,5+p->style);
            satellites[total]=(Companion){0,0,5+p->style,id};
            item(p->name,at.x,at.y,at.z,radius,base*(.77f+.29f*k),64+id%27);
            items[total-1].sound=FX_PLANET;
            ball(0,0,0,2*radius,2*radius,2*radius,0xffffff);
            items[total-1].radius=radius;
        }
        base=min(330,base*2.06f);
    }
    /* A second path threads the planets on the approach to the star. */
    for(;slot<count;slot++){
        int id=first+slot;
        const Exoplanet *p=exoplanets+id;
        float ang=a+slot*2.39f,side=slot%2?487:793;
        float k=__builtin_sqrtf(__builtin_sqrtf(p->km/12742.f));
        float r=294*modelRatio(p);
        V at=openOrbit(ang,side,1180+158*(slot-45),r,5+p->style);
        satellites[total]=(Companion){0,0,5+p->style,id};
        item(p->name,at.x,at.y,at.z,r,101+46*k,79+id%27);
        items[total-1].sound=FX_PLANET;
        ball(0,0,0,2*r,2*r,2*r,0xffffff);
        items[total-1].radius=r;
    }
    static const Beacon extra[]={
        {"ポルックス",SOL*8.8,0,0xffab46,0xffefae,-2.36f},
        {"リゲル",SOL*79,0,0x5695ff,0xbdf3ff,.55f},
        {"かじき座R星",SOL*350,0,0xe73421,0xff9a50,-.77f}
    };
    /* Three former stops remain at their real relative diameter. */
    for(int j=0;j<deep;j++){
        const Beacon *b=extra+deep-1+j;
        float r=(float)(.5*b->km/kmUnit);
        float u=deep==2&&!j?-1:1;
        V at=openOrbit(u>0?.41f:2.73f,3.45f*r,5.12f*r,r,0);
        satellites[total]=(Companion){b->tint,b->accent,0,-1};
        item(b->name,at.x,at.y,at.z,r,r*1.51f,385);
        items[total-1].sound=FX_STAR;
        ball(0,0,0,2*r,2*r,2*r,b->tint);
        items[total-1].radius=r;
    }
}
static void companions(V target){
    if(deep<3){exoSystem();return;}
    int scene=skyIndex();
    /* Four overlapping ranges of sizes along the route, with a separate
       group on the flank. Repeat at twice the scale across large jumps.
       No randomness here shares the particle generator's state. */
    float base=min(295,.90f*diam);
    float angle=beacon->bearing;
    int id=0;
    for(int tier=0;tier<13;tier++){
        float yaw=angle+PI+.83f*sn(tier*2.31f+scene);
        for(int k=0;k<7;k++){
            float t=scene*2.35f+id*1.47f;
            float turn=yaw+(k==0?-.77f:k==1?.79f:k==2?-1.94f:k==3?1.76f:k==4?-.29f:k==5?.57f:2.66f);
            float distance=k<4?1.43f+.23f*cs(t):k==6?2.26f:2.88f+.24f*sn(t);
            float z=k<4?1.62f+.58f*k+.12f*sn(t):k==6?-.92f:.45f+.78f*cs(t);
            float r=k<4?.48f+.084f*k+.044f*sn(t):k==6?.32f:.47f+.16f*cs(t);
            V p=deepPath(cs(turn)*distance,sn(turn)*distance,z);
            companion(mul(p,base),base*r,id++);
        }
        if(base>=253)break;
        base=min(310,base*2);
    }
    /* A loose pair of moonside groups outside the large body's surface.
       Their positions vary in depth as well as in the plane of the sky. */
    for(int j=0;j<6;j++){
        float a=angle+1.07f*j+.31f*cs(scene*1.74f);
        float r=85+73*(.5f+.5f*cs(scene*4.1f+j*2.73f));
        V p=deepPath((j<2?298:636)*cs(a),(j<2?298:636)*sn(a),j<2?-693:-320+132*sn(a));
        companion(add(target,p),r,id++);
    }
}
static void flyOut(int idx){
    double u=skyway[idx].km*.001,ratio=(stage==5?kmUnit:1.)/u;
    float k=(float)ratio;
    echoName=idx?beacon->name:"太陽";
    deep=idx;kmUnit=u;beacon=&skyway[idx];
    if(!idx){deepSky=0;sideTaken=planetsTaken=0;framing=0;}
    sideHere=deepOpen=0;deepUnlockAge=0;
    area*=ratio*ratio;committed*=ratio*ratio;
    cam*=k;diam*=k;focus=mul(sub(focus,player),k);vel=mul(vel,k);
    for(int i=0;i<n;i++){
        Shard *a=&shards[i];
        a->pos=mul(sub(a->pos,player),k);a->trail=mul(sub(a->trail,player),k);
        a->origin=mul(a->origin,k);a->kick=mul(a->kick,k);
        a->axial=mul(a->axial,k);a->ring*=k;a->edge*=k;a->m*=ratio*ratio;
    }
    player=v(0,0,0);entryDiameter=diam;
    makeStage(5);
    float a=beacon->bearing;
    V offset=deepPath(718*cs(a),718*sn(a),3100);
    item(beacon->name,offset.x,offset.y,offset.z,500,756,
         beacon->kind==0?2320:2860);
    items[total-1].sound=beacon->kind==0?FX_STAR:beacon->kind<=4?FX_NEBULA:FX_GALAXY;
    ball(0,0,0,1000,1000,1000,0xffffff);
    items[0].radius=500;required=1;hub=0;
    companions(offset);
    contactBounds();
    geometry();
    active=nextBig=-1;closest=0;assisting=0;
    aim=nearest(&items[0],player);phase=0;grace=2.7f;
    if(idx==0||idx==3||idx==8||idx==14||idx==BEACONS-1)sfx(2);
}
