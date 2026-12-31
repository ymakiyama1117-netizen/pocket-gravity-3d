/* Coordinates in logical units. Input hit areas and HUD share one layout. */
extern void label(const char*,float,float,float,int,int,int,float);
extern void rect(float,float,float,float,float,int,float,float);
extern void arc(float,float,float,float,float,int,float,float);
extern void path(float*,int,int,float,float);
#define INK 0x0d2037
#define ICE 0x88f4db
#define LILAC 0xc0dded
#define WHITE 0xfffcff
#define GOLD 0xffd77c
static float width,height,mx,my,bx,by,stickX,stickY,dx,dy;
static int keys[256],drag=-1,up=-1,down=-1;
static int wide;
static void release(void){
    drag=up=down=-1;dx=dy=0;
    for(int i=0;i<256;i++)keys[i]=0;
}
void cancel(void){release();}
void resize(float w,float h,int coarse){
    W=w;H=h;touch=coarse;
    scale=clamp(min(w/375,h/380),.68f,touch?1.12f:1.35f);
    width=w/scale;height=h/scale;wide=width>680;
    mx=wide?89:72;my=height-(wide?88:76);
    bx=width-(wide?56:45);by=height-(wide?125:112);
    release();
}
static int held(int dir){
    return dir>0?(up!=-1||keys[69]||keys[32]):(down!=-1||keys[81]||keys[16]);
}
static V controls(void){
    if(home||finale)return v(0,0,0);
    return v(dx+(keys[68]||keys[39])-(keys[65]||keys[37]),
             held(1)-held(-1),dy+(keys[83]||keys[40])-(keys[87]||keys[38]));
}
static int hit(float x,float y,float a,float b,float r){return (x-a)*(x-a)+(y-b)*(y-b)<r*r;}
static void toggle(void){if(!won){paused=!paused;release();}}
/* Keep both sound buttons above the dialog on short, narrow screens. */
static int compactMenu(void){return (won||paused)&&width<510&&height<480;}
static V soundButtons(void){return compactMenu()?v(width-176,34,0):v(width-80,82,0);}
void pointer(int action,int id,float x,float y){
    x/=scale;y/=scale;
    if(action>=2){
        if(id==drag){drag=-1;dx=dy=0;}
        if(id==up)up=-1;
        if(id==down)down=-1;
        return;
    }
    if(!action){
        if(hit(x,y,width-32,34,24)){toggle();return;}
        if(hit(x,y,width-80,34,24)){mute=!mute;if(mute)prizeTone(0);return;}
        V sound=soundButtons();
        if(hit(x,y,sound.x,sound.y,23)){fxOff=!fxOff;if(fxOff)prizeTone(0);return;}
        if(hit(x,y,sound.x+48,sound.y,23)){musicOff=!musicOff;return;}
        if(won||paused){
            if(ab(x-width/2)<113){
                if(ab(y-height/2-(won?83:91))<24){restart();return;}
                if(paused&&ab(y-height/2-37)<23)toggle();
            }
            return;
        }
        if(home)return;
        if(hit(x,y,bx,by,35)){up=id;return;}
        if(hit(x,y,bx,by+66,35)){down=id;return;}
        if(drag==-1){
            drag=id;stickX=x;stickY=y;
            if(hit(x,y,mx,my,60)){stickX=mx;stickY=my;}
        }
    }
    if(id==drag){
        float rx=x-stickX,ry=y-stickY,r=__builtin_sqrtf(rx*rx+ry*ry);
        float amount=sat((r-3)/32)/max(.0001f,r);
        dx=rx*amount;dy=ry*amount;
    }
}
int key(int code,int pressed,int repeat){
    if(code<0||code>=256)return 0;
    if(pressed&&!repeat){
        if(code==82||(won&&code==13))restart();
        if(code==80||code==27)toggle();
        if(code==77)mute=!mute;
        if(code==66)musicOff=!musicOff;
        if(code==70)fxOff=!fxOff;
        if(mute||fxOff)prizeTone(0);
    }
    if(!pressed||(!home&&!repeat))keys[code]=pressed;
    return code==32||(code>=37&&code<=40)||code==16;
}
static void panel(float x,float y,float w,float h,float r,uint c,float a,float b){
    rect(x*scale,y*scale,w*scale,h*scale,r*scale,c,a,b*scale);
}
static void circle(float x,float y,float r,uint c,float a,float b){
    arc(x*scale,y*scale,r*scale,0,TAU,c,a,b*scale);
}
static void line(float x,float y,float z,float w,uint c,float a,float thick){
    float p[]={x*scale,y*scale,z*scale,w*scale};path(p,2,c,a,thick*scale);
}
static void tri(float x,float y,float a,float b,float u,float w,uint c,float alpha,float thick){
    float p[]={x*scale,y*scale,a*scale,b*scale,u*scale,w*scale};
    path(p,3,c,alpha,thick*scale);
}
static void txt(const char *s,float x,float y,float size,uint c,int align,int bold){
    label(s,x*scale,y*scale,size*scale,bold,align,c,1);
}
static void center(const char *s,float x,float y,float size,uint c){
    txt(s,x,y,size,c,1,700);
}
static char buf[128];
static int at;
static void clearText(void){at=0;buf[0]=0;}
static void append(const char *s){while(*s&&at<125)buf[at++]=*s++;buf[at]=0;}
static void digits(int n,int minLen){
    if(n>=10||minLen>1)digits(n/10,minLen-1);
    if(at<125)buf[at++]='0'+n%10;
    buf[at]=0;
}
static void decimal(float x,int d){
    int f=d==1?10:100,k=(int)(ab(x)*f+.5f);
    if(x<0&&k)append("−");
    digits(k/f,1);append(".");digits(k%f,d);
}
static void disk(float x,float y,float r,int on){
    circle(x,y,r,on?ICE:INK,on?.95f:.76f,0);
    circle(x,y,r,on?WHITE:LILAC,on?.8f:.43f,1.15f);
}
static const char *sceneName[]={"リビング","街","海と陸","地球","宇宙"};
/* World units change as we leave the room and then the city. */
static void measure(float value){
    if(stage==5){
        double km=ab(value)*kmUnit;
        if(value<0)append("−");
        const char *suffix;
        double number;
        if(km>=LY*1.e8){number=km/(LY*1.e8);suffix="億光年";}
        else if(km>=LY*1.e4){number=km/(LY*1.e4);suffix="万光年";}
        else if(km>=LY*.01){number=km/LY;suffix=" 光年";}
        else if(km>=1.e8){number=km/1.e8;suffix="億 km";}
        else if(km>=1.e4){number=km/1.e4;suffix="万 km";}
        else {number=km;suffix=" km";}
        if(number<99.95)decimal((float)number,number<9.995?2:1);
        else digits((int)(number+.5),1);
        append(suffix);return;
    }
    float m=ab(value)*worldMetres();
    if(m<.00005f&&stage>0){append(stage==1?"0 m":"0 km");return;}
    if(value<0 && m>.00005f)append("−");
    const char *unit;
    if(m<.9995f){m*=100;unit=" cm";}
    else if(m<999.5f)unit=" m";
    else if(m<9999500){m*=.001f;unit=" km";}
    else {m*=.0000001f;unit="万 km";}
    if(m<9.995f||(unit[0]!=' '&&m<999.995f))decimal(m,2);
    else if(m<99.95f)decimal(m,1);
    else digits((int)(m+.5f),1);
    append(unit);
}
static float textWidth(float size){
    float em=0;
    for(int i=0;i<at;i++){
        unsigned char c=buf[i];
        if(c<128)em+=c==' '?.32f:c=='m'?.92f:.6f;
        else if(c>=192)em+=1;
    }
    return (em+.25f)*size;
}
static int atHome(void){return home;}
static int hudTarget(void){
    return !atHome()&&!won&&closest>=0&&closest<total&&
           live(closest)&&canTake(&items[closest]);
}
static void fitLabel(float x,float y,float maxW,float size,uint c,int align){
    txt(buf,x,y,min(size,maxW/max(1,textWidth(1))),c,align,700);
}
/* These streamers are just light. They do not allocate fragments,
   change the score or pay out mass before an actual capture. */
static float flareAt=-2;
static void tide(void){
    if(stage!=5||finale>0)return;
    V h=project(player),p=project(items[0].pos);
    float age=clock_s-flareAt;
    float x=h.x/scale,y=h.y/scale,r=h.z*apparent()*.5f/scale;
    float q=sat(diam/items[0].gate),near=ease((q-.42f)/.58f);
    float surge=age>=0&&age<.81f?1-ease(age/.81f):0;
    if(surge>0){
        float k=1-surge;
        circle(x,y,r*(1.26f+1.69f*k),GOLD,.63f*surge,1.2f+1.8f*surge);
        circle(x,y,r*(1.26f+1.69f*k),0xff8557,.15f*surge,9);
    }
    if(p.z<=0||near<.001f)return;
    V d=v(x-p.x/scale,y-p.y/scale,0);
    float dist=len(d),edge=items[0].radius*p.z*emerge(0)/scale;
    if(edge<2)return;
    if(dist<r+edge*.69f||edge>width*1.25f)return;
    V dir=unit(d),right=v(-dir.y,dir.x,0);
    int open=q>=1;
    float lift=open?.69f+.31f*surge:near*.66f;
    float reach=open?1:.22f+.63f*near;
    for(int i=-1;i<=1;i++){
        float t=clock_s*(1.4f+i*.18f)+2.7f*i;
        float offset=.33f*i+.133f*sn(t);
        float radius=edge*(.92f+.045f*cs(t*.84f));
        V start=add(v(p.x/scale,p.y/scale,0),add(mul(dir,radius*cs(offset)),mul(right,radius*sn(offset))));
        V delta=sub(v(x,y,0),start);
        if(len(delta)<r*1.06f)continue;
        V end=sub(v(x,y,0),mul(dir,r*1.2f));
        float points[34],bead=t*.69f-__builtin_floorf(t*.69f);
        float amp=min(31,len(delta)*.29f);
        for(int j=0;j<=16;j++){
            float a=reach*j/16.f;
            float curve=sn(a*PI)*(.72f*i+.41f*sn(t+a*3.1f)+.15f*cs(t*1.65f-a*7));
            V b=add(add(start,mul(sub(end,start),a)),mul(right,curve*amp));
            points[j*2]=b.x*scale;points[j*2+1]=b.y*scale;
        }
        uint color=i==0?GOLD:ICE;
        path(points,17,color,.13f*lift,(5+lift*6)*scale);
        path(points,17,color,.19f*lift,(2+lift*3)*scale);
        path(points,17,i?color:WHITE,.95f*lift,(.45f+1.25f*lift)*scale);
        int j=(int)(bead*16);
        float blend=bead*16-j;
        float bx=points[j*2]+(points[j*2+2]-points[j*2])*blend;
        float by=points[j*2+1]+(points[j*2+3]-points[j*2+1])*blend;
        circle(bx/scale,by/scale,1+lift*1.25f,WHITE,lift*sn(bead*PI),0);
    }
}
static void topButtons(void){
    float x=width-80,y=34;
    disk(x,y,19,0);disk(x+48,y,19,0);
    panel(x-9,y-3,5,6,1,WHITE,1,0);
    tri(x-6,y,x,y-7,x,y+7,WHITE,1,0);
    if(mute){
        line(x+4,y-3,x+10,y+3,GOLD,1,2);
        line(x+4,y+3,x+10,y-3,GOLD,1,2);
    }else for(int j=0;j<2;j++)arc((x-1)*scale,y*scale,(6+j*4)*scale,-.78f,.78f,ICE,1,1.65f*scale);
    if(paused)tri(x+44,27,x+44,41,x+55,34,WHITE,1,0);
    else for(int j=0;j<2;j++)panel(x+43+j*7,27,3.4f,14,1,WHITE,1,0);

    V sound=soundButtons();
    x=sound.x;y=sound.y;
    disk(x,y,19,0);
    center("FX",x,y,14,fxOff||mute?LILAC:ICE);
    if(fxOff||mute)line(x-9,y-10,x+9,y+10,GOLD,1,2.3f);
    x+=48;
    disk(x,y,19,0);
    uint note=musicOff||mute?LILAC:ICE;
    line(x-3,y-6,x+6,y-8,note,1,2.6f);
    for(int j=0;j<2;j++){
        float xx=x-3+j*9,yy=y-6-j*2;
        line(xx,yy,xx,yy+11,note,1,1.8f);
        circle(xx-2.6f,yy+11,3.2f,note,1,0);
    }
    if(musicOff||mute)line(x-9,y-10,x+9,y+10,GOLD,1,2.3f);
}
static void top(void){
    float left=wide?21:12,t=wide?18:12,w=min(wide?326:278,width-left-108);
    if(stage==5&&width>620&&height<505)w=min(252,w);
    float split=left+w*.45f,r=left+w-14,a=split+14;
    panel(left,t,w,70,17,INK,.86f,0);
    panel(left,t,w,70,17,WHITE,.23f,1);
    line(split,t+12,split,t+58,LILAC,.25f,1);
    clearText();append("直径   /   ");append(atHome()?"家":stage<5?sceneName[stage]:deep<3?"惑星と恒星":deep<8?"星雲":deep<14?"銀河":"大宇宙");
    txt(buf,left+13,t+16,11,ICE,0,700);
    clearText();measure(diam);
    float maxWidth=split-left-24;
    float size=min(wide?24:21,maxWidth/max(1,textWidth(1)));
    txt(buf,left+12,t+44,size,WHITE,0,800);

    int house=atHome();
    int locked=!house&&nextBig>=0&&nextBig<total&&
               live(nextBig)&&!items[nextBig].broken&&!enough(&items[nextBig]);
    float threshold=locked?items[nextBig].gate:stage==0?HOUSE_GATE:0;
    float f=threshold>previousGate?sat((forecast()-previousGate)/(threshold-previousGate)):1;
    if(house){
        /* This is the house sequence's timeline. Diameter still comes
           exclusively from mass that has crossed the event horizon. */
        f=sat(houseClock/5.83f);
        txt("街へ",a,t+15,11,LILAC,0,600);
        clearText();digits((int)(100*f),1);append(" %");
        fitLabel(r,t+15,r-a-31,12,ICE,2);
        clearText();append(f>=1?"街に到着":"家を吸収中");
    }else if(stage==5){
        int ready=diam>=items[0].gate||finale;
        txt(ready?"太陽の先":"必要径",a,t+15,11,LILAC,0,600);
        clearText();
        if(ready){digits(deep+items[0].broken,1);append(" / ");digits(BEACONS,1);}
        else measure(items[0].gate);
        fitLabel(r,t+15,max(26,r-a-(ready?47:35)),12,ICE,2);
        f=ready?1:sat(diam/items[0].gate);
        if(!finale&&!won&&!paused){
            float x=left+106,y=t+89,span=left+w-x;
            uint c=ready?GOLD:ICE;
            panel(x,y-14,span,28,14,INK,.89f,0);
            panel(x,y-14,span,28,14,c,.33f+.48f*ease((f-.76f)/.24f),1);
            clearText();
            if(phase<.86f&&echoName&&!ready){append(echoName);append(" を吸収中");}
            else if(ready)append("吸える！");
            else {append("あと ");measure(items[0].gate-diam);}
            fitLabel(x+span*.5f,y,span-12,13,c,1);
        }
        clearText();append(won?"クリア！":finale>0?"宇宙を吸収中":beacon->name);
    }else if(stage>=1&&!won&&(stage>1||diam>=14)){
        int island=stage==1||stage==2;
        int space=stage==4;
        const char *title=island?"地表の残り":space?"太陽系":"大陸の残り";
        txt(title,a,t+15,11,LILAC,0,600);
        int available=island?islandEnd[district]-terrain[district]-1+(stage==1?shore-street:0):space?10:5;
        clearText();
        if(space){digits(9-remaining+(items[hub].broken&&!n),1);append(" / 10");}
        else{digits(remaining,1);append(island?" 区画":" / 5");}
        fitLabel(r,t+15,max(20,r-a-55),12,ICE,2);
        f=space?(9-remaining)/10.f:1-(float)remaining/max(1,available);
        clearText();
        if(!remaining&&closest>=0)append(items[closest].name);
        else if(!remaining&&n)append("吸収中");
        else if(!remaining)append(island?items[terrain[district]].name:space?"太陽":"地球");
        else if(closest>=0)append(items[closest].name);
        else append(locked?items[nextBig].name:"吸収中");
    }else{
        const char *title=locked?"次の解禁":stage<2?"次の舞台":stage==4?"最後の目標":"目標";
        const char *goal=locked?items[nextBig].name:stage==0?"家":stage==1?sceneName[2]:
                         hub>=0&&hub<total?items[hub].name:sceneName[stage];
        txt(title,a,t+15,11,LILAC,0,600);
        if(threshold>0){
            clearText();measure(threshold);
            fitLabel(r,t+15,max(16,r-a-48),12,ICE,2);
        }
        clearText();append(won?"クリア！":goal);
    }
    fitLabel(a,t+36,r-a,wide?16:14,GOLD,0);
    panel(a,t+52,r-a,5,2.5f,0x4b6278,.97f,0);
    if(f>0)panel(a,t+52,max(5,(r-a)*f),5,2.5f,ICE,1,0);
    if(chain>=2&&!won&&!paused){
        float y=t+89,shine=ease(chainFlash);
        panel(left,y-14,100,28,14,INK,.92f,0);
        panel(left,y-14,100,28,14,GOLD,.44f+.46f*shine,1);
        circle(left+14,y+2,4.6f,ICE,1,1.8f);
        circle(left+21,y-2,4.6f,GOLD,1,1.8f);
        clearText();digits(chain,1);append(" 連鎖");
        fitLabel(left+61,y,64,14+shine*1.4f,GOLD,1);
    }
}
/* A bearing in the movement plane. Positive Z is towards the
   player at the bottom of the screen, independently of elevation. */
static void bearing(float x,float y,float u,float w,float size,uint col){
    float m=__builtin_sqrtf(u*u+w*w);
    if(m<.000001f)return;
    u/=m;w/=m;
    float tipX=x+size*u,tipY=y+size*w;
    float baseX=x-.68f*size*u,baseY=y-.68f*size*w;
    tri(tipX,tipY,baseX+.717f*size*w,baseY-.717f*size*u,
        baseX-.717f*size*w,baseY+.717f*size*u,col,1,0);
}
static float navX(void){
    /* Wide, short screens leave space beside the altitude buttons,
       but the centre of their lower third is still part of the orbit. */
    if(stage==5&&width>620&&height<505)return bx-(touch?128:159);
    return width/2+(width<480?17:0);
}
static void nav(void){
    if(home){
        panel(width*.5f-89,height-65,178,34,17,INK,.84f,0);
        center(houseClock<2.7f?"家全体に引力が広がる":"家をまるごと吸収中",width*.5f,height-48,13,GOLD);
        return;
    }
    float r=wide?57:52;
    disk(mx,my,r,0);
    circle(mx,my,r*.56f,LILAC,.23f,1);
    for(int j=-1;j<=1;j+=2){
        line(mx+14*j,my,mx+r*j,my,LILAC,.21f,1);
        line(mx,my+14*j,mx,my+r*j,LILAC,.21f,1);
    }
    int guided=hudTarget();
    V target=sub(aim,player);
    float range=max(6*diam,pull()*4);
    if(stage==3)range=12750;
    for(int i=0;i<total;i++){
        Item *o=&items[i];
        if(atHome()||!live(i)||!o->pieces||o->broken||(guided&&i==closest))continue;
        V rel=sub(o->pos,player);
        float dist=__builtin_sqrtf(rel.x*rel.x+rel.z*rel.z);
        int can=canTake(o);
        if(!can&&dist>range*1.3f)continue;
        float k=(r-7)/max(range,dist);
        float x=mx+k*rel.x,y=my+k*rel.z;
        circle(x,y,can?2.45f:1.65f,can?GOLD:LILAC,can?.96f:.5f,0);
    }
    if(guided){
        float dist=__builtin_sqrtf(target.x*target.x+target.z*target.z);
        if(dist>.12f*pull()){
            float u=target.x/dist,w=target.z/dist;
            float lenPx=clamp(dist*(r-7)/range,34,r-8);
            float x=mx+u*lenPx,y=my+w*lenPx;
            line(mx,my,x,y,ICE,.81f,1.6f);
            circle(x,y,7,INK,.97f,0);
            bearing(x,y,u,w,6.24f,ICE);
        }else circle(mx,my,13,ICE,.86f,1.6f);
    }
    if(!atHome()){
        for(int j=-1;j<=1;j+=2){
            float y=my+j*(r+4);
            panel(mx-16,y-7,32,14,7,INK,.88f,0);
            center(j<0?"奥":"手前",mx,y,10.5f,LILAC);
        }
    }
    V vec=controls();
    float m=max(1,len(vec));
    circle(mx+vec.x*24/m,my+vec.z*24/m,13,ICE,.25f,0);
    circle(mx+vec.x*24/m,my+vec.z*24/m,7,ICE,.95f,0);
    if(drag!=-1&&!hit(stickX,stickY,mx,my,64)){
        circle(stickX,stickY,32,WHITE,.36f,1);
        circle(stickX+26*dx,stickY+26*dy,12,ICE,.58f,0);
    }
    for(int j=0;j<2;j++){
        int dir=j?-1:1,on=held(dir);
        float x=bx,y=by+66*j;
        int col=on?INK:ICE;
        disk(x,y,28,on);
        if(assisting&&guided&&dir*target.y>0)circle(x,y,31,GOLD,.92f,2);
        tri(x-10,y-5+dir*4,x,y-5-dir*5,x+10,y-5+dir*4,col,1,3);
        center(j?"下降":"上昇",x,y+11,11,on?INK:WHITE);
        if(wide&&!touch){
            circle(x-44,y,11,INK,.69f,0);
            center(j?"Q":"E",x-44,y,12,WHITE);
        }
    }
    float cx=navX(),yy=height-37;
    clearText();
    if(stage==3){
        append("地表から  ");
        measure(max(0,len(sub(player,globeCenter))-6371.f));
    }else{
        if(stage==5&&deep<3&&closest>0&&satellites[closest].exo>=0){
            const Exoplanet *p=exoplanets+satellites[closest].exo;
            append("実径 ");digits(p->km,1);append(" km");
        }
        else if(stage==5&&deep<3){append("目標は太陽の ");decimal((float)(beacon->km/SOL),deep?1:2);append(" 倍");}
        else if(stage==5){append("小天体  ");digits(sideTaken,1);append(" 個");}
        else {append("高さ  ");measure(player.y);}
    }
    panel(cx-66,yy-14,132,28,14,INK,.82f,0);
    fitLabel(cx,yy,120,13,ICE,1);
    if(!started){
        int tiny=width<495&&height<490;
        const char *hint=touch?(tiny?"ドラッグで移動":"ドラッグで移動　▲▼で上下"):
                         (tiny?"矢印で移動・E Q で上下":"WASD / 矢印で移動　E・Q で上下");
        float y=height-((width<495&&!tiny)?160:81),w=tiny?146:touch?228:272;
        panel(cx-w/2,y-18,w,36,18,INK,.83f,0);
        center(hint,cx,y,tiny?11:14,WHITE);
    }else if(stage==2&&!remaining&&closest>=0){
        panel(cx-83,yy-52,166,32,16,INK,.82f,0);
        center("陸地を吸える！",cx,yy-36,13,GOLD);
    }else if(stage==5&&deep<3&&closest>0){
        clearText();append(items[closest].name);
        panel(cx-76,yy-52,152,32,16,INK,.88f,0);
        fitLabel(cx,yy-36,136,14,ICE,1);
    }else if(n&&flowName){
        clearText();append(flowName);
        append(burst>.1f?"を分解":"を吸収中");
        float w=width<480?155:198;
        panel(cx-w/2,yy-52,w,32,16,INK,.82f,0);
        center(buf,cx,yy-36,min(14,(w-16)/textWidth(1)),GOLD);
    }
}

/* Project the actual closest point. Screen Y mixes altitude and depth,
   so the directions below are calculated separately in world axes. */
static void directionText(V rel,float extent,float distance){
    clearText();
    /* Over the globe, moving horizontally rolls distant coasts towards us.
       The curvature below the horizon is not a request to descend. */
    if(stage==3){
        float floor=6371+.47f*diam*ease((diam-1100)/3800);
        rel.y=-max(0,len(sub(player,globeCenter))-floor);
    }
    float horiz=__builtin_sqrtf(rel.x*rel.x+rel.z*rel.z);
    float cutoff=max(extent*.125f,horiz*.27f);
    int side=ab(rel.x)>cutoff;
    int depth=ab(rel.z)>cutoff;
    int heightNeeded=ab(rel.y)>max(.27f*extent,.065f*distance);
    if(side)append(rel.x<0?"左":"右");
    if(depth)append(rel.z<0?"奥":"手前");
    if(side||depth)append("へ");
    if(stage==5&&closest==0){
        clearText();
        append("星に向かって移動");
        if(!held(1)&&!held(-1))append("　高さ自動");
    }else if(stage>=4){
        if(!at)append("星に向かって移動");
        if(heightNeeded&&!held(1)&&!held(-1))append("　高さ自動");
    }else if(stage==3&&!heightNeeded){
        if(!at)append("地表に沿って移動");
    }else if(assisting){
        if(at)append("　");
        append(rel.y>0?"上昇補助中":"下降補助中");
    }else if(heightNeeded||!at){
        if(at)append("　");
        append(rel.y>0?"上へ ":"下へ ");
        measure(ab(rel.y));
    }
}
/* Fit the label to the free space on either side of the contact mark.
   The score favours a short leader without covering the hole or controls. */
/* Reserve the gap above the horizon, or the gap between HUD clusters on
   short landscape screens. Coordinates are in the same units as the HUD. */
static V prizeTitle(void){
    if(width>620&&height<535)
        return v(width*.5f+92,77,min(47,(width-440)*.138f));
    return v(width*.5f,max(166,height*.288f),min(min(width*.124f,55),height*.063f));
}
static V tagLocation(float x,float y,float pad,float hx,float hy,float radius){
    float best=1.e19f;
    V pos=v(0,0,0);
    V body=v(0,0,0);
    if(stage>=4){
        Item *goal=&items[closest];
        body=mul(project(goal->pos),1/scale);
        body.z*=parts[goal->start].half.x;
    }
    for(int j=0;j<(stage>=4?10:8);j++){
        float u=j==2||j==4||j==6?-1:j==3||j==5||j==7?1:0;
        float w=j==0||j==4||j==5?-1:j==1||j==6||j==7?1:0;
        float sx=clamp(x+u*(pad+24),pad+15,width-pad-15);
        float topEdge=sx-pad<(wide?352:293)?119:36;
        if((chain>=2&&sx-pad<130)||(stage==5&&sx-pad<(wide?360:286)))topEdge=wide?147:141;
        if(sx+pad>width-112)topEdge=max(topEdge,131);
        float bottomEdge=height-34;
        if(sx-pad<mx+71)bottomEdge=min(bottomEdge,my-(wide?100:95));
        if(sx+pad>bx-(wide?65:39))bottomEdge=min(bottomEdge,by-67);
        if(stage==5&&width>620&&height<505?ab(sx-navX())<pad+112:ab(sx-width*.5f)<pad+145){
            float margin=!started?(width<495&&height>=490?212:132):n?124:89;
            bottomEdge=min(bottomEdge,height-margin);
        }
        if(bottomEdge<topEdge)bottomEdge=topEdge;
        float sy=clamp(j>=8?body.y+(j==8?-1:1)*(body.z+35):y+w*58,topEdge,bottomEdge);
        float dx=max(0,ab(sx-hx)-pad),dy=max(0,ab(sy-hy)-22);
        float score=ab(sx-x)+ab(sy-y)+j*2;
        if(prize){
            V title=prizeTitle();
            if(ab(sx-title.x)<pad+3.3f*title.z&&ab(sy-title.y)<title.z+26)score+=960;
        }
        if(stage>=4){
            float a=max(0,ab(sx-body.x)-pad),b=max(0,ab(sy-body.y)-22);
            if(a*a+b*b<(body.z+6)*(body.z+6))score+=390;
            if(stage==5){
                /* Leave the line of light from the object to the core clear. */
                if(sy+25>min(hy,body.y)&&sy-25<max(hy,body.y)&&
                   sx+pad>min(hx,body.x)-12&&sx-pad<max(hx,body.x)+12)score+=370;
                if(j>=8)score-=28;
            }
        }
        if(ab(sx-x)<pad+10&&ab(sy-y)<33)score+=370;
        if(dx<radius*1.89f+8&&dy<radius*1.27f+9)
            score+=580-2*min(139,dx+dy);
        if(score<best){best=score;pos=v(sx,sy,0);}
    }
    return pos;
}
static void guide(void){
    if(!hudTarget()||(stage<2&&burst>.61f))return;
    V rel=sub(aim,player),q=project(aim),h=project(player);
    float extent=pull(),distance=len(rel),gap=max(0,distance-extent);
    if(distance<.000001f)return;
    float hx=h.x/scale,hy=h.y/scale,hr=max(1,apparent()*h.z*.5f/scale);
    float x=q.x/scale,y=q.y/scale;
    int off=q.z<0||x<10||x>width-10||y<10||y>height-10;
    if(off){
        /* Aim along the projected ray even if the contact is behind
           the camera. Fall back to depth for an axial approach. */
        V d=q.z>0?v(x-hx,y-hy,0):v(rel.x,ss*rel.z-cc*rel.y,0);
        if(len(d)<.00001f) d=v(0,rel.z<0?-1:1,0);
        d=unit(d);
        float k=min((d.x<0?hx:width-hx)/max(.00001f,ab(d.x)),
                    (d.y<0?hy:height-hy)/max(.00001f,ab(d.y)));
        x=hx+k*d.x;y=hy+k*d.y;
    }
    if(stage==5&&closest!=0){
        /* Companions change quickly. Keep the directions in one place
           rather than swinging a text box across the main target. */
        V p=project(items[closest].pos);
        float u=p.x/scale,w=p.y/scale;
        float rad=clamp(items[closest].radius*emerge(closest)*p.z/scale+4,9,39);
        if(p.z>0&&u>5&&u<width-5&&w>121&&w<height-118&&!hit(u,w,hx,hy,hr*1.3f)){
            for(int i=0;i<4;i++){
                float a=PI*.5f*i;
                arc(u*scale,w*scale,rad*scale,a-.34f,a+.34f,INK,.85f,3.6f*scale);
                arc(u*scale,w*scale,rad*scale,a-.34f,a+.34f,ICE,.99f,1.8f*scale);
            }
        }
        float cx=navX(),cy=height-109;
        float pad=min(77,min(cx-mx-57,bx-cx-33));
        if(pad>45&&height>370){
            panel(cx-pad,cy-12,pad*2,24,12,INK,.83f,0);
            bearing(cx-pad+13,cy,rel.x,rel.z,6,ICE);
            directionText(rel,extent,distance);
            fitLabel(cx+9,cy,pad*2-29,12,ICE,1);
        }
        return;
    }
    clearText();append(items[closest].name);
    float nameWidth=textWidth(13);
    clearText();
    if(stage==5){append("径 ");measure(2*items[closest].radius);}
    else if(gap>extent*.002f){append("あと ");measure(gap);}
    else append("吸収圏内");
    float gapWidth=textWidth(11.5f);
    directionText(rel,extent,distance);
    float pad=clamp(.5f*max(nameWidth+gapWidth+14,textWidth(12))+11,65,min(111,width*.339f));
    V tag=tagLocation(x,y,pad,hx,hy,hr);
    float tx=tag.x,ty=tag.y;
    V dir=unit(v(x-tx,y-ty,0));
    float reach=1/max(.0001f,max(ab(dir.x)/(pad+5),ab(dir.y)/27));
    float px=tx+reach*dir.x,py=ty+reach*dir.y;
    int visible=!off && (x>(wide?352:293)||y>88) && (x<width-104||y>107) &&
                !hit(x,y,mx,my,69)&&!hit(x,y,bx,by+33,79)&&
                (ab(x-hx)>1.3f*hr||ab(y-hy)>1.13f*hr);
    if(visible){
        float d=len(v(x-tx,y-ty,0));
        if(d>reach+7&&d<reach+86){
            line(tx,ty,x,y,INK,.78f,3);
            line(tx,ty,x,y,ICE,.96f,1.12f);
        }
        circle(x,y,5.5f,INK,.84f,0);
        circle(x,y,4.2f,ICE,.99f,1.65f);
        circle(x,y,1,WHITE,.96f,0);
    }
    if(!visible||len(v(x-px,y-py,0))>19){
        bearing(px,py,dir.x,dir.y,7,INK);
        bearing(px,py,dir.x,dir.y,4.8f,ICE);
    }
    panel(tx-pad,ty-22,2*pad,44,13,INK,.88f,0);
    panel(tx-pad,ty-22,2*pad,44,13,ICE,.58f,1);
    float fact=min(1,(2*pad-21)/(nameWidth+gapWidth+13));
    float split=tx+(nameWidth-gapWidth)*.5f*fact;
    clearText();append(items[closest].name);
    txt(buf,split-6*fact,ty-9,13*fact,WHITE,2,700);
    line(split,ty-14,split,ty-4,LILAC,.46f,1);
    clearText();
    if(stage==5){append("径 ");measure(2*items[closest].radius);}
    else if(gap>extent*.002f){append("あと ");measure(gap);}
    else append("吸収圏内");
    txt(buf,split+6*fact,ty-9,11.5f*fact,GOLD,0,700);
    directionText(rel,extent,distance);
    fitLabel(tx,ty+9,pad*2-16,12,assisting?GOLD:ICE,1);
}
static void button(float x,float y,const char *s,int lit){
    panel(x-109,y-21,218,42,21,lit?ICE:0x252d4d,1,0);
    center(s,x,y,15,lit?INK:WHITE);
}
static void modal(void){
    float x=width/2,y=height/2;
    panel(0,0,width,height,0,INK,.51f,0);
    panel(x-151,y-134,302,268,24,INK,.95f,0);
    panel(x-151,y-134,302,268,24,LILAC,.42f,1);
    if(won){
        clearText();append("小天体 ");digits(sideTaken,1);append("（系外惑星 ");digits(planetsTaken,1);append("） /  大物 ");digits(BEACONS,1);
        center(buf,x,y-101,13,ICE);
    }else center("POCKET  GRAVITY",x,y-101,13,ICE);
    center(won?"宇宙を飲み込んだ！":"ひとやすみ",x,y-69,24,WHITE);
    if(won){
        clearText();append("最終直径  ");measure(diam);
        center(buf,x,y-38,16,GOLD);
        clearText();digits(eaten,1);append(" 粒   /   ");
        digits((int)finish_s/60,1);append(" 分 ");
        digits((int)finish_s%60,2);append(" 秒");
        center(buf,x,y-15,13,WHITE);
        line(x,y+6,x,y+48,LILAC,.32f,1);
        center("最高連鎖",x-63,y+12,12,LILAC);
        center(newRecord?"ベスト更新！":"自己ベスト",x+63,y+12,12,newRecord?GOLD:LILAC);
        clearText();digits(peak,1);append(" 連鎖");
        center(buf,x-63,y+36,17,ICE);
        clearText();digits(record,1);append(" 連鎖");
        center(buf,x+63,y+36,17,GOLD);
        button(x,y+83,"もう一度あそぶ",1);
    }else{
        center("金色の点は、今吸い込めるもの",x,y-35,13,GOLD);
        center("水色の矢印に沿って動こう",x,y-14,13,ICE);
        center(stage==5?"大物は直径の半分まで育つと吸える":"高さは上昇・下降で調整できるよ",x,y+5,12,WHITE);
        button(x,y+37,"つづける",1);
        button(x,y+91,"はじめから",0);
    }
}
/* Light emitted at the live horizon returns there even while steering.
   Analytic positions keep this independent of gameplay RNG and frame rate. */
static const uint spectrum[]={0xff718c,0xffb556,0xfff48a,0x74ffbb,0x65efff,0x9590ff,0xff8ce2};
static void glint(float x,float y,float r,float angle,uint color,float alpha){
    float p[16];
    for(int i=0;i<8;i++){
        float len=r*(i&1?.27f:i%4?.76f:1);
        float a=angle+i*PI*.25f;
        p[2*i]=(x+len*cs(a))*scale;p[2*i+1]=(y+len*sn(a))*scale;
    }
    path(p,8,color,alpha,0);
    if(r>4)circle(x,y,.22f*r,WHITE,alpha,0);
}
static void prizeWaves(float x,float y,float radius,int k,float t){
    float span=min(width,height),reach=span*(k==6?.91f:.66f);
    for(int j=0;j<(k==6?3:k>=3?2:1);j++){
        float u=sat((t-j*.085f)*1.68f);
        if(u<=0||u>=1)continue;
        float a=(1-ease(u))*ease(16*u);
        float r=radius+reach*u*(1.76f-.76f*u);
        uint c=j==0?GOLD:j==1?(k>=4?0xb59eff:ICE):WHITE;
        circle(x,y,r,c,.115f*a,14);
        circle(x,y,r,c,.36f*a,6);
        circle(x,y,r,WHITE,.95f*a,1.65f);
        if(k==6)for(int i=0;i<14;i++){
            float start=(i/14.f+t*.63f+j*.27f)*TAU;
            arc(x*scale,y*scale,(r+5)*scale,start,start+.376f,spectrum[i%7],a*.92f,3*scale);
        }
    }
    float out=sat(t*1.48f),fade=(1-ease(out))*ease(t*40);
    if(fade>0)for(int i=0;i<15+k*4;i++){
        float a=2.4f*i+.28f*out;
        float dirX=cs(a),dirY=sn(a);
        float r=radius+(1-(1-out)*(1-out))*span*(.30f+.052f*(i*17%13));
        float l=span*(.05f+.018f*(i%5))*fade;
        uint c=k>=5?spectrum[i%7]:k>=2&&i%3==0?ICE:GOLD;
        float tx=x+dirX*r,ty=y+dirY*r;
        line(tx,ty,tx-dirX*l,ty-dirY*l,c,.25f*fade,5);
        line(tx,ty,tx-dirX*l,ty-dirY*l,c,fade,1.7f);
        glint(tx,ty,3+i%7,a,c,fade);
    }
    if(k>=2)for(int j=0;j<(k==6?7:k>=4?4:2);j++){
        uint color=k==6?spectrum[j]:j==0?GOLD:j==1?ICE:0xca9bff;
        float lastX=0,lastY=0;
        for(int i=0;i<=14;i++){
            float u=sat(t*1.15f-i*.009f);
            float a=TAU*(1.27f*u+j/(k==6?7.f:k>=4?4.f:2.f));
            float r=radius+span*sn(PI*u)*(k==6?.57f:.35f);
            float tx=x+cs(a)*r,ty=y+sn(a)*r*(k==6?.9f:.6f);
            float alpha=(1-i/15.f)*ease(u*8)*ease((1-u)*6);
            if(i){
                line(lastX,lastY,tx,ty,color,.31f*alpha,6);
                line(lastX,lastY,tx,ty,color,alpha,2.4f);
            }else glint(tx,ty,k==6?12:8,a,WHITE,alpha);
            lastX=tx;lastY=ty;
        }
    }
    if(k>=5)for(int i=0;i<(k==6?51:36);i++){
        float u=sat(t*1.65f-(i*13%23)*.026f);
        if(u<=0||u>=1)continue;
        float r=3+i*11%8,px=width*((i*59%103)*.011f-.12f+.23f*u);
        float py=height*(u*1.13f-.09f);
        uint c=spectrum[i%7];
        float a=ease(u*5)*ease((1-u)*3);
        line(px,py,px-4,py-r*2.6f,c,a*.48f,1.7f);
        glint(px,py,r,7*u+i,c,a);
    }
}
static V pullGlyph(float x,float y,float hx,float hy,float u,float turns){
    float a=u*u*turns,csA=cs(a),snA=sn(a),r=(1-u)*(1+.52f*u);
    return v(hx+r*((x-hx)*csA-(y-hy)*snA),hy+r*((x-hx)*snA+(y-hy)*csA),0);
}
/* Sparse silhouettes for the last few frames of each disintegrating glyph. */
static const unsigned char strokes[][7]={
    {14,17,17,17,17,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
    {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
    {14,17,17,15,1,1,14},{0,31,1,1,1,31,0},{16,8,1,1,2,4,24},
    {5,4,31,4,21,21,4},{4,4,4,4,4,0,4}
};
static void celebrate(void){
    if(!prize){if(!finale)guide();return;}
    int k=prize>=600?6:prize/100;
    V h=project(player),title=prizeTitle();
    float hx=h.x/scale,hy=h.y/scale,t=prizeAge/prizeLife();
    float radius=h.z*apparent()*.5f/scale;
    prizeWaves(hx,hy,radius,k,t);
    if(!finale)guide();
    float x=title.x,y=title.y+title.z*(.74f*(1-ease(t*8))-.37f*t);
    float z=title.z*(.42f+.58f*ease(t*9)+.16f*ease(t*12)*(1-ease((t-.10f)*9))-.053f*ease((t-.17f)*18)*(1-ease((t-.22f)*13)));
    int style=k==6?960:950;
    uint color=k==6?0xdfffff:k>=4?0xf5a2ff:k>=2?ICE:GOLD;
    float a=ease(t*25+.37f)*(1-ease((t-.47f)*10));
    if(a>0){
        for(int j=-1;j<=1;j+=2){
            float tx=x+j*2.95f*z,ty=y-j*.17f*z;
            glint(tx,ty,.23f*z,2*t,color,a);
            if(k>=3)glint(tx-j*z*.2f,ty-.43f*z,.14f*z,2*t,GOLD,a);
        }
        if(k==6)for(int j=-3;j<=3;j++){
            float tx=x+j*.48f*z,ty=y-z*(1.03f-.054f*ab(j)+j*.027f);
            glint(tx,ty,(j?.16f:.34f)*z,.14f,spectrum[j+3],a);
        }
    }
    clearText();digits(prize,1);int count=at;
    if(t<.55f){
        append("コンボ！");
        label(buf,x*scale,y*scale,z*scale,style,1,color,ease(t*25+.47f));
        return;
    }
    static const char *suffix[]={"コ","ン","ボ","！"};
    float step=.56f,offset=-(count*step+4)*.5f;
    for(int i=0;i<count+4;i++){
        char digit[]={buf[i],0};
        float size=i<count?step:1;
        float dx=(offset+size*.5f)*z;offset+=size;
        float tx=x+dx,ty=y-dx*.052f;
        /* Peel from the leading edge so the digits stay legible while the
           punctuation and kana begin their clockwise sweep. */
        float u=sat((t-.55f-(count+3-i)*.017f)*3);
        float turns=k==6?6.7f:4.85f;
        float dissolve=ease((u-.24f)*3.5f);
        if(dissolve<1){
            V p=pullGlyph(tx,ty,hx,hy,u,turns);
            label(i<count?digit:suffix[i-count],p.x*scale,p.y*scale,z*scale*(1-.7f*u),style,1,color,1-dissolve);
        }
        if(!dissolve)continue;
        int glyph=i<count?digit[0]-'0':10+i-count;
        for(int j=0;j<35;j++){
            if(!(strokes[glyph][j/5]&(16>>(j%5))))continue;
            float w=sat(u+(j%7-3)*.036f*dissolve);
            float ox=tx+z*.19f*size*(j%5-2),oy=ty+z*.124f*(j/5-3);
            V p=pullGlyph(ox,oy,hx,hy,w,turns);
            float d=(p.x-hx)*(p.x-hx)+(p.y-hy)*(p.y-hy);
            if(d<radius*radius*.68f)continue;
            uint c=k>=5?spectrum[(i+j)%7]:j%3?GOLD:color;
            float alpha=dissolve*ease((1-u)*6);
            V trail=pullGlyph(ox,oy,hx,hy,max(0,w-.023f),turns);
            line(p.x,p.y,trail.x,trail.y,c,alpha*.59f,2.3f);
            if(j%5==0)glint(p.x,p.y,4.5f,w*4,c,alpha);
            else circle(p.x,p.y,1.8f,c,alpha,0);
        }
    }
}
static void hud(void){
    if(!won&&!paused){
        if(finale>0){if(blackTime==0)celebrate();return;}
        tide();celebrate();nav();
    }
    if(!compactMenu())top();
    if(won||paused)modal();
    topButtons();
}
/* The browser owns the playback clock. Musical progression and all
   settings belong to the same simulation as the SFX and pause button. */
float score(int query){
    if(query==1)return ((!started||paused)?1:0)|(mute?2:0)|(musicOff?4:0)|(won?8:0)|(fxOff?16:0);
    if(query==2)return session;
    if(query==3)return 1-ease((blackTime-.10f)/2.32f);
    if(query==4)return fxOff||mute?0:burst;
    if(!stage)return home?.15f+.10f*sat(houseClock/5):.11f*sat(diam/120);
    if(stage==1)return .28f+.07f*sat(diam/85);
    if(stage==2)return .36f+.025f*district;
    if(stage==3)return .52f;
    if(stage==4)return .56f+.085f*(9-remaining)/9;
    return .66f+.34f*min(1,(skyIndex()+sat(finale))/20.f);
}
