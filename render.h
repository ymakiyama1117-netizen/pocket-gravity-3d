#include "deepart.h"
#include "space.h"
static const char screen_vs[]="attribute vec2 a;void main(){gl_Position=vec4(a,0.,1.);}";
static const char material_vs[]=
"attribute vec3 a;attribute vec4 b;attribute vec2 d;attribute vec3 norm;"
"uniform vec3 proj,base;uniform vec2 tilt;uniform float ortho,cut;"
"varying highp float worldZ;varying lowp vec4 tint;varying mediump vec2 uv;varying mediump vec3 N,coord,ray;"
"void main(){"
" vec3 rel=(a-base)/proj.z;"
" N=norm;"
/* Deep space uses the otherwise idle cutaway uniform for each body's
   emergence factor. Keep static vertex buffers and the original pivot. */
" if(b.a>.0764){"
"   float grow=min(1.,cut);"
"   if(b.a>.0804&&b.a<.1275){"
"     vec3 offset=a-norm;"
"     vec2 local=vec2(dot(offset.yz,vec2(.8772685,-.48)),dot(offset.yz,vec2(.48,.8772685)));"
"     rel=(norm-base+grow*vec3(offset.x,local.x*vec2(tilt.y,-tilt.x)+local.y*tilt))/proj.z;"
"     N=vec3(0.,0.,1.);"
"   }else{rel+=norm*((grow-1.)/proj.z);N=normalize(norm);}"
" }"
" float z=1.-dot(tilt,rel.yz);"
" worldZ=a.z;"
" gl_Position=vec4(rel.x*proj.x,dot(rel.yz,vec2(tilt.y,-tilt.x))*proj.y,mix(z-.016,(z-1.)*.125,ortho),mix(z,1.,ortho));"
" tint=b;uv=d;coord=b.a<.007?a:rel;"
" ray=vec3(0.,tilt)-rel*(1.-ortho);}";
static const char material_fs[]=
"varying highp float worldZ;varying lowp vec4 tint;varying mediump vec2 uv;varying mediump vec3 N,coord,ray;"
"uniform vec2 tilt;uniform float t,cut;"
"vec3 exoplanet(vec3 n,vec3 c,float kind){" DEEP_TEXT(EXO_PAINT) "}"
"void main(){"
" if(tint.a<.0764&&worldZ>cut)discard;"
" float mat=floor(tint.a*255.+.5);"
" vec3 n=normalize(N),view=normalize(ray);"
" vec3 light=normalize(vec3(-.45,.80,.39));"
" float lam=max(0.,dot(n,light));"
" float shine=pow(max(0.,dot(n,normalize(light+view))),26.);"
" vec3 c=tint.rgb;float alpha=1.;"
DEEP_MATERIAL
" if(mat>8.){"
"   c=planet(n,mat-8.);"
"   float rim=pow(1.-clamp(dot(n,view),0.,1.),2.7);"
"   if(mat!=13.)c=c*(.35+.8*lam)+vec3(.24,.55,.95)*rim*.65;"
"   else c=c*1.1+rim*.26;"
" }else if(mat==4.){"
"   vec2 h=abs(uv*2.-1.);"
"   float r=length(vec2(max(h.x-tint.r,0.)/(1.-tint.r),h.y));"
"   alpha=.34*(1.-smoothstep(.16,1.,r));c=vec3(.11,.038,.025);"
"   if(alpha<.01)discard;"
" }else if(mat==6.){c=tint.rgb;alpha=.48;}"
" else {"
"   if(mat==1.){"
"    vec2 w=coord.xz;float x=w.x*.29,z=w.y*5.;"
"    float k=z+.75*sin(x+sin(z*.19))+sin(.7*x+.4*z)+.032*w.x;"
"    float grain=.030*sin(k)+.012*sin(3.2*k)+.017*sin(k*.35);"
"    c+=grain*vec3(1.,.9,.64);"
"   }"
"   if(mat==2.){float r=sin(coord.x*146.+sin(coord.z*334.)+t);c+=.021*r;}"
"   if(mat==3.)c+=.011*sin(164.*coord.x)*sin(133.*coord.z);"
"   c*=vec3(.64,.67,.76)+.44*lam+.095*n.y-.055*n.x;"
"   c+=shine*(mat==1.?.027:.096)+vec3(.022,.012,0.);"
"   if(mat==5.)c*=1.-.18*smoothstep(.34,.5,max(abs(uv.x-.5),abs(uv.y-.5)));"
" }"
" gl_FragColor=vec4(c,alpha);}";
typedef struct {V pos;uint color;V n;uint uv;} Vertex;
#define BATCH 24576
static Vertex buf3[BATCH];
static int nv,all,mode;
static float ss,cc;
extern void gpu(const char*,const char*,const char*,const char*,const char*,const char*,unsigned char*);
extern void begin(float t,float fx,float x,float y,float radius,float dist,float px,float py,float pz,float heat,float tilt,int stage,int sunk,float fade,float time,void *peeling,V *axes,int hideHUD);
extern void mesh(Vertex*,int count,int mode,int offset);
extern void display(int start,int count,float cut);
extern void horizon(void);
static V project(V pos){
    V a=sub(pos,focus);
    float d=stage==4?cam:cam-ss*a.y-cc*a.z;
    float f=focal/max(cam*.005f,d);
    return v(.5f*W+a.x*f,.5f*H-(cc*a.y-ss*a.z)*f,d>cam*.01f?f:-1);
}
static void flush3(void){
    if(nv){mesh(buf3,nv,mode,all);all+=nv;nv=0;}
}
static uint packed(uint c){return (c&0xff00ff00)|((c&255)<<16)|((c>>16)&255);}
static void put(V p,V normal,uint c,uint uv){
    buf3[nv++]=(Vertex){p,packed(c),normal,uv};
}
static void quad(V a,V b,V c,V d,V i,V j,V k,V l,uint col){
    if(nv+6>BATCH)flush3();
    put(a,i,col,0);put(b,j,col,255);put(c,k,col,65535);
    put(a,i,col,0);put(c,k,col,65535);put(d,l,col,65280);
}
static void flat(V a,V b,V c,V d,V nrm,uint col){quad(a,b,c,d,nrm,nrm,nrm,nrm,col);}
static V had(V a,V b){return v(a.x*b.x,a.y*b.y,a.z*b.z);}
static V basis(int axis){return v(axis==0,axis==1,axis==2);}
static V perp(V a){return unit(cross(a,ab(a.y)<.9f?v(0,1,0):v(1,0,0)));}
static void loaf(Part *p){
    V h=p->half;
    float r=p->a;
    int count=r?3:1;
    for(int a=0;a<3;a++)for(int sign=-1;sign<=1;sign+=2){
        V normal=mul(basis(a),sign),u=basis((a+1)%3),w=basis((a+2)%3);
        float x=dot(h,u),y=dot(h,w);
        float xx[]={-x,r?(-x+r):x,x-r,x},yy[]={-y,r?(-y+r):y,y-r,y};
        V corner[4][4],no[4][4];
        for(int i=0;i<=count;i++)for(int j=0;j<=count;j++){
            V q=add(had(h,normal),add(mul(u,xx[i]),mul(w,yy[j])));
            V dir=normal;
            if(r>0){
                V inner=v(h.x-r,h.y-r,h.z-r);
                V core=v(clamp(q.x,-inner.x,inner.x),clamp(q.y,-inner.y,inner.y),clamp(q.z,-inner.z,inner.z));
                dir=unit(sub(q,core));
                q=add(core,mul(dir,r));
            }
            corner[i][j]=add(q,p->p);no[i][j]=dir;
        }
        for(int i=0;i<count;i++)for(int j=0;j<count;j++)
            quad(corner[i][j],corner[i+1][j],corner[i+1][j+1],corner[i][j+1],
                 no[i][j],no[i+1][j],no[i+1][j+1],no[i][j+1],p->color);
    }
}
static void revolve(Part *p){
    int planet=(p->color>>24)>8;
    int count=planet?56:stage<=1&&p>=parts+items[street].start?12:20,rows=count/2;
    V prev[57],normals[57],h=p->half;
    for(int i=0;i<=rows;i++){
        float a=PI*(i/(float)rows-.5f);
        V last={0},ln={0},old={0},on={0};
        for(int j=0;j<=count;j++){
            float t=TAU*j/count;
            V q=v(cs(a)*sn(t),sn(a),cs(a)*cs(t));
            V pos=add(p->p,had(q,h)),normal=unit(v(q.x/h.x,q.y/h.y,q.z/h.z));
            if(i&&j)quad(old,prev[j],pos,last,on,normals[j],normal,ln,p->color);
            if(i){old=prev[j];on=normals[j];}
            prev[j]=last=pos;normals[j]=ln=normal;
        }
    }
}
static void barrel(Part *p){
    V d=sub(p->q,p->p),axis=unit(d),u=perp(axis),w=cross(axis,u);
    float slope=(p->a-p->b)/max(.00001f,len(d));
    int steps=stage==0&&p<parts+items[street].start?24:12;
    V a={0},b={0},n={0};
    for(int i=0;i<=steps;i++){
        float t=TAU*i/steps;
        V radial=add(mul(u,sn(t)),mul(w,cs(t)));
        V l=add(p->p,mul(radial,p->a)),r=add(p->q,mul(radial,p->b)),q=unit(add(radial,mul(axis,slope)));
        if(i){
            quad(a,b,r,l,n,n,q,q,p->color);
            if(nv+6>BATCH)flush3();
            V neg=mul(axis,-1);
            put(a,neg,p->color,0);put(l,neg,p->color,0);put(p->p,neg,p->color,0);
            put(b,axis,p->color,0);put(r,axis,p->color,0);put(p->q,axis,p->color,0);
        }
        a=l;b=r;n=q;
    }
}
static void gable(Part *p){
    V h=p->half,q=p->p;
    V a=add(q,v(-h.x,-h.y,-h.z)),b=add(q,v(h.x,-h.y,-h.z)),c=add(q,v(0,h.y,-h.z)),d=v(0,0,2*h.z);
    V A=add(a,d),B=add(b,d),C=add(c,d);
    flat(a,b,c,c,v(0,0,-1),p->color);flat(A,B,C,C,v(0,0,1),p->color);
    flat(a,c,C,A,unit(v(-2*h.y,h.x,0)),p->color);
    flat(b,c,C,B,unit(v(2*h.y,h.x,0)),p->color);
    flat(a,b,B,A,v(0,-1,0),p->color);
}
static int shadowStart[MAX_ITEMS],shadowVerts[MAX_ITEMS];
static void footprint(Item *o){
    int id=(int)(o-items);
    if(stage<2&&id>=shore&&id<islandEnd[0]){
        for(int i=treeStart[id];i<treeEnd[id];i++){
            Copse t=copse[i];
            if(!stage){t.p=mul(sub(t.p,lot),100);t.width*=100;}
            float r=t.width*1.46f;
            V p=t.normal;
            V u=v(r,-r*p.x/p.y,0),w=v(0,-r*p.z/p.y,r);
            V a=add(add(t.p,v(0,stage?.095f:9.5f,0)),sub(mul(u,.26f),mul(w,.19f)));
            flat(sub(sub(a,u),w),sub(add(a,u),w),add(add(a,u),w),add(sub(a,u),w),v(0,1,0),0x04400000);
        }
        return;
    }
    if(stage>1||!o->pieces||(id>=interior&&id<street)||id>=shore)return;
    int table=id<7;
    float y=table?.025f:-71.70f;
    if(id>=street){
        float k=stage?1:100;
        float height=o->pos.y/k+(stage?0:lot.y);
        if(height<=0||o->radius>23*k)return;
        y=k*((height>1?.154f:.048f)-(stage?0:lot.y));
    }
    float x=0,z=0;
    for(int i=o->start;i<o->end;i++){
        Part *p=&parts[i];V d=p->p;float rx=p->half.x,rz=p->half.z;
        if(p->shape==ROD){
            d=mul(add(p->p,p->q),.5f);
            rx=ab(d.x-p->p.x)+max(p->a,p->b);
            rz=ab(d.z-p->p.z)+max(p->a,p->b);
        }
        x=max(x,ab(d.x-o->pos.x)+rx);z=max(z,ab(d.z-o->pos.z)+rz);
    }
    float lift=max(0,o->pos.y-y);
    V a=v(o->pos.x+lift*.31f,y,o->pos.z-lift*.17f);
    V u=v(x*1.32f,0,0),w=v(0,0,z*1.44f);
    uint tint=0x04400000;
    if(table&&(o-items==0||o-items==2)){
        int pencil=o==items;
        u=pencil?v(8.7f,0,-2.18f):v(6,0,3.04f);
        w=pencil?v(.25f,0,.99f):v(-.63f,0,1.24f);
        tint=0x04db0000;
    }
    flat(sub(sub(a,u),w),sub(add(a,u),w),add(add(a,u),w),add(sub(a,u),w),v(0,1,0),tint);
}
#include "deepmesh.h"
static void geometry(void){
    all=nv=0;mode=1;mesh(buf3,0,3,0);
    for(int i=0;i<total;i++){
        Item *o=&items[i];o->first=all+nv;
        if(stage==5&&!o->broken){
            if(!i)deepMesh(o,beacon->kind,beacon->tint,beacon->accent);
            else companionMesh(o,satellites[i]);
        }
        int skip=stage==5||o->broken||(stage<2&&i>=islandEnd[0]);
        for(int j=o->start;!skip&&j<o->end;j++){
            Part *p=&parts[j];
            if(p->shape==ROD)barrel(p);
            else if(p->shape==BALL)revolve(p);
            else if(p->shape==ROOF)gable(p);
            else loaf(p);
        }
        for(int j=firstFace[i];!skip&&j<endFace[i];j++){
            Facet *f=&facets[j];
            V norm=unit(cross(sub(f->b,f->a),sub(f->c,f->a)));
            if(norm.y<0)norm=mul(norm,-1);
            if(nv+3>BATCH)flush3();
            put(f->a,norm,f->color,0);put(f->b,norm,f->color,0);put(f->c,norm,f->color,0);
        }
        o->verts=all+nv-o->first;
        shadowStart[i]=all+nv;
        footprint(o);shadowVerts[i]=all+nv-shadowStart[i];
    }
    flush3();mesh(buf3,0,4,all);
}
void init(void){
    gpu(screen_vs,sky_fs,hole_fs,material_vs,material_fs,planet_glsl,earthMap());
    landPoints();restart();
}
static void side(V q,V axis,V a,V b,V eye,uint color){
    if(dot(axis,eye)<0)axis=mul(axis,-1);
    q=add(q,axis);
    V lo=sub(q,b),hi=add(q,b);
    flat(sub(lo,a),add(lo,a),add(hi,a),sub(hi,a),unit(axis),color);
}
static void particles(void){
    mode=0;all=0;
    V eye=add(focus,mul(v(0,ss,cc),cam));
    for(int i=0;i<n;i++){
        Shard *s=&shards[i];
        if(s->waiting)continue;
        float f=.51f*s->edge*(1-.38f*sat((s->age-s->delay)/s->duration));
        f=max(f,cam*.00165f);
        float b=s->spin*s->age,a=s->angle+b;
        V x=v(f*cs(a),0,-f*sn(a)),z=v(f*sn(a),0,f*cs(a));
        V y=add(v(0,f*cs(b),0),mul(z,sn(b)));
        z=add(v(0,-f*sn(b),0),mul(z,cs(b)));
        V d=sub(eye,s->pos);
        uint c=s->color|0x05000000;
        side(s->pos,x,y,z,d,c);side(s->pos,y,z,x,d,c);side(s->pos,z,x,y,d,c);
    }
    flush3();mode=2;
    for(int i=0;i<n;i++){
        Shard *s=&shards[i];
        if(s->waiting)continue;
        if(s->spin>3&&s->age>s->delay+.2f){
            if(nv+2>BATCH)flush3();
            put(s->pos,v(0,1,0),s->color|0x06000000,0);
            put(s->trail,v(0,1,0),s->color|0x06000000,0);
        }
    }
    flush3();
}
static void render(void){
    focal=1.11f*min(W,H);
    ss=tiltNow;
    cc=__builtin_sqrtf(1-ss*ss);
    V h=project(player);
    /* The last expansion covers even the far corners on a tall phone.
       Only the Laniakea grains pay mass. The final lens is cinematic. */
    float end=sat(blackTime/3.04f);
    float aperture=h.z*apparent()*.5f+.66f*__builtin_sqrtf(W*W+H*H)*end*end;
    float skyTime=stage==5?(blackTime?25+blackTime:5+deepSky):stage==4?phase:0;
    begin(spinTime,focal,h.x,H-h.y,aperture,cam,focus.x,focus.y,focus.z,pulse+combo*.32f,ss,stage,sunk,skyTime,clock_s,peel,atlasAxes,finale>0&&!paused&&!won&&(!prize||blackTime>0));
    int glow[sizeof satellites/sizeof satellites[0]],glows=0;
    for(int i=0;i<total;i++){
        Item *o=&items[i];
        if(o->broken||!o->verts||i==earth)continue;
        if(!stage&&i>=street&&cam<126)continue;
        if(!stage&&i>=upstairs&&i<street&&cam<535)continue;
        if(stage<2&&i>=islandEnd[0])continue;
        if(!stage&&i>=shore&&cam<435)continue;
        if(stage==1&&i>=shore&&cam<22&&H<W&&ab(player.x)<17&&ab(player.z)<17)continue;
        if(stage==2&&i>=shore&&len(sub(player,o->pos))-o->radius>cam*2.7f)continue;
        V a=sub(o->pos,focus);
        float grow=stage==5?emerge(i):1;
        if(grow<=.004f)continue;
        float d=stage==4?cam:cam-ss*a.y-cc*a.z,r=o->radius*grow;
        if(stage==4&&ab(ss*a.y+cc*a.z)>cam*7+r)continue;
        if(stage==5&&i&&(d<max(cam*.51f,r*5.5f)||r>diam*1.16f||d>cam*2.55f))continue;
        if(d+r<0||(stage!=5&&d-r>cam*7)||r*focal/max(.001f,d)<.65f)continue;
        if(ab(a.x)-r>(d+r)*W*.5f/focal||ab(cc*a.y-ss*a.z)-r>(d+r)*H*.5f/focal)continue;
        float cut=1e15f;
        /* Only the roof and upstairs can occlude the playable room.
           Move the cutaway plane with the camera while pulling back. */
        if(!stage&&i>=upstairs&&i<street)cut=-261+.72f*(cam-535);
        if(stage==5){
            if(grow<1)cut=grow;
            if(i&&satellites[i].type>=5){
                display(o->first,o->verts,cut);
                continue;
            }
            /* Stars begin with one corona quad. Draw the opaque photospheres first
               so that a nearby halo cannot cut a hole into a more distant star. */
            if(!(i?satellites[i].type:beacon->kind))display(o->first+6,o->verts-6,cut);
            glow[glows++]=i;
        }else display(o->first,o->verts,cut);
    }
    for(int k=0;k<glows;k++){
        int i=glow[k]; Item *o=&items[i];
        float grow=emerge(i);
        display(o->first,(i?satellites[i].type:beacon->kind)?-o->verts:-6,grow<1?grow:1e15f);
    }
    /* Translucent contact shadows require a complete opaque depth buffer. */
    if(stage<2)for(int i=0;i<total;i++){
        if(!stage&&i>=street&&cam<126)continue;
        if(stage<2&&i>=islandEnd[0])continue;
        if(!stage&&i>=shore&&cam<435)continue;
        if(stage==1&&i>=shore&&cam<22&&H<W&&ab(player.x)<17&&ab(player.z)<17)continue;
        if(shadowVerts[i]&&!items[i].broken)display(shadowStart[i],-shadowVerts[i],1.e15f);
    }
    particles();horizon();
}
