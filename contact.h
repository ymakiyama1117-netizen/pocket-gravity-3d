/* Closest point of a solid, in the same units as here. Points inside
   a solid already touch it. Keep the HUD and the field on the same test. */
static float gap2(V a,V b){V d=sub(a,b);return dot(d,d);}
static V onSegment(V a,V b,V p){
    V e=sub(b,a);
    return add(a,mul(e,sat(dot(sub(p,a),e)/max(1.e-25f,dot(e,e)))));
}
static V onTriangle(V a,V b,V c,V p){
    V ab=sub(b,a),bc=sub(c,b),ca=sub(a,c),n=cross(ab,bc);
    float nn=dot(n,n);
    if(nn>1.e-26f && dot(cross(ab,sub(p,a)),n)>=0 &&
       dot(cross(bc,sub(p,b)),n)>=0 && dot(cross(ca,sub(p,c)),n)>=0)
        return sub(p,mul(n,dot(n,sub(p,a))/nn));
    V q=onSegment(a,b,p),r=onSegment(b,c,p),s=onSegment(c,a,p);
    if(gap2(p,r)<gap2(p,q))q=r;
    return gap2(p,s)<gap2(p,q)?s:q;
}
static V onBox(V p,V lo,V hi){
    return v(clamp(p.x,lo.x,hi.x),clamp(p.y,lo.y,hi.y),clamp(p.z,lo.z,hi.z));
}
static V solidPoint(Part *s,V p){
    V d=sub(p,s->p),h=s->half;
    if(s->shape==ROD){
        /* A capped frustum reduces to a line segment in (axial, radial)
           coordinates, plus a disk at each end. */
        V axis=sub(s->q,s->p);
        float l=len(axis);
        if(l<1.e-10f)return s->p;
        axis=mul(axis,1/l);
        float z=dot(d,axis),a=s->a,b=s->b-a;
        V side=sub(d,mul(axis,z));
        float r=len(side);
        if(r<=a+b*sat(z/l)){
            if(z<0)return add(s->p,side);
            if(z>l)return add(s->q,side);
            return p;
        }
        float t=sat((z*l+(r-a)*b)/(l*l+b*b));
        return add(add(s->p,mul(axis,l*t)),mul(side,(a+t*b)/max(1.e-15f,r)));
    }
    if(s->shape==ROOF){
        V q=onTriangle(v(-h.x,-h.y,0),v(h.x,-h.y,0),v(0,h.y,0),v(d.x,d.y,0));
        q.z=clamp(d.z,-h.z,h.z);
        return add(s->p,q);
    }
    if(s->shape==BALL && min(h.x,min(h.y,h.z))>0){
        if(h.x==h.y && h.x==h.z){
            float r=len(d);
            return r<=h.x?p:add(s->p,mul(d,h.x/r));
        }
        V u=v(d.x/h.x,d.y/h.y,d.z/h.z);
        if(dot(u,u)<=1)return p;
        /* The shortest line meets the ellipsoid along its normal.
           Solve sum((d_i*h_i / (h_i^2 + t))^2) = 1 for t >= 0. */
        V k=v(h.x*h.x,h.y*h.y,h.z*h.z),m=v(d.x*h.x,d.y*h.y,d.z*h.z);
        float hi=len(m),lo=max(0,hi-max(k.x,max(k.y,k.z)));
        hi-=min(k.x,min(k.y,k.z));
        for(int i=0;i<20;i++){
            float t=(lo+hi)*.5f;
            V w=v(m.x/(k.x+t),m.y/(k.y+t),m.z/(k.z+t));
            if(dot(w,w)>1)lo=t;else hi=t;
        }
        return add(s->p,v(d.x*k.x/(k.x+hi),d.y*k.y/(k.y+hi),d.z*k.z/(k.z+hi)));
    }
    float r=s->shape==ROUND?s->a:0;
    V core=sub(h,v(r,r,r));
    V q=onBox(p,sub(s->p,core),add(s->p,core));
    if(!r)return q;
    float l=len(sub(p,q));
    return l<=r?p:add(q,mul(sub(p,q),r/l));
}

/* Adjacent faces in an island come from neighbouring terrain samples.
   Group them once per stage, without changing the order of the mesh. */
#define CONTACT_BATCH 16
typedef struct {V lo,hi;} FaceBox;
static FaceBox faceBox[MAX_FACES/CONTACT_BATCH+MAX_ITEMS];
static int boxStart[MAX_ITEMS];
static void contactBounds(void){
    int k=0;
    for(int i=0;i<total;i++){
        boxStart[i]=k;
        for(int j=firstFace[i];j<endFace[i];j+=CONTACT_BATCH){
            V lo=facets[j].a,hi=lo;
            for(int l=j;l<endFace[i] && l<j+CONTACT_BATCH;l++){
                Facet *f=&facets[l];
                for(int n=0;n<3;n++){
                    V p=n==0?f->a:n==1?f->b:f->c;
                    lo=v(min(lo.x,p.x),min(lo.y,p.y),min(lo.z,p.z));
                    hi=v(max(hi.x,p.x),max(hi.y,p.y),max(hi.z,p.z));
                }
            }
            faceBox[k++]=(FaceBox){lo,hi};
        }
    }
}

/* Each run of land pixels is a spherical rectangle. Search its best
   longitude and then latitude. Tiny islands are retained even if they
   are smaller than the spacing of a uniform set of sample points. */
typedef struct {unsigned short x0,x1,y,next;} LandRun;
static LandRun coastRuns[8192];
static int firstRun[17];
static V meridian[513],parallel[257];
static void landPoints(void){
    int count=0;
    for(int i=0;i<=16;i++)firstRun[i]=0;
    /* One texel spans 2*pi/512 radians. The +Z meridian is 25 W. */
    V lon=v(-.422618262f,0,-.906307787f),lat=v(0,-1,0);
    const float s=.0122715383f,c=.999924702f;
    for(int x=0;x<=512;x++){
        meridian[x]=lon;
        lon=unit(v(lon.x*c+lon.z*s,0,lon.z*c-lon.x*s));
        if(x<=256){
            parallel[x]=lat;
            lat=unit(v(lat.x*c-lat.y*s,lat.y*c+lat.x*s,0));
        }
    }
    for(int y=0;y<256;y++)for(int x=0;x<512;){
        int i=x++,id=atlasPixels[y][i][3]>>5;
        if(!id || id>5)continue;
        while(x<512 && (atlasPixels[y][x][3]>>5)==id)x++;
        int bit=1<<(id-1);
        if(count+1<(int)(sizeof(coastRuns)/sizeof(*coastRuns))){
            coastRuns[++count]=(LandRun){i,x,y,firstRun[bit]};
            firstRun[bit]=count;
        }
    }
}
static V coastPoint(int bit,V p){
    V n=toMap(unit(sub(p,globeCenter)));
    if(dot(n,n)<.5f)n=earthCenter(bit);
    if(earthId(n)==bit)return add(globeCenter,mul(fromMap(n),6371));
    int col=(int)__builtin_floorf(512*(155.f/360+globeAngle(n.x,n.z)/TAU))&511;
    V eq=unit(v(n.x,0,n.z));
    if(dot(eq,eq)<.5f)eq=v(0,0,1);
    float best=-2;
    V q=earthCenter(bit);
    for(int i=firstRun[bit];i;i=coastRuns[i].next){
        LandRun s=coastRuns[i];
        V x=eq;
        if(col<s.x0 || col>=s.x1){
            V a=meridian[s.x0],b=meridian[s.x1];
            int left=dot(n,a)>dot(n,b);
            /* Stay just inside the coast when the closest point is
               shared by a land texel and a neighbouring sea texel. */
            x=left?add(a,mul(v(a.z,0,-a.x),.00004f))
                  :add(b,mul(v(-b.z,0,b.x),.00004f));
        }
        float z=dot(n,x);
        V a=parallel[s.y],b=parallel[s.y+1];
        V y;
        if(z>0 && a.x*n.y>a.y*z && b.x*n.y<b.y*z)y=unit(v(z,n.y,0));
        else if(a.x*z+a.y*n.y>b.x*z+b.y*n.y)y=add(a,mul(v(-a.y,a.x,0),.00004f));
        else y=add(b,mul(v(b.y,-b.x,0),.00004f));
        float score=y.x*z+y.y*n.y;
        if(score>best){best=score;q=v(y.x*x.x,y.y,y.x*x.z);}
    }
    return add(globeCenter,mul(fromMap(unit(q)),6371));
}

static V nearest(Item *o,V here){
    if(o->land)return coastPoint(o->land,here);
    int id=(int)(o-items),k=boxStart[id];
    float best=3.e36f;
    V result=o->pos;
    for(int j=o->start;j<o->end;j++){
        V q=solidPoint(&parts[j],here);
        float d=gap2(here,q);
        if(d<best){best=d;result=q;}
        if(best==0)return here;
    }
    for(int j=firstFace[id];j<endFace[id];j+=CONTACT_BATCH){
        FaceBox box=faceBox[k++];
        if(gap2(here,onBox(here,box.lo,box.hi))>=best)continue;
        for(int l=j;l<endFace[id] && l<j+CONTACT_BATCH;l++){
            Facet *f=&facets[l];
            V q=onTriangle(f->a,f->b,f->c,here);
            float d=gap2(here,q);
            if(d<best){best=d;result=q;}
        }
    }
    return result;
}
static inline float distanceTo(Item *o,V here){return len(sub(here,nearest(o,here)));}
#undef CONTACT_BATCH
