/* An irregular coast, sampled from the city edge out to the shallows.
   Coordinates in this file use a 430 m reference island. The six land
   masses are scaled about sea level, preserving the road surface at home. */
#ifndef POCKET_GRAVITY_ISLAND_H
#define POCKET_GRAVITY_ISLAND_H
static float isleScale;
static int isleID,isleN,isleR;
static V isleGrid[129][23];

static V isleWorld(V a){
    return v(a.x*isleScale,(a.y+1.4f)*isleScale-1.4f,a.z*isleScale);
}
static void isleTri(V a,V b,V c,uint color){
    tri3(isleWorld(a),isleWorld(b),isleWorld(c),color);
}
static void isleBox(float x,float y,float z,float w,float h,float d,uint c){
    V p=isleWorld(v(x,y,z));
    box(p.x,p.y,p.z,w*isleScale,h*isleScale,d*isleScale,c);
}
static void islePillar(V p,float bottom,float top,float r,float s,uint c){
    V t=isleWorld(p);
    rod(t.x,t.y+bottom*isleScale,t.z,t.x,t.y+top*isleScale,t.z,
        r*isleScale,s*isleScale,c);
}
static uint isleMix(uint a,uint b,float t){
    uint q=(uint)(sat(t)*256),p=256-q;
    return ((((a&0xff00ff)*p+(b&0xff00ff)*q)>>8)&0xff00ff)
         | ((((a&0x00ff00)*p+(b&0x00ff00)*q)>>8)&0x00ff00);
}

/* A hand-drawn profile. Cubic interpolation rounds the coves and headlands.
   Each subsequent island has different asymmetry, folds and orientation. */
static float isleCoast(float angle){
    static const float key[32]={
        135,156,213,228,163,148,172,145,113,114,143,170,147,129,161,215,
        224,206,147,158,212,205,177,198,160,148,195,212,198,211,229,160
    };
    float a=angle+1.31f*isleID;
    float t=(a+(isleID?.097f*sn(5*a):0))*32/TAU;
    int i=(int)t;t-=i;
    float b=key[(i-1)&31],c=key[i&31],d=key[(i+1)&31],e=key[(i+2)&31];
    float r=c+.5f*t*(d-b+t*(2*b-5*c+4*d-e+t*(3*(c-d)+e-b)));
    r+=6.3f*sn(15*a+.35f)+3.4f*sn(29*a+3)+2.8f*cs(39*a);
    if(isleID>0){
        float bend=sn(a*3+isleID);
        r*=.9f+.13f*sn(2*a)+.105f*bend;
        r=max(r,113+8*sn(7*a));
    }
    return r;
}
static float islePeak(float x,float z,float cx,float cz,float w,float d){
    x=(x-cx)/w;z=(z-cz)/d;
    float f=sat(1-__builtin_sqrtf(x*x+z*z));
    return f*(.7f+.3f*f);
}
static float isleAltitude(float x,float z,float fromTown,float inland){
    float ox=x,oz=z;
    if(isleID){
        float a=isleID*.96f;
        x=cs(a)*ox+sn(a)*oz;z=cs(a)*oz-sn(a)*ox;
    }
    float u=x+8*sn(.071f*z+.2f*isleID),w=z+7*sn(.092f*x);
    float ridge=59*islePeak(u,w,-103,-132,106,94)+37*islePeak(u,w,-17,-142,109,63)
               +49*islePeak(u,w,83,-116,103,95)+36*islePeak(u,w,153,-94,73,88)
               +36*islePeak(u,w,-158,-23,77,85)+21*islePeak(u,w,-45,102,72,61)
               +19*islePeak(u,w,134,66,72,58);
    if(isleID>=4){
        ridge+=58*islePeak(u,w,-22,6,149,85)+34*islePeak(u,w,74,29,82,91);
        ridge*=1.29f;
    }
    float crags=sn(.16f*x+sn(.075f*w))*cs(.113f*w+.041f*x);
    float h=(3.35f+ridge)*(1+.117f*crags)+2.4f*sn(.075f*u+.084f*w)+1.7f*sn(.11f*w);
    if(!isleID&&ox>64)h*=ease((ab(oz+10)-15)/27);
    float rise=isleID<4?ease(fromTown/24):1;
    return -.27f+max(.15f,h)*rise*ease(inland/20);
}
static float isleCliff(float a){
    a+=1.31f*isleID;
    return ease(.54f+.56f*cs(3*a-1.1f)-.43f*sn(a)+.21f*sn(7*a));
}
static V islePoint(int j,int i){
    float a=j*TAU/isleN;
    float core=isleID>=4?5:isleID==1?37:isleID==2?49:70;
    float rim=core/max(ab(cs(a)),ab(sn(a))),coast=isleCoast(a);
    float span=coast-rim;
    float t=i/(isleR-4.f),r=rim+t*(span-10);
    /* The channel is built into the topology, rather than painted across
       slopes. The last bend opens out into the southwest cove. */
    float water=-1.2f+17*ease((j-53)/28.f);
    if(!isleID&&j>=49&&j<=87&&i<=isleR-4){
        float flow=ease((j-49)/4.f)*ease((87-j)/5.f);
        float d=min(span-15,22+4.2f*sn(.53f*j)+4*cs(.24f*j));
        d+=(span-15-d)*ease((59-j)/6.f);
        float half=1.22f+1.9f*sat((82-j)/27.f);
        float rr=i<=3?(d-half)*i/3.f:d+half+(span-10-d-half)*(i-4)/(isleR-8);
        r+=(rr+rim-r)*flow;
    }
    int k=i-(isleR-4);
    float cliff=isleCliff(a);
    if(isleID<=1)cliff*=ease((ab(sn(a))-.105f)*8+1-cs(a));
    if(k>0)r=coast+(k==1?-4:k==2?0:k==3?1.8f:7.1f+1.5f*sn(11*a));
    if(i>0&&k<0&&isleID!=0)
        a+=.009f*sn(13.1f*i+8.71f*j)*sn(PI*t);
    float x=cs(a)*r,z=sn(a)*r-10;
    float h=isleAltitude(x,z,r-rim,coast-r);
    if(k==0)h=1.02f+cliff*(10+4*cs(9*a));
    if(k==1)h=-.28f+cliff*(8.3f+2.7f*cs(9*a));
    if(k>=2)h=-1.07f-(k-2)*.13f;
    if(!isleID&&j>=53&&j<=82){
        if(i==3||i==4)h=water;
        if(i==2||i==5)h=max(water+1.15f,h*.49f+water*.51f+.6f);
        if((j==53||j==54)&&i>=4&&k<2)h=-1.15f;
        /* Cut and fill for the approach to the bridge and castle. */
        if(j>=65&&j<=67&&i<=12&&i!=3&&i!=4){
            if(i<3)h=-.27f+4.09f*i;
            else h=8.6f+14.8f*ease((i-4)/8.f);
        }
    }
    return v(x,h,z);
}

/* Moist valleys and connected bands of woodland. The same density
   field shades the ground and drives the scatter, so clearings persist
   at a distance even when individual crowns become subpixel. */
static float isleGrove(float x,float z){
    float t=isleID*.821f;
    float band=sn(.076f*x+t+1.3f*cs(.041f*z))*cs(.083f*z+.018f*x);
    float folds=sn(.143f*x-.073f*z+t)+.76f*cs(.11f*x+.18f*z);
    return ease(.5f+.69f*band+.23f*folds);
}
static uint isleColor(int j,int i,V a,V b,V c){
    int shore=i-(isleR-4);
    float angle=(j+.5f)*TAU/isleN;
    float cliffs=isleCliff(angle);
    if(!isleID&&((i==3&&j>=53&&j<82)||(j==53&&i>=4&&shore<2)))
        return 0x38b4ce|WATER;
    if(shore==3)return isleMix(0x4ad3d1,0x20a4c0,.46f+.4f*cs(angle*7))|WATER;
    if(shore==2)return isleMix(0xd3fff1,0x89e9dd,cliffs)|WATER;
    if(shore>=0){
        uint sand=shore?0xf9da8b:0xe8bd68;
        return isleMix(sand,shore?0x977668:0xb69b78,ease((cliffs-.19f)*1.46f));
    }
    float h=(a.y+b.y+c.y)/3;
    V normal=unit(cross(sub(b,a),sub(c,a)));
    float slope=1-ab(normal.y);
    float hue=.51f+.19f*sn(.087f*a.x+.18f*b.z)+.14f*cs(.089f*c.x-.17f*c.z);
    uint grass=isleMix(0x52995b,0xa3bf56,hue);
    grass=isleMix(grass,0x2c754e,ease((h-4)/23)*.83f);
    float grove=isleGrove((a.x+b.x+c.x)/3,(a.z+b.z+c.z)/3);
    grass=isleMix(grass,0x215d42,grove*.77f*sat((h+.24f)*1.1f));
    uint stone=isleMix(0x84786a,0xb1aa95,hue);
    uint tint=isleMix(grass,stone,sat((slope-.21f)*2.25f+(h-35)*.019f));
    if(isleID>=4)tint=isleMix(tint,0xf2f8f4,ease((h-43+4*sn(a.z*.24f))/12.f));
    return tint|GROUND;
}
static void isleLand(void){
    for(int j=0;j<isleN;j++)
        for(int i=0;i<=isleR;i++)isleGrid[j][i]=islePoint(j,i);
    for(int i=0;i<=isleR;i++)isleGrid[isleN][i]=isleGrid[0][i];
    V center=v(0,isleID<4?-.27f:isleAltitude(0,-10,0,99),-10);
    for(int j=0;j<isleN;j++){
        uint mid=isleID>=4?0x999482:0x84ac60;
        isleTri(center,isleGrid[j+1][0],isleGrid[j][0],mid|GROUND);
        for(int i=0;i<isleR;i++){
            V a=isleGrid[j][i],b=isleGrid[j+1][i];
            V c=isleGrid[j+1][i+1],d=isleGrid[j][i+1];
            if((i+j)&1){V save=a;a=b;b=c;c=d;d=save;}
            isleTri(a,b,c,isleColor(j,i,a,b,c));
            isleTri(a,c,d,isleColor(j,i,a,c,d));
        }
    }
}

/* Irregular crowns and overlapping boughs, separate from the game's
   random stream. Detail is concentrated where the camera starts. */
static uint isleSeed;
static float isleRandom(void){
    isleSeed=1664525u*isleSeed+1013904223u;
    return (isleSeed>>8)*(1.f/16777216);
}
/* Contact patches lie in the local hillside plane, outside the solids. */
typedef struct { V p,normal;float width; } Copse;
static Copse copse[1024];
static int trees;
static int isleTree(V p,float density,V normal){
    float moisture=.54f+.32f*sn(.062f*p.x+.071f*p.z);
    int fir=isleRandom()<sat(.32f+.017f*p.y+.22f*moisture);
    float h=(isleID?11:7.3f)*(.63f+isleRandom()*.85f+.33f*density);
    float width=h*(fir?.318f:.465f)*(.81f+.34f*isleRandom());
    if(!isleID&&trees<1024)copse[trees++]=(Copse){p,normal,width};
    float angle=TAU*isleRandom();
    V tip=add(p,v(width*.24f*cs(angle),h,width*.21f*sn(angle)));
    uint leaf=fir?isleMix(0x124f48,0x3f8a47,isleRandom()):isleMix(0x398247,0x99bb42,isleRandom());
    if(!fir&&isleRandom()<.063f)leaf=isleMix(0xcd6c2c,0xf1bd3c,isleRandom());
    uint dark=isleMix(0x0e3d33,leaf,.42f);
    uint light=isleMix(leaf,0xe0e96c,.16f+.12f*isleRandom());
    int faces=0;
    if(!isleID){
        float d=width*.116f;
        V a=add(p,v(-d,-.7f,d)),b=add(p,v(d,-.7f,d)),c=add(p,v(0,-.7f,-d));
        V end=add(p,v(.12f*d,h*.63f,-d));
        isleTri(a,b,end,0x704728);isleTri(c,a,end,0x57402a);isleTri(b,c,end,0x54452d);
        faces+=3;
    }
    if(fir){
        int layers=isleID?2:3;
        for(int k=0;k<layers;k++){
            float f=(float)k/(layers-1),w=width*(1-.45f*f);
            V apex=k==layers-1?tip:add(p,v(0,h*(.69f+.26f*f),0));
            V edge[6];
            for(int j=0;j<6;j++){
                float a=angle+j*TAU/6+.77f*k,r=w*(.79f+.46f*isleRandom());
                edge[j]=add(p,v(cs(a)*r,h*(.16f+.43f*f+.115f*isleRandom()),sn(a)*r));
            }
            for(int j=0;j<6;j++)
                isleTri(edge[j],apex,edge[(j+1)%6],isleMix(dark,light,.21f+.64f*f+.14f*isleRandom()));
            faces+=6;
        }
    }else{
        /* The two rings are offset and skewed, producing broad asymmetric
           silhouettes with a shaded lower skirt and broken sunlit edge. */
        V skirt[6],crown[6];
        int sides=isleID?5:6;
        for(int j=0;j<sides;j++){
            float a=angle+j*TAU/sides;
            float r=width*(.68f+.49f*isleRandom());
            skirt[j]=add(p,v(r*cs(a),h*(.31f+.19f*isleRandom()),r*sn(a)));
            float b=a+.34f;
            crown[j]=add(p,v(r*.85f*cs(b),h*(.64f+.26f*isleRandom()),r*.9f*sn(b)));
        }
        for(int j=0;j<sides;j++){
            int k=(j+1)%sides;
            isleTri(skirt[j],crown[j],skirt[k],isleMix(dark,leaf,isleRandom()*.54f));
            isleTri(skirt[k],crown[j],crown[k],isleMix(dark,leaf,.59f+isleRandom()*.41f));
            isleTri(crown[j],tip,crown[k],isleMix(leaf,light,.28f+.72f*isleRandom()));
            if(!isleID){
                V low=add(p,v(0,h*.24f,0));
                isleTri(skirt[k],low,skirt[j],dark);
            }
        }
        faces+=sides*(isleID?3:4);
        if(!isleID){
            /* A lateral spray breaks up the outline of the sun-facing
               crown. Its position follows the leaning trunk. */
            V offset=v(.89f*width*cs(angle),0,.89f*width*sn(angle));
            V branch=add(add(p,offset),v(0,h*(.49f+.2f*isleRandom()),0));
            V top=add(branch,v(.2f*offset.x,h*.23f,-.2f*offset.z));
            V base=add(p,v(.35f*offset.x,h*.29f,.35f*offset.z));
            V ring[4];
            for(int j=0;j<4;j++){
                float a=angle+.5f*PI*j,r=width*(.44f+.28f*isleRandom());
                ring[j]=add(branch,v(cs(a)*r,.07f*h*sn(3*a),sn(a)*r));
            }
            for(int j=0;j<4;j++){
                V a=ring[j],b=ring[(j+1)%4];
                isleTri(a,top,b,j==1?light:leaf);
                isleTri(a,b,base,dark);
            }
            faces+=8;
        }
    }
    return faces;
}

static void isleWoods(void){
    isleSeed=0xad1423u+isleID*19;
    if(!isleID)trees=0;
    int budget=isleID?1790:23900;
    static V roots[1024];
    int placed=0,tries=isleID?4500:18000;
    while(tries-->0&&budget>=35&&placed<1024){
        int j=(int)(isleRandom()*isleN),i=(int)(isleRandom()*(isleR-4));
        if(!isleID){
            if(j>=52&&j<=82&&i>=2&&i<=4)continue;
            if((j>=64&&j<=67&&i<=14)||j<3||j>=124||(j>=7&&j<=11&&i>=11))continue;
        }
        V a=isleGrid[j][i],b=isleGrid[j+1][i],c=isleGrid[j+1][i+1],d=isleGrid[j][i+1];
        if((i+j)&1){V tmp=a;a=b;b=c;c=d;d=tmp;}
        if(isleRandom()<.5f)b=d;
        V normal=cross(sub(b,a),sub(c,a));
        float area=ab(normal.y),slope=area/(len(normal)+.001f);
        if(slope<.71f||area<isleRandom()*28)continue;
        float u=isleRandom(),w=isleRandom();
        if(u+w>1){u=1-u;w=1-w;}
        V p=add(a,add(mul(sub(b,a),u),mul(sub(c,a),w)));
        if(p.y<-.05f||p.y>39)continue;
        float density=isleGrove(p.x,p.z);
        if(isleRandom()>.037f+density*density)continue;
        float sep=(isleID?7.f:4.25f)*(1.24f-.45f*density);
        int crowded=0;
        for(int k=0;k<placed;k++){
            V q=sub(roots[k],p);
            if(q.x*q.x+q.z*q.z<sep*sep){crowded=1;break;}
        }
        if(crowded)continue;
        roots[placed++]=p;
        budget-=isleTree(p,density,unit(normal));
    }
}
static void isleRibbon(V a,V b,float half,uint c){
    V along=sub(b,a),side=mul(unit(v(-along.z,0,along.x)),half);
    V p=add(a,side),q=add(b,side),r=sub(b,side),s=sub(a,side);
    isleTri(p,q,r,c);isleTri(p,r,s,c);
}
static void isleRoad(V a,V b){
    isleRibbon(a,b,2.7f,0xded1aa);
    a.y+=.058f;b.y+=.058f;
    isleRibbon(a,b,2.22f,0x626f78);
    a.y+=.042f;b.y+=.042f;
    isleRibbon(add(mul(a,.78f),mul(b,.22f)),add(mul(a,.22f),mul(b,.78f)),.11f,0xffdc83);
}
static void isleRoute(int j,int end,V start){
    for(int i=0;i<=end;i++){
        V q=isleGrid[j][i];q.y+=.39f;
        if(i==0)q.y=.01f;
        if(!isleID&&j==66&&i>=2&&i<=5){
            q.y=9.95f;
            if(i==2||i==5)islePillar(isleGrid[j][i],-3,9.92f-isleGrid[j][i].y,1.53f,1.53f,0x999188);
        }
        if(i&&i<isleR-3){
            q.y=max(q.y,(isleGrid[(j+1)%isleN][i].y+isleGrid[(j+isleN-1)%isleN][i].y)*.5f+.35f);
        }
        if(!isleID&&j==66&&i>=3&&i<=5){
            V edge=mul(unit(v(q.z-start.z,0,start.x-q.x)),2.49f);
            for(int s=-1;s<=1;s+=2){
                V off=add(mul(edge,s),v(0,.68f,0));
                V a=add(start,off),b=add(q,off);
                isleRibbon(a,b,.17f,0xd05032);
                islePillar(a,-.75f,.19f,.18f,.18f,0x9d3c26);
                islePillar(mul(add(a,b),.5f),-.75f,.19f,.16f,.16f,0x9d3c26);
            }
        }
        isleRoad(start,q);
        start=q;
    }
}

/* Granite along the river bank and on the exposed headlands. */
static void isleOutcrops(void){
    for(int i=0;i<38;i++){
        int j=i<17?54+i*5%28:(i*13)%128;
        int row=i<17?((i&1)?2:5):isleR-4;
        V p=isleGrid[j][row];
        if(j<4||j>122||ab(j-66)<=2)continue;
        float r=i<17?1.2f+isleRandom()*1.86f:2.8f+3*isleRandom();
        V summit=add(p,v(r*.4f,r*(.58f+.66f*isleRandom()),-.15f*r));
        V last=add(p,v(r,-r*.32f,0));
        for(int k=1;k<=6;k++){
            float a=k*TAU/6;
            V q=add(p,v(cs(a)*r,-r*.32f,sn(a)*r*.81f));
            isleTri(last,summit,q,isleMix(0x776d62,0xc1b39c,.25f+.46f*isleRandom()));
            last=q;
        }
    }
    for(int j=55;j<=80;j+=3){
        V a=isleGrid[j][3],b=isleGrid[j][4];
        a.y+=.047f;b.y+=.047f;
        isleRibbon(add(mul(a,.32f),mul(b,.68f)),add(mul(a,.77f),mul(b,.23f)),.097f,0xb2eae2);
    }
}
static void isleBeacon(V p){
    islePillar(p,-7,1,8.1f,6.2f,0x8c755d);
    for(int k=0;k<5;k++)
        islePillar(p,1+4.3f*k,5.3f+4.3f*k,4.7f-.45f*k,4.25f-.45f*k,
                   k%2?0xda4039:0xfff5dc);
    islePillar(p,22.5f,23.7f,3.9f,3.9f,0x304355);
    islePillar(p,23.7f,27.2f,2.5f,2.5f,0xffcf52);
    islePillar(p,27.2f,30,3.5f,.4f,0xd23635);
    islePillar(p,30,32,.23f,.23f,0x365269);
}
static void isleFort(V p){
    isleBox(p.x,p.y-1,p.z,24,11,20,0x826e54);
    isleBox(p.x,p.y+9,p.z,19,12,15,0xf2daa5);
    isleBox(p.x,p.y+16,p.z,11,11,10,0xffefcb);
    for(int s=-1;s<=1;s+=2)for(int t=-1;t<=1;t+=2){
        V q=add(p,v(9*s,0,7*t));
        islePillar(q,1,16,3.7f,3.45f,0xe6cda1);
        islePillar(q,16,25,4.5f,.17f,0x36667b);
    }
    for(int s=-1;s<=1;s++)
        isleBox(p.x+3.1f*s,p.y+17,p.z+5.1f,1.4f,4,.52f,0x375769);
    islePillar(p,21.5f,33,8,.15f,0x2d6073);
    islePillar(p,31,39,.22f,.22f,0xffdf9b);
    isleTri(add(p,v(0,39,0)),add(p,v(0,35,0)),add(p,v(8,37,2)),0xf24b3e);
}
static void islePort(void){
    float x=isleCoast(0)+1;
    isleBox(x-2,-.76f,-10,16,2.6f,34,0xa5a392);
    isleBox(x+19,-1,-23,30,2.6f,5,0x8b8e89);
    isleBox(x+29,-1,-19,8,2.6f,10,0xb5ac94);
    for(int i=0;i<3;i++){
        isleBox(x+15,-.91f,-11+i*8,21,2.2f,2.2f,0xc79a66);
        for(int k=0;k<3;k++)isleBox(x-5+k*4,2.1f,-19+i*6,3.5f,3.4f,4.7f,
                                     (k+i)%3==1?0x2d8299:k==1?0xe7a546:0xd8683b);
    }
    for(int i=0;i<3;i++){
        float u=x+14+i*2,z=-15+i*8;
        isleBox(u,-.6f,z,10,1.95f,3.85f,i==0?0xd74737:0xf7f1df);
        isleBox(u-1,1,z,4.82f,1.63f,3.18f,0xeef4ee);
        islePillar(v(u,0,z),1,10,.21f,.21f,0x495d66);
        isleTri(v(u+.32f,9.7f,z),v(u+.32f,2,z),v(u+4.8f,2,z+.14f),
                i==1?0xeeb03e:0xffffe6);
    }
}
static void isleTown(void){
    int urban=isleID==3,port=isleID==1;
    float city=port?35:urban?68:47;
    for(int i=-1;i<=1;i++){
        float d=.58f*city*i;
        isleBox(d,-.14f,-10,4,.32f,2*city,0x67778a);
        isleBox(0,-.14f,d-10,2*city,.32f,4,0x778794);
    }
    for(int i=-2;i<2;i++)for(int j=-2;j<2;j++){
        float u=(i==1?.805f:i==0?.29f:i==-1?-.29f:-.805f);
        float w=(j==1?.805f:j==0?.29f:j==-1?-.29f:-.805f);
        float x=u*city,z=w*city-10;
        float f=sn(3.2f*i+4.15f*j+isleID);
        float h=port?8+3*f:(urban?36:20)+(urban?16:10)*f;
        float b=city*.25f;
        isleBox(x,h*.5f-.2f,z,b,h,b*.87f,port?0xffdb99:0x4b849a);
        isleBox(x,h,z,b+.8f,1.5f,b*.87f+.6f,port?0xcc6246:0xeaf6f8);
        if(!port){
            for(int k=1;k<=3;k++)
                isleBox(x,h*k*.235f,z,b+.35f,1,b*.87f+.34f,0xc0d6d8);
            isleBox(x,h+1.6f,z,b*.48f,2,b*.37f,0x989a96);
        }
    }
    if(port){
        islePort();
        isleRoute(0,isleR-3,v(33,0,-10));
    }
}
static void isleBuild(int id,const char *name,float x,float z,float widthM,
                      float gate,float gain,int count){
    item(name,x,0,z,gate,gain,count);
    isleID=id;isleScale=widthM/430;
    isleN=id?96:128;isleR=id?14:20;
    isleLand();
    isleWoods();
    if(!id){
        isleRoute(0,17,v(65,.024f,-18.6f));
        isleRoute(66,12,v(-65,.024f,-18.6f));
        isleBeacon(isleGrid[9][14]);
        isleFort(isleGrid[66][12]);
        isleOutcrops();
        islePort();
    }else if(id<=3)isleTown();
    else if(id==4)isleBeacon(isleGrid[23][8]);
}

static void buildIslands(void){
    isleBuild(0,"故郷の島",0,0,430,63,410,2800);
    isleBuild(1,"港町",-1350,-850,1800,330,1800,1650);
    isleBuild(2,"市街地",5000,-3000,7100,1600,8500,1900);
    isleBuild(3,"都市圏",-20000,16000,35000,7000,40000,2150);
    isleBuild(4,"半島",104000,-64000,150000,31000,150000,2200);
    isleBuild(5,"列島",-380000,-245000,660000,123000,690000,2500);
}
#endif
