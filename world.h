/* Positions are in cm indoors, metres outdoors, km from the coast up.
   A model is a compound of ordinary solids. No fragment grid is used
   until the surface enters the player's spherical field. */
#define WOOD 0x01000000u
#define WATER 0x02000000u
#define GROUND 0x03000000u
#define MAX_ITEMS 180
#define MAX_PARTS 3900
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
static int total,np,stage,sunk,earth,hub,required;
static void item(const char *name,float x,float y,float z,float gate,float gain,int count){
    if(total>=MAX_ITEMS)return;
    items[total++]=(Item){name,{x,y,z},gate,gain,0,count,np,np,0,0,0,0};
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
static void planetBody(const char *name,int type,V p,float radius,float gate,float grow,int num){
    item(name,p.x,p.y,p.z,gate,grow,num);
    ball(0,0,0,2*radius,2*radius,2*radius,((uint)(type+8)<<24)|0xffffff);
    items[total-1].radius=radius;
}
/* A shoreline is a chain of overlapping, soft, irregular headlands.
   Scale replicas keep a skyline visible as it recedes into a whole city. */
static void coast(const char *name,float x,float z,float k,float gate,float gain,int count,int town){
    item(name,x,.075f*k,z,gate,gain,count);
    ball(0,-.104f*k,0,k*1.07f,.136f*k,.79f*k,0xe5c78a);
    ball(0,-.08f*k,0,k,.15f*k,.72f*k,0x64ac64|GROUND);
    for(int j=0;j<9;j++){
        float a=j*2.4f,px=.32f*k*cs(a),pz=.24f*k*sn(a);
        ball(px,-.067f*k,pz,k*(.28f+.1f*cs(a)),k*(.12f+.044f*cs(j)),k*.29f,(j%2?0x73b557:0x55995d)|GROUND);
    }
    if(town){
        box(0,-.002f*k,0,.55f*k,.015f*k,.42f*k,0x8b979e);
        for(int j=-2;j<=2;j++)for(int l=-2;l<=2;l++){
            float h=k*(.06f+.10f*(1+sn(4.f*j+8*l))*.5f);
            float xx=j*.11f*k,zz=l*.081f*k;
            box(xx,h*.5f,zz,k*.08f,h,k*.06f,(j+l)%2?0xe3e0d4:0x829db3);
            box(xx,h,zz,k*.071f,k*.008f,k*.052f,0xfaf7f1);
            for(int m=1;m<=3;m++)box(xx,h*m*.25f,zz,.081f*k,.008f*k,.061f*k,0x497191);
        }
    }else{
        for(int j=0;j<5;j++){
            float r=(.16f-.015f*j)*k,xx=(j-2)*.091f*k,zz=sn(j*3)*k*.08f;
            rod(xx,-k*.02f,zz,xx,k*.17f-j*k*.018f,zz,r,.003f*k,0x82916a);
            if(j<3)rod(xx,k*(.121f-j*.018f),zz,xx,k*(.172f-j*.018f),zz,r*.27f,.002f*k,0xf3f6fe);
        }
    }
}
static void buildCoast(void){
    coast("湾岸地区",.29f,-.03f,.34f,.060f,.41f,1700,1);
    coast("港町",-1.35f,-.85f,1.8f,.33f,1.8f,1650,1);
    coast("市街地",5,-3,7.1f,1.6f,8.5f,1900,1);
    coast("都市圏",-20,16,35,7,40,2150,1);
    coast("半島",104,-64,150,31,150,2200,0);
    coast("列島",-380,-245,660,123,690,2500,0);
    coast("大陸棚",1460,950,2400,555,1970,3000,0);
    hub=total-1;
}
static void buildGlobe(void){
    const char *lands[]={"北アメリカ","南アメリカ","アフリカ","ユーラシア","オセアニア"};
    for(int i=0;i<5;i++){
        V p=mul(earthCenter(1<<i),6371);
        item(lands[i],p.x,p.y,p.z,1650,3400,2100);
        items[total-1].land=1<<i;items[total-1].radius=1400;
    }
    earth=total;
    planetBody("地球",1,v(0,0,0),6371,6100,13400,3900);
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
static void makeStage(int s){
    total=np=0;stage=s;sunk=0;earth=hub=-1;required=0;
    if(s==0)buildRoom();
    if(s==1)buildCity();
    if(s==2)buildCoast();
    if(s==3)buildGlobe();
    if(s==4)buildSpace();
    for(int i=0;i<total;i++)if(items[i].pieces)required++;
}
static float partDistance(Part *p,V x){
    V d=sub(x,p->p);
    if(p->shape==ROD){
        V axis=sub(p->q,p->p);
        float t=sat(dot(axis,d)/max(1.e-17f,dot(axis,axis)));
        return len(sub(d,mul(axis,t)))-(p->a*(1-t)+p->b*t);
    }
    if(p->shape==BALL){
        V h=p->half;
        V q=v(d.x/h.x,d.y/h.y,d.z/h.z);
        float k=len(q);
        return k<=1?0:len(d)*(1-1/k);
    }
    V h=p->half;
    return len(v(max(0,ab(d.x)-h.x),max(0,ab(d.y)-h.y),max(0,ab(d.z)-h.z)));
}
static float distanceTo(Item *o,V here){
    if(o->land)return max(0,len(sub(here,o->pos))-o->radius);
    float d=1e12f;
    for(int i=o->start;i<o->end;i++)d=min(d,partDistance(&parts[i],here));
    return d;
}
