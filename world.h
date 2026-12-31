/* Positions are in cm indoors, metres outdoors, km from the coast up.
   A model is a compound of ordinary solids. No fragment grid is used
   until the surface enters the player's spherical field. */
#define WOOD 0x01000000u
#define WATER 0x02000000u
#define GROUND 0x03000000u
#define MAX_ITEMS 270
#define MAX_PARTS 6000
#define MAX_FACES 74000
enum {
    FX_STONE, FX_PENCIL, FX_RUBBER, FX_PLASTIC, FX_PAPER, FX_CHINA, FX_METAL,
    FX_WOOD, FX_LEAF, FX_CLOTH, FX_GLASS, FX_LAND, FX_PLANET, FX_STAR,
    FX_NEBULA, FX_GALAXY, FX_TYPES
};
typedef struct {
    const char *name;
    V pos;
    float gate,gain,radius;
    int pieces,start,end,land,broken,first,verts;
    int sound;
} Item;
typedef struct {
    V p,q,half;
    float a,b,weight;
    uint color;
    int shape;
} Part;
enum { BOX,ROUND,BALL,ROD,ROOF };
static Item items[MAX_ITEMS];
static Part parts[MAX_PARTS];
typedef struct {V a,b,c;uint color;float area;} Facet;
static Facet facets[MAX_FACES];
static int nf,firstFace[MAX_ITEMS],endFace[MAX_ITEMS];
static int total,np,stage,sunk,earth,hub,required;
static void item(const char *name,float x,float y,float z,float gate,float gain,int count){
    if(total>=MAX_ITEMS)return;
    firstFace[total]=endFace[total]=nf;
    items[total++]=(Item){name,{x,y,z},gate,gain,0,count,np,np,0,0,0,0,FX_STONE};
}
static void tri3(V a,V b,V c,uint color){
    Item *o=&items[total-1];
    if(nf==MAX_FACES)return;
    float size=.5f*len(cross(sub(b,a),sub(c,a)));
    if(size<1e-9f)return;
    o->radius=max(o->radius,max(len(a),max(len(b),len(c))));
    facets[nf++]=(Facet){add(o->pos,a),add(o->pos,b),add(o->pos,c),color,size};
    endFace[total-1]=nf;
}
static float root3(float x){
    if(x<=0)return 0;
    union {float f;uint i;} t={x};
    t.i=t.i/3+709921077;
    for(int i=0;i<3;i++)t.f=(2*t.f+x/(t.f*t.f))/3;
    return t.f;
}
static void primitive(int shape,V p,V q,V size,float a,float b,uint color){
    if(np>=MAX_PARTS)return;
    Item *o=&items[total-1];
    V h=mul(size,.5f);
    float weight=h.x*h.y*h.z*8;
    float radius=len(p)+len(h);
    if(shape==BALL)weight*=.524f;
    if(shape==ROD){
        weight=len(sub(q,p))*PI/3*(a*a+b*b+a*b);
        radius=max(len(p)+a,len(q)+b);
    }
    if(shape==ROOF)weight*=.5f;
    parts[np++]=(Part){add(p,o->pos),add(q,o->pos),h,a,b,weight,color,shape};
    o->end=np;o->radius=max(o->radius,radius);
}
static void box(float x,float y,float z,float w,float h,float d,uint color){
    primitive(BOX,v(x,y,z),v(0,0,0),v(w,h,d),0,0,color);
}
static void roundbox(float x,float y,float z,float w,float h,float d,float r,uint color){
    primitive(ROUND,v(x,y,z),v(0,0,0),v(w,h,d),min(r,min(w,min(h,d))*.499f),0,color);
}
static void ball(float x,float y,float z,float w,float h,float d,uint color){
    primitive(BALL,v(x,y,z),v(0,0,0),v(w,h,d),0,0,color);
}
static void rod(float x,float y,float z,float xx,float yy,float zz,float a,float b,uint color){
    primitive(ROD,v(x,y,z),v(xx,yy,zz),v(0,0,0),a,b,color);
}
static void roof(float x,float y,float z,float w,float h,float d,uint color){
    primitive(ROOF,v(x,y,z),v(0,0,0),v(w,h,d),0,0,color);
}
#include "room.h"
#include "city.h"
#include "cosmos.h"
#include "island.h"
#include "house.h"
static void planetBody(const char *name,int type,V p,float radius,float gate,float grow,int num){
    item(name,p.x,p.y,p.z,gate,grow,num);
    items[total-1].sound=type==5?FX_STAR:FX_PLANET;
    ball(0,0,0,2*radius,2*radius,2*radius,((uint)(type+8)<<24)|0xffffff);
    items[total-1].radius=radius;
}
/* The island lies on the tangent plane of the North Atlantic. */
static const V globeCenter={0,-6371.0014f,0};
static V atlasAxes[3];
static void northAtlantic(void){
    atlasAxes[0]=v(1,0,0);atlasAxes[1]=v(0,.57357644f,.81915204f);
    atlasAxes[2]=v(0,-.81915204f,.57357644f);
}
static V toMap(V p){return add(mul(atlasAxes[0],p.x),add(mul(atlasAxes[1],p.y),mul(atlasAxes[2],p.z)));}
static V fromMap(V p){return v(dot(atlasAxes[0],p),dot(atlasAxes[1],p),dot(atlasAxes[2],p));}
static void buildGlobe(void){
    const char *lands[]={"北アメリカ","南アメリカ","アフリカ","ユーラシア","オセアニア"};
    for(int i=0;i<5;i++){
        V p=add(globeCenter,mul(fromMap(earthCenter(1<<i)),6371));
        item(lands[i],p.x,p.y,p.z,600,3550,2100);
        items[total-1].sound=FX_LAND;
        items[total-1].land=1<<i;items[total-1].radius=6400;
    }
    earth=total;
    planetBody("地球",1,globeCenter,6371,6100,13400,3900);
    hub=earth;
}
/* Earth's mass is already on board. Rings are part of the solid target. */
static int saturn;
static V belt(float r,float a){
    return v(r*cs(a),.158f*r*cs(a)-.24f*r*sn(a),.97f*r*sn(a));
}
static void buildSpace(void){
    planetBody("月",2,v(-27800,6500,10800),1737,12000,10600,1150);
    planetBody("水星",6,v(22800,8600,-25300),2440,15500,13200,1250);
    planetBody("火星",3,v(61200,-7600,24300),3390,19300,17900,1470);
    planetBody("金星",7,v(-20600,13600,67100),6052,23200,26100,1730);
    planetBody("天王星",9,v(-117000,24000,-17600),25362,34500,47500,2150);
    planetBody("海王星",10,v(-12000,51000,-159000),24622,51500,60500,2280);
    saturn=total;
    planetBody("土星",8,v(234000,-28000,-63000),58232,75600,140000,3660);
    static const uint bands[]={0x866754,0xbba074,0xf7d99a,0xe8c192,0x987558,0xe2c69f,0xb1845c};
    for(int i=0;i<7;i++)for(int j=0;j<90;j++){
        float a=j*TAU/90,b=(j+1)*TAU/90,lo=74100+i*8370+(i>=5?4300:0),hi=lo+7980;
        V u=belt(lo,a),w=belt(lo,b),x=belt(hi,b),y=belt(hi,a);
        tri3(u,w,x,bands[i]);tri3(u,x,y,bands[i]);
    }
    planetBody("木星",4,v(88000,-85000,378000),69911,129000,230000,3200);
    planetBody("太陽",5,v(-1260000,175000,280000),696340,245000,1660000,4100);
    hub=total-1;
}
#include "contact.h"
#define HOUSE_GATE 117.f
static const V lot={0,1.04f,-8.55f};
static V transform(V p,float k,V t,int bend){
    p=add(mul(p,k),t);
    if(bend)p.y-=6371-__builtin_sqrtf(max(0,6371.f*6371.f-p.x*p.x-p.z*p.z));
    return p;
}
static void convertModel(int i,float k,V t,int bend){
    Item *o=&items[i];
    o->pos=transform(o->pos,k,t,bend);o->radius*=k;o->gate*=k;o->gain*=k;
    for(int j=o->start;j<o->end;j++){
        Part *p=&parts[j];
        p->p=transform(p->p,k,t,bend);p->q=transform(p->q,k,t,bend);
        p->a*=k;p->b*=k;p->half=mul(p->half,k);p->weight*=k*k*k;
    }
    for(int j=firstFace[i];j<endFace[i];j++){
        Facet *f=&facets[j];
        f->a=transform(f->a,k,t,bend);f->b=transform(f->b,k,t,bend);
        f->c=transform(f->c,k,t,bend);f->area*=k*k;
    }
}
/* The street, living room and upstairs share one coordinate frame. */
static int district,remaining;
static float bare;
static void centreBounds(int i){
    Item *o=&items[i];
    V lo=v(1e12f,1e12f,1e12f),hi=mul(lo,-1);
    for(int j=o->start;j<o->end;j++){
        Part *p=&parts[j];V a=p->p,b=p->shape==ROD?p->q:p->p;
        V h=p->half;
        if(p->shape==ROD){float r=max(p->a,p->b);h=v(r,r,r);}
        lo=v(min(lo.x,min(a.x,b.x)-h.x),min(lo.y,min(a.y,b.y)-h.y),min(lo.z,min(a.z,b.z)-h.z));
        hi=v(max(hi.x,max(a.x,b.x)+h.x),max(hi.y,max(a.y,b.y)+h.y),max(hi.z,max(a.z,b.z)+h.z));
    }
    for(int j=firstFace[i];j<endFace[i];j++){
        Facet *f=&facets[j];
        for(int k=0;k<3;k++){
            V a=k==0?f->a:k==1?f->b:f->c;
            lo=v(min(lo.x,a.x),min(lo.y,a.y),min(lo.z,a.z));
            hi=v(max(hi.x,a.x),max(hi.y,a.y),max(hi.z,a.z));
        }
    }
    o->pos=mul(add(lo,hi),.5f);o->radius=.501f*len(sub(hi,lo));
}
static void makeStage(int s){
    stage=s;if(s!=4)sunk=0;
    earth=hub=saturn=-1;required=home=remaining=district=0;
    houseClock=bare=0;
    if(!s||s>=3)total=np=nf=0;
    if(!s){
        northAtlantic();buildRoom();interior=hub+1;address();
        int roomGoal=hub;
        buildCity();shore=total;hub=roomGoal;
        for(int i=street;i<shore;i++){
            if(!items[i].pos.x&&!items[i].pos.y&&!items[i].pos.z)centreBounds(i);
            convertModel(i,100,mul(lot,-100),0);
        }
        buildIslands();
        for(int j=0;j<6;j++)for(int i=terrain[j]+1;i<islandEnd[j];i++)centreBounds(i);
        for(int i=shore;i<islandEnd[0];i++)convertModel(i,100,mul(lot,-100),0);
    }
    if(s==1){
        for(int i=0;i<islandEnd[0];i++)convertModel(i,.01f,lot,0);
        hub=terrain[0];
    }
    if(s==2){
        for(int i=0;i<total;i++){
            convertModel(i,.001f,v(0,0,0),i>=shore);
            if(i>=shore)centreBounds(i);
        }
        hub=terrain[5];
    }
    if(s==3)buildGlobe();
    if(s==4)buildSpace();
    for(int i=0;i<total;i++)if(items[i].pieces)required++;
    contactBounds();
}
static int surfaceCount(void){
    if(stage==5)return 0; /* Companions never block departure. */
    int start=stage==1?street:stage==2?terrain[district]+1:0;
    int stop=stage<3?islandEnd[district]:stage==3?earth:hub;
    int count=0;
    for(int i=start;i<stop;i++){
        if(stage==1&&i==shore)continue;
        if(!items[i].broken&&items[i].pieces)count++;
    }
    return count;
}
static int live(int i){
    if(items[i].broken||!items[i].pieces||home)return 0;
    if(stage==5)return !items[0].broken;
    if(!stage)return i<interior;
    if(stage==1)return i>=street&&i!=shore&&i<islandEnd[0];
    if(stage==2)return i==terrain[district]?remaining==0:i>terrain[district]&&i<islandEnd[district];
    if(stage==3)return i!=earth||remaining==0;
    return i!=hub||remaining==0;
}
