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
    {"ポルックス",SOL*8.8,0,0xffab46,0xffefae,-2.36f},
    {"アークトゥルス",SOL*25,0,0xfe742b,0xffdb67,2.03f},
    {"リゲル",SOL*79,0,0x5695ff,0xbdf3ff,.55f},
    {"かじき座R星",SOL*350,0,0xe73421,0xff9a50,-.77f},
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
    {"ラニアケア超銀河団",LY*5.2e8,10,0xffab48,0x588dff,.64f},
    {"観測可能な宇宙",LY*9.3e10,11,0x93bbff,0xffc65d,-1.05f}
};
enum { BEACONS=sizeof(skyway)/sizeof(*skyway) };
static int deep;
static double kmUnit;
static const Beacon *beacon;
static float finale,deepSky,deepUnlockAge;
static int sideTaken,sideHere,deepOpen;
typedef struct {uint tint,accent;int type;} Companion;
static Companion satellites[MAX_ITEMS];
static V deepSample(Item*,int,uint,uint,int,uint*);
static V companionSample(Item*,Companion,int,uint*);
static float apparent(void){return diam;}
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
    int key=serial+deep*13,style=0;
    double span=kmUnit*r*2/LY;
    if(span>.05)style=span>2.e6?4:span>250?3:(key%3?1:2);
    else if(span>.004&&key%3==1)style=1;
    uint c=stars[(key*5+2)%7],h=stars[(key*3+1)%7];
    if(style==2){c=key%2?0xff5281:0x41dce8;h=0x8866fa;}
    if(style>=3){c=key%2?0x679eff:0xb98bff;h=0xffbd71;}
    satellites[total]=(Companion){c,h,style};
    /* The gate is one half of the object's model diameter. As for a
       destination, shattering only reserves the gain for future grains. */
    item(names[style],p.x,p.y,p.z,r,r*1.68f,(style?98:62)+key%27);
    ball(0,0,0,2*r,2*r,2*r,c);
    items[total-1].radius=r;
}
static void companions(V target){
    /* Four overlapping ranges of sizes along the route, with a separate
       group on the flank. Repeat at twice the scale across large jumps.
       No randomness here shares the particle generator's state. */
    float base=min(295,.90f*diam);
    float angle=beacon->bearing;
    int id=0;
    for(int tier=0;tier<13;tier++){
        float yaw=angle+PI+.83f*sn(tier*2.31f+deep);
        for(int k=0;k<7;k++){
            float t=deep*2.35f+id*1.47f;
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
        float a=angle+1.07f*j+.31f*cs(deep*1.74f);
        float r=85+73*(.5f+.5f*cs(deep*4.1f+j*2.73f));
        V p=deepPath((j<2?298:636)*cs(a),(j<2?298:636)*sn(a),j<2?-693:-320+132*sn(a));
        companion(add(target,p),r,id++);
    }
}
static void flyOut(int idx){
    double u=skyway[idx].km*.001,ratio=(stage==5?kmUnit:1.)/u;
    float k=(float)ratio;
    deep=idx;kmUnit=u;beacon=&skyway[idx];
    if(!idx){deepSky=0;sideTaken=0;}
    sideHere=deepOpen=0;deepUnlockAge=0;
    area*=ratio*ratio;committed*=ratio*ratio;
    cam*=k;diam*=k;focus=mul(sub(focus,player),k);vel=mul(vel,k);
    for(int i=0;i<n;i++){
        Shard *a=&shards[i];
        a->pos=mul(sub(a->pos,player),k);a->trail=mul(sub(a->trail,player),k);
        a->origin=mul(a->origin,k);a->kick=mul(a->kick,k);
        a->axial=mul(a->axial,k);a->ring*=k;a->edge*=k;a->m*=ratio*ratio;
    }
    player=v(0,0,0);tiltNow=.48f;
    makeStage(5);
    float a=beacon->bearing;
    V offset=deepPath(718*cs(a),718*sn(a),3100);
    item(beacon->name,offset.x,offset.y,offset.z,500,idx==BEACONS-1?1230:756,
         idx==BEACONS-1?6100:beacon->kind==0?2320:2860);
    ball(0,0,0,1000,1000,1000,0xffffff);
    items[0].radius=500;required=1;hub=0;
    companions(offset);
    contactBounds();
    geometry();
    active=nextBig=-1;closest=0;assisting=0;
    aim=nearest(&items[0],player);phase=0;grace=2.7f;
    if(idx==0||idx==6||idx==11||idx==17||idx==BEACONS-1)sfx(2);
}
