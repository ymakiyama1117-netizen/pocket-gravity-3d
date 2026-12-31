/* A point, a short glowing strand or a diffused knot of gas. Each sample
   has a position in the body's own three-dimensional frame. Its number
   is also the shard number, so breaking a cloud does not reshuffle it. */
typedef struct {V p,q;uint rgb;float size;int mat;} DeepMark;
static float deepRand(uint i){
    uint h=i*0x9e3779b9u+0xcaf27dadu;
    h=(h^(h>>16))*0x7feb352du;h=(h^(h>>15))*0x846ca68bu;
    return (h^(h>>16))*(1.f/4294967296.f);
}
static V deepRGB(uint rgb){return v((rgb>>16)&255,(rgb>>8)&255,rgb&255);}
static uint deepMix(uint a,uint b,float f){return color24(atlasMix(deepRGB(a),deepRGB(b),f));}
static V deepTurn(V p,float angle){
    float a=cs(angle),b=sn(angle);return v(p.x*a-p.y*b,p.x*b+p.y*a,p.z);
}
static V deepSlant(V p,float c){
    float s=__builtin_sqrtf(1-c*c);return v(p.x,p.y*c-p.z*s,p.y*s+p.z*c);
}
/* Tilt the body into the orthographic camera's coordinate frame. */
static V deepAxis(V p){return v(p.x,.8772685f*p.y+.48f*p.z,-.48f*p.y+.8772685f*p.z);}
static V deepPoint(Item *o,V local){
    float radius=o->radius;
    if(o->broken)radius*=emerge((int)(o-items));
    return add(o->pos,mul(local,radius));
}
static V deepAt(Item *o,V p){
    V q=deepAxis(p);
    if(o->broken){
        float s=tiltNow,c=__builtin_sqrtf(1-s*s);
        q=v(p.x,c*p.y+s*p.z,-s*p.y+c*p.z);
    }
    return deepPoint(o,q);
}
/* Unlit gas has no surface normal. Store its local pivot there so the
   vertex shader can follow camera pitch without re-uploading a mesh. */
static V deepPivot(Item *o){return o->pos;}
static void deepQuad(Item *o,V p,V right,V up,uint c){
    V a=deepAt(o,p),u=mul(deepAxis(right),o->radius),w=mul(deepAxis(up),o->radius);
    flat(sub(sub(a,u),w),sub(add(a,u),w),add(add(a,u),w),add(sub(a,u),w),deepPivot(o),c);
}
static void deepRay(Item *o,V p,V q,float width,uint color){
    V u=sub(q,p),w=unit(v(-u.y,u.x,0));
    deepQuad(o,mul(add(p,q),.5f),add(mul(u,.58f),mul(unit(u),width*.35f)),mul(w,width),color);
}
static int loopCount(uint col){return (col&255)>(col>>16)?10:(col&255)<36?22:15;}
static V deepLoop(int id,float t,uint col){
    /* Blue-white stars have short, clean arches. Red supergiants have
       flaring clusters of turbulent plumes rooted in broad granules. */
    float heat=(col&255)/255.f,flare=1-heat;
    uint key=col+id*17;
    float a=(id/2)*2.39996f+6*deepRand(col)+.36f*deepRand(key+3);
    float seed=deepRand(key+771),spread=.025f+(.054f+.115f*flare)*deepRand(key+87);
    float h=(.045f+(.064f+.24f*flare)*seed*seed)*sn(PI*t);
    float b=TAU*t+id;
    return deepTurn(v(.975f+h*(1+(.035f+.13f*flare)*sn(3*b)),
                      spread*cs(PI*t)+h*(.43f*sn(a)+.21f*flare*sn(b)),
                      .18f*sn(3*a)+.21f*h*cs(b)),a);
}
static uint deepHeat(V normal,uint col){
    V c=deepRGB(col);
    float cells=.59f+.83f*c.z/255;
    float x=normal.x*cells+c.z*.82f/255,y=normal.y*cells+c.y*.76f/255,z=normal.z*cells+c.x*.89f/255;
    /* Evaluate the photosphere field from the material shader. */
#define sin sn
    DEEP_SURFACE
#undef sin
    V hot=atlasMix(had(c,v(.48f,.27f,.33f)),mul(c,1.1f),ease((f+.1f)/.68f));
    hot=atlasMix(hot,v(255,255,255),.78f*ease((f-.55f)/.63f));
    return color24(v(min(hot.x,255),min(hot.y,255),min(hot.z,255)));
}
/* Keep the radial offset as the normal for inexpensive GPU scaling. */
static void deepBall(Item *o,int rings,uint material){
    V prev[57];
    for(int i=0;i<=rings;i++){
        float a=PI*((float)i/rings-.5f);
        V q=v(0,0,0),old=q;
        for(int j=0;j<=2*rings;j++){
            float t=PI*j/rings;
            V p=mul(unit(v(cs(a)*sn(t),sn(a),cs(a)*cs(t))),o->radius);
            if(i&&j)quad(add(o->pos,old),add(o->pos,prev[j]),add(o->pos,p),add(o->pos,q),
                         old,prev[j],p,q,material);
            if(i)old=prev[j];
            prev[j]=q=p;
        }
    }
}
static void deepStar(Item *o,uint col,uint accent){
    /* Corona behind an opaque sphere, followed by arching magnetic loops. */
    deepQuad(o,v(0,0,0),v(1.56f,0,0),v(0,1.56f,0),0x15000000|col);
    deepBall(o,28,col|0x14000000);
    for(int k=0;k<loopCount(col);k++){
        V p=deepLoop(k,0,col);
        for(int j=1;j<=23;j++){
            V q=deepLoop(k,j/23.f,col);
            float r=.018f+(.052f-.035f*(col&255)/255.f)*deepRand(col+k+13);
            deepRay(o,p,q,r,0x16000000|deepMix(col,accent,.48f));
            p=q;
        }
    }
}

/* The gas is distributed around deformed shells. Each strand is also
   the centreline of a cloud of lower-density, displaced particles. */
static V deepGas(int kind,int id,float t,float seed){
    float a=TAU*t,h=deepRand(id+743),j=deepRand(id+203)*2-1;
    float b=seed+id*2.39996f,k=sn(5*a+b)+.55f*cs(9*a-2*b);
    float w=.037f*k+.017f*sn(16*a+1.8f*k);
    if(kind==1){
        /* The compact Spirograph Nebula. Interleaved windings trace the
           bright shell around a smaller, blue-green volume. */
        float r=.71f+.095f*cs((id%2?6:7)*a+b)+.68f*w+.054f*sn(3*a+b);
        if(id%3==0)r=.44f+.10f*sn(5*a+b)+.51f*w;
        V p=v(r*cs(a),r*.82f*sn(a),.35f*sn(7*a+b)+.06f*j);
        return deepTurn(p,.98f);
    }
    if(kind==2){
        /* Separate layers in the Ring Nebula leave the centre open. */
        float r=.52f+.35f*h+.71f*w+.032f*cs(3*a+.5f)+.053f*cs(2*a+b);
        V p=v(r*cs(a),(.74f*r+.28f*w)*sn(a),.32f*j+.17f*sn(a));
        return deepTurn(p,.69f);
    }
    if(kind==3){
        /* Tangled shock front, with filaments crossing a blue cavity. */
        float r=.51f+.35f*h+w+.052f*sn(3*a+b)+.041f*sn(10*a+w*9);
        V p=deepTurn(deepSlant(v(r*cs(a),r*sn(a),.08f*k),.28f+.67f*ab(j)),b);
        p.y*=.72f;p.y+=.08f*sn(4*p.x+b);return deepTurn(p,.56f);
    }
    if(kind==12){
        /* Expanding, radiating gas lanes around the Tarantula's core. */
        float r=(.63f+.32f*h)*__builtin_sqrtf(t);
        float u=id*2.39996f+.39f*sn(5*t+id)+.065f*k;
        return v((r+w)*cs(u),.82f*(r-w)*sn(u),j*(.21f+.25f*t)+.04f*k);
    }
    /* The Lagoon's two luminous banks leave a dark, sinuous channel. */
    float x=t*1.84f-.92f;
    float gap=.052f+.124f*sn(4*x+.6f)+.027f*sn(13*x+b);
    float bank=(.124f+h*.42f+.066f*cs(3*a+b))*__builtin_sqrtf(max(0,1-x*x));
    return deepTurn(v(x,(id%2?1:-1)*(bank+w)+gap,.21f*j+.14f*sn(a+b)),.23f);
}
static DeepMark deepCloud(int kind,uint col,uint accent,int i,float a,float b,float h,float j){
    int line=i%3==0,k=i/3,id=k/49;
    float t=(k%49)/49.f,phase=deepRand(col)*TAU;
    if(kind==3&&(col&255)>100)kind=12;
    if(!line)t=a;
    V p=deepGas(kind,id,t,phase);
    uint rgb=deepMix(col,accent,.45f+.40f*cs(id*3.71f+4*t)+.20f*b);
    if(kind==3)rgb=line?deepMix(col,0xffad4a,.63f*b):deepMix(0x182d7a,0xb74c29,.15f+.74f*h);
    if(kind==1)rgb=id%3?deepMix(0xea3922,0xff9335,b):deepMix(0x0b82ba,0x1be3c1,h);
    if(kind==2)rgb=deepMix(0x0ec2dd,0xf35921,ease((deepRand(id+743)-.26f)*1.84f));
    if(kind==12)rgb=deepMix(0xce245f,0x3555c0,h*.8f);
    if(kind==4)rgb=deepMix(0xff3475,0x3668ef,ease(.5f+.7f*p.x+.16f*sn(t*7)));
    if(line){
        V q=deepGas(kind,id,t+1/49.f,phase);
        return (DeepMark){p,q,rgb,.013f+.025f*j,25};
    }
    V cloud=v(b-.5f,h-.5f,j-.5f);
    p=add(p,mul(cloud,kind==3?.29f:kind==2?.21f:.27f));
    if(kind==1&&i%4==2){p=mul(p,.52f);rgb=0x0a7caa;}
    if(kind==2&&i%5==2){p=mul(p,.81f);rgb=0x1474b6;}
    if(kind==3&&i%5<2){p=mul(p,.51f);rgb=deepMix(0x2164c4,accent,j);}
    if(kind==4&&i%4==1)rgb=deepMix(0xb82342,0xff9036,j);
    int sparkle=i%23==1;
    if(i==1&&kind!=4)return (DeepMark){.p={0,0,0},.rgb=0xfff3db,.size=.167f,.mat=26};
    if(sparkle)rgb=deepMix(0x87cbff,0xffdfb2,h);
    if(i%131==2)return (DeepMark){.p=p,.rgb=rgb,.size=.049f+.067f*b,.mat=26};
    float r=sparkle?.009f+.016f*b:(.043f+.067f*j)*(kind==12?.91f:1);
    return (DeepMark){.p=p,.rgb=rgb,.size=r,.mat=sparkle?24:23};
}

/* Disks are built before rotating them into the observer's line of
   sight. A luminous arm, the dust lane beside it and the sparse halo
   therefore stay aligned even as they start coming apart. */
static DeepMark deepGalaxy(int kind,uint col,uint accent,int i,float a,float b,float h,float j){
    float phase=deepRand(col),fog=deepRand(i+1851),s=deepRand(i+4323);
    float r=.075f+.875f*__builtin_sqrtf(a),angle=b*TAU;
    int gas=fog<.5f,flare=i%73==0;
    uint warm=deepMix(0xff8428,0xffcc73,h),rgb=deepMix(col,accent,h*h);
    V p;
    if(kind==5){
        /* Irregular satellite galaxies. Individual groups of young stars
           are embedded in an off-centre bar and its trailing fan. */
        float x=(a*2-1)*.78f;
        float w=.24f+.17f*cs(3.47f*x+phase*3);
        p=v(x,.16f*sn(4*x+phase*TAU)+(b+h-1)*(.29f+w),.34f*(j-.5f));
        if(i%4==0){
            int clump=i%7;
            float theta=clump*2.4f+phase*TAU;
            p=v(.62f*cs(theta)+.295f*(a-.5f),.46f*sn(theta)+.253f*(b-.5f),.21f*sn(2*theta)+.21f*(j-.5f));
            rgb=deepMix(col,clump%2?0xff3279:0x2473ff,.43f+.57f*h);
        }else if(i%7==3)p=mul(p,1.2f);
        p=deepTurn(p,phase*3.64f-.75f);
    }else{
        int bar=i%15==0;
        if(kind==6){
            /* Two long streams leave the ends of the bar at changing
               pitch. Shorter branches split off at different radii.
               Older stars fill in the faint disk between the arms. */
            float side=i%2?1:-1,split=deepRand(i+4939);
            r=.144f+(.774f+.048f*side)*a;
            float turn=(6.34f+.41f*side)*(r-.228f)/(r+.21f);
            float drift=.13f*sn(13*r+side)+.054f*cs(31*r-side);
            angle=.45f+(i%2?0:PI)+turn+drift;
            if(split<.31f)angle+=side*(.21f+1.14f*ease((r-.32f-side*.09f)*2.32f));
            else if(split>.72f)angle=b*TAU;
            float scatter=.28f+.2f*sn(24*r+side)+.17f*h;
            angle+=(b+j-1)*scatter;
            r+=.088f*(h-.5f);
            p=v(r*cs(angle),r*sn(angle),.125f*(j-.5f));
            if(bar)p=deepTurn(v(.58f*(a-.5f),.182f*(h+b-1),.15f*(j-.5f)),.45f);
            rgb=split>.72f?deepMix(0x372a71,0xae5d33,h):deepMix(0x2e66ff,0x8aeaff,h*h);
            if(r<.48f&&j<.4f)rgb=deepMix(0xbc5922,0xffc16c,b);
            p=deepTurn(deepSlant(p,.79f),.53f);
        }else if(kind==7){
            /* Andromeda's inclined, ring-rich disk and its bright bulge. */
            angle=(i%2)*PI+8.5f*(1-r)+.74f*(b+h-1)+.086f*sn(39*r+j);
            if(i%4==0)angle=b*TAU;
            if(i%5==1)r=.45f+.25f*a;
            p=v(r*cs(angle),r*sn(angle),.062f*(j-.5f));
            if(bar)p=v(.41f*(a-.5f),.29f*(b-.5f),.27f*(h-.5f));
            rgb=deepMix(0x4675cc,0xbd7842,ease(.54f+h-.85f*r));
            p=deepTurn(deepSlant(p,.35f),.54f);
        }else{
            /* The long pair of tidal arms of NGC 6872, with a companion. */
            float q=.128f+.798f*__builtin_sqrtf(a);
            angle=(i%2)*PI+.15f+(i%2?3.42f:3.08f)*(1-q)*(1-q)+.32f*(h+b-1);
            angle+=.076f*sn(14*q+h)+(i%11<3?.29f:0);
            p=v(q*cs(angle)+.14f*(j-.5f),q*sn(angle)+.175f*(b-.5f),.12f*(j-.5f));
            if(bar)p=v(.54f*(a-.5f),.21f*(b-.5f),.125f*(h-.5f));
            if(i%21==2){p=v(-.33f+.23f*(a-.5f),.59f+.15f*(h-.5f),.21f*(b-.5f));rgb=warm;}
            else rgb=deepMix(0x4c53df,0xd355a6,h*h);
            p=deepTurn(deepSlant(p,.86f),-.41f);
        }
        if(bar||r<.19f)rgb=warm;
        else if(i%11==2)rgb=deepMix(0xff2662,0xff8db4,b);
        else if(i%5==2)rgb=deepMix(0x5c6cc4,0x65c9ff,a);
        if(kind==7&&i%57==2){p=v(.09f+.091f*(a-.5f),.54f+.07f*(h-.5f),-.33f);rgb=warm;}
        if(i==0)return (DeepMark){.p={0,0,0},.rgb=0xffdf94,.size=.212f,.mat=26};
    }
    if(!gas&&s<.18f)rgb=deepMix(0xffcd91,0x8fcbff,b);
    if(flare)return (DeepMark){.p=p,.rgb=rgb,.size=.04f+.048f*h,.mat=26};
    float radius=gas?.059f+.047f*s:.012f+.014f*s*s;
    if(kind>=7)radius*=kind==7?.77f:.68f;
    return (DeepMark){.p=p,.rgb=rgb,.size=radius,.mat=gas?23:24};
}
static DeepMark deepCluster(uint col,uint accent,int i,float a,float b,float h,float j){
    /* Two large ellipticals and many small edge-on or face-on disks. */
    int local=((col>>8)&255)>180;
    int id=i%34;float k=deepRand(id+491),angle=id*2.39996f;
    if(local&&i%4<2){
        /* The Local Group is dominated by two very different disks. */
        int galaxy=i%4;
        float rad=.06f+.325f*__builtin_sqrtf(a),turn=5.9f*a+PI*(i%7%2)+1.22f*(h-.5f)+.11f*sn(j*31);
        if(i%9==0)rad*=.23f;
        V p=deepSlant(v(rad*cs(turn),rad*sn(turn),.034f*(b-.5f)),galaxy?.45f:.87f);
        p=add(deepTurn(p,galaxy?-.69f:.79f),galaxy?v(.37f,.18f,-.1f):v(-.34f,-.24f,.22f));
        uint c=rad<.11f?0xffb25a:deepMix(0x367de1,accent,h*h);
        return (DeepMark){.p=p,.rgb=c,.size=i%3?.012f:.064f,.mat=i%3?24:23};
    }
    float r=.89f*__builtin_sqrtf(id/34.f),theta=b*TAU;
    V centre=v(r*cs(angle),r*sn(angle),(.6f-r*.21f)*(2*deepRand(id+621)-1));
    if(id<2)centre=v(id?.16f:-.19f,id?.09f:-.085f,id?.16f:-.11f);
    float size=local?.045f+.049f*k:id<2?.194f:.045f+.096f*k;
    uint rgb=deepMix(col,accent,k);
    if(id<2||id%4==2)rgb=deepMix(0xeb8831,0xffbc76,h);
    V p=centre;
    if(i<34)return (DeepMark){.p=p,.rgb=rgb,.size=size*1.47f,.mat=26};
    if(id>1&&id%3==1)theta=(i%3==1?0:PI)+4.4f*a+.71f*b;
    float spread=id<2?.71f:.24f+.63f*k;
    V offset=deepTurn(deepSlant(v(cs(theta)*a,sn(theta)*a,.15f*(h-.5f)),spread),angle*3);
    p=add(p,mul(offset,size));
    if(i%7==2)p=add(p,v(.31f*(a-.5f),.25f*(j-.5f),.29f*(h-.5f)));
    int gas=i%3==0;
    return (DeepMark){.p=p,.rgb=rgb,.size=size*(gas?.71f:.121f+.16f*j),.mat=gas?23:24};
}

/* A sparse 3D set of nodes. Nearby knots are linked by bowed filaments,
   leaving voids. The final web is roughly spherical. Laniakea is drawn
   out into branches converging towards the Great Attractor. */
static V deepNode(int i,int whole){
    float h=deepRand(i+179)*2-1,a=i*2.399963f,r=.92f*root3((i+1)/41.f);
    float f=__builtin_sqrtf(1-h*h);
    V p=v(r*f*cs(a),r*f*sn(a),r*h);
    if(!whole){
        p.x=p.x*.9f-.11f*cs(6*p.y);
        p.y=.61f*p.y+.265f*sn(3.8f*p.x);p.z*=.53f;
        p=deepTurn(p,-.27f);
    }
    return p;
}
static V deepLink(int index,int whole,float t){
    /* Several consecutive samples run along each edge. */
    static int cached=-1;
    static V p,q;
    if(cached!=index*2+whole){
        cached=index*2+whole;
        int source=index%41;
        p=deepNode(source,whole);
        float best=12;
        for(int j=0;j<41;j++){
            if(j==source)continue;
            V other=deepNode(j,whole),d=sub(other,p);
            float score=dot(d,d)*(.38f+deepRand(index*51+j));
            if(j<source)score*=.61f;
            if(score<best){q=other;best=score;}
        }
    }
    V curve=v(cs(index*1.57f),sn(index*2.3f),cs(index*.7f));
    return add(atlasMix(p,q,t),mul(curve,sn(t*PI)*(.023f+.12f*len(sub(p,q)))));
}
static DeepMark deepWeb(int kind,uint col,uint accent,int i,float a,float b,float h,float j){
    int whole=kind==11;
    uint rgb=deepMix(col,accent,h>.55f?.92f:.06f);
    if(i<41)return (DeepMark){.p=deepNode(i,whole),.rgb=deepMix(rgb,0xffffe1,b),.size=.078f+.093f*a,.mat=26};
    int strand=(i-41)/12;
    if(whole&&strand%2&&i%5<2){
        float theta=TAU*a,z=2*h-1,r=.865f+.116f*b;
        float f=__builtin_sqrtf(1-z*z);
        V p=v(cs(theta)*r*f,sn(theta)*r*f,r*z);
        rgb=deepMix(0x65bafa,0xff9659,.5f+.31f*sn(7*theta+14*z)+.17f*b);
        int gas=i%2;
        return (DeepMark){.p=p,.rgb=rgb,.size=gas?.134f:.024f,.mat=gas?23:24};
    }
    float t=((i-41)%12)/12.f;
    V p=deepLink(strand,whole,t);
    if(strand%2==0){
        V q=deepLink(strand,whole,t+1/12.f);
        rgb=deepMix(col,accent,ease((deepRand(strand+180)-.25f)*2));
        return (DeepMark){p,q,rgb,.012f+.018f*b,25};
    }
    float scatter=.037f+.078f*j*j;
    p=add(p,mul(v(a-.5f,b-.5f,h-.5f),scatter));
    int gas=i%3==1;
    return (DeepMark){.p=p,.rgb=rgb,.size=gas?.064f+.04f*h:.006f+.023f*j,.mat=gas?23:24};
}
static DeepMark deepMark(int kind,uint col,uint accent,int i){
    uint key=(uint)i*13+col;
    float a=deepRand(key),b=deepRand(key+1),h=deepRand(key+2),j=deepRand(key+3);
    if(kind<=4)return deepCloud(kind,col,accent,i,a,b,h,j);
    if(kind<=8)return deepGalaxy(kind,col,accent,i,a,b,h,j);
    if(kind==9)return deepCluster(col,accent,i,a,b,h,j);
    return deepWeb(kind,col,accent,i,a,b,h,j);
}
static void deepMesh(Item *o,int kind,uint col,uint accent){
    col&=0xffffff;accent&=0xffffff;
    if(!kind){deepStar(o,col,accent);return;}
    if(kind<=4){
        const float tilt[]={0,.98f,.69f,.56f,.23f};
        uint mat=kind==3&&(col&255)>100?32:27+kind;
        deepQuad(o,v(0,0,-1),deepTurn(v(1,0,0),tilt[kind]),deepTurn(v(0,1,0),tilt[kind]),(mat<<24)|col);
    }else if(kind>=6&&kind<=8){
        float a=kind==8?-.41f:.54f,b=kind==7?.41f:.79f;
        deepQuad(o,v(0,0,-1),deepTurn(v(.96f,0,0),a),deepTurn(v(0,b,0),a),0x17b6c5ff);
        deepQuad(o,v(0,0,-1),deepTurn(v(.55f,0,0),a),deepTurn(v(0,.29f,0),a),0x17ff7621);
    }
    if(kind==11)deepQuad(o,v(0,0,-1),v(1.12f,0,0),v(0,1.12f,0),0x1b81cbff);
    float weight=clamp(__builtin_sqrtf(2840.f/max(o->pieces,1)),.82f,1.16f);
    for(int i=0;i<o->pieces;i++){
        DeepMark m=deepMark(kind,col,accent,i);
        float r=weight*m.size;
        uint c=m.rgb|((uint)m.mat<<24);
        if(m.mat==25)deepRay(o,m.p,m.q,r,c);
        else deepQuad(o,m.p,v(r,0,0),v(0,r,0),c);
    }
}
static V deepSample(Item *o,int kind,uint col,uint accent,int j,uint *color){
    col&=0xffffff;accent&=0xffffff;
    if(!kind){
        if(j%25==0){
            *color=deepMix(col,accent,.48f);
            return deepAt(o,deepLoop((j/25)%loopCount(col),deepRand(j+61),col));
        }
        float h=deepRand(j+213)*2-1,a=TAU*deepRand(j+103);
        float r=__builtin_sqrtf(1-h*h);
        V d=unit(v(r*sn(a),h,r*cs(a)));
        *color=deepHeat(d,col);
        return deepPoint(o,d);
    }
    DeepMark m=deepMark(kind,col,accent,j);
    *color=m.rgb;
    return deepAt(o,m.mat==25?atlasMix(m.p,m.q,deepRand(j+479)):m.p);
}

static uint exoTint(Companion style){
    /* Adjacent catalogue entries often cycle through the same four types.
       An eleven-colour sequence avoids locking a type to one or two hues. */
    static const uint palette[4][11]={
        {0xd98953,0xb6b2ae,0x8198ae,0xb75144,0xffc982,0xbb93ac,0xd26838,0x89b8ba,0xa3978c,0xc7bc8b,0xe1c7b0},
        {0xfb6021,0x3ad6bd,0xf4be69,0x8b8ae3,0xe58c4d,0x55baff,0xce4f45,0x62c1a4,0xae87ce,0xec9363,0x5dcfde},
        {0x32cad7,0x6582f5,0x76edd4,0xb493f8,0x96e4fb,0x37b5a9,0x629fec,0xdba9da,0x88f0f6,0x4dbce8,0x9481ec},
        {0xffaa47,0xa08bcf,0xf1c697,0xe66443,0x68a6e1,0xffcf83,0xc67d69,0x86c7ba,0xe4869c,0xed9b55,0xc8aeea}
    };
    const uint *p=palette[style.type-5];
    uint id=(uint)style.exo;
    return deepMix(p[(id/4)%11],p[(id/4+6)%11],.22f*deepRand(id+952));
}
#define vec3 V
#define clip sat
#define abs ab
#define dye atlasMix
#define rgb(r,g,b) mul(v(r,g,b),1.f/255.f)
#define sin sn
static V exoPaint(V n,V c,float kind){EXO_PAINT}
#undef sin
#undef rgb
#undef dye
#undef abs
#undef clip
#undef vec3
/* Small satellites share a low-cost point distribution with their own
   fragments. One little disk uses fewer vertices than a hundred stars. */
static V companionSample(Item *o,Companion style,int j,uint *color){
    if(!style.type&&deep<3)return deepSample(o,0,style.tint,style.accent,j,color);
    uint key=style.tint+61u*(uint)(o-items)+13u*j;
    float a=deepRand(key),b=deepRand(key+1),h=deepRand(key+2);
    float angle=a*TAU;
    V p;
    *color=deepMix(style.tint,style.accent,b*b);
    if(style.type>=5){
        float y=h*2-1,r=__builtin_sqrtf(1-y*y);
        p=v(r*cs(angle),y,r*sn(angle));
        V tint=mul(deepRGB(exoTint(style)),1.f/255.f);
        *color=color24(mul(exoPaint(p,tint,style.type),255));
        return deepPoint(o,p);
    }else if(!style.type){
        float h2=h*2-1,r=__builtin_sqrtf(1-h2*h2);
        p=v(r*cs(angle),r*sn(angle),h2);
        *color=deepMix(style.tint,0xffffff,.38f*h);
    }else if(style.type>=3){
        int clump=style.type==4?j%5:0;
        float r=.035f+.93f*b;
        float phi=(j%2)*PI+5*r+.81f*(a-.5f);
        p=deepSlant(v(r*cs(phi),r*sn(phi),.17f*(h-.5f)),.34f+.52f*deepRand(style.tint+clump));
        if(r<.29f)*color=0xffcd75;
        if(clump)p=add(mul(p,.26f),v(.72f*cs(2.41f*clump),.67f*sn(2.41f*clump),clump*.11f));
        else if(style.type==4)p=mul(p,.52f);
        p=deepTurn(p,6*deepRand(style.accent+(int)(o-items)));
    }else{
        float r=style.type==1?.93f*b:.42f+.41f*b+.12f*sn(3*angle);
        p=deepTurn(v(r*cs(angle),r*.76f*sn(angle),r*(h-.5f)),deepRand(style.tint)*TAU);
    }
    return deepAt(o,p);
}
static void companionMesh(Item *o,Companion style){
    if(!style.type&&deep<3){deepStar(o,style.tint,style.accent);return;}
    if(style.type>=5){
        deepBall(o,10,exoTint(style)|((uint)(style.type+29)<<24));
        return;
    }
    if(!style.type){
        deepQuad(o,v(0,0,0),v(1.57f,0,0),v(0,1.57f,0),0x15000000|style.tint);
        deepBall(o,7,style.tint|0x21000000);
        return;
    }
    V zero=v(0,0,0);
    deepQuad(o,zero,v(.93f,0,0),v(0,.93f,0),style.tint|(style.type==2?0x1e000000:0x17000000));
    deepQuad(o,zero,v(.54f,0,0),v(0,.54f,0),style.accent|0x1a000000);
    for(int j=0;j<o->pieces;j++){
        uint c;
        V p=companionSample(o,style,j,&c);
        float r=o->radius*(j%11==0?.23f:j%3?.093f:.31f);
        uint mat=j%11==0?26:j%3?24:23;
        V u=v(r,0,0),w=deepAxis(v(0,r,0));
        flat(sub(sub(p,u),w),sub(add(p,u),w),add(add(p,u),w),add(sub(p,u),w),deepPivot(o),(mat<<24)|c);
    }
}
