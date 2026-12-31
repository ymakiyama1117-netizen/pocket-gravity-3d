/* The same field colours a star's photosphere and its ejected material.
   No additional textures. The inputs to DEEP_SURFACE are x, y, z on a
   unit sphere. deepmesh.h evaluates this expression in C as well. */
#define DEEP_SURFACE \
    float a=sin(6.*x+3.*z+sin(8.*y))+sin(8.*y-5.*z+sin(6.*x)); \
    float w=sin(13.*z-9.*x+2.*a)+sin(17.*y+10.*z-a); \
    float b=sin(31.*x+17.*y+a+1.4*w)*sin(28.*z-19.*y+2.*a); \
    float d=sin(68.*x+50.*z+2.*b+w)*sin(73.*y+43.*x-w); \
    float f=.52+.16*a+.11*w+.17*b+.115*d+.058*sin(156.*z-128.*x+4.*d);
#define DEEP_TEXT_INNER(...) #__VA_ARGS__
#define DEEP_TEXT(...) DEEP_TEXT_INNER(__VA_ARGS__)
/* Shared between GLSL and the shattering pass. The palette is an artist's
   interpretation, not a measurement of an exoplanet's surface colour. */
#define EXO_PAINT \
    float seed=c.y*23.+c.x*14.+c.z*12.; \
    float roll=.85*sin(seed),turn=seed*.71,mode=sin(seed*1.19); \
    float sr=sin(roll),cr=sin(roll+1.570796),su=sin(turn),cu=sin(turn+1.570796); \
    float u=n.x*cr-n.y*sr,y=n.x*sr+n.y*cr; \
    float x=u*cu-n.z*su,z=u*su+n.z*cu; \
    float a=sin(6.*x+4.*z+sin(5.*y)+seed)+sin(8.*y-5.*x+3.*z); \
    float b=sin(12.*y-9.*x+3.*a)*sin(17.*z+9.*y+1.7*a); \
    float d=sin(41.*y+31.*z-2.*a+4.*b)*sin(36.*x-26.*y+5.*a); \
    float f=.5+.19*a+.18*b+.096*d; \
    vec3 milk=rgb(249.,249.,244.); \
    if(kind==5.){ \
        vec3 local=n;local.x=x;local.y=y;local.z=z; \
        float chips=pit(local,-.31,.45,.83,.16+.073*mode)+pit(local,.55,.1,.82,.14-.064*mode); \
        chips+=pit(local,-.72,.38,-.58,.22)+pit(local,.18,-.42,.89,.14)*clip(mode*3.); \
        chips*=clip(1.3+2.*mode); \
        float grit=.084*sin(133.*z+104.*x+6.*d); \
        float rift=clip(1.-abs(x-.18*a+.04*d)*18.)*clip(-mode); \
        vec3 rock=dye(rgb(48.,32.,48.),c,f+.17+grit+chips-.37*rift); \
        return dye(rock,rgb(255.,234.,193.),(f+chips-.62)*1.86+grit-.3*rift); \
    } \
    if(kind==6.){ \
        if(c.x>c.z){ \
            float rift=clip(1.-abs(a+.32*b+.14*d)*4.1); \
            vec3 basalt=dye(rgb(47.,32.,57.),c,.25+.43*b+.35*f+.12*d); \
            vec3 hot=dye(c,rgb(255.,232.,101.),.39+.46*d+.28*b); \
            return dye(basalt,hot,.93*rift+clip((f-.69)*3.5)); \
        } \
        vec3 water=dye(rgb(16.,38.,103.),c,.41+.75*f); \
        vec3 land=dye(rgb(51.,109.,77.),rgb(236.,190.,119.),.44+.36*b+.19*d+.34*mode); \
        float coast=clip(25.*(f-.57-.23*mode)); \
        float clouds=sin(11.*y+3.*x+a-2.*z+.47*b)+.39*b+.21*d; \
        vec3 globe=dye(water,land,coast); \
        return dye(globe,milk,.81*clip((clouds-.71+.31*mode)*2.4)+clip((abs(y)-.85+.17*mode)*9.+b)); \
    } \
    float dy=y+.39*sin(.89*seed); \
    float eye=(18.*x*x+84.*dy*dy+7.*(z-.95)*(z-.95))*(1.17+.52*mode)+clip(-mode*3.)*2.; \
    float l=y+.012*a+.008*b+.004*d+.066*clip(1.75-eye); \
    float wind=l*(1.+mode*.33); \
    if(kind==7.){ \
        float band=.72+.16*sin(16.*wind+seed)+.082*sin(49.*wind)+.09*b+.07*d; \
        vec3 cloud=dye(rgb(21.,33.,111.),c,band+.26*y-.52*clip(1.62-eye*2.)); \
        float ice=clip((abs(l)-.71+.2*mode)*2.8); \
        return dye(cloud,milk,.58*ice+clip((sin(31.*wind)+.17*b-.84)*4.)*clip(.46+.45*a)); \
    } \
    float belt=.41+.31*sin(17.*wind+.8*sin(9.*l)+seed)+.18*sin(39.*wind+seed)+.092*sin(82.*wind)+.084*b; \
    vec3 band=dye(dye(rgb(71.,31.,52.),c,.55),dye(c,milk,.72),belt); \
    band=dye(band,milk,.7*clip(1.-2.8*abs(eye-.93))); \
    return dye(band,dye(c,rgb(159.,43.,31.),.54+.27*sin(13.*eye+a)),1.63-2.*eye);
/* 20/33 are photospheres, 34-37 are solid planets. 21-22 are the corona
   and prominences. 23-27 are knots and filaments.
   28-32 are the faint emission of the gas filling the space between
   filaments, integrated once per body rather than for every particle. */
#define DEEP_HAZE \
"   }else if(mat>=28.){" \
"     vec2 p=q; if(rr>1.16)discard;" \
"     float a=sin(dot(p,vec2(7.,-6.)))+sin(dot(p,vec2(3.,11.)));" \
"     float b=sin(14.*p.x+1.8*a)*sin(17.*p.y+2.6*a);" \
"     float w=sin(33.*p.y+9.*p.x+3.*b)*sin(37.*p.x+a-b);" \
"     float d=sin(69.*p.x+47.*p.y+5.*w+3.*a);" \
"     float dust=clamp(.62+.143*a+.21*b+.115*w+.055*d,.1,1.);" \
"     float swell=.024*a+.036*b+.019*w+.006*d;" \
"     float r=length(p*vec2(1.,1.22))+swell;" \
"     if(mat==28.){" \
"       c=mix(vec3(.08,.59,.91),vec3(.05,.84,.72),smoothstep(.13,.53,r));" \
"       c=mix(c,vec3(1.,.28,.046),smoothstep(.49,.7,r));" \
"       alpha=(.25+.25*dust)*(1.-smoothstep(.72,.92,r))*(.58+.42*smoothstep(.09,.61,r));" \
"     }else if(mat==29.){" \
"       r=length(p*vec2(1.,1.37))+swell+.03*sin(8.*p.x-5.*p.y);" \
"       c=mix(vec3(.05,.18,.65),vec3(.02,.83,.94),smoothstep(.18,.61,r));" \
"       c=mix(c,vec3(1.,.24,.047),smoothstep(.6,.82,r));" \
"       alpha=(.23+.31*dust)*(1.-smoothstep(.75,.99,r))*(.42+.58*smoothstep(.25,.59,r));" \
"     }else if(mat==30.){" \
"       r=length(p*vec2(1.,1.39))+swell*2.;" \
"       c=mix(vec3(.13,.44,.87),vec3(.59,.19,.39),smoothstep(.17,.75,r));" \
"       alpha=(.16+.49*dust)*(1.-smoothstep(.39,1.02,r));" \
"     }else if(mat==31.){" \
"       float lane=p.y-.052-.124*sin(4.*p.x+.6)+swell;" \
"       c=mix(vec3(.91,.075,.26),vec3(.23,.36,.98),smoothstep(-.2,.54,p.x+.17*a));" \
"       c=mix(c,vec3(.95,.45,.09),.55*smoothstep(.62,1.,dust));" \
"       r=length(vec2(p.x,lane*1.43))+swell;" \
"       alpha=(.14+.56*dust)*smoothstep(.01,.18,abs(lane))*(1.-smoothstep(.61,1.03,r));" \
"     }else{" \
"       r=length(p)+swell*2.;" \
"       c=mix(vec3(.16,.19,.85),vec3(.94,.14,.43),dust);" \
"       alpha=(.17+.52*dust)*(1.-smoothstep(.38,1.05,r));" \
"     }" \
"     alpha*=1.-smoothstep(.89,1.,max(abs(q.x),abs(q.y)));"
#define DEEP_MATERIAL \
" if(mat>=20.){" \
"   vec2 q=2.*uv-1.;float rr=dot(q,q);" \
"   if(mat>=34.){" \
"     c=exoplanet(n,c,mat-29.);" \
"     vec3 sun=normalize(vec3(-.79,.51*tilt.y+.42*tilt.x,-.51*tilt.x+.42*tilt.y));" \
"     float noon=dot(n,sun),day=smoothstep(-.13,.23,noon);" \
"     float rim=1.-clamp(dot(n,view),0.,1.);rim*=rim;" \
"     vec3 air=mix(vec3(.53,.81,1.),vec3(1.,.69,.39),step(.51,tint.r));" \
"     c*=vec3(.078,.096,.17)+day*(.27+.81*sqrt(max(noon,0.)));" \
"     c+=air*rim*(.24+.51*day)+vec3(.026,.04,.078)*(1.-day);" \
"     c+=pow(max(0.,dot(n,normalize(sun+view))),39.)*(mat==35.?.32:.074);" \
"   }else if(mat==33.){" \
"     float facing=max(0.,dot(n,view));" \
"     n*=.56+c.b+.1*sin(c.r*20.);" \
"     float a=sin(dot(n,vec3(4.,7.,-5.))+c.r*7.)+sin(dot(n,vec3(-6.,3.,8.))+c.b*6.);" \
"     float b=sin(13.*n.x+9.*n.y+a)*sin(15.*n.z-9.*n.y-1.7*a);" \
"     float f=.52+.14*a+.19*b+.12*sin(30.*n.y+19.*n.x+3.*b)*sin(34.*n.x-21.*n.z+a);" \
"     c=mix(c*c*.57,c*1.05,smoothstep(.04,.74,f));" \
"     c=mix(c,vec3(1.),.38*smoothstep(.65,1.06,f)+.13*facing*facing);" \
"     c+=.18*(1.-facing)*(1.-facing);" \
"   }else if(mat==20.){" \
"     float cells=.59+.83*c.b;" \
"     float x=n.x*cells+c.b*.82,y=n.y*cells+c.g*.76,z=n.z*cells+c.r*.89;" DEEP_TEXT(DEEP_SURFACE) \
"     float rim=1.-clamp(dot(n,view),0.,1.);" \
"     c=mix(c*vec3(.48,.27,.33),c*1.1,smoothstep(-.1,.58,f));" \
"     c=mix(c,vec3(1.),.78*smoothstep(.55,1.18,f)+.28*rim*rim);" \
"     c+=.095*rim*rim+.035*d;" \
"   }else if(mat==21.){" \
"     float r=sqrt(rr); if(r>=1.)discard;" \
"     float a=atan(q.y,q.x+.0001)+17.*c.g;" \
"     float k=sin((8.+floor(25.*c.b))*a+1.7*sin(7.*a+t*.42))+.53*sin(57.*a-3.*r+t*.39)+.22*sin(128.*a+t);" \
"     float flare=pow(.5+.5*sin((3.+floor(4.*c.r))*a+t*.64+1.35*sin(a*3.)),6.);" \
"     float g=max(0.,(r-.637)*2.76);" \
"     alpha=(.55+.14*k+.15*flare)*exp(-(4.9+c.b-3.*flare)*g)*(1.-g)+.057*(1.-g);" \
"     c+=.36*exp(-14.*g);" \
"   }else if(mat==22.||mat==25.){" \
"     float d=abs(q.y),m=1.-d*d;" \
"     float spine=exp(-27.*d*d);" \
"     alpha=(mat==22.?.72:.095)*(.31*m*m+spine)*(1.-smoothstep(.73,1.,abs(q.x)));" \
"     c+=vec3(.14,.12,.07)*spine;" \
DEEP_HAZE \
"   }else if(mat==27.){" \
"     float r=sqrt(rr); if(r>1.)discard;" \
"     float a=atan(q.y,q.x+.0001);" \
"     float d=abs(r-.87+.003*sin(a*43.));" \
"     float p=.5+.24*sin(13.*a+4.*r)+.22*sin(63.*a+r*47.);" \
"     c=mix(c,vec3(1.,.56,.29),p);" \
"     alpha=.041*(1.-smoothstep(.86,.91,r))+.14*exp(-d*31.)+.29*exp(-d*182.);" \
"   }else{" \
"     if(rr>=1.)discard;" \
"     float h=1.-rr;" \
"     if(mat==23.){alpha=.061*h*h*h;c*=.54+.46*c;}" \
"     else{" \
"       float pin=exp(-41.*rr);" \
"       float spike=max(0.,1.-min(abs(q.x),abs(q.y))*23.);" \
"       c+=pin*(mat==24.?.105:.31);" \
"       alpha=mat==24.?(.095*h*h*h+.67*exp(-12.*rr)):(.055*h*h+.19*exp(-10.*rr)+pin+.37*h*h*spike);" \
"     }" \
"   }" \
"   if(alpha<.002)discard;" \
" }else "
