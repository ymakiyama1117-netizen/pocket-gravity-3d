/* A small hand-drawn world atlas. Pairs are longitude, latitude (degrees).
   Each closed path starts with a region number and ends with 999.
   The Bering Strait crosses the wrap boundary at 180 E. */
static const short atlasCoast[]={
 1,-168,65,-161,67,-166,69,-156,71,-146,70,-140,69,-131,70,-126,69,-117,69,-111,68,-105,69,-101,67,-94,69,-88,68,-91,65,-94,63,-94,59,-89,56,-83,55,-80,51,-79,56,-76,58,-78,62,-74,62,-69,58,-65,60,-60,55,-56,52,-65,50,-70,47,-63,49,-63,46,-59,46,-65,43,-67,45,-71,42,-70,41,-74,40,-76,37,-75,35,-79,33,-81,31,-80,26,-81,25,-83,29,-89,30,-90,29,-94,30,-97,27,-97,23,-96,19,-92,18,-90,21,-87,21,-88,16,-83,16,-83,11,-80,9,-77,9,-77,7,-82,8,-86,11,-88,14,-94,16,-99,16,-105,20,-106,23,-111,27,-114,32,-115,31,-110,24,-111,23,-117,32,-121,35,-124,41,-124,48,-128,51,-131,55,-137,59,-146,61,-151,59,-155,58,-163,55,-158,59,-165,60,-166,63,-161,64,999,
 1,-73,78,-62,81,-45,83,-24,82,-14,80,-19,76,-18,72,-22,70,-23,66,-37,65,-44,60,-49,61,-53,67,-51,70,-57,74,-59,76,999,
 1,-90,73,-83,73,-86,70,-78,71,-75,68,-71,67,-73,64,-65,63,-62,66,-67,68,-66,70,-78,74,-84,74,999,
 1,-90,81,-81,83,-63,81,-79,76,-88,76,999,
 1,-126,73,-121,75,-118,72,-113,73,-106,73,-102,70,-114,70,999,
 1,-119,77,-111,78,-102,77,-97,75,-110,75,999,
 1,-59,48,-56,52,-55,49,-53,48,-55,47,999,
 1,-85,22,-81,23,-74,20,-79,20,-81,22,999,
 1,-75,19,-70,20,-68,18,-73,18,999,
 2,-79,8,-76,9,-75,11,-72,12,-71,10,-68,12,-62,11,-61,9,-58,7,-53,5,-51,2,-51,0,-48,-1,-45,-1,-40,-3,-35,-5,-35,-9,-39,-14,-40,-20,-42,-23,-46,-24,-49,-28,-51,-31,-56,-35,-58,-35,-57,-38,-62,-39,-63,-42,-66,-44,-66,-47,-69,-50,-68,-53,-64,-55,-70,-55,-75,-51,-73,-48,-75,-46,-73,-41,-72,-35,-71,-30,-70,-24,-71,-18,-76,-14,-80,-7,-81,-5,-80,-2,-81,1,-78,3,999,
 3,-17,21,-13,26,-10,29,-9,32,-6,36,-2,35,6,37,11,37,10,34,15,32,19,31,21,33,26,32,31,31,33,31,35,28,37,23,40,17,44,12,51,12,49,7,44,2,41,-1,39,-5,40,-10,40,-15,35,-19,35,-23,33,-26,31,-30,27,-34,19,-35,16,-31,14,-24,12,-17,13,-13,12,-8,10,-4,9,3,6,4,4,6,-1,5,-5,5,-9,4,-13,9,-17,14,-16,18,999,
 3,49,-12,50,-16,47,-25,44,-25,43,-21,44,-17,999,
 4,-9,37,-9,43,-2,44,-1,46,-5,48,0,50,4,51,9,54,8,57,11,57,12,54,17,54,23,55,24,58,29,60,24,60,21,63,25,66,22,66,19,62,17,59,13,56,11,59,6,58,5,62,10,64,15,68,22,70,30,71,40,68,41,66,36,65,43,64,47,67,54,68,60,69,67,68,69,73,72,72,72,67,75,72,82,73,86,74,92,76,104,77,108,73,115,73,120,72,127,73,130,71,138,72,145,71,152,71,161,69,169,69,178,67,189,66,186,64,179,65,179,62,171,60,163,60,162,56,157,51,155,52,157,57,160,61,155,59,147,59,141,54,141,49,136,44,131,42,130,39,129,35,126,34,126,38,124,40,122,39,122,41,118,39,119,37,123,37,120,35,121,32,122,29,119,25,115,22,110,21,108,21,106,20,109,15,109,11,105,9,103,11,102,13,100,13,100,9,104,2,103,1,99,6,98,12,96,16,94,16,92,21,89,22,87,21,85,19,80,15,80,10,77,8,75,12,72,19,72,22,69,21,67,24,62,25,58,25,56,27,52,27,49,30,48,29,51,25,55,24,56,26,58,23,60,22,58,18,52,16,45,13,43,13,39,21,35,28,34,30,32,31,35,34,36,37,31,36,28,37,26,40,29,41,25,41,24,38,22,37,19,41,15,44,13,45,16,42,18,40,16,39,15,38,15,41,12,42,9,44,6,43,3,42,0,39,-4,36,999,
 4,-6,50,-5,52,-3,54,-6,57,-5,59,-2,58,-2,55,1,53,1,51,999,
 4,-10,52,-10,54,-7,55,-6,54,-6,52,999,
 4,-25,65,-19,67,-13,66,-15,64,-22,64,999,
 4,130,31,131,34,136,35,139,37,141,41,142,39,140,35,134,34,133,33,999,
 4,140,42,142,46,146,44,144,42,999,
 4,142,46,141,52,143,54,144,49,999,
 4,121,25,122,24,121,22,120,23,999,
 4,120,18,123,18,122,14,125,12,124,10,121,13,999,
 4,123,8,126,9,126,6,123,6,999,
 4,95,6,100,3,105,-2,105,-6,101,-4,97,1,999,
 4,105,-6,112,-7,115,-8,114,-9,107,-8,999,
 4,109,2,114,4,117,7,119,5,117,1,116,-4,111,-3,109,-1,999,
 4,120,1,125,1,121,-1,123,-4,120,-5,119,-2,999,
 4,80,10,82,8,81,6,80,7,999,
 5,113,-22,116,-20,121,-18,125,-14,129,-15,130,-12,136,-12,136,-15,140,-17,142,-10,145,-15,146,-19,150,-22,153,-27,152,-31,150,-36,146,-39,141,-38,138,-35,135,-35,133,-32,128,-31,123,-33,116,-35,114,-30,999,
 5,145,-41,149,-41,147,-44,145,-43,999,
 5,131,0,136,-1,138,-3,141,-2,146,-5,151,-10,146,-9,143,-7,138,-8,137,-5,132,-3,999,
 5,167,-46,168,-44,173,-40,174,-42,170,-46,999,
 5,173,-35,177,-37,178,-39,175,-42,175,-39,999,
 /* Lakes and inland seas cut out of the preceding paths. */
 6,27,42,29,45,32,46,36,45,39,46,41,43,39,41,35,42,32,41,999,
 6,47,45,48,47,52,47,52,44,51,42,53,40,54,37,49,37,50,40,47,43,999,
 6,-92,47,-88,49,-84,47,-81,46,-79,44,-83,42,-85,45,-87,42,-87,46,999,
 0};

static unsigned char atlasPixels[256][512][4];
static V earthDir(float lon,float lat){
    float a=(lon+25)*(PI/180),b=lat*(PI/180);
    return v(sn(a)*cs(b),sn(b),cs(a)*cs(b));
}
static V earthCenter(int bit){
    if(bit==1)return earthDir(-99,45);
    if(bit==2)return earthDir(-56,-14);
    if(bit==4)return earthDir(20,9);
    if(bit==8)return earthDir(77,47);
    return earthDir(134,-25);
}
/* A periodic noise field for relief, cloud banks and the ice edge. */
static float texHash(int x,int y){
    uint h=(uint)x*3432918353u+(uint)y*461845907u;
    h=(h^(h>>16))*2246822519u;
    return (h>>16)*(1.f/65536);
}
static float texNoise(float x,float y,int k){
    int m=(512>>k)-1;
    x/=1<<k;y/=1<<k;
    int i=(int)__builtin_floorf(x),j=(int)__builtin_floorf(y);
    float a=ease(x-i),b=ease(y-j);
    return (texHash(i&m,j)*(1-a)+texHash((i+1)&m,j)*a)*(1-b)
          +(texHash(i&m,j+1)*(1-a)+texHash((i+1)&m,j+1)*a)*b;
}
static V atlasMix(V a,V b,float f){return add(a,mul(sub(b,a),sat(f)));}
static uint color24(V c){return ((uint)c.x<<16)|((uint)c.y<<8)|(uint)c.z;}
static V seaTint(float y,float cloud){
    return atlasMix(atlasMix(v(9,136,226),v(14,54,167),ab(y)),v(245,251,255),cloud);
}
/* Scan-convert paths once at startup. RGB contains the finished surface.
   Alpha packs region (top three bits) and cloud coverage (low five). */
static unsigned char *earthMap(void){
    static unsigned char land[256][512];
    if(atlasPixels[0][0][0])return &atlasPixels[0][0][0];
    for(const short *path=atlasCoast;*path;){
        int id=*path++;
        const short *end=path;
        while(*end!=999)end+=2;
        for(int y=0;y<256;y++){
            float lat=(y+.5f)*(180.f/256)-90;
            int cuts[128],m=0;
            for(const short *a=end-2,*b=path;b<end;a=b,b+=2){
                if((a[1]>lat)==(b[1]>lat))continue;
                float lon=a[0]+(lat-a[1])*(b[0]-a[0])/(b[1]-a[1]);
                int i=m++,x=(int)((lon+180)*(512.f/360)+.5f);
                while(i && cuts[i-1]>x){cuts[i]=cuts[i-1];i--;}
                cuts[i]=x;
            }
            for(int i=0;i<m;i+=2)
                for(int x=cuts[i];x<cuts[i+1];x++)land[y][x&511]=(unsigned char)(id==6?0:id);
        }
        path=end+1;
    }
    for(int y=0;y<256;y++)for(int x=0;x<512;x++){
        float lat=(y+.5f)*(180.f/256)-90,lon=(x+.5f)*(360.f/512)-180;
        float a=texNoise(x,y,4),b=texNoise(x,y,2),d=texHash(x,y);
        float f=.52f*a+.30f*b+.18f*d;
        int i=(x+(int)((b-.5f)*2.7f+(d-.5f)*1.4f))&511;
        int j=(int)min(255,max(0,y+(int)((texNoise(x,y+112,2)-.5f)*2.9f)));
        int id=land[j][i];
        V c=seaTint(sn(lat*(PI/180)),0);
        if(id){
            float arid=sat(1.3f-ab(ab(lat)-23)*.089f);
            if(id==2||id==1)arid*=.26f;
            if(id==4)arid*=ease((104-lon+9*f)/26);
            if(id==5)arid=sat(1.24f-ab(lat+25)*.12f);
            float desert=arid+(f-.5f)*.93f;
            float grass=sat(.25f+f*1.22f-ab(lat)*.004f);
            c=atlasMix(v(14,93,68),v(121,195,82),grass);
            c=atlasMix(c,atlasMix(v(187,121,65),v(255,224,142),f),ease((desert-.23f)*1.4f));
            if(id==1 && lon<-25 && lon>-57 && lat>62)c=v(219,240,248);
            float frost=(lat+f*16-69)*.085f;
            if(id==4 && ab(lat-32)<4 && lon>73 && lon<95)frost=f*2-1;
            c=atlasMix(c,v(234,248,250),frost);
        }else if(lat<-65-f*13 || lat>78+f*9){
            /* Polar ice leaves with the adjoining hemisphere's Americas. */
            id=lat<0?2:1;
            c=atlasMix(v(168,219,234),v(245,251,255),f+.25f);
        }else if(j>0 && j<255){
            int shore=land[j][(i+1)&511];
            if(!shore)shore=land[j][(i-1)&511];
            if(!shore)shore=land[j+1][i];
            if(!shore)shore=land[j-1][i];
            if(shore){id=shore;c=atlasMix(c,v(53,224,217),.72f);}
        }
        float sx=x+22*a,sy=y*1.62f+22*texNoise(x+60,y,5)+6*b;
        /* Twist the cloud front over the North Atlantic. */
        float dx=x-194,dy=y-172,q=sat(1-(dx*dx+dy*dy)*.0015f);
        float twist=q*q*3.55f;
        sx+=(cs(twist)-1)*dx-sn(twist)*dy;
        sy+=(cs(twist)-1)*dy+sn(twist)*dx;
        float fog=.37f*texNoise(sx,sy,4)+.31f*texNoise(sx,sy,3)+.19f*texNoise(sx,sy,2)
                 +.08f*texNoise(sx,sy,1)+.05f*d;
        int cloud=(int)(ease((fog-.505f)*3.9f)*29+.5f);
        c=atlasMix(c,v(245,251,255),cloud/31.f);
        unsigned char *t=atlasPixels[y][x];
        t[0]=c.x;t[1]=c.y;t[2]=c.z;t[3]=id*32+cloud;
    }
    return &atlasPixels[0][0][0];
}
/* Bounded atan2 for selecting the same map texel in freestanding C. */
static float globeAngle(float y,float x){
    float a=ab(x),b=ab(y),q=min(a,b)/(max(a,b)+.0000001f),s=q*q;
    float t=q*(.999866f+s*(-.3302995f+s*(.180141f+s*(-.085133f+.0208351f*s))));
    if(b>a)t=PI*.5f-t;
    if(x<0)t=PI-t;
    return y<0?-t:t;
}
static unsigned char *earthPixel(V n){
    int i=(int)__builtin_floorf(512*(155.f/360+globeAngle(n.x,n.z)/TAU));
    int j=(int)(256*(.5f+globeAngle(n.y,__builtin_sqrtf(n.x*n.x+n.z*n.z))/PI));
    return atlasPixels[j<0?0:j>255?255:j][i&511];
}
static int earthId(V n){
    int i=earthPixel(n)[3]>>5;
    return i?1<<(i-1):0;
}
static uint oceanColor(V n){
    return color24(seaTint(n.y,0));
}

/* One set of formulae for both the smooth GPU spheres and CPU fragments.
   All noise is evaluated in sphere space, so there is no longitude seam. */
#define ORB_PAINT \
    float x=n.x,y=n.y,z=n.z; \
    float a=sin(7.*x-5.*y+9.*z)+.66*sin(19.*x+10.*y+2.*z); \
    float b=sin(23.*y+11.*z+3.*a)*sin(17.*x+14.*y-8.*z); \
    float d=sin(70.*x+27.*y+90.*z+4.*b)*sin(92.*y+51.*z+4.*a); \
    float f=.51+.20*a+.23*b+.12*d; \
    if(kind<2.5){ \
        float m=pit(n,-.49,.36,.79,.24)+pit(n,.40,.16,.90,.18)+pit(n,.18,-.51,.84,.12) \
               +pit(n,-.20,-.17,.96,.09)+pit(n,.51,.60,.61,.12)+pit(n,.3,.3,-.90,.24); \
        return dye(rgb(79.,85.,113.),rgb(248.,243.,224.),.22+f*.81+m); \
    } \
    if(kind<3.5){ \
        float valley=clip(1.-abs(y+.17+.05*a+.04*b)*18.); \
        vec3 rust=dye(rgb(140.,43.,31.),rgb(255.,162.,91.),f-.33*valley); \
        return dye(rust,rgb(255.,233.,211.),(abs(y)-.90)*13.+.17*b); \
    } \
    if(kind<4.5){ \
        float r=(x-.28)*(x-.28)*17.+(y+.30)*(y+.30)*76.+(z-.91)*(z-.91)*6.; \
        float l=y+.015*a+.011*b+.006*d-.075*clip(1.8-r); \
        float stripe=.6+.29*sin(31.*l+2.*sin(l*10.))+.16*sin(68.*l)+.13*sin(136.*l)+.1*b; \
        vec3 band=dye(rgb(165.,83.,55.),rgb(255.,239.,198.),stripe); \
        band=dye(band,rgb(255.,225.,167.),1.35-abs(r-1.1)*2.); \
        return dye(band,dye(rgb(181.,62.,30.),rgb(252.,161.,93.),.4+.21*sin(15.*r+b)+.08*d),1.65-1.6*r+.13*b); \
    } \
    if(kind<5.5){ \
        float flare=.54+.23*b+.20*d+.18*sin(35.*z+32.*x+2.*a+5.*b); \
        return dye(rgb(255.,85.,5.),rgb(255.,247.,142.),flare); \
    } \
    if(kind<6.5){ \
        float rock=.47+.10*a+.15*b+.18*d+.07*sin(141.*x+130.*z+4.*d); \
        float m=pit(n,-.28,-.07,.96,.17)+pit(n,.26,.46,.85,.12)+pit(n,.49,-.1,.86,.17) \
              +pit(n,.07,-.54,.84,.088)+pit(n,-.64,.38,.67,.094)+pit(n,-.39,.4,-.83,.19); \
        return dye(rgb(82.,67.,65.),rgb(210.,190.,162.),rock+m); \
    } \
    if(kind<7.5){ \
        float swirl=5.*x+3.*z-13.*y*y+.8*a+.28*b; \
        float veil=.49+.24*sin(swirl)+.18*sin(2.7*swirl+.6*b)+.12*sin(5.2*swirl+d)+.11*f; \
        return dye(rgb(202.,111.,34.),rgb(255.,243.,193.),veil); \
    } \
    if(kind<8.5){ \
        float h=y+.003*b+.002*d; \
        float belt=.53+.18*sin(h*18.)+.07*sin(h*58.)+.046*sin(h*176.)+.20*clip(1.-abs(y)*5.); \
        vec3 sand=dye(rgb(151.,102.,65.),rgb(254.,237.,185.),belt); \
        return dye(sand,rgb(126.,143.,142.),clip((abs(y)-.51)*1.68)); \
    } \
    if(kind<9.5){ \
        float polar=.976*x+.218*y; \
        float haze=.50+.10*polar+.06*sin(17.*polar)+.046*f+.36*clip((polar-.47)*3.); \
        return dye(rgb(38.,152.,186.),rgb(205.,255.,245.),haze); \
    } \
    float storm=(x+.30)*(x+.30)*23.+(y+.25)*(y+.25)*111.+(z-.92)*(z-.92)*7.; \
    float h=y+.036*clip(1.8-storm)+.008*b; \
    float wind=.51+.18*sin(h*14.)+.1*sin(h*29.)+.04*sin(h*83.)+.07*f; \
    vec3 deep=dye(rgb(15.,34.,145.),rgb(60.,158.,254.),wind); \
    deep=dye(deep,rgb(15.,45.,127.),1.6-1.7*storm); \
    return dye(deep,rgb(203.,226.,255.),clip((sin(36.*h)+.12*d-.87)*6.)*clip(.65*b+.4*a+.18));
#define ORB_PIT \
    float t=((n.x-x)*(n.x-x)+(n.y-y)*(n.y-y)+(n.z-z)*(n.z-z))/(s*s); \
    return .28*clip(1.-abs(t-1.)*3.)-.37*clip(1.5-2.*t);
#define ORB_TEXT_(...) #__VA_ARGS__
#define ORB_TEXT(...) ORB_TEXT_(__VA_ARGS__)
static const char planet_glsl[]=
"uniform sampler2D land;uniform vec4 peel[5];"
"float clip(float x){return clamp(x,0.,1.);}"
"vec3 rgb(float r,float g,float b){return vec3(r,g,b)/255.;}"
"vec3 dye(vec3 a,vec3 b,float t){return mix(a,b,clip(t));}"
"float pit(vec3 n,float x,float y,float z,float s){" ORB_TEXT(ORB_PIT) "}"
/* Peel distances are chord lengths on the unit sphere, in atlas space.
   WebGL 1 supports constant indices for fragment shader uniform arrays. */
"float sweep(vec4 p,vec3 n){"
" if(p.w<=0.)return 0.;"
" if(p.w>=2.02)return 1.;"
" return smoothstep(-.014,.014,p.w-length(n-p.xyz));"
"}"
"vec3 terrain(vec2 cell,vec3 sea,vec4 masks,float fifth,float mist){"
" vec4 tex=texture2D(land,(cell+.5)/vec2(512.,256.));"
" float code=floor(tex.a*255.+.5),id=floor(code/32.);"
" float w=id<.5?1.:id<1.5?masks.x:id<2.5?masks.y:id<3.5?masks.z:id<4.5?masks.w:fifth;"
" vec3 water=mix(sea,rgb(245.,251.,255.),mod(code,32.)*mist);"
" return mix(tex.rgb,water,w);"
"}"
"vec3 planet(vec3 n,float kind){"
" if(kind<1.5){"
"  float last=min(min(peel[0].w,peel[1].w),min(peel[2].w,min(peel[3].w,peel[4].w)));"
"  vec3 sea=mix(rgb(9.,136.,226.),rgb(14.,54.,167.),abs(n.y));"
"  if(last>=2.02)return sea;"
"  vec2 st=vec2(.430555556+atan(n.x,n.z+.0000001)/6.28318531,.5+atan(n.y,length(n.xz))/3.14159265);"
"  if(max(max(peel[0].w,peel[1].w),max(peel[2].w,max(peel[3].w,peel[4].w)))<=0.)return texture2D(land,st).rgb;"
"  vec4 m=vec4(sweep(peel[0],n),sweep(peel[1],n),sweep(peel[2],n),sweep(peel[3],n));"
"  float f=sweep(peel[4],n),h=(1.-smoothstep(.12,1.62,last))/31.;"
/* Mask each contributing texel before interpolation. A sea neighbour
   cannot inherit a line of colour from an already removed coastline. */
"  vec2 pos=st*vec2(512.,256.)-.5,base=floor(pos),w=fract(pos);"
"  vec3 a=mix(terrain(base,sea,m,f,h),terrain(base+vec2(1,0),sea,m,f,h),w.x);"
"  vec3 b=mix(terrain(base+vec2(0,1),sea,m,f,h),terrain(base+1.,sea,m,f,h),w.x);"
"  return mix(a,b,w.y);"
" }"
ORB_TEXT(ORB_PAINT)
"}";
#undef ORB_TEXT
#undef ORB_TEXT_
#define vec3 V
#define clip sat
#define abs ab
#define dye atlasMix
#define rgb v
#define sin sn
static float pit(V n,float x,float y,float z,float s){ORB_PIT}
static V orbPaint(V n,int kind){ORB_PAINT}
static uint planetColor(V n,int kind){
    if(kind!=1)return color24(orbPaint(n,kind));
    unsigned char *t=earthPixel(n);
    return ((uint)t[0]<<16)|((uint)t[1]<<8)|t[2];
}
#undef sin
#undef rgb
#undef dye
#undef abs
#undef clip
#undef vec3
#undef ORB_PAINT
#undef ORB_PIT
