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
static float finale,deepSky;
static V deepSample(Item*,int,uint,uint,int,uint*);
static float apparent(void){
    /* Keep a finger-sized event horizon visible during the extreme jumps
       between classes. Its mass, contact geometry and readout never use it. */
    if(stage<5)return diam;
    return max(min(diam,cam*.235f),cam*.074f);
}
static void flyOut(int idx){
    double u=skyway[idx].km*.001,ratio=(stage==5?kmUnit:1.)/u;
    float k=(float)ratio;
    deep=idx;kmUnit=u;beacon=&skyway[idx];
    if(!idx)deepSky=0;
    area*=ratio*ratio;committed*=ratio*ratio;
    cam*=k;diam*=k;focus=mul(sub(focus,player),k);vel=mul(vel,k);
    for(int i=0;i<n;i++){
        Shard *a=&shards[i];
        a->pos=mul(sub(a->pos,player),k);a->trail=mul(sub(a->trail,player),k);
        a->origin=mul(a->origin,k);a->kick=mul(a->kick,k);
        a->axial=mul(a->axial,k);a->ring*=k;a->edge*=k;a->m*=ratio*ratio;
    }
    player=v(0,0,0);
    makeStage(5);
    float a=beacon->bearing;
    float az=sn(a);
    /* A slanted route across the camera plane keeps height meaningful
       and the two-dimensional bearing legible even on a narrow phone. */
    V offset=mul(unit(v(cs(a),-.56f*az+.12f*cs(3*a),.84f*az)),idx==BEACONS-1?1700:1480);
    item(beacon->name,offset.x,offset.y,offset.z,0,idx==BEACONS-1?1230:756,
         idx==BEACONS-1?6100:beacon->kind==0?2320:2860);
    ball(0,0,0,1000,1000,1000,0xffffff);
    items[0].radius=500;required=1;hub=0;
    geometry();
    active=nextBig=-1;closest=0;assisting=0;
    aim=nearest(&items[0],player);phase=0;grace=2.7f;
    if(idx==0||idx==6||idx==11||idx==17||idx==BEACONS-1)sfx(2);
}
