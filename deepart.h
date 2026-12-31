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
/* 20-22 use ordinary alpha compositing. 23-27 are knots and filaments.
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
"   if(mat==33.){" \
"     float facing=max(0.,dot(n,view));" \
"     float a=sin(dot(n,vec3(4.,7.,-5.))+c.r*7.)+sin(dot(n,vec3(-6.,3.,8.))+c.b*6.);" \
"     float b=sin(13.*n.x+9.*n.y+a)*sin(15.*n.z-9.*n.y-1.7*a);" \
"     float f=.52+.14*a+.19*b+.12*sin(30.*n.y+19.*n.x+3.*b)*sin(34.*n.x-21.*n.z+a);" \
"     c=mix(c*c*.57,c*1.05,smoothstep(.04,.74,f));" \
"     c=mix(c,vec3(1.),.38*smoothstep(.65,1.06,f)+.13*facing*facing);" \
"     c+=.18*(1.-facing)*(1.-facing);" \
"   }else if(mat==20.){" \
"     float x=n.x+c.b*.82,y=n.y+c.g*.76,z=n.z+c.r*.89;" DEEP_TEXT(DEEP_SURFACE) \
"     float rim=1.-clamp(dot(n,view),0.,1.);" \
"     c=mix(c*vec3(.48,.27,.33),c*1.1,smoothstep(-.1,.58,f));" \
"     c=mix(c,vec3(1.),.78*smoothstep(.55,1.18,f)+.28*rim*rim);" \
"     c+=.095*rim*rim+.035*d;" \
"   }else if(mat==21.){" \
"     float r=sqrt(rr); if(r>=1.)discard;" \
"     float a=atan(q.y,q.x+.0001);" \
"     float k=sin(22.*a+1.7*sin(7.*a+t*.42))+.53*sin(57.*a-3.*r+t*.39)+.22*sin(128.*a+t);" \
"     float g=max(0.,(r-.637)*2.76);" \
"     alpha=(.61+.115*k)*exp(-4.7*g)*(1.-g)+.065*(1.-g);" \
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
