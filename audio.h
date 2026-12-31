/* Pocket Gravity: fixed polyphony, mono float PCM, no external samples. */
typedef struct {
    float age, length, hz, slide, gain, phase;
} FxGrain;

static FxGrain fxGrains[12];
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

void sfx(int type){
    if(type==5)flareAt=clock_s;
    if(type==4&&!paused&&!mute)flareAt=-2;
    if(type == 4 || mute || paused){
        for(int i=0; i<12; i++) fxGrains[i].length = 0;
        fxAir = fxHit = fxSlow = fxLow = fxBand = fxSmooth = fxChain = 0;
        fxSeed = 1971u;
    }else if(type == 0){
        /* A short, rounded tap followed by scattered falling grains.
           Coalesce nearby bursts instead of stacking them. */
        if(fxGrains[7].length > 0) return;
        float c=sat(combo);
        fxGrain(0, 0, .135f, 255.f+44.f*c, -.69f+.10f*c, .103f-.009f*c);
        for(int i=1; i<8; i++){
            float delay = (.028f-.004f*c)*i + .014f*fxRandom();
            float hz = (390.f + 470.f*fxRandom())*(1+.18f*c);
            fxGrain(i,delay,.055f+.055f*fxRandom(),hz,-.52f+.17f*c,.076f-.005f*i-.006f*c);
        }
    }else if(type == 1){
        /* Every absorption feeds one continuously smoothed air stream. */
        fxHit = 1;
    }else if(type==5){
        /* The unlock and the starburst can share one frame. Leave
           the capture grains alone, lift only the two upper partials. */
        fxGrain(8,0,.48f,410,.25f,.044f);
        fxGrain(9,.045f,.51f,778,.009f,.027f);
        fxGrain(10,.08f,.46f,1042,.009f,.023f);
        fxGrain(11,.11f,.40f,1560,.005f,.014f);
    }else if(type == 2){
        if(fxGrains[11].length>0 || (fxGrains[8].length>0 && fxGrains[8].age<.18f))return;
        fxGrain(8, 0, .49f, 565.f, .014f, .072f);
        fxGrain(9, .008f, .397f, 569.5f, .009f, .034f);
        fxGrain(10, .014f, .26f, 1136.f, -.005f, .024f);
    }else if(type == 3 && fxGrains[11].length<=0){
        /* A single upward shimmer. The air fades underneath the gliding
           attack, and the glassy upper partials linger briefly. */
        fxGrain(8, 0, .29f, 407.f, .69f, .066f);
        fxGrain(9, .085f, .99f, 673.f, .008f, .062f);
        fxGrain(10, .106f, .81f, 677.2f, .004f, .028f);
        fxGrain(11, .168f, .80f, 1361.f, -.011f, .025f);
    }
}

float *audio(float rate){
    if(mute || paused || rate < 8000.f){
        sfx(4);
        return fxSilence;
    }
    float dt = 1.f/rate;
    for(int j=0; j<1024; j++){
        float mix = 0;
        for(int i=0; i<12; i++){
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
        if(fxGrains[11].length>0)target=0;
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
        fxBuffer[j] = (1-ease((blackTime-.68f)/1.91f))*mix/(1.f+1.8f*ab(mix));
    }
    return fxBuffer;
}
