/* Residential street through to the business district. Metres.
   The helpers keep all heights relative to the street. Each item owns
   its trim as well as its shell, so no windows or lamps float after a hit. */
#ifndef POCKET_GRAVITY_CITY_H
#define POCKET_GRAVITY_CITY_H

static float streetOriginY;
static void streetItem(const char *name,float x,float y,float z,
                       float gateAt,float growth,int pieces){
    streetOriginY=y;
    item(name,x,y,z,gateAt,growth,pieces);
}
static void streetBox(float x,float y,float z,float w,float h,float d,uint c){
    box(x,y-streetOriginY,z,w,h,d,c);
}
static void streetSoft(float x,float y,float z,float w,float h,float d,float r,uint c){
    roundbox(x,y-streetOriginY,z,w,h,d,r,c);
}
static void streetRound(float x,float y,float z,float w,float h,float d,uint c){
    ball(x,y-streetOriginY,z,w,h,d,c);
}
static void streetPole(float x,float y,float z,float a,float b,float d,
                       float r,float end,uint c){
    rod(x,y-streetOriginY,z,a,b-streetOriginY,d,r,end,c);
}
static void streetGable(float x,float y,float z,float w,float h,float d,uint c){
    roof(x,y-streetOriginY,z,w,h,d,c);
}

/* The road runs east-west. The two central spans, including the paint,
   are independent targets, with a darker gravel bed underneath. */
static void streetSpan(float z){
    streetItem("道路",0,-.10f,z,4,6.2f,1250);
    streetBox(0,-.11f,0,19.4f,.22f,6.6f,0x657485);
    for(int i=-2;i<=2;i++)streetBox(3.1f*i,.014f,0,1.48f,.026f,.105f,0xffde8b);
    for(int j=-1;j<=1;j+=2){
        streetBox(0,.015f,j*2.91f,19.4f,.027f,.105f,0xf8f5e9);
        streetBox(j*6.92f,.015f,-j*1.47f,.23f,.026f,2.8f,0xf8f5e9);
        for(int i=-3;i<=3;i++)
            streetBox(j*8.48f,.015f,i*.79f,1.67f,.026f,.43f,0xf8f5e9);
    }
}
/* The avenues form a loop. At the end of the zoom-out the shoreline
   previews the next scale, without adding distant, unreachable targets. */
static void streetShore(void){
    streetBox(0,-1.62f,0,5600,.51f,5600,0x53acc8);
    streetRound(0,-1.65f,-10,247,2.365f,219,0xe3cb8e);
    streetRound(0,-1.62f,-10,232,2.64f,203,0x86b96b);
    streetBox(0,-.544f,-10,137,.535f,137,0x86b96b);
    for(int s=-1;s<=1;s+=2){
        streetBox(65*s,-.115f,-10,4.3f,.22f,131,0x74818a);
        streetBox(0,-.129f,-10+64*s,134,.231f,4.3f,0x74818a);
        streetBox(32*s,-.106f,25,61,.151f,2.67f,0x89938e);
        streetBox(0,-.106f,25,4,.151f,2.67f,0x89938e);
        /* Patchwork gardens and farmland beyond the cross street. */
        for(int j=0;j<4;j++)for(int k=0;k<3;k++){
            float x=s*(23.55f+j*11.072f),z=12.65f+k*14.347f;
            if(j==0&&k==1)continue;
            streetBox(x,.104f,z,10.28f,.069f,10.813f,
                      (k+j)%3==0?0xe1c36d:(k+j)%3==1?0x92b754:0x6ea055);
            for(int l=-1;l<=1;l++)
                streetBox(x+2.984f*l,.153f,z,.187f,.033f,10.32f,0xbbcb79);
        }
        for(int j=0;j<7;j++){
            float a=j*1.924f+s;
            float x=82*s+4*sn(a),z=-62+j*17;
            streetRound(x,-.83f,z,27+4*sn(a),11+5*cs(a),29, j%2?0x6ba55c:0x458f5b);
            streetRound(x+11*s,-1,z+8,31,19+12*sn(a),34,j%2?0x569d60:0x437c56);
            streetRound(x-5*s,1,z-5,9,11+5*cs(a),12,0x609b4e);
        }
        for(int j=0;j<4;j++){
            float x=s*(11+j*18);
            streetRound(x,-1.58f,-88,45,11+5*sn(j),23,0x5d965c);
            streetRound(x+4,-2.1f,69,33,10+5*cs(j),19,0x67a359);
            streetRound(x*2,-1.73f,-184+sn(j)*15,73,2.396f,55,0xf2d293);
            streetRound(x*2,-2,-184+sn(j)*15,68,7+3*cs(j),46,0x68a867);
            streetRound(x*2+8,-1.83f,-183+sn(j)*15,35,15+9*sn(j),28,0x56915c);
        }
    }
    /* A pair of painted playing courts on the park side. */
    for(int j=0;j<2;j++){
        float z=16+j*18;
        streetBox(0,.107f,z,15,.066f,14,0x68aba1);
        streetBox(0,.141f,z,10,.036f,12.1f,0x5d8fa8);
        for(int s=-1;s<=1;s+=2){
            streetBox(5*s,.17f,z,.11f,.027f,12.07f,0xf8f2df);
            streetBox(0,.171f,z+6*s,10.1f,.029f,.107f,0xf8f2df);
            streetBox(0,.172f,z+3.65f*s,10.1f,.031f,.11f,0xf8f2df);
        }
        streetBox(0,.17f,z,.11f,.028f,7.32f,0xf8f2df);
        streetBox(0,.17f,z,11.41f,.028f,.201f,0xf8f2df);
    }
}
static void streetGrid(void){
    streetItem("街路",0,0,0,0,0,0);
    streetShore();
    streetBox(0,-.235f,-8,19.4f,.027f,26,0x9d8c7b);
    for(int s=-1;s<=1;s+=2){
        /* Wide avenues, their traffic islands and sidewalks. */
        streetBox(s*13,-.113f,-10,6.6f,.22f,128,0x657485);
        for(int j=-12;j<=9;j++){
            float z=j*5+1.4f;
            if(j!=0&&j!=-4)streetBox(s*13,.012f,z,.115f,.024f,2.15f,0xffe6a4);
        }
        for(int t=0;t<2;t++){
            float z=1.4f-20*t;
            streetBox(s*40.15f,-.11f,z,47.7f,.22f,6.6f,0x657485);
            for(int j=0;j<8;j++)streetBox(s*(19+6*j),.013f,z,2.8f,.025f,.11f,0xffde8b);
            for(int j=-1;j<=1;j+=2){
                streetBox(s*40.15f,.012f,z+2.91f*j,47.7f,.024f,.13f,0xf7f3e8);
                streetBox(s*40.15f,-.073f,z+4.2f*j,47.7f,.366f,1.8f,0xdad9cf);
            }
        }
        for(int j=0;j<3;j++){
            float z=j==0?-44.95f:j==1?-8.6f:24.7f;
            float d=j==0?46.1f:j==1?13.4f:40;
            streetBox(s*17.22f,-.069f,z,1.84f,.36f,d,0xd8d9d2);
        }
        /* Curb and tactile paving parallel to the main street. */
        streetBox(0,-.072f,1.4f+s*4.33f,19.4f,.36f,2.06f,0xe2ded4);
        streetBox(0,.115f,1.4f+s*3.43f,19.4f,.06f,.21f,0xf6f2de);
        streetBox(0,.123f,1.4f+s*3.9f,16.9f,.024f,.27f,0xefbc57);
        for(int j=-5;j<=5;j++)
            streetBox(j*1.72f,.119f,1.4f+s*4.69f,.026f,.021f,1.28f,0xb2b5af);
    }
    /* Front gardens set back from the pavement, then a plaza behind. */
    streetBox(0,-.085f,-9.63f,19.4f,.345f,11.34f,0x88be70);
    streetBox(0,-.065f,-14.42f,19.4f,.355f,1.76f,0xd8d8cf);
    streetBox(0,-.085f,24.9f,19.4f,.34f,36.28f,0xa3bf76);
    streetBox(0,-.078f,-44.95f,19.4f,.35f,46.1f,0xded9c9);
    for(int s=-1;s<=1;s+=2){
        streetBox(9.04f*s,-.068f,-8.6f,1.32f,.36f,13.38f,0xd8d9d2);
        streetBox(9.04f*s,-.068f,24.7f,1.32f,.36f,40,0xd8d9d2);
        streetBox(40.2f*s,-.08f,-8.6f,44.2f,.34f,9.82f,0x8dbd74);
        streetBox(40.2f*s,-.08f,25.5f,44.2f,.34f,38,0x94bc70);
        streetBox(40.2f*s,-.08f,-45.8f,44.2f,.34f,44.2f,0xc6cfba);
    }
    streetSpan(1.4f);
    streetSpan(-18.6f);
}

/* Smooth shells, rolled belt line, inset glass, separate tires and hubs.
   The front of each compact faces dir along the X axis. */
static void streetCar(float x,float z,int dir,uint paint,int taxi){
    streetItem(taxi?"タクシー":"車",x,.76f,z,1.1f,3,880);
    uint trim=0x25354a,glass=0x365875;
    streetSoft(0,.39f,0,3.96f,.33f,1.76f,.145f,trim);
    streetSoft(0,.676f,0,4.10f,.79f,1.82f,.305f,paint);
    streetSoft(-.19f*dir,1.087f,0,2.75f,.845f,1.626f,.364f,glass);
    streetSoft(-.226f*dir,1.456f,0,2.08f,.183f,1.49f,.087f,paint);
    streetSoft(.005f,.918f,0,3.7f,.109f,1.79f,.045f,paint);
    streetSoft(1.392f*dir,.956f,0,1.08f,.196f,1.58f,.095f,paint);
    for(int s=-1;s<=1;s+=2){
        for(int i=-1;i<=1;i+=2){
            float a=1.30f*i;
            streetPole(a,.364f,.723f*s,a,.364f,.954f*s,.36f,.36f,0x242b38);
            streetPole(a,.364f,.95f*s,a,.364f,.975f*s,.224f,.207f,0xd2dae3);
            streetPole(a,.364f,.974f*s,a,.364f,.991f*s,.085f,.085f,0x56677b);
        }
        streetBox(-.244f*dir,1.206f,.808f*s,.097f,.437f,.025f,trim);
        streetPole(.95f*dir,.999f,.784f*s,.66f*dir,1.414f,.643f*s,.043f,.046f,paint);
        streetPole(-1.462f*dir,1,.708f*s,-1.14f*dir,1.426f,.599f*s,.07f,.07f,paint);
        streetSoft(.842f*dir,1.075f,.938f*s,.269f,.145f,.252f,.067f,paint);
        streetSoft(-.72f*dir,.851f,.905f*s,.23f,.05f,.033f,.015f,0xe2e8e2);
        streetSoft(.19f*dir,.851f,.905f*s,.23f,.05f,.033f,.015f,0xe2e8e2);
        streetSoft(1.997f*dir,.791f,.566f*s,.132f,.226f,.482f,.065f,0xfff5c8);
        streetSoft(-1.982f*dir,.781f,.535f*s,.155f,.293f,.406f,.072f,0xb52e40);
        streetBox(-2.053f*dir,.835f,.531f*s,.02f,.075f,.246f,0xffad59);
    }
    streetSoft(2.021f*dir,.569f,0,.114f,.263f,1.123f,.05f,trim);
    streetBox(2.084f*dir,.564f,0,.025f,.177f,.435f,0xfff9da);
    streetBox(-2.057f*dir,.602f,0,.026f,.188f,.455f,0xfff9da);
    if(taxi){
        streetSoft(0,1.631f,0,.493f,.20f,.332f,.069f,0xffecb3);
        for(int i=-1;i<=1;i+=2)streetBox(0,.711f,i*.914f,2.05f,.135f,.026f,0x197e83);
    }
}
static void streetTree(float x,float z,float h,int variety){
    streetItem("街路樹",x,h*.5f,z,2.4f,2.5f,730);
    uint dark=variety==0?0x40966d:variety==1?0x589552:0xae704c;
    uint mid=variety==0?0x61b771:variety==1?0x86b64e:0xe98944;
    uint lit=variety==0?0x98cd64:variety==1?0xb6ce64:0xf5b743;
    streetPole(0,.09f,0,.04f,h*.72f,0,h*.036f,h*.021f,0x835b43);
    streetPole(.035f,h*.405f,0,-h*.16f,h*.62f,.025f,h*.019f,h*.011f,0x835b43);
    streetRound(-.084f*h,.642f*h,.034f*h,.427f*h,.436f*h,.48f*h,dark);
    streetRound(.145f*h,.668f*h,.036f*h,.361f*h,.403f*h,.397f*h,mid);
    streetRound(.024f*h,.795f*h,-.026f*h,.48f*h,.46f*h,.436f*h,lit);
    streetRound(-.024f*h,.728f*h,.182f*h,.375f*h,.34f*h,.286f*h,mid);
}
static void streetLamp(float x,float z,int sign,int withSign){
    streetItem("街灯",x,2.37f,z,2.8f,2.1f,700);
    uint steel=0x526379;
    streetPole(0,.11f,0,0,4.48f,0,.103f,.061f,steel);
    streetPole(0,.11f,0,0,.59f,0,.169f,.127f,steel);
    streetPole(0,4.37f,0,0,4.65f,.71f*sign,.062f,.062f,steel);
    streetSoft(0,4.66f,.842f*sign,.337f,.154f,.793f,.075f,steel);
    streetSoft(0,4.593f,.899f*sign,.285f,.114f,.68f,.05f,0xfff6cc);
    if(withSign){
        streetSoft(0,3.21f,.119f,1.1f,.689f,.099f,.045f,0xf6f3e8);
        streetBox(0,3.21f,.173f,1.02f,.61f,.021f,0x286ba6);
        streetBox(0,3.21f,.194f,.65f,.092f,.024f,0xf6f3e8);
        for(int s=-1;s<=1;s+=2)
            streetPole(.324f,3.21f,.195f,.115f,3.21f+.183f*s,.195f,.042f,.042f,0xf6f3e8);
    }
}

static void streetWindow(float x,float y,float z,float w,float h,int detail){
    streetBox(x,y,z,w+.16f,h+.16f,.144f,0xfff5dc);
    streetBox(x,y,z+.069f,w,h,.055f,0x47738b);
    streetBox(x,y+h*.226f,z+.099f,w-.06f,h*.43f,.026f,0x83b7c3);
    streetBox(x,y,z+.135f,.067f,h,.094f,0xf5eee2);
    if(detail){
        streetBox(x,y-h*.5f-.077f,z+.07f,w+.31f,.128f,.281f,0xaa7650);
        streetBox(x,y+h*.11f,z+.129f,w,.061f,.078f,0xf5eee2);
    }
}
static void streetHouse(float x,float z,uint paint,uint tile,int home){
    streetItem(home?"わが家":"住宅",x,3.9f,z,4,8.4f,1590);
    streetBox(0,.366f,0,7.41f,.572f,6.03f,0xb2a996);
    streetBox(0,3.13f,0,7.35f,5.2f,6,paint);
    streetBox(0,3.17f,0,7.5f,.154f,6.13f,0xe2d4bc);
    streetGable(0,6.59f,0,7.35f,1.84f,5.998f,0xffe7c4);
    streetBox(0,5.735f,0,8.02f,.19f,6.57f,0x714f40);
    streetGable(0,6.825f,0,8.15f,2.06f,6.68f,tile);
    streetGable(0,6.766f,3.362f,7.65f,1.907f,.078f,0xf9edd9);
    streetGable(0,6.694f,3.41f,7.04f,1.788f,.035f,paint);
    streetPole(0,6.47f,3.422f,0,6.47f,3.502f,.318f,.319f,0xfaf4df);
    streetPole(0,6.47f,3.503f,0,6.47f,3.543f,.239f,.239f,0x3a5c74);
    streetBox(-2.53f,6.604f,-1.43f,.81f,1.9f,.802f,0xb5664b);
    streetBox(-2.53f,7.59f,-1.43f,1,.199f,1,0xe1ba89);
    /* A recessed door with transom, a shallow stoop and a projecting canopy. */
    streetBox(-1.91f,1.677f,3.01f,1.501f,2.47f,.152f,0xfff3d8);
    streetBox(-1.91f,1.607f,3.11f,1.252f,2.33f,.095f,0x8f5433);
    streetBox(-1.91f,2.32f,3.172f,.83f,.548f,.037f,0x8bc5c4);
    streetBox(-1.91f,2.955f,3.421f,2.291f,.167f,1.03f,tile);
    streetBox(-1.91f,.261f,3.654f,1.957f,.34f,1.305f,0xceb59e);
    streetBox(-1.91f,.168f,4.441f,2.15f,.146f,.526f,0xe3cfb7);
    streetWindow(1.396f,1.841f,3.019f,2.86f,1.589f,home);
    for(int j=-1;j<=1;j+=2){
        streetWindow(1.884f*j,4.406f,3.019f,1.84f,1.368f,home);
        for(int i=0;i<2;i++){
            streetBox(3.705f*j,1.841f+2.568f*i,.114f,.115f,1.531f,2.145f,0xf5f2db);
            streetBox(3.766f*j,1.841f+2.568f*i,.114f,.053f,1.313f,1.922f,0x5989a2);
        }
    }
    if(!home)return;
    streetPole(-1.477f,1.347f,3.227f,-1.477f,1.656f,3.227f,.036f,.036f,0xefc282);
    streetBox(-.912f,2.193f,3.062f,.25f,.487f,.22f,0x513e3e);
    streetBox(-.912f,2.197f,3.151f,.206f,.331f,.191f,0xffefb7);
    streetBox(1.396f,.929f,3.318f,2.49f,.373f,.54f,0xc0784e);
    streetBox(-1.91f,.107f,5.05f,1.994f,.078f,.776f,0xe2cdb7);
    for(int j=0;j<6;j++){
        float a=.376f+j*.405f;
        streetRound(a,1.149f,3.34f,.515f,.337f,.451f,j%2?0x699749:0x438653);
        streetRound(a+.069f,1.282f,3.422f,.252f,.239f,.264f,j%2?0xff8946:0xf96676);
    }
    /* Side garden hedge and a freestanding postbox. */
    for(int s=-1;s<=1;s+=2){
        streetSoft(4.61f*s,.551f,-.193f,.862f,.969f,6.983f,.352f,0x4c975f);
        streetRound(3.733f*s,.588f,3.577f,1.65f,1.203f,1.578f,0x6aaa47);
    }
    streetBox(-3.198f,.656f,4.124f,.128f,1.146f,.11f,0x6f5a44);
    streetSoft(-3.198f,1.228f,4.128f,.663f,.509f,.371f,.067f,0xda4e3f);
    streetBox(-3.198f,1.30f,4.322f,.494f,.069f,.04f,0x503b41);
}

static void streetCafe(float x,float z){
    streetItem("カフェ",x,3.9f,z,7,10,1530);
    streetBox(0,3.601f,0,9.8f,7.103f,7.253f,0xf1c786);
    streetBox(0,7.25f,0,10.24f,.384f,7.735f,0xfff0d8);
    streetBox(0,7.55f,-.35f,9.61f,.282f,6.831f,0xb67652);
    streetBox(-2,8.02f,0,1.7f,.836f,1.737f,0xd6d5c7);
    streetBox(0,1.71f,3.639f,9.4f,3.154f,.136f,0x226d71);
    for(int i=-2;i<=2;i++){
        streetBox(i*1.838f,1.825f,3.734f,1.612f,2.309f,.089f,0x8dc5c7);
        streetBox(i*1.838f,1.17f,3.795f,1.612f,.925f,.05f,0x49858f);
        streetBox(i*1.838f,2.317f,3.805f,1.703f,.102f,.065f,0xffecca);
    }
    streetBox(0,.515f,3.809f,1.58f,.666f,.16f,0xd8b879);
    streetBox(0,.15f,4.116f,2.115f,.123f,1.019f,0xe4dac4);
    for(int j=-6;j<=6;j++){
        uint c=j%2?0xfff3d4:0xe45a4a;
        streetBox(j*.76f,3.339f,4.083f,.758f,.227f,1.062f,c);
        streetSoft(j*.76f,3.178f,4.608f,.754f,.373f,.214f,.103f,c);
    }
    for(int j=-1;j<=1;j++)streetWindow(j*3.13f,5.53f,3.673f,2.116f,1.746f,0);
    /* A projecting round cafe sign with a cup and saucer. */
    streetBox(-4.078f,4.21f,4.147f,.136f,.131f,1.207f,0x465261);
    streetPole(-4.078f,3.889f,4.642f,-4.078f,3.889f,4.873f,.755f,.755f,0x227476);
    streetSoft(-4.142f,3.931f,4.9f,.597f,.415f,.117f,.055f,0xfff6cf);
    streetPole(-3.81f,3.97f,4.892f,-3.81f,3.97f,4.94f,.157f,.157f,0xfff6cf);
    streetBox(-4.11f,3.639f,4.899f,.833f,.071f,.072f,0xfff6cf);
}

/* Ribbon glazing wraps each storey. Horizontal parapets and vertical
   mullions are continuous elements rather than collections of cubes. */
static void streetOffice(float x,float z,float h,float w,int floors,int variant){
    int tall=h>20;
    streetItem(tall?"高層ビル":"オフィスビル",x,h*.505f,z,tall?20:12,tall?27:17,tall?2120:1790);
    uint wall=variant?0xe8dfcb:0xd1e0e2;
    uint sky=variant?0x62909e:0x517e9e;
    uint deep=variant?0x34576e:0x315673;
    float d=w*.834f,pitch=h/floors;
    streetBox(0,h*.505f,0,w,h,d,wall);
    for(int i=0;i<floors;i++){
        float y=pitch*(i+.53f);
        streetBox(0,y,0,w+.094f,pitch*.645f,d+.094f,i<2?deep:sky);
        streetBox(0,y+.136f*pitch,0,w+.121f,.173f*pitch,d+.121f,i<2?sky:0x8ab6c4);
        streetBox(0,pitch*(i+1),0,w+.448f,.288f,d+.448f,wall);
    }
    for(int s=-1;s<=1;s+=2){
        for(int i=-3;i<=3;i++)
            streetBox(w*i*.152f,h*.503f,s*(d*.5f+.094f),i==0?.351f:.143f,h,.174f,wall);
        for(int i=-2;i<=2;i++)
            streetBox(s*(w*.5f+.094f),h*.503f,d*i*.214f,.173f,h,.153f,wall);
        streetBox(s*1.717f,1.549f,d*.5f+1.14f,.229f,3.015f,.237f,deep);
        streetBox(s*.666f,1.508f,d*.5f+.181f,1.23f,2.72f,.125f,0x8fbbbf);
    }
    streetBox(0,3.088f,d*.5f+.697f,4.425f,.298f,1.722f,variant?0xd38752:0x218a90);
    streetBox(0,h+.162f,0,w-.68f,.335f,d-.78f,0x96a6ac);
    streetBox(.15f*w,h+1.114f,-.163f*d,w*.328f,1.775f,.273f*d,wall);
    for(int s=-1;s<=1;s+=2)
        streetPole(-.248f*w,h+.304f,.148f*d*s,-.248f*w,h+1.52f,.148f*d*s,.782f,.782f,0xb8c5c4);
    if(tall){
        streetPole(.149f*w,h+1.973f,0,.149f*w,h+5.372f,0,.147f,.065f,0xd5dce0);
        streetRound(.149f*w,h+5.42f,0,.239f,.267f,.239f,0xff654e);
    }
}
static void streetBlock(float x,float z,float w,float d,float h,uint glass,int floors){
    streetBox(x,h*.5f+.089f,z,w,h,d,glass);
    for(int j=1;j<=floors;j++)
        streetBox(x,h*j/floors,z,w+.287f,.373f,d+.286f,0xe3e7de);
    for(int s=-1;s<=1;s+=2)
        streetBox(x+w*.426f*s,h*.5f,z,.341f,h,d+.282f,0xeff0de);
    streetBox(x+.104f*w,h+.736f,z-.065f*d,.442f*w,1.397f,.346f*d,0xb4bec2);
}
static void streetDistrict(int center){
    if(center){
        streetItem("都心街区",0,24,-49,45,58,2580);
        hub=total-1;
        streetBox(0,.229f,0,18.873f,.328f,28.71f,0xbac4c3);
        streetBlock(0,-.555f,12.773f,10.713f,32,0x3e738a,10);
        streetBlock(0,-.583f,9.815f,8.708f,42,0x689eae,14);
        streetBlock(0,-.76f,6.882f,5.99f,48.615f,0x82b3bc,16);
        streetPole(0,48.9f,-.76f,0,55.778f,-.76f,.583f,.126f,0xf0e7d5);
        streetRound(0,55.945f,-.76f,.594f,.594f,.594f,0xff5843);
        for(int s=-1;s<=1;s+=2){
            streetBlock(s*5.03f,9.146f,6.72f,6.479f,s<0?18:22,0x668595,s<0?6:7);
            streetBlock(s*4.485f,-10.078f,7.312f,7.133f,s<0?31:26,0x638eac,s<0?10:8);
        }
    }else{
        streetItem("中心街",31.5f,17.5f,-43,30,44,2380);
        streetBox(0,.228f,0,26.17f,.316f,28.876f,0xabbbb5);
        streetBlock(-5.737f,.71f,11.421f,10.783f,34.4f,0x496e92,11);
        streetBlock(6.085f,-1.325f,8.881f,10.923f,24.8f,0x5d9c9b,8);
        streetBlock(-5.541f,10.675f,10.48f,5.817f,11.5f,0xb4755c,4);
        streetBlock(6.441f,9.131f,9.12f,8.387f,16.5f,0x7396ab,5);
        streetBlock(-5.685f,-9.5f,10.086f,7.423f,24.5f,0x718599,8);
        streetBlock(5.477f,-10.144f,9.966f,5.411f,29.5f,0x487e9e,10);
    }
}

static void buildCity(void){
    streetGrid();
    streetCar(4,-.15f,1,0xf25542,0);
    streetCar(-5.216f,2.967f,-1,0x419ccc,0);
    streetCar(19.04f,-17.13f,-1,0xffb639,1);
    streetTree(-4.971f,-3.107f,4.678f,0);
    streetTree(5.934f,-3.15f,4.433f,1);
    streetTree(-7.674f,6.29f,4.73f,1);
    streetTree(7.824f,6.22f,4.23f,0);
    streetTree(18.98f,-3.174f,4.97f,0);
    streetTree(-18.94f,-3.36f,4.98f,1);
    streetTree(23.81f,-22.96f,5.734f,2);
    streetTree(-21.36f,-22.98f,5.24f,0);
    streetLamp(-7.964f,-3.048f,1,1);
    streetLamp(7.993f,-3.044f,1,0);
    streetLamp(-16.969f,5.511f,-1,0);
    streetLamp(16.984f,-14.37f,-1,1);
    streetHouse(0,-8.55f,0xffe5b3,0xc1533d,1);
    streetHouse(-23.374f,-8.702f,0xe6eee5,0x387b87,0);
    streetHouse(-34.422f,-8.646f,0xefd9c2,0x677594,0);
    streetHouse(35.941f,-8.37f,0xffe4ad,0xae644b,0);
    streetCafe(24.977f,-8.979f);
    streetOffice(0,-28.357f,16.2f,10.716f,5,0);
    streetOffice(-24.913f,-29.243f,19.2f,11.223f,6,1);
    streetOffice(-25.398f,-43.272f,28.42f,12.045f,9,0);
    streetOffice(-40.824f,-31.827f,25.12f,12.148f,8,1);
    streetDistrict(0);
    streetDistrict(1);
}
#endif
