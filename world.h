/* Positions are in cm indoors, metres outdoors, km from the coast up.
   A model is a compound of ordinary solids. No fragment grid is used
   until the surface enters the player's spherical field. */
#define WOOD 0x01000000u
#define WATER 0x02000000u
#define GROUND 0x03000000u
#define MAX_ITEMS 250
#define MAX_PARTS 6000
#define MAX_FACES 60000
typedef struct {
    const char *name;
    V pos;
    float gate,gain,radius;
    int pieces,start,end,land,broken,first,verts;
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
    items[total++]=(Item){name,{x,y,z},gate,gain,0,count,np,np,0,0,0,0};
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
    ball(0,0,0,2*radius,2*radius,2*radius,((uint)(type+8)<<24)|0xffffff);
    items[total-1].radius=radius;
}
/* The island lies on the tangent plane of the North Atlantic. */
static const V globeCenter={0,-6371.0014f,0};
static V toMap(V p){return v(p.x,.57357644f*p.y-.81915204f*p.z,.81915204f*p.y+.57357644f*p.z);}
static V fromMap(V p){return v(p.x,.57357644f*p.y+.81915204f*p.z,-.81915204f*p.y+.57357644f*p.z);}
static void buildGlobe(void){
    const char *lands[]={"北アメリカ","南アメリカ","アフリカ","ユーラシア","オセアニア"};
    for(int i=0;i<5;i++){
        V p=add(globeCenter,mul(fromMap(earthCenter(1<<i)),6371));
        item(lands[i],p.x,p.y,p.z,600,3550,2100);
        items[total-1].land=1<<i;items[total-1].radius=6400;
    }
    earth=total;
    planetBody("地球",1,globeCenter,6371,6100,13400,3900);
    hub=earth;
}
static void buildSpace(void){
    planetBody("月",2,v(-38500,18000,9000),1737,12000,13000,1400);
    planetBody("火星",3,v(50000,-10000,-29000),3390,17000,34000,1800);
    planetBody("木星",4,v(-134000,-63000,-103000),69911,32500,143000,3100);
    planetBody("青い恒星",6,v(462000,175000,-280000),240000,118000,580000,3300);
    planetBody("太陽",5,v(-1530000,780000,670000),696340,510000,1660000,4100);
    hub=total-1;
}

#include "contact.h"
#define HOUSE_GATE 117.f
#define COAST_GATE 63.f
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
/* Change units in place. The plot, roads, remaining props and hills keep
   their positions and destroyed flags, including while crossing the coast. */
static void makeStage(int s){
    int old=stage;
    stage=s;sunk=0;earth=hub=-1;required=0;home=s==1;houseClock=0;
    if(!s||s>=3)total=np=nf=0;
    if(s<=2){
        if(!s||old>1||s==old||(!old&&!total)){
            total=np=nf=0;buildRoom();interior=hub+1;
            /* The same roads and buildings can already be seen past the
               cutaway as the last pieces of furniture spiral in. */
            street=total;
            streetGrid();streetOffice(0,-28.357f,16.2f,10.716f,5,0);
            streetPath();streetCoupe(4,-.15f);
            for(int j=street;j<total;j++)convertModel(j,100,mul(lot,-100),0);
        }
        if(s==1||(s==2&&old!=1)){
            np=items[street].start;nf=firstFace[street];total=street;
            for(int i=0;i<total;i++)convertModel(i,.01f,lot,0);
            address();buildCity();shore=total;buildIslands();
        }
        if(s==2){
            for(int i=0;i<total;i++)convertModel(i,.001f,v(0,0,0),i>=shore);
            hub=total-1;
        }
    }
    if(s==3)buildGlobe();
    if(s==4)buildSpace();
    for(int i=0;i<total;i++)if(items[i].pieces)required++;
    contactBounds();
}
static int live(int i){
    if(items[i].broken||!items[i].pieces)return 0;
    if(!stage)return i<interior;
    if(stage==1)return !home&&i>=street&&i<shore;
    if(stage==2)return i>=shore;
    return !items[i].land||!items[earth].broken;
}
