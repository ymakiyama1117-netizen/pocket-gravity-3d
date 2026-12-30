/* Coordinates in logical units. Input hit areas and HUD share one layout. */
extern void label(const char*,float,float,float,int,int,int,float);
extern void rect(float,float,float,float,float,int,float,float);
extern void arc(float,float,float,float,float,int,float,float);
extern void path(float*,int,int,float,float);
#define INK 0x0a102b
#define ICE 0x83f6e2
#define LILAC 0xc3baff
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
static void box(float x,float y,float w,float h,float r,uint c,float a,float b){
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
static void top(void){
    float x=width-80,y=34;
    disk(x,y,19,0);disk(x+48,y,19,0);
    box(x-9,y-3,5,6,1,WHITE,1,0);
    tri(x-6,y,x,y-7,x,y+7,WHITE,1,0);
    if(mute){
        line(x+4,y-3,x+10,y+3,GOLD,1,2);
        line(x+4,y+3,x+10,y-3,GOLD,1,2);
    }else for(int j=0;j<2;j++)arc((x-1)*scale,y*scale,(6+j*4)*scale,-.78f,.78f,ICE,1,1.65f*scale);
    if(paused)tri(x+44,27,x+44,41,x+55,34,WHITE,1,0);
    else for(int j=0;j<2;j++)box(x+43+j*7,27,3.4f,14,1,WHITE,1,0);
    float left=wide?24:14;
    float top=wide?21:13;
    float panel=wide?344:243;
    box(left,top,panel,64,17,INK,.75f,0);
    box(left,top,panel,64,17,LILAC,.25f,1);
    txt("直径",left+14,top+15,11,ICE,0,700);
    clearText();decimal(diam,2);
    txt(buf,left+12,top+40,27,WHITE,0,800);
    txt("cm",left+72,top+44,13,WHITE,0,600);
    float a=left+108,span=panel-124;
    line(a-8,top+14,a-8,top+50,LILAC,.26f,1);
    clearText();
    append(level==0?"あひる":level==1?"ロケット":"土星");
    append(won?"クリア！":broken[COUNT-1]?"を吸収中…":level==3?"を吸いこもう！":"  ");
    if(level!=3){decimal(goals[level+1],1);append(" cm");}
    txt(buf,a+1,top+23,wide?15:12,GOLD,0,700);
    float f=level==3?1:sat((diam-goals[level])/(goals[level+1]-goals[level]));
    box(a,top+41,span,6,3,0x404269,1,0);
    box(a,top+41,max(6,span*f),6,3,ICE,1,0);
    if(width>940&&height>480){
        txt("POCKET  GRAVITY",width/2,34,16,LILAC,1,800);
        txt("小さな星から土星まで",width/2,57,12,WHITE,1,600);
    }
}
static void nav(void){
    float r=wide?57:52;
    disk(mx,my,r,0);
    circle(mx,my,r*.56f,LILAC,.23f,1);
    for(int j=-1;j<=1;j+=2){
        line(mx+14*j,my,mx+r*j,my,LILAC,.21f,1);
        line(mx,my+14*j,mx,my+r*j,LILAC,.21f,1);
    }
    for(int i=0;i<COUNT;i++)if(!broken[i]){
        V rel=sub(toys[i].pos,player);
        float k=(r-6)/max(10,__builtin_sqrtf(rel.x*rel.x+rel.z*rel.z));
        int can=available(toys[i].kind);
        float x=mx+k*rel.x,y=my+k*rel.z;
        circle(x,y,can?2.3f:1.7f,can?GOLD:LILAC,can?.98f:.55f,0);
        if(i==closest)circle(x,y,5,ICE,.9f,1);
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
        if(wide&&!touch)center(j?"Q":"E",x-43,y,14,LILAC);
    }
    float cx=width/2+(wide?0:15),yy=height-38;
    clearText();append("高さ  ");decimal(player.y,1);append(" cm");
    box(cx-60,yy-14,120,28,14,INK,.73f,0);
    center(buf,cx,yy,13,ICE);
    if(!started){
        const char *hint=touch?"ドラッグで移動　▲▼で高さ調整":"WASD / 矢印で移動　 E・Qで上下";
        float y=height-(wide?82:160),w=touch?235:268;
        box(width/2-w/2,y-18,w,36,18,INK,.8f,0);
        center(hint,width/2,y,14,WHITE);
    }
}
static void guide(void){
    if(closest>=0&&!n){
        int k=toys[closest].kind;
        V pos=toys[closest].pos,rel=sub(pos,player),q=project(pos);
        float rr=(sizes[k]*.57f*q.z)/scale;
        float x=q.x/scale,y=q.y/scale;
        if(q.z<0){x=width/2+rel.x*100;y=height/2+rel.z*100;}
        V hole=project(player);
        float hx=hole.x/scale,hy=hole.y/scale,hr=diam*hole.z*.5f/scale;
        float xx=clamp(x,58,width-58),yy=clamp(y-rr-20,110,height-112);
        int below=0;
        if(ab(xx-hx)<hr*2+67&&ab(yy-hy)<hr*1.55f+20){
            below=y>hy;
            yy=below?max(y+rr+22,hy+hr*1.55f+20):min(yy,hy-hr*1.55f-20);
            yy=clamp(yy,94,height-64);
        }
        int out=x<15||x>width-15||y<85||y>height-65;
        clearText();append(names[k]);
        if(ab(rel.y)>.75f){
            append(rel.y>0?"  ↑ ":"  ↓ ");decimal(ab(rel.y),1);append(" cm");
        }
        float pad=at>24?78:at>15?60:at>10?51:36;
        xx=clamp(xx,pad+6,width-pad-6);
        box(xx-pad,yy-13,2*pad,26,13,INK,.83f,0);
        box(xx-pad,yy-13,2*pad,26,13,ICE,.53f,1);
        center(buf,xx,yy,12,ICE);
        if(!out){
            float sign=below?-1:1;
            float m=yy+sign*(19+sn(clock_s*3)*2);
            tri(xx-5,m-2*sign,xx,m+3*sign,xx+5,m-2*sign,ICE,1,2);
        }else{
            V axis=unit(v(x-xx,y-yy,0));
            float a=xx+axis.x*(pad-7),b=yy+axis.y*22;
            tri(a+7*axis.x,b+7*axis.y,a-4*axis.x+5*axis.y,b-4*axis.y-5*axis.x,
                a-4*axis.x-5*axis.y,b-4*axis.y+5*axis.x,ICE,1,0);
        }
    }
    if(n>0 || notice>0 || warning>0){
        float y=height-(wide?90:126);
        if(height<480)y=height-78;
        clearText();
        if(notice>0)append(level==1?"あひる・エイリアン 解禁！":level==2?"ロケット 解禁！":"土星 解禁！");
        else if(n){
            if(burst>0)append("粉砕！");
            else{append("吸収  ");digits(eaten,1);append(" 粒");}
        }
        else append("小さな物を吸って成長しよう");
        float w=(warning>0&&!n)||notice>0?214:132;
        box(width/2-w/2,y-16,w,32,16,INK,.82f,0);
        center(buf,width/2,y,14,GOLD);
    }
}
static void button(float x,float y,const char *s,int lit){
    box(x-109,y-21,218,42,21,lit?ICE:0x252d4d,1,0);
    center(s,x,y,15,lit?INK:WHITE);
}
static void modal(void){
    float x=width/2,y=height/2;
    box(0,0,width,height,0,INK,.51f,0);
    box(x-151,y-134,302,268,24,INK,.95f,0);
    box(x-151,y-134,302,268,24,LILAC,.42f,1);
    center("POCKET  GRAVITY",x,y-101,13,ICE);
    center(won?"土星を吸収！":"ひとやすみ",x,y-66,27,WHITE);
    if(won){
        clearText();append("直径 ");decimal(diam,2);append(" cm   /   ");digits(eaten,1);append(" 粒");
        center(buf,x,y-20,16,GOLD);
        clearText();decimal(finish_s,1);append(" 秒");
        center(buf,x,y+10,15,WHITE);
        button(x,y+65,"もう一度あそぶ",1);
    }else{
        center("星を吸って大きくなり、土星をめざそう",x,y-29,13,GOLD);
        center("レーダーは真上から見た位置だよ",x,y-5,13,WHITE);
        button(x,y+37,"つづける",1);
        button(x,y+91,"はじめから",0);
    }
}
static void hud(void){
    if(!won&&!paused){guide();nav();}
    top();
    if(won||paused)modal();
}
