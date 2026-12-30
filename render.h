#include "space.h"
/* GPU draws only the three camera-facing sides of each cube. Vertex
   colour includes directional light, ambient fill and a low rim light. */
static const char screen_vs[]="attribute vec2 a;void main(){gl_Position=vec4(a,0.,1.);}";
static const char block_vs[]=
"attribute vec3 a; attribute vec4 b; attribute vec2 d;"
"uniform vec3 proj;varying lowp vec4 tint;varying mediump vec2 uv;"
"void main(){"
" float z=proj.z-dot(a.yz,vec2(.5,.8660254));"
" gl_Position=vec4(a.x*proj.x,dot(a.yz,vec2(.8660254,-.5))*proj.y,z-.12,z);"
" tint=b;uv=d;}";
static const char block_fs[]=
"precision mediump float; varying lowp vec4 tint;varying mediump vec2 uv;"
"void main(){"
" vec2 d=abs(uv-.5);float edge=smoothstep(.39,.5,max(d.x,d.y));"
" float rim=(uv.y-uv.x)*edge;"
" gl_FragColor=vec4(tint.rgb*(1.03-.14*edge)+max(rim,0.)*.20,tint.a);}";
typedef struct {float x,y,z;uint color,uv;} Vertex;
#define BATCH 24576
static Vertex verts[BATCH];
static int count;
extern void gpu(const char *screen,const char *sky,const char *hole,const char *vs,const char *fs);
extern void begin(float t,float fx,float x,float y,float radius,float dist,float px,float py,float pz,float heat);
extern void draw(Vertex *data,int number,int lines);
extern void horizon(void);
static float lightMap[sizeof(cells)/sizeof(cells[0])];
/* A small local occlusion bake shared by all instances of each toy.
   Test for overhangs on the lit side, and for recessed corners. */
static void lighting(void){
    for(int k=0;k<6;k++){
        for(int i=offsets[k];i<offsets[k+1];i++){
            Cell p=cells[i];
            int near=0;
            float shadow=0;
            for(int j=offsets[k];j<offsets[k+1];j++){
                if(i==j)continue;
                Cell q=cells[j];
                V d=mul(v(q.x-p.x,q.y-p.y,q.z-p.z),.5f);
                if(dot(d,d)<2.5f)near++;
                float t=dot(d,v(-.44f,.83f,.34f));
                if(t>1.05f)shadow=max(shadow,sat(1.15f-(dot(d,d)-t*t))/(1+.2f*t));
            }
            lightMap[i]=1.075f-.012f*near-.28f*shadow;
        }
    }
}
void init(void){
    gpu(screen_vs,sky_fs,hole_fs,block_vs,block_fs);
    lighting();
    restart();
}
/* Project the same +Y up coordinates for the HUD and the 3D pass. */
static V project(V pos){
    V a=sub(pos,focus);
    float d=cam-.5f*a.y-.8660254f*a.z;
    float f=focal/max(.1f,d);
    return v(.5f*W+a.x*f,.5f*H-(.8660254f*a.y-.5f*a.z)*f,d>.1f?f:-1);
}
static uint rgba8(float r,float g,float b,float a){
    return (uint)min(255,r)|((uint)min(255,g)<<8)|((uint)min(255,b)<<16)|((uint)(a*255)<<24);
}
static void emit(V a,uint c,uint t){
    verts[count++]=(Vertex){a.x,a.y,a.z,c,t};
}
static void segment(V a,V b,uint color){
    emit(sub(a,focus),color,0x8080);emit(sub(b,focus),color,0x8080);
}
static void flush(int lines){if(count){draw(verts,count,lines);count=0;}}
static void face(V center,V normal,V u,V w,V eyeV,uint color,float alpha,float ao){
    if(dot(eyeV,normal)<0)normal=mul(normal,-1);
    V o=add(center,normal);
    V l=unit(normal);
    float diffuse=max(0,dot(l,v(-.44f,.83f,.34f)));
    float f=ao*(.65f+.43f*diffuse+.13f*l.z+.10f*l.y);
    float shine=23*diffuse*diffuse;
    uint c=rgba8(((color>>16)&255)*f+shine+4,
                 ((color>>8)&255)*f+shine+3,
                 (color&255)*f+shine+14-9*l.y,alpha);
    V A=sub(sub(o,u),w),B=add(sub(o,w),u),C=add(add(o,u),w),D=add(sub(o,u),w);
    emit(A,c,0);emit(B,c,255);emit(C,c,65535);
    emit(A,c,0);emit(C,c,65535);emit(D,c,65280);
}
static void cube(V world,float size,float angle,float pitch,uint color,float alpha,float shade){
    V center=sub(world,focus);
    V eyeV=sub(v(0,.5f*cam,.8660254f*cam),center);
    float f=size*.5f;
    V x=v(cs(angle)*f,0,-sn(angle)*f);
    V z=v(sn(angle)*f,0,cs(angle)*f);
    V y=add(v(0,cs(pitch)*f,0),mul(z,sn(pitch)));
    z=add(v(0,-sn(pitch)*f,0),mul(z,cs(pitch)));
    if(count+18>BATCH)flush(0);
    face(center,x,z,y,eyeV,color,alpha,shade);
    face(center,y,x,z,eyeV,color,alpha,shade);
    face(center,z,x,y,eyeV,color,alpha,shade);
}
static void tracks(void){
    for(int i=0;i<n;i++){
        Shard *s=&shards[i];
        if(s->spin>2.35f&&s->age>s->delay+.23f){
            uint rgb=s->color;
            segment(s->trail,s->pos,rgba8((rgb>>16)+52,((rgb>>8)&255)+52,(rgb&255)+52,.53f));
        }
    }
    /* A dotted equator shows the horizontal plane of motion. */
    float radius=strength(0);
    for(int j=0;j<72;j++){
        float a=TAU*j/72;
        float b=a+(j%9?.022f:.07f);
        segment(add(player,mul(v(sn(a),0,cs(a)),radius)),
                add(player,mul(v(sn(b),0,cs(b)),radius)),j%9?0x6084e8ff:0xc0acfcff);
    }
    if(closest>=0&&!n){
        V dest=toys[closest].pos;
        V foot=v(dest.x,player.y,dest.z);
        float h=dest.y-player.y;
        if(ab(h)>.65f){
            int ticks=(int)(ab(h)*4)+2;
            for(int i=0;i<ticks;i++){
                V a=add(foot,v(0,h*i/ticks,0));
                segment(a,add(a,v(0,h*.52f/ticks,0)),0xa5f4ffd0);
            }
            for(int i=0;i<26;i++){
                float a=TAU*i/26,b=TAU*(i+1)/26;
                segment(add(foot,mul(v(sn(a),0,cs(a)),.22f)),
                        add(foot,mul(v(sn(b),0,cs(b)),.22f)),0xb0ffffa8);
            }
        }
    }
    flush(1);
}
static void render(void){
    focal=1.17f*min(W,H);
    V hole=project(player);
    begin(clock_s,focal,hole.x,H-hole.y,hole.z*diam*.5f,cam,focus.x,focus.y,focus.z,pulse);
    tracks();
    for(int i=0;i<COUNT;i++){
        if(broken[i])continue;
        int k=toys[i].kind;
        V place=toys[i].pos,q=project(place);
        float r=sizes[k]*q.z*.66f;
        if(q.z<0 || q.x<-r||q.y<-r||q.x>W+r||q.y>H+r)continue;
        float a=turn(i),edge=sizes[k]/spans[k];
        float camDist=focal/q.z;
        float alpha=ease((camDist-sizes[k]*.5f)/(cam*.36f));
        if(alpha<.03f)continue;
        for(int j=offsets[k];j<offsets[k+1];j++){
            Cell c=cells[j];
            V local=mul(v(c.x,c.y,c.z),edge*.5f);
            V pos=add(place,yaw(local,a));
            float light=lightMap[j]+.23f*local.y/sizes[k];
            cube(pos,edge*1.001f,a,0,palette[c.color],alpha,light);
        }
    }
    for(int i=0;i<n;i++){
        Shard *s=&shards[i];
        float t=sat((s->age-s->delay)/s->duration);
        float angle=s->spin*s->age;
        float size=s->edge*(1-.41f*t*t);
        cube(s->pos,size,s->angle+angle,.8f*angle,s->color,1,1+.26f*t);
    }
    flush(0);
    horizon();
}
