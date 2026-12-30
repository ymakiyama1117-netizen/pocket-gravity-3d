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
    return v(dx+(keys[68]||keys[39])-(keys[65]||keys[37]),
             held(1)-held(-1),dy+(keys[83]||keys[40])-(keys[87]||keys[38]));
}
static int hit(float x,float y,float a,float b,float r){return (x-a)*(x-a)+(y-b)*(y-b)<r*r;}
static void toggle(void){if(!won){paused=!paused;release();}}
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
        if(hit(x,y,width-80,34,24)){mute=!mute;return;}
        if(won||paused){
            if(ab(x-width/2)<113){
                if(ab(y-height/2-(won?65:91))<24){restart();return;}
                if(paused&&ab(y-height/2-37)<23)toggle();
            }
            return;
        }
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
    }
    keys[code]=pressed;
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
static void top(void){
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

    float left=wide?21:12,t=wide?18:12,w=min(wide?326:278,width-left-108);
    float split=left+w*.45f,r=left+w-14,a=split+14;
    panel(left,t,w,70,17,INK,.86f,0);
    panel(left,t,w,70,17,WHITE,.23f,1);
    line(split,t+12,split,t+58,LILAC,.25f,1);
    clearText();append("直径   /   ");append(sceneName[stage]);
    txt(buf,left+13,t+16,11,ICE,0,700);
    clearText();measure(diam);
    float maxWidth=split-left-24;
    float size=min(wide?24:21,maxWidth/max(1,textWidth(1)));
    txt(buf,left+12,t+44,size,WHITE,0,800);

    int locked=nextBig>=0;
    float threshold=locked?items[nextBig].gate:stage==0?117.f:stage==1?63.f:0;
    float f=threshold>previousGate?sat((diam-previousGate)/(threshold-previousGate)):1;
    const char *goal=locked?items[nextBig].name:stage<2?sceneName[stage+1]:items[hub].name;
    txt(locked?"次の解禁":stage<2?"次の舞台":stage==4?"最終目標":"目標",a,t+15,11,LILAC,0,600);
    if(threshold>0){
        clearText();measure(threshold);
        txt(buf,r,t+15,min(12,(r-a-48)/textWidth(1)),ICE,2,700);
    }
    txt(goal,a,t+36,wide?16:14,GOLD,0,700);
    panel(a,t+52,r-a,5,2.5f,0x4b6278,.97f,0);
    if(f>0)panel(a,t+52,max(5,(r-a)*f),5,2.5f,ICE,1,0);
}
static void nav(void){
    float r=wide?57:52;
    disk(mx,my,r,0);
    circle(mx,my,r*.56f,LILAC,.23f,1);
    for(int j=-1;j<=1;j+=2){
        line(mx+14*j,my,mx+r*j,my,LILAC,.21f,1);
        line(mx,my+14*j,mx,my+r*j,LILAC,.21f,1);
    }
    float range=max(6*diam,pull()*4);
    if(stage==3)range=12750;
    for(int i=0;i<total;i++){
        Item *o=&items[i];
        if(!o->pieces||o->broken||(o->land&&items[earth].broken))continue;
        V rel=sub(o->pos,player);
        float dist=__builtin_sqrtf(rel.x*rel.x+rel.z*rel.z);
        int can=canTake(o);
        if(!can&&dist>range*1.3f)continue;
        float k=(r-7)/max(range,dist);
        float x=mx+k*rel.x,y=my+k*rel.z;
        circle(x,y,can?2.45f:1.65f,can?GOLD:LILAC,can?.96f:.5f,0);
        if(i==closest)circle(x,y,5,ICE,1,1.4f);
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
        tri(x-10,y-5+dir*4,x,y-5-dir*5,x+10,y-5+dir*4,col,1,3);
        center(j?"下降":"上昇",x,y+11,11,on?INK:WHITE);
        if(wide&&!touch){
            circle(x-44,y,11,INK,.69f,0);
            center(j?"Q":"E",x-44,y,12,WHITE);
        }
    }
    float cx=width/2+(width<480?17:0),yy=height-37;
    clearText();append("高さ  ");measure(player.y);
    panel(cx-66,yy-14,132,28,14,INK,.78f,0);
    center(buf,cx,yy,min(13,120/textWidth(1)),ICE);
    if(!started){
        int tiny=width<495&&height<490;
        const char *hint=touch?(tiny?"ドラッグで移動":"ドラッグで移動　▲▼で上下"):
                         (tiny?"矢印で移動・E Q で上下":"WASD / 矢印で移動　E・Q で上下");
        float y=height-((width<495&&!tiny)?160:81),w=tiny?146:touch?228:272;
        panel(cx-w/2,y-18,w,36,18,INK,.83f,0);
        center(hint,cx,y,tiny?11:14,WHITE);
    }else if(n&&active>=0){
        clearText();append(items[active].name);
        append(burst>.1f?"を分解":"を吸収中");
        float w=width<480?155:198;
        panel(cx-w/2,yy-52,w,32,16,INK,.82f,0);
        center(buf,cx,yy-36,min(14,(w-16)/textWidth(1)),GOLD);
    }
}

/* Project solid endpoints, not the enclosing sphere. A long pencil
   should get a tag just above the ferrule, never on the barrel. */
static void guide(void){
    if(closest<0||n||advance||arrival>.2f)return;
    Item *o=&items[closest];
    V rel=sub(o->pos,player),q=project(o->pos);
    float x=q.x/scale,y=q.y/scale;
    if(q.z<0){
        x=width*.5f+rel.x*width/max(.001f,diam);
        y=height*.5f+(ss*rel.z-cc*rel.y)*height/max(.001f,diam);
    }
    float upper=y,lower=y;
    if(o->land){upper-=o->radius*q.z/scale;lower+=o->radius*q.z/scale;}
    else for(int i=o->start;i<o->end;i++){
        Part *p=&parts[i];
        for(int end=0;end<1+(p->shape==ROD);end++){
            V a=project(end?p->q:p->p);
            if(a.z<=0)continue;
            float r=p->shape==ROD?(end?p->b:p->a):p->half.y*cc+p->half.z*ss;
            upper=min(upper,(a.y-a.z*r)/scale);
            lower=max(lower,(a.y+a.z*r)/scale);
        }
    }
    clearText();append(o->name);
    if(ab(rel.y)>.56f*pull()){
        append(rel.y>0?"  ↑ ":"  ↓ ");measure(ab(rel.y));
    }
    float pad=clamp(textWidth(12.5f)*.5f+13,34,width*.33f);
    float xx=clamp(x,pad+21,width-pad-21);
    float low=xx-pad<350?106:36;
    if(xx+pad>width-110)low=max(low,74);
    float high=height-112;
    if(xx-pad<138||xx+pad>width-90)high=height-163;
    if(height<445)high=height-101;
    float yy=clamp(upper-29,low,high);
    int outside=q.z<0||x<12||x>width-12||y<low-25||y>high+65;
    V h=project(player);
    float hx=h.x/scale,hy=h.y/scale,hr=diam*h.z*.5f/scale;
    int below=0;
    if(!outside && y>hy && lower+26<=high){yy=lower+26;below=1;}
    if(ab(xx-hx)<hr*2.2f+pad && ab(yy-hy)<hr*1.8f+23){
        below=y>hy && hy+1.8f*hr+23<high;
        yy=clamp(hy+(below?1:-1)*(1.8f*hr+23),low,high);
    }
    panel(xx-pad,yy-13,2*pad,26,13,INK,.84f,0);
    panel(xx-pad,yy-13,2*pad,26,13,ICE,.64f,1);
    center(buf,xx,yy,min(12.5f,(pad*2-12)/textWidth(1)),ICE);
    V dir=outside?unit(v(x-xx,y-yy,0)):v(0,below?-1:1,0);
    if(ab(dir.x)+ab(dir.y)<.001f)dir=v(0,1,0);
    float distance=1/max(ab(dir.x)/(pad+8),ab(dir.y)/21);
    float a=xx+dir.x*distance,b=yy+dir.y*distance;
    tri(a+6*dir.x,b+6*dir.y,a-4*dir.x+6*dir.y,b-4*dir.y-6*dir.x,
        a-4*dir.x-6*dir.y,b-4*dir.y+6*dir.x,INK,.82f,0);
    tri(a+4*dir.x,b+4*dir.y,a-3*dir.x+4*dir.y,b-3*dir.y-4*dir.x,
        a-3*dir.x-4*dir.y,b-3*dir.y+4*dir.x,ICE,1,0);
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
    center("POCKET  GRAVITY",x,y-101,13,ICE);
    center(won?"太陽を吸収！":"ひとやすみ",x,y-66,27,WHITE);
    if(won){
        clearText();append("最終直径  ");measure(diam);
        center(buf,x,y-26,17,GOLD);
        clearText();digits(eaten,1);append(" 粒   /   ");
        digits((int)finish_s/60,1);append(" 分 ");
        digits((int)finish_s%60,2);append(" 秒");
        center(buf,x,y+7,14,WHITE);
        button(x,y+65,"もう一度あそぶ",1);
    }else{
        center("小さな物から吸い込んで太陽をめざそう",x,y-29,13,GOLD);
        center("左下の金色の点が今吸える物だよ",x,y-5,13,WHITE);
        button(x,y+37,"つづける",1);
        button(x,y+91,"はじめから",0);
    }
}
static void hud(void){
    if(!won&&!paused){guide();nav();}
    top();
    if(won||paused)modal();
}
