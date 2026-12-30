/* Pocket Gravity: fixed polyphony, mono float PCM, no external samples. */
typedef struct {
    float age, length, hz, slide, gain, phase;
} FxGrain;

static FxGrain fxGrains[12];
static unsigned fxSeed = 1971u;
static float fxAir, fxHit, fxSlow, fxLow, fxBand, fxSmooth;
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
    if(type == 4 || mute || paused){
        for(int i=0; i<12; i++) fxGrains[i].length = 0;
        fxAir = fxHit = fxSlow = fxLow = fxBand = fxSmooth = 0;
        fxSeed = 1971u;
    }else if(type == 0){
        /* A short, rounded tap followed by scattered falling grains.
           Coalesce nearby bursts instead of stacking them. */
        if(fxGrains[7].length > 0) return;
        fxGrain(0, 0, .135f, 255.f, -.69f, .103f);
        for(int i=1; i<8; i++){
            float delay = .028f*i + .014f*fxRandom();
            float hz = 390.f + 470.f*fxRandom();
            fxGrain(i, delay, .055f+.055f*fxRandom(), hz, -.52f, .076f-.005f*i);
        }
    }else if(type == 1){
        /* Every absorption feeds one continuously smoothed air stream. */
        fxHit = 1;
    }else if(type == 2 || type == 3){
        /* One glassy ping with a brighter, longer tail on completion. */
        float hz = type == 3 ? 675.f : 565.f;
        float tail = type == 3 ? .88f : .49f;
        fxGrain(8, 0, tail, hz, .014f, .072f);
        fxGrain(9, .008f, tail*.81f, hz*1.008f, .009f, .034f);
        fxGrain(10, .014f, tail*.53f, hz*2.011f, -.005f, .024f);
        if(type == 3) fxGrain(11, .081f, .56f, hz*3.005f, -.008f, .014f);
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
            float env = sat(g->age*260.f)*(1-u)*(1-u);
            g->phase += TAU*dt*g->hz*(1+u*g->slide);
            if(g->phase > TAU) g->phase -= TAU;
            mix += g->gain*env*sn(g->phase);
        }

        /* A slowly moving band of filtered noise. Release continues after
           the last fragment has disappeared. No per-fragment oscillators. */
        fxHit = max(0, fxHit - 4*dt);
        float target = max(n > 0 ? .24f : 0, max(fxHit, sat(pulse)));
        fxAir += (target-fxAir)*dt*(target>fxAir ? 22.f : 8.f);
        if(fxAir > .0001f){
            fxSlow += dt*4.7f;
            if(fxSlow > TAU) fxSlow -= TAU;
            float hz = 365.f + 210.f*fxAir + 71.f*sn(fxSlow) - 20.f*min(diam,6);
            float f = TAU*hz*dt;
            fxBand += f*(2*fxRandom()-1 - fxLow - .46f*fxBand);
            fxLow += f*fxBand;
            fxSmooth += min(1,8500.f*dt)*(fxLow-fxSmooth);
            mix += .136f*fxAir*fxSmooth;
        }
        fxBuffer[j] = mix/(1.f+1.8f*ab(mix));
    }
    return fxBuffer;
}
