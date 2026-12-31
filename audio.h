/* Pocket Gravity: fixed polyphony, mono float PCM, no external samples. */
typedef struct {
    float age, length, hz, slide, gain, phase;
} FxGrain;

static FxGrain fxGrains[4];
static unsigned fxSeed = 1971u;
static float fxAir, fxHit, fxSlow, fxLow, fxBand, fxSmooth, fxChain;
static float fxBuffer[1024], fxSilence[1024];

static float fxRandom(void){
    fxSeed = fxSeed*1664525u + 1013904223u;
    return (float)(fxSeed >> 8) * (1.f/16777216.f);
}

static void fxGrain(int i, float delay, float length, float hz, float slide, float gain){
    FxGrain *g = &fxGrains[i];
    g->age = -delay;
    g->length = length;
    g->hz = hz;
    g->slide = slide;
    g->gain = gain;
    g->phase = 0;
}

/* Each row describes a fracture. The first contacts give the object its
   body. The later grains scatter, ring or rustle independently.
   Start Hz, life ms, pitch sweep %, delay ms, level / 1000, attack ms,
   proportion of filtered excitation %. Noise uses Hz as cutoff. */
typedef struct {
    unsigned short hz,life;
    short sweep;
    unsigned char delay,level,attack,dust;
} Contact;
enum { PARTIALS=7, BURSTS=4 };
static const Contact fractures[FX_TYPES][PARTIALS]={
    [FX_PENCIL]={
        {467,79,-12,0,123,2,10},{1360,39,-21,1,85,1,57},{886,42,-17,13,65,2,19},
        {1620,34,-10,38,69,1,74},{628,72,-15,65,82,2,9},{1070,45,-12,110,66,2,18},{511,81,-14,181,53,2,10}},
    [FX_RUBBER]={
        {326,105,-72,0,116,5,3},{653,50,-61,1,52,3,18},{185,76,40,38,64,6,1},
        {432,85,-64,94,70,5,4},{358,82,-49,190,55,6,5},{570,65,5,153,35,5,65},{514,56,-60,238,31,5,6}},
    [FX_PLASTIC]={
        {773,64,-10,0,96,2,8},{1010,46,-8,0,62,2,11},{1850,24,-21,7,42,2,70},
        {488,91,-20,25,94,2,10},{940,37,-18,64,54,2,15},{670,61,-9,91,69,2,9},{798,55,-6,160,49,2,7}},
    [FX_PAPER]={
        {1850,102,-76,0,111,5,100},{398,59,-67,2,84,4,21},{900,117,76,38,86,8,97},
        {1980,55,-49,89,77,4,100},{662,136,-42,116,72,12,80},{1300,88,20,178,70,9,100},{490,85,-54,206,51,6,41}},
    [FX_CHINA]={
        {699,257,-4,0,95,3,2},{1433,107,-2,0,52,2,2},{286,110,-43,5,64,3,5},
        {1850,53,-18,22,35,3,38},{957,161,-4,58,65,3,1},{1218,120,-3,117,36,3,2},{585,171,-5,209,51,4,4}},
    [FX_METAL]={
        {263,237,-17,0,100,3,3},{617,242,-3,2,72,2,3},{1292,124,-2,3,35,2,15},
        {638,223,-4,24,49,3,1},{1733,53,-22,43,41,2,62},{380,121,-13,95,66,3,6},{837,200,-6,184,42,3,5}},
    [FX_WOOD]={
        {242,135,-29,0,127,2,8},{574,71,-16,2,64,2,14},{1160,49,-19,13,55,1,64},
        {347,121,-22,25,78,2,9},{1240,51,-25,56,59,2,70},{433,88,-20,104,68,3,11},{290,103,-14,184,59,3,8}},
    [FX_LEAF]={
        {1060,140,-43,0,93,5,96},{566,71,-36,7,69,2,16},{1760,110,-32,18,65,7,97},
        {1390,134,-50,45,57,10,99},{899,64,-34,91,50,2,38},{1560,158,-40,108,60,17,98},{617,76,-27,182,45,3,32}},
    [FX_CLOTH]={
        {172,187,-56,0,110,8,7},{338,122,-42,6,56,9,14},{630,222,-60,0,115,13,98},
        {860,192,-65,53,71,20,100},{271,155,-41,96,63,7,9},{480,173,22,152,68,16,89},{390,110,-26,218,35,7,12}},
    [FX_GLASS]={
        {1050,277,-2,0,70,3,1},{1614,119,-2,1,39,2,6},{1970,59,-22,3,47,3,77},
        {804,296,-1,21,61,3,0},{1242,185,-1,66,44,3,2},{1462,162,-2,135,31,3,6},{970,185,-2,235,39,4,1}},
    [FX_STONE]={
        {159,252,-59,0,134,4,5},{305,149,-48,0,80,2,14},{708,142,-50,13,103,4,82},
        {260,109,-32,29,71,2,23},{520,128,-51,57,60,3,58},{202,144,-46,106,69,4,12},{354,85,-42,171,44,3,28}},
    [FX_LAND]={
        {126,389,-53,0,138,8,2},{251,247,-60,3,83,5,7},{460,327,-75,7,153,8,95},
        {166,231,-32,42,93,4,10},{774,121,-48,76,50,3,72},{310,154,-47,133,57,4,40},{135,215,-40,219,64,8,14}},
    [FX_PLANET]={
        {230,255,-78,0,105,4,0},{124,361,-45,9,113,8,2},{676,138,-67,4,63,3,31},
        {405,228,-49,24,49,4,5},{806,100,-45,58,36,5,18},{293,278,-53,88,57,6,4},{537,167,-45,161,32,6,3}},
    [FX_STAR]={
        {156,358,-57,0,122,6,1},{330,310,38,0,73,9,4},{1270,179,-65,5,74,4,85},
        {661,248,35,12,42,7,1},{344,364,32,38,45,18,1},{946,241,17,81,26,16,2},{449,370,-38,136,39,18,2}},
    [FX_NEBULA]={
        {391,303,-29,0,70,9,5},{786,253,-33,2,39,9,4},{1670,331,-55,0,71,24,99},
        {269,419,13,31,64,36,4},{556,342,10,66,41,29,2},{1108,326,-8,99,24,19,1},{845,347,-13,173,25,27,1}},
    [FX_GALAXY]={
        {133,497,-28,0,94,9,2},{528,387,4,0,52,8,0},{1058,230,-4,7,29,5,1},
        {265,534,-17,22,79,31,0},{538,458,-3,55,39,34,0},{804,397,-4,111,24,23,1},{394,397,-4,194,33,24,0}}
};

/* No sound event touches the simulation RNG. The old air current even
   keeps its own noise stream, independent of texture and arrival density. */
static uint voiceSeed;
static float variation(void){
    voiceSeed=voiceSeed*1664525u+1013904223u;
    return (float)(voiceSeed>>8)*(1.f/16777216.f);
}
typedef struct {
    float age,life,hz,bend,phase,gain,rise,dust,low,smooth;
} Chip;
typedef struct {
    Chip chips[PARTIALS];
    float left;
} Break;
typedef struct {
    float age,life,hz,grain,gain,low,body,edge;
} Scratch;
typedef struct {
    Break breaks[BURSTS];
    float pending[FX_TYPES],cool[FX_TYPES],spacing;
    Scratch scratch[4];
    int count;
    uint seed;
    float wait,load,recent,mass;
} FxState;
static FxState fx;

/* One request per material per audio block, not one per street tree.
   Keep the fourth set of oscillators available for the largest objects. */
static void fxCrack(Item *o){
    if(mute||fxOff||paused)return;
    float size=sat(o->pieces*.00055f);
    int landmark=stage==5?o==items:stage>=2&&o->pieces>=1800;
    fx.pending[o->sound]=max(fx.pending[o->sound],landmark?1.09f:.24f+.76f*size);
}
static void fxFractures(float seconds){
    fx.spacing=max(0,fx.spacing-seconds);
    int live=0;
    for(int i=0;i<BURSTS;i++)live+=fx.breaks[i].left>0;
    for(int k=0;k<FX_TYPES;k++)fx.cool[k]=max(0,fx.cool[k]-seconds);
    int triggered=0;
    for(int pass=0;pass<2;pass++){
        int key=-1;
        float weight=0;
        for(int k=0;k<FX_TYPES;k++){
            float w=fx.pending[k];
            if(!w||(fx.cool[k]>0&&w<=1)||(fx.spacing>0&&w<.93f))continue;
            if(w>weight){key=k;weight=w;}
        }
        if(key<0)break;
        fx.pending[key]=0;
        int slot=weight>=.93f?BURSTS-1:BURSTS-2;
        while(slot>=0&&fx.breaks[slot].left>0)slot--;
        if(slot<0)break;
        Break *b=&fx.breaks[slot];
        float tuning=(.92f+variation()*.16f)*(1.08f-.15f*weight+.06f*combo);
        float level=(.60f+.50f*weight)*(.93f+.11f*variation())/(1+.21f*live);
        float stretch=.87f+.24f*variation();
        for(int i=0;i<PARTIALS;i++){
            const Contact *s=&fractures[key][i];
            if(!s->life)break;
            Chip *g=b->chips+i;
            float jitter=variation()-.5f;
            g->age=-.001f*s->delay*(stretch+.18f*jitter)-.019f*pass;
            g->life=.001f*s->life*(stretch+.13f*jitter);
            g->hz=s->hz*tuning*(1+jitter*(s->delay>18?.13f:.018f));
            g->phase=g->low=g->smooth=0;
            g->gain=.001f*s->level*level*(.91f+.16f*variation());
            g->rise=1000.f/s->attack;g->dust=.01f*s->dust;
            g->bend=.01f*s->sweep;
            b->left=max(b->left,g->life-g->age);
        }
        fx.cool[key]=.112f+variation()*.059f;
        live++;triggered=1;
    }
    for(int k=0;k<FX_TYPES;k++)fx.pending[k]=0;
    if(triggered)fx.spacing=.046f;
}
static float fxCrumbs(float dt){
    float sample=0;
    for(int i=0;i<BURSTS;i++){
        Break *b=fx.breaks+i;
        if(b->left<=0)continue;
        b->left-=dt;
        for(int k=0;k<PARTIALS;k++){
            Chip *g=b->chips+k;
            if(g->age>=g->life)continue;
            g->age+=dt;
            if(g->age<=0||g->age>=g->life)continue;
            float u=g->age/g->life;
            float f=TAU*dt*g->hz*(1+g->bend*u);
            g->phase+=f;
            if(g->phase>TAU)g->phase-=TAU;
            float amp=g->gain*sat(g->age*g->rise)*(1-u)*(1-u);
            float wave=sn(g->phase);
            if(g->dust){
                float c=f/(1+f);
                g->low+=c*(2*variation()-1-g->low);
                g->smooth+=c*(g->low-g->smooth);
                wave+=(g->smooth*3.f-wave)*g->dust;
            }
            sample+=amp*wave;
        }
    }
    return sample;
}

/* The simulation calls this only after adding actual arrivals to area.
   Gather the mass share AND the number of hits, across object/scene
   boundaries. There is no timer which plays notes without fresh hits. */
static void fxArrive(int count,float share){
    if(mute||fxOff||paused)return;
    fx.count+=count;
    fx.load+=share;
}
/* Dry, closely spaced contacts at the event horizon. There is no
   pitch sweep or sustained tone. The low pass keeps the edge soft,
   and the other pole takes out the rumble under the original air. */
static float gritRandom(void){
    fx.seed=fx.seed*1664525u+1013904223u;
    return (float)(fx.seed>>8)*(1.f/16777216.f);
}
static void fxSwallow(float seconds){
    fx.wait=max(0,fx.wait-seconds);
    float decay=1/(1+seconds*13);
    fx.recent=fx.recent*decay+fx.count;
    fx.mass=fx.mass*decay+fx.load;
    if(!fx.count)return;
    float density=fx.recent/(fx.recent+91.f);
    float weight=sat(.58f*density+.42f*sat(4*fx.mass));
    int count=fx.count;
    fx.count=0;fx.load=0;
    if(fx.wait>0)return;
    /* Groups become denser rather than louder. A single arrival has
       only one small contact. All other grains belong to this intake. */
    int teeth=count==1?1:2+(weight+gritRandom()>.74f)+(density+gritRandom()>1.31f);
    float delay=0;
    float gain=(.040f+.007f*gritRandom())*(1-.13f*density);
    float pitch=(.90f+.21f*gritRandom())*(1+.06f*combo-.12f*weight);
    for(int i=0;i<teeth;i++){
        Scratch *s=fx.scratch+i;
        s->age=-delay;
        s->life=.012f+.012f*gritRandom()+.005f*weight;
        s->hz=(845+390*gritRandom())*pitch;
        s->grain=1.85f+.62f*gritRandom();
        s->gain=gain*(i==0?1.f:.41f+.40f*gritRandom());
        s->low=s->body=s->edge=0;
        delay+=i==0?.007f+.006f*gritRandom():.012f+.011f*gritRandom();
    }
    fx.wait=max(delay+.009f,.091f-.038f*density+.060f*gritRandom());
}
static float fxScratch(float dt){
    float sum=0;
    for(int i=0;i<4;i++){
        Scratch *s=fx.scratch+i;
        if(s->age>=s->life)continue;
        s->age+=dt;
        if(s->age<=0||s->age>=s->life)continue;
        float phase=TAU*s->hz*s->age;
        float k=dt*TAU*s->hz;
        float a=2.15f*k/(1+2.15f*k);
        s->edge+=a*(2*gritRandom()-1-s->edge);
        s->body+=a*(s->edge-s->body);
        s->low+=k/(1+k)*(s->body-s->low);
        float t=1-s->age/s->life;
        float env=ease(s->age*1040)*t*t;
        float tick=.42f*sn(phase)+.26f*t*sn(s->grain*phase+.39f);
        sum+=s->gain*env*(tick+2.40f*(s->body-s->low));
    }
    return sum/(1+9*ab(sum));
}

/* A separate, short-lived voice so a capture or unlock can't steal the
   impact. Its noise generator never advances the fracture/air streams. */
static struct {
    int level;
    float t,lp,hp,phase;
    uint seed;
} medal;
static void prizeTone(int level){
    medal.level=mute||fxOff?0:(level>6?6:level);
    medal.t=medal.lp=medal.hp=medal.phase=0;
    medal.seed=85493;
}
static float prizeSample(float dt){
    int k=medal.level;
    if(!k)return 0;
    float t=medal.t+=dt;
    int grand=k==6;
    float end=grand?1.34f:1.07f;
    if(t>=end){medal.level=0;return 0;}
    /* Drum head, with a fast falling transient and a small-speaker body. */
    float d=sat(1-t*12);
    medal.phase+=TAU*dt*((grand?65:79)+149*d*d);
    float p=medal.phase,body=sat(1-t*(grand?1.65f:2.4f));
    float hit=body*body*(.177f*sn(p)+.089f*sn(2.05f*p)+.044f*sn(3.04f*p));
    /* Airy, band-limited splash and inharmonic, slowly beating glints. */
    medal.seed=1664525u*medal.seed+1013904223u;
    float r=(medal.seed>>8)*(1.f/8388608)-1;
    medal.lp+=min(.86f,15800*dt)*(r-medal.lp);
    medal.hp+=min(.72f,6100*dt)*(medal.lp-medal.hp);
    float u=1-t/end,shimmer=ease(t*52)*u*u;
    float q=TAU*t;
    float shine=.038f*sn(q*706)+.026f*sn(q*1058)+.021f*sn(q*1438)+.013f*sn(q*1774);
    if(k>=2)shine+=.017f*sn(q*712)+.013f*sn(q*1935);
    float air=(medal.lp-medal.hp)*(.215f+.135f*body);
    float y=ease(t*330)*hit+shimmer*(shine+air);
    /* A second bloom opens behind the initial strike at the upper tiers.
       At 600 the broad low resonance and the returning trail overlap. */
    if(k>=3){
        float b=ease((t-.071f)*14)*u;
        y+=b*(.022f*sn(q*523)+.024f*sn(q*798)+.015f*sn(q*(1568+28*t)));
        if(k>=4)y+=b*.014f*sn(q*1064);
    }
    if(k>=5){
        float w=ease((t-.12f)*5)*u;
        y+=w*(.021f*sn(q*(1220+410*t))+.016f*sn(q*2123));
        if(grand){
            float bloom=ease((t-.132f)*16)*u;
            float sweep=ease((t-.61f)*2.7f)*ease((end-t)*3.7f);
            y+=bloom*(.084f*sn(q*131)+.043f*sn(q*267)+.034f*sn(q*394)+.024f*sn(q*531));
            float glint=ease((t-.275f)*36)*u*u;
            y+=glint*(.054f*sn(q*1048)+.030f*sn(q*1573)+.027f*sn(q*1054));
            y+=sweep*(.21f*medal.hp+.020f*sn(q*(1540-491*t))+.012f*sn(q*(2130-477*t)));
            y*=.91f;
        }
    }
    return y;
}

void sfx(int type){
    if(type==5)flareAt=clock_s;
    if(type==4&&!paused&&!mute&&!fxOff)flareAt=-2;
    if(type == 4 || mute || fxOff || paused){
        for(int i=0; i<4; i++) fxGrains[i].length = 0;
        fxAir = fxHit = fxSlow = fxLow = fxBand = fxSmooth = fxChain = 0;
        fxSeed = 1971u;voiceSeed=83209u;fx=(FxState){.seed=7343u};
    }else if(type == 1){
        /* Every absorption feeds one continuously smoothed air stream. */
        fxHit = 1;
    }else if(type==5){
        /* The unlock and the starburst can share one frame. Leave
           the capture grains alone, lift only the two upper partials. */
        fxGrain(0,0,.48f,410,.25f,.044f);
        fxGrain(1,.045f,.51f,778,.009f,.027f);
        fxGrain(2,.08f,.46f,1042,.009f,.023f);
        fxGrain(3,.11f,.40f,1560,.005f,.014f);
    }else if(type == 2){
        if(fxGrains[3].length>0 || (fxGrains[0].length>0 && fxGrains[0].age<.18f))return;
        fxGrain(0, 0, .49f, 565.f, .014f, .072f);
        fxGrain(1, .008f, .397f, 569.5f, .009f, .034f);
        fxGrain(2, .014f, .26f, 1136.f, -.005f, .024f);
    }else if(type == 3 && fxGrains[3].length<=0){
        /* A single upward shimmer. The air fades underneath the gliding
           attack, and the glassy upper partials linger briefly. */
        fxGrain(0, 0, .29f, 407.f, .69f, .066f);
        fxGrain(1, .085f, .99f, 673.f, .008f, .062f);
        fxGrain(2, .106f, .81f, 677.2f, .004f, .028f);
        fxGrain(3, .168f, .80f, 1361.f, -.011f, .025f);
    }
}

float *audio(float rate){
    if(mute || fxOff || paused || rate < 8000.f){
        sfx(4);
        return fxSilence;
    }
    float dt = 1.f/rate;
    fxFractures(1024*dt);fxSwallow(1024*dt);
    for(int j=0; j<1024; j++){
        float mix = 0;
        for(int i=0; i<4; i++){
            FxGrain *g = &fxGrains[i];
            if(g->length <= 0) continue;
            g->age += dt;
            if(g->age <= 0) continue;
            if(g->age >= g->length){ g->length = 0; continue; }
            float u = g->age/g->length;
            float env = sat(g->age*(g->length>.55f?72.f:260.f))*(1-u)*(1-u);
            g->phase += TAU*dt*g->hz*(1+u*g->slide);
            if(g->phase > TAU) g->phase -= TAU;
            mix += g->gain*env*sn(g->phase);
        }

        /* A slowly moving band of filtered noise. Release continues after
           the last fragment has disappeared. No per-fragment oscillators. */
        fxHit = max(0, fxHit - 4*dt);
        float target = max(n > 0 ? .24f : 0, max(fxHit, sat(pulse)));
        if(fxGrains[3].length>0)target=0;
        fxChain += (sat(combo)-fxChain)*dt*7.f;
        fxAir += (target-fxAir)*dt*(target>fxAir ? 22.f : 8.f);
        if(fxAir > .0001f){
            fxSlow += dt*4.7f;
            if(fxSlow > TAU) fxSlow -= TAU;
            float hz = 365.f + 210.f*fxAir + 71.f*sn(fxSlow) - 20.f*min(diam,6) + 163.f*fxChain;
            float f = TAU*hz*dt;
            fxBand += f*(2*fxRandom()-1 - fxLow - .46f*fxBand);
            fxLow += f*fxBand;
            fxSmooth += min(1,8500.f*dt)*(fxLow-fxSmooth);
            mix += (.136f-.022f*fxChain)*fxAir*fxSmooth;
        }
        mix+=fxCrumbs(dt)+fxScratch(dt)+prizeSample(dt);
        fxBuffer[j] = (1-ease((blackTime-.68f)/1.91f))*mix/(1.f+1.8f*ab(mix));
    }
    return fxBuffer;
}
