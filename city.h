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
    streetItem("道路",0,-.10f,z,z<0?7.2f:4.85f,5.52f,1250);
    streetBox(0,-.11f,0,19.4f,.22f,6.6f,0x657485);
    for(int i=-2;i<=2;i++)streetBox(3.1f*i,.014f,0,1.48f,.026f,.105f,0xffde8b);
    for(int j=-1;j<=1;j+=2){
        streetBox(0,.015f,j*2.91f,19.4f,.027f,.105f,0xf8f5e9);
        streetBox(j*6.92f,.015f,-j*1.47f,.23f,.026f,2.8f,0xf8f5e9);
        for(int i=-3;i<=3;i++)
            streetBox(j*8.48f,.015f,i*.79f,1.67f,.026f,.43f,0xf8f5e9);
    }
}
/* Only town terrain here. The main island supplies the land and sea. */
static void streetGardens(void){
    for(int s=-1;s<=1;s+=2){
        streetItem(s<0?"西の農地":"東の農地",0,0,0,22,4,510);
        items[total-1].sound=FX_LEAF;
        streetBox(65*s,-.115f,-10,4.3f,.22f,131,0x74818a);
        streetBox(0,-.129f,-10+64*s,134,.231f,4.3f,0x74818a);
        streetBox(40*s,.083f,25,44,.077f,2.603f,0xaaae93);
        if(s>0)streetBox(0,.069f,25,19.4f,.089f,2.41f,0xcbc29c);
        /* Patchwork gardens and farmland beyond the cross street. */
        for(int j=0;j<4;j++)for(int k=0;k<3;k++){
            float x=s*(23.55f+j*11.072f),z=12.65f+k*14.347f;
            if(k==0&&(j==3||(s<0?j==2:j==0)))continue;
            if(k==1&&(s<0?j!=3:j!=0))continue;
            if(k==2&&(s<0?j>=2:j==0))continue;
            streetBox(x,.104f,z,10.28f,.069f,10.813f,
                      (k+j)%3==0?0xe1c36d:(k+j)%3==1?0x92b754:0x6ea055);
            for(int l=-1;l<=1;l++)
                streetBox(x+2.984f*l,.153f,z,.187f,.033f,10.32f,0xbbcb79);
        }
    }
    /* Separate the gardens and footpaths from their houses. */
    static const float plots[][2]={
        {-55,-29},{-55,-41},{-53,-58},{-41,-63},{-28,-62},
        {55,-27},{54,-40},{56,-57},{41,-63},{27,-63},
        {-56,13},{-45,13},{-24,28},{-55,40},{-44,40},
        {23,13},{56,13},{56,28},{24,39}
    };
    static const uint tiles[]={0xc7523c,0x355c79,0xa64b3b,0x306e69,0xd57943};
    for(int s=-1;s<=1;s+=2){
        streetItem(s<0?"西の小道":"東の小道",0,0,0,25,3,440);
        streetBox(54*s,.11f,-45,16.4f,.095f,44,0x77a964);
        streetBox(37*s,.11f,-63,39,.086f,10.6f,0x8eae59);
        streetBox(60.1f*s,.157f,-45,2.22f,.05f,48,0xbca57b);
        streetBox(39*s,.167f,-51.9f,46,.042f,1.7f,0xbca57b);
        streetBox(41*s,.174f,-56.9f,39,.055f,1.55f,0xebcc96);
        streetBox(40*s,.14f,19.7f,45,.048f,2.13f,0xd4bb82);
        streetBox(40*s,.15f,34.5f,45,.062f,1.86f,0xd4bb82);
        streetBox(50.9f*s,.16f,26,.9f,.047f,39,0xe7cc97);
        streetBox(39*s,.115f,-9,41,.057f,1.14f,0xbdcc87);
        for(int j=0;j<5;j++){
            float x=s*(21.6f+j*9.45f);
            streetBox(x,.133f,-8.9f,1.08f,.047f,8.8f,0xd7caac);
            streetBox(x-1.14f*s,.22f,-11.86f,2.6f,.38f,.76f,0x407d43);
        }
    }
    for(int i=0;i<(int)(sizeof(plots)/sizeof(plots[0]));i++){
        streetItem("郊外の家",0,0,0,6.45f,3.7f,275);
        float x=plots[i][0],z=plots[i][1],h=3.18f+1.82f*(i%3==0);
        float w=6.5f+.74f*(i%3),d=5.45f+.55f*(i%2);
        streetBox(x,.165f,z,w+1.64f,.12f,d+2,0xcebd8e);
        streetBox(x,h*.5f+.17f,z,w,h,d,i%4?0xffedbd:0xe48e65);
        streetGable(x,h+1.12f,z,w+.69f,2.04f,d+.68f,tiles[i%5]);
        streetBox(x+1.65f,h+1.64f,z-.95f,.75f,2.31f,.84f,0x945143);
        streetBox(x,1.36f,z+d*.5f,1.32f,2.36f,.14f,0x915538);
        for(int side=-1;side<=1;side+=2)
            streetBox(x+side*2.24f,1.97f,z+d*.5f,1.47f,1.47f,.19f,0x427191);
        if(h>4)streetBox(x,h-.95f,z+d*.5f,w*.69f,1.22f,.175f,0x50808b);
    }
    /* A mill with four tapered canvas sails. */
    streetItem("風車",0,0,0,10,6,490);
    items[total-1].sound=FX_WOOD;
    float wx=38,wz=27;
    streetPole(wx,.11f,wz,wx,9.21f,wz,3.82f,2.46f,0xffedc3);
    streetPole(wx,9.21f,wz,wx,12.56f,wz,3.1f,.19f,0xb14637);
    streetBox(wx,1.62f,wz+3.47f,1.43f,2.93f,.53f,0x774633);
    streetPole(wx,8,wz+2,wx,8,wz+4.47f,.55f,.55f,0x674028);
    for(int j=0;j<4;j++){
        float a=PI*.5f*j+.52f,x=cs(a),y=sn(a);
        V p=v(wx,8,wz+4.16f),axis=v(x,y,0),wing=v(-y,x,0);
        V q=add(p,mul(axis,7.2f)),r=add(p,mul(axis,1.4f));
        V u=add(q,mul(wing,1.29f)),t=add(r,mul(wing,.54f));
        streetPole(p.x,p.y,p.z,q.x,q.y,q.z,.15f,.1f,0x785135);
        tri3(q,r,u,0xfff7e1);tri3(u,r,t,0xf5e9c2);
    }
    /* A circular garden with a pond, flowers and a gravel walk. */
    streetItem("噴水公園",0,0,0,12,5,460);
    streetPole(-37,.12f,27,-37,.21f,27,9.34f,9.34f,0xe1c594);
    streetPole(-37,.21f,27,-37,.28f,27,7.94f,7.94f,0x65924e);
    streetPole(-37,.28f,27,-37,.58f,27,5.2f,5.2f,0xffedcf);
    streetPole(-37,.58f,27,-37,.64f,27,4.78f,4.78f,0x46c3cb|WATER);
    streetPole(-37,.64f,27,-37,2.12f,27,.87f,.33f,0xe7cb9c);
    streetPole(-37,2.12f,27,-37,2.74f,27,.45f,2.4f,0xffeecd);
    for(int j=0;j<18;j++){
        float a=j*TAU/18,x=-37+6.71f*cs(a),z=27+6.71f*sn(a);
        streetPole(x,.26f,z,x,.68f,z,.97f,.82f,j%3==0?0xff8366:j%3==1?0xffcd40:0xf8dfdf);
    }
    /* Uneven orchard rows and pocket gardens inside the perimeter. */
    for(int j=0;j<54;j++){
        if(j%6==0){
            streetItem("庭木",0,0,0,9,2.4f,295);
            items[total-1].sound=FX_LEAF;
        }
        float a=j*1.91f,x,z;
        int s=(j&1)?-1:1;
        if(j<16){x=s*(20.8f+(j/2)*5.5f);z=-68.5f+1.3f*cs(a);}
        else if(j<30){x=s*(19+(j-16)/2*6.76f);z=48+1.1f*cs(a);}
        else if(j<42){x=s*(59.76f+1.1f*sn(a));z=-34+12.9f*((j-30)/2);}
        else if(j<50){x=s*(28+((j-42)/2)*8.45f);z=7.33f+.42f*sn(a);}
        else{x=-40+(j-50)*4.1f;z=-46.5f+1.82f*cs(a);}
        float h=4.12f+1.23f*sn(a),radius=1.8f+.55f*cs(2.17f*a);
        streetPole(x,-.246f,z,x,h*.79f,z,.28f,.16f,0x69412d);
        V low=v(x,h*.41f,z),tip=v(x+.39f*cs(a),h+.53f,z+.44f*sn(a)),ring[7];
        uint c=j%5==0?0xefa64a:j%3==0?0x9ec648:0x5aab56;
        for(int k=0;k<7;k++){
            float b=a+TAU*k/7,r=radius*(1+.24f*cs(4*b));
            ring[k]=v(x+r*cs(b),h*(.71f+.12f*sn(3*b)),z+r*sn(b));
        }
        for(int k=0;k<7;k++){
            V p=ring[k],q=ring[(k+1)%7];
            tri3(p,q,low,0x397449);tri3(q,p,tip,c);
        }
    }
    /* A pair of painted playing courts on the park side. */
    streetItem("テニスコート",0,0,0,14,4,470);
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
    streetGardens();
    streetItem("街路と歩道",0,0,0,35,7,1280);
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
    /* An empty patch marks the former floor, with a path to the street. */
    streetBox(2,.101f,-8.875f,9.1f,.033f,3.75f,0xbeb292);
    streetBox(2,.118f,-8.875f,8.83f,.026f,3.5f,0xcdbd9a);
    for(int j=0;j<4;j++)
        streetBox(-1.92f,.126f,-6.59f+j*.74f,1.51f,.063f,.655f,0xded3bf);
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

/* Each wheel has a dark sidewall, inset hub and centre cap. */
static void streetAxle(float x,float z,float r,uint hubColor){
    for(int s=-1;s<=1;s+=2){
        streetPole(x,r,(z-.21f)*s,x,r,(z+.035f)*s,r,r,0x23293a);
        streetPole(x,r,(z+.036f)*s,x,r,(z+.063f)*s,r*.63f,r*.604f,hubColor);
        streetPole(x,r,(z+.064f)*s,x,r,(z+.085f)*s,r*.201f,r*.191f,0x4c5c73);
    }
}

static void streetCoupe(float x,float z){
    const uint red=0xf34232, black=0x1f2d45, trim=0xfff6df;
    streetItem("スポーツカー",x,.667f,z,1.42f,1.98f,850);
    items[total-1].sound=FX_METAL;
    streetSoft(0,.302f,0,4.163f,.286f,1.947f,.129f,black);
    streetSoft(-.034f,.551f,0,4.28f,.702f,1.925f,.276f,red);
    streetSoft(-.267f,.919f,0,2.46f,.773f,1.634f,.343f,0x284b62);
    streetSoft(-.362f,1.249f,0,1.598f,.133f,1.454f,.059f,red);
    streetSoft(1.356f,.813f,0,1.268f,.198f,1.565f,.091f,red);
    streetAxle(-1.398f,.942f,.363f,0xffdfa0);
    streetAxle( 1.334f,.942f,.348f,0xffdfa0);
    streetBox(-1.904f,1.037f,0,.297f,.066f,1.858f,black);
    streetBox(2.116f,.472f,0,.102f,.191f,1.294f,black);
    for(int s=-1;s<=1;s+=2){
        streetBox(-1.906f,.896f,.605f*s,.121f,.252f,.086f,black);
        streetBox(-.341f,1.319f,.151f*s,1.492f,.018f,.156f,trim);
        streetBox(1.412f,.916f,.151f*s,1.014f,.019f,.156f,trim);
        streetBox(2.094f,.576f,.151f*s,.041f,.201f,.156f,trim);
        streetBox(-.94f,.906f,.148f*s,1.87f,.016f,.152f,trim);
        streetBox(.049f,.313f,.972f*s,1.938f,.078f,.043f,trim);
        streetPole(.866f,.839f,.782f*s,.389f,1.228f,.667f*s,.041f,.043f,red);
        streetPole(-1.393f,.894f,.689f*s,-.966f,1.227f,.677f*s,.084f,.072f,red);
        streetBox(-.668f,1.051f,.812f*s,.057f,.383f,.043f,black);
        streetSoft(.662f,.959f,.925f*s,.277f,.123f,.297f,.058f,red);
        streetSoft(2.041f,.719f,.583f*s,.14f,.154f,.441f,.062f,0xfffbd2);
        streetBox(-2.132f,.558f,.571f*s,.084f,.143f,.528f,0x992439);
        streetPole(-2.096f,.301f,.599f*s,-2.214f,.301f,.599f*s,.098f,.093f,0x949fae);
    }
}

static void streetBus(float x,float z){
    const uint aqua=0x23acaa,ivory=0xfff1cc,navy=0x22425e;
    streetItem("ミニバス",x,1.319f,z,2.61f,2.98f,1080);
    items[total-1].sound=FX_METAL;
    streetSoft(0,1.324f,0,5.846f,2.273f,2.118f,.347f,aqua);
    streetSoft(0,1.753f,0,5.854f,1.576f,2.124f,.289f,ivory);
    streetSoft(0,1.754f,0,5.926f,1.133f,2.197f,.173f,navy);
    streetSoft(0,2.517f,0,5.31f,.151f,1.789f,.069f,ivory);
    streetSoft(.694f,2.679f,0,1.662f,.229f,1.322f,.101f,0xc4d7dd);
    for(int j=-2;j<=2;j++) streetBox(.7f+.243f*j,2.803f,0,.124f,.028f,.978f,0x738d9b);
    streetAxle(-1.802f,1.074f,.425f,0xece4cd);
    streetAxle( 1.831f,1.074f,.425f,0xece4cd);
    streetBox(-2.97f,2.215f,0,.052f,.23f,1.249f,0x30394c);
    streetBox(-3.002f,2.216f,0,.021f,.088f,.769f,0xffd169);
    streetBox(-2.945f,1.62f,0,.087f,.847f,.086f,0x20364c);
    streetSoft(-2.894f,.47f,0,.165f,.183f,1.871f,.075f,0xb8cbcb);
    for(int s=-1;s<=1;s+=2){
        streetBox(0,.889f,1.065f*s,5.365f,.097f,.035f,0xf9ad44);
        for(int j=0;j<5;j++){
            streetBox(-2.153f+j*1.075f,1.762f,s*1.104f,.969f,.864f,.038f,0x436c84);
            streetBox(-2.153f+j*1.075f,2.008f,s*1.128f,.918f,.294f,.016f,0x7eacb8);
        }
        streetBox(-2.643f,1.223f,1.139f*s,.055f,1.861f,.061f,navy);
        streetPole(-2.792f,1.923f,.951f*s,-2.968f,1.913f,1.297f*s,.033f,.038f,navy);
        streetSoft(-2.966f,1.826f,s*1.296f,.106f,.346f,.217f,.042f,navy);
        streetPole(-2.863f,.772f,.683f*s,-2.963f,.772f,.683f*s,.122f,.132f,0xfffadd);
        streetBox(2.904f,.744f,.663f*s,.055f,.297f,.233f,0xf05842);
    }
    streetBox(-1.071f,1.218f,1.137f,.987f,1.928f,.069f,navy);
    for(int s=-1;s<=1;s+=2){
        streetBox(-1.071f+.225f*s,1.529f,1.178f,.407f,1.212f,.037f,0x6097a5);
        streetBox(-1.071f+.225f*s,.598f,1.178f,.407f,.521f,.037f,aqua);
    }
}

static void streetDelivery(float x,float z){
    const uint green=0x5ba54c,silver=0xd5dfdf,frame=0x253952;
    streetItem("配送トラック",x,1.556f,z,3.28f,3.29f,1100);
    items[total-1].sound=FX_METAL;
    streetBox(0,.567f,0,5.596f,.364f,1.916f,frame);
    streetSoft(1.989f,1.373f,0,1.966f,2.14f,2.18f,.273f,green);
    streetSoft(2.06f,1.848f,0,1.909f,1.03f,2.218f,.188f,frame);
    streetBox(3.012f,1.87f,0,.046f,.744f,1.777f,0x60869e);
    streetBox(2.95f,.758f,0,.244f,.417f,2.183f,silver);
    streetBox(2.984f,1.077f,0,.05f,.212f,1.2f,frame);
    streetAxle(2.07f,1.071f,.453f,silver);
    streetAxle(-1.937f,1.071f,.453f,silver);
    streetBox(-.985f,1.945f,0,3.772f,2.323f,2.215f,0xf4eecc);
    streetBox(-.985f,3.133f,0,3.827f,.125f,2.335f,silver);
    for(int s=-1;s<=1;s+=2){
        streetBox(2.023f,1.859f,1.111f*s,1.38f,.768f,.025f,0x60869e);
        streetBox(2.743f,1.825f,1.136f*s,.073f,.936f,.071f,green);
        streetBox(3.028f,1.038f,.815f*s,.082f,.207f,.309f,0xffecac);
        streetBox(-.981f,1.063f,1.123f*s,3.732f,.248f,.047f,green);
        streetBox(-.981f,1.25f,1.123f*s,3.732f,.081f,.047f,0xffaa48);
        streetBox(-1.02f,2.115f,1.123f*s,1.073f,.826f,.058f,0xe3a34d);
        streetBox(-1.02f,2.321f,1.162f*s,.247f,.413f,.027f,0xffdf8e);
        streetBox(-2.915f,1.918f,.722f*s,.074f,2.134f,.094f,frame);
        streetBox(-2.926f,.681f,.78f*s,.11f,.166f,.382f,0xea6946);
    }
}

static void streetTaxi(float x,float z){
    int dir=-1;
    uint paint=0xffb632;
    streetItem("タクシー",x,.76f,z,2.05f,2.18f,840);
    items[total-1].sound=FX_METAL;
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
    {
        streetSoft(0,1.631f,0,.493f,.20f,.332f,.069f,0xffecb3);
        for(int s=-1;s<=1;s+=2){
            streetBox(0,.711f,s*.914f,2.05f,.135f,.026f,0x197e83);
            for(int j=-3;j<=3;j++)
                streetBox(.227f*j,.711f+.033f*(j%2?1:-1),s*.931f,.105f,.063f,.015f,0xfff5c7);
        }
    }
}
/* Crown lobes use a loose, offset outline. Lighter growth is near the
   top, shadowed foliage underneath. Noise is local and deterministic,
   independent of the particle simulation. */
static uint streetShade(uint base,float brightness){
    return ((uint)min(255,(base>>16)*brightness)<<16) |
           ((uint)min(255,((base>>8)&255)*brightness)<<8) |
           (uint)min(255,(base&255)*brightness);
}
/* Limb endpoints are in street coordinates. Foliage is a triangle mesh
   rooted at those same endpoints, local to the individual tree. */
static void streetLimb(V a,V b,float r,float s,uint bark){
    streetPole(a.x,a.y,a.z,b.x,b.y,b.z,r,s,bark);
}
static V streetLeafPoint(V p){
    p.y-=streetOriginY;return p;
}
static V streetMix(V a,V b,float f){return add(a,mul(sub(b,a),f));}
static void streetSpray(V p,float radius,float height,float twist,float lift,
                        const uint *c,float light){
    /* Irregular, asymmetric sprays: a ragged lower edge, folded shoulders
       and a high point offset along the direction of the branch. */
    V rim[11],crest[11];
    p=streetLeafPoint(p);
    V out=v(sn(twist),0,cs(twist));
    V bottom=add(add(p,mul(out,-.23f*radius)),v(0,-.66f*height,0));
    V top=add(add(p,mul(out,.4f*radius)),v(0,height,0));
    for(int i=0;i<11;i++){
        float a=i*TAU/11+.092f*sn(5*i+twist);
        float lobe=1+.21f*cs(4*a+twist)+.17f*sn(7.1f*a+.6f*twist);
        float w=radius*lobe*(1+.18f*cs(a));
        V along=mul(out,w*cs(a));
        V across=mul(v(out.z,0,-out.x),w*.82f*sn(a));
        float liftY=lift*cs(a)+.24f*sn(3*a+twist);
        rim[i]=add(add(add(p,along),across),v(0,height*(liftY-.17f),0));
        crest[i]=add(add(add(p,mul(along,.59f)),mul(across,.76f)),
                     v(0,height*(.5f+.38f*liftY+.21f*cs(5*a-twist)),0));
    }
    for(int i=0;i<11;i++){
        int j=(i+1)%11;
        float b=light*(1+.079f*sn(5.87f*i+twist));
        tri3(bottom,rim[j],rim[i],streetShade(c[0],b));
        tri3(rim[i],rim[j],crest[i],streetShade(c[1],b*.86f));
        tri3(crest[i],rim[j],crest[j],streetShade(c[1],b));
        tri3(crest[i],crest[j],top,streetShade(c[2],b));
    }
}

/* Each needle-covered bough sweeps down, then tips upwards. */
static void streetFir(V *stem,float h){
    for(int level=0;level<7;level++){
        float f=level/6.f;
        V core=streetLeafPoint(stem[level+1]);
        for(int k=0;k<9;k++){
            float a=TAU*k/9+level*1.49f;
            float reach=h*(.276f-.197f*f)*(1+.157f*sn(4.65f*k+level));
            V dir=v(sn(a),0,cs(a)),side=v(cs(a),0,-sn(a));
            V base=add(core,v(0,h*(.05f+.09f*f),0));
            V tip=add(add(core,mul(dir,reach)),v(0,h*(-.032f+.052f*f),0));
            V root=add(core,v(0,-.035f*h,0));
            V ridge=add(add(core,mul(dir,.42f*reach)),v(0,.025f*h,0));
            uint green=streetShade(level<3?0x25724d:0x379354,.89f+.11f*sn(a+level));
            for(int s=-1;s<=1;s+=2){
                V left=add(add(root,mul(dir,.39f*reach)),mul(side,s*.31f*reach));
                V end=add(add(root,mul(dir,.86f*reach)),mul(side,s*.21f*reach));
                end.y+=h*(.019f*cs(5*a)+.024f*f);
                tri3(base,ridge,left,green);
                tri3(left,ridge,end,streetShade(green,.86f));
                tri3(end,ridge,tip,streetShade(green,1.22f));
                tri3(left,root,base,0x195444);
                tri3(end,root,left,0x18523e);
                tri3(tip,root,end,0x236047);
            }
        }
    }
}
static void streetFrond(V core,float h,int index){
    float a=index*2.399963f;
    V along=v(sn(a),0,cs(a)),side=v(cs(a),0,-sn(a));
    float drop=.174f+.137f*cs(index*3.6f),reach=.312f+.076f*sn(index*1.31f);
    uint green=index%2?0x40933e:0x69b744;
    V last=streetLeafPoint(core);
    for(int j=0;j<8;j++){
        float t=(j+1)/8.f;
        V at=add(streetLeafPoint(core),mul(along,h*reach*t));
        at.y+=h*(.158f*sn(PI*t)+.115f*t-drop*t*t);
        float w=h*(.009f+.041f*sn(PI*(t-.06f)));
        for(int s=-1;s<=1;s+=2){
            V edge=add(mul(side,w*s),mul(along,.027f*h));
            edge.y=-w*.72f;
            V l=add(last,edge),r=add(streetMix(last,at,.86f),edge);
            uint c=streetShade(green,s==1?1.05f:.83f);
            tri3(last,at,l,c);tri3(l,at,r,streetShade(c,.89f));
        }
        last=at;
    }
}
static void streetWillow(V p,float a,float h){
    /* Separate pendant sprays, each bent by a different amount. */
    p=streetLeafPoint(p);
    V side=v(cs(a),0,-sn(a));
    for(int j=0;j<6;j++){
        float t=j-2.5f,drop=h*(.29f+.092f*sn(4.5f*t+a));
        V last=add(p,mul(side,t*h*.029f));
        for(int k=1;k<=5;k++){
            float f=k*.2f;
            V q=add(p,mul(side,h*(t*.031f+.019f*sn(f*4+t))));
            q=add(q,v(h*.065f*f*sn(a),-drop*f,h*.065f*f*cs(a)));
            V w=mul(side,h*(.026f-.017f*f));
            uint c=streetShade(j%2?0x79af41:0x488347,1.17f-.25f*f);
            tri3(sub(last,w),add(last,w),sub(q,w),c);
            tri3(add(last,w),add(q,w),sub(q,w),streetShade(c,.92f));
            last=q;
        }
    }
}
static void streetTree(float x,float z,float h,int species){
    static const char *names[]={"桜の木","イチョウ","モミの木","ポプラ","ケヤキ","カエデ","ヤシの木","シダレヤナギ"};
    streetItem(names[species],x,h*.5f,z,species<2?1.43f:1.81f,
               species<2?1.39f:1.69f,710);
    items[total-1].sound=FX_LEAF;
    streetBox(0,.157f,0,1.213f,.119f,.937f,0xb8b9ad);
    streetBox(0,.217f,0,1.052f,.027f,.803f,0x916444);
    const uint bark=species==0?0x674132:species==6?0x916441:0x725039;
    /* A gently bent, tapered leader. Every fork starts on the leader or
       another branch. The flare meets the soil rather than the pavement. */
    V stem[8];
    stem[0]=v(0,.226f,0);
    float r=.031f*h;
    for(int j=1;j<=7;j++){
        float f=j/7.f;
        float x=.024f*f*sn(4*f+species),w=.021f*f*cs(5*f+species);
        float y=.129f+.104f*j;
        if(species==6){x=.093f*f*f-.054f*f;w=.022f*f;y=.105f*j+.072f;}
        if(species==2){x*=.3f;w*=.3f;}
        stem[j]=v(h*x,h*y,h*w);
        float s=h*(species==6?.021f-.006f*f:.025f-.019f*f);
        streetLimb(stem[j-1],stem[j],r,s,streetShade(bark,1+.053f*sn(3*j)));
        r=s;
    }
    for(int j=0;j<4;j++){
        float a=species+TAU*j/4+.26f*sn(j*2);
        V flare=v(h*.067f*sn(a),.242f,h*.067f*cs(a));
        streetLimb(flare,streetMix(stem[0],stem[1],.42f),h*.008f,h*.024f,bark);
    }
    if(species==2)streetFir(stem,h);
    else if(species==6){
        for(int j=0;j<19;j++)streetFrond(stem[7],h,j);
        for(int j=0;j<3;j++)
            streetRound(stem[7].x+.113f*sn(j*2),stem[7].y-.158f,
                        stem[7].z+.124f*cs(j*2),.232f,.308f,.216f,0xa37434);
    }else{
        static const uint palette[][3]={
            {0xb45272,0xed8ea8,0xffc4cc},{0xae661c,0xeda72b,0xffda50},{0,0,0},
            {0x295a32,0x509542,0x9ac651},{0x225d48,0x3f8e54,0x8bbd51},
            {0x95312c,0xe65331,0xff9432},{0,0,0},{0x2a5b30,0x55924c,0x90c850}
        };
        const uint *c=palette[species];
        int count=species==0||species==5?11:species==3||species==7?9:10;
        for(int j=0;j<count;j++){
            float f=(j+.22f)/count;
            float a=2.399963f*j+species+.17f*sn(j*5);
            V axis=v(sn(a),0,cs(a)),side=v(cs(a),0,-sn(a));
            float reach=.262f*(1-.69f*f),y=.569f+.324f*f;
            float spread=.146f-.044f*f,tall=.113f,tilt=.19f;
            if(!species||species==5){
                reach=.305f*(1-.73f*f);y=.521f+.36f*f;
                spread=.166f-.041f*f;tall=.091f;
            }
            if(species==1){
                reach=.148f*(1-.58f*f);y=.506f+.358f*f;
                spread=.113f-.022f*f;tall=.143f;tilt=.48f;
            }
            if(species==3){
                reach=.062f*(1-.49f*f);y=.348f+.53f*f;
                spread=.091f-.027f*f;tall=.164f;tilt=.55f;
            }
            if(species==7){
                reach=j<7?.228f:.09f;y=j<7?.723f+.064f*cs(6*a):.841f;
                spread=.168f;tall=.137f;tilt=-.22f;
            }
            y+=.024f*sn(3*a);reach*=1+.14f*cs(5*a);
            float t=min(5.9f,species==3?1+4.7f*f:1.5f+3.82f*f);
            int k=(int)t;
            V fork=streetMix(stem[k],stem[k+1],t-k);
            V end=add(mul(axis,h*reach),v(0,h*y,0));
            V elbow=add(streetMix(fork,end,.51f),mul(side,h*.026f*sn(4*a)));
            elbow.y-=h*(species==7?-.056f:.015f+.024f*cs(a));
            V twig=add(streetMix(elbow,end,.62f),mul(side,h*spread*(j%2?.86f:-.92f)));
            twig.y-=h*tall*.24f;
            streetLimb(fork,elbow,h*(.015f-.006f*f),h*.009f,bark);
            streetLimb(elbow,end,h*.0094f,h*.0038f,bark);
            streetLimb(elbow,twig,h*.0072f,h*.0026f,bark);
            float lit=.86f+.135f*f+.066f*sn(3.8f*j);
            streetSpray(end,h*spread,h*tall,a,tilt,c,lit);
            streetSpray(twig,h*spread*.73f,h*tall*.81f,a+.74f,tilt,c,lit*.94f);
            if(species==7&&j<7)streetWillow(end,a,h);
        }
        streetSpray(stem[7],h*(species==3?.083f:.14f),h*.143f,species,.14f,c,1);
        if(!species)for(int j=0;j<6;j++)
            streetBox(.596f*cs(j*4),.141f,.736f*sn(j*3),.133f,.033f,.088f,0xffc0cf);
    }
}
static void streetLamp(float x,float z,int sign,int withSign){
    streetItem("街灯",x,2.37f,z,2.42f,1.28f,700);
    items[total-1].sound=FX_METAL;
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
static void streetHouse(float x,float z,uint paint,uint tile){
    streetItem("三角屋根の家",x,3.9f,z,5.25f,7.64f,1590);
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
    streetWindow(1.396f,1.841f,3.019f,2.86f,1.589f,1);
    for(int j=-1;j<=1;j+=2){
        streetWindow(1.884f*j,4.406f,3.019f,1.84f,1.368f,1);
        for(int i=0;i<2;i++){
            streetBox(3.705f*j,1.841f+2.568f*i,.114f,.115f,1.531f,2.145f,0xf5f2db);
            streetBox(3.766f*j,1.841f+2.568f*i,.114f,.053f,1.313f,1.922f,0x5989a2);
        }
    }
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

/* The old front walk remains between hedges. The letter box and flowers
   break away independently of the already-absorbed building. */
static void streetPath(void){
    streetItem("花壇",2.706f,.524f,-5.22f,1.53f,.74f,590);
    items[total-1].sound=FX_LEAF;
    streetBox(0,.264f,0,3.686f,.345f,1.021f,0xad603e);
    streetBox(0,.427f,0,3.812f,.102f,1.147f,0xdf8558);
    streetBox(0,.472f,0,3.579f,.083f,.909f,0x704a34);
    for(int j=0;j<8;j++){
        float x=-1.526f+j*.436f,y=.826f+.106f*sn(j*4);
        streetRound(x,.602f,.174f*cs(j*3),.544f,.361f,.567f,j%2?0x70ae41:0x32885a);
        streetPole(x,.552f,0,x+.04f,y,.003f,.019f,.015f,0x467b36);
        streetRound(x+.04f,y,.016f,.262f,.206f,.236f,j%3==0?0xf86552:j%3==1?0xffbf34:0xfff3b2);
    }
    streetItem("生け垣",-3.675f,.567f,-8.361f,1.83f,1.09f,640);
    items[total-1].sound=FX_LEAF;
    streetBox(0,.293f,0,.943f,.409f,6.835f,0xada89b);
    for(int j=0;j<6;j++)
        streetSoft(0,.818f,-2.733f+j*1.097f,1.028f,.92f,1.163f,.316f,j%2?0x529744:0x4a8b53);
    streetItem("ポスト",-2.605f,.819f,-4.942f,1.6f,.94f,680);
    items[total-1].sound=FX_METAL;
    streetPole(0,.108f,0,0,.31f,0,.39f,.379f,0x534e4b);
    streetPole(0,.31f,0,0,1.383f,0,.288f,.288f,0xe24831);
    streetPole(0,1.383f,0,0,1.493f,0,.372f,.376f,0xc9342a);
    streetRound(0,1.462f,0,.726f,.292f,.726f,0xea5236);
    streetBox(0,1.13f,.312f,.481f,.229f,.159f,0xb93127);
    streetBox(0,1.135f,.393f,.379f,.101f,.021f,0x543536);
    streetBox(0,.767f,.289f,.272f,.237f,.046f,0xffeed3);
    streetBox(0,.819f,.317f,.159f,.029f,.015f,0xc64037);
    streetBox(0,.77f,.317f,.159f,.027f,.015f,0xc64037);
    streetBox(0,.721f,.317f,.031f,.089f,.015f,0xc64037);
}

static void streetStop(void){
    const uint navy=0x28495e;
    streetItem("バス停",-4.368f,1.457f,5.939f,1.98f,1.08f,710);
    items[total-1].sound=FX_METAL;
    streetPole(-1.548f,.119f,0,-1.548f,.278f,0,.359f,.294f,0x727f87);
    streetPole(-1.548f,.262f,0,-1.548f,2.614f,0,.069f,.056f,navy);
    streetPole(-1.548f,2.53f,-.059f,-1.548f,2.53f,.124f,.446f,.447f,0x178c95);
    streetPole(-1.548f,2.53f,.126f,-1.548f,2.53f,.157f,.355f,.355f,0xfff7dc);
    streetSoft(-1.548f,2.53f,.177f,.462f,.285f,.079f,.037f,navy);
    for(int j=-1;j<=1;j+=2){
        streetBox(-1.548f+j*.093f,2.584f,.226f,.149f,.122f,.025f,0xdbf4f4);
        streetPole(-1.548f+j*.119f,2.379f,.177f,-1.548f+j*.119f,2.379f,.243f,.054f,.054f,navy);
        streetBox(.17f+j*.94f,.37f,.044f,.124f,.501f,.571f,navy);
        streetBox(.17f+j*.94f,.758f,.302f,.124f,.737f,.093f,navy);
    }
    streetBox(-1.548f,1.506f,.084f,.574f,.814f,.079f,0xfff8de);
    for(int i=0;i<5;i++)streetBox(-1.548f,1.756f-i*.13f,.135f,.418f,i?.039f:.102f,.025f,i?0x98afb2:0xdd8061);
    for(int j=-1;j<=1;j++)streetBox(.17f,.62f,.189f*j,2.465f,.11f,.151f,0xc87a46);
    streetBox(.17f,1.03f,.327f,2.465f,.252f,.106f,0xde9b51);
    streetItem("信号機",9.173f,2.662f,-3.126f,3.19f,1.443f,780);
    items[total-1].sound=FX_METAL;
    streetPole(0,.128f,0,0,5.169f,0,.132f,.086f,0x546478);
    streetPole(0,4.641f,0,1.994f,4.641f,0,.082f,.078f,0x546478);
    streetSoft(2.05f,4.604f,.091f,1.583f,.613f,.253f,.106f,navy);
    for(int j=0;j<3;j++){
        float x=1.576f+j*.47f;
        streetPole(x,4.592f,.217f,x,4.592f,.271f,.195f,.183f,j==0?0x28e2a1:j==1?0x8d7742:0x9c403c);
        streetBox(x,4.818f,.29f,.383f,.039f,.216f,0x435063);
    }
}

/* Single-storey tiled cottage with a raised veranda and paper screens. */
static void streetCottage(float x,float z){
    const uint wood=0x905336,dark=0x39546c;
    streetItem("平屋",x,2.578f,z,4.97f,6.71f,1330);
    streetBox(0,.391f,0,8.647f,.615f,6.083f,0xc2b198);
    streetBox(0,1.991f,-.263f,8.342f,2.925f,5.381f,0xf4dfb8);
    streetGable(0,4.399f,-.284f,8.338f,1.907f,5.417f,0xe7ccaa);
    streetBox(0,3.378f,-.093f,9.236f,.266f,6.674f,wood);
    streetGable(0,4.538f,-.13f,9.467f,2.192f,6.761f,dark);
    streetPole(0,5.644f,-3.679f,0,5.644f,3.429f,.159f,.158f,0x273b50);
    for(int s=-1;s<=1;s+=2){
        for(int i=0;i<5;i++){
            float u=.338f+i*.946f;
            streetPole(s*u,5.644f-.463f*u,-3.529f,s*u,5.644f-.463f*u,3.277f,.046f,.048f,0x506374);
        }
        streetBox(1.942f*s,1.887f,2.51f,3.492f,2.194f,.164f,0xbad5cf);
        for(int j=0;j<3;j++)
            streetBox(s*1.942f,1.143f+j*.684f,2.611f,3.515f,.066f,.072f,wood);
        streetBox(s*3.984f,1.935f,3.017f,.181f,2.807f,.196f,wood);
    }
    for(int i=-6;i<=6;i++)
        streetBox(i*.618f,1.879f,2.641f,i%3?.071f:.136f,2.327f,.089f,wood);
    streetBox(0,.639f,3.049f,8.527f,.198f,1.351f,wood);
    streetBox(0,.269f,3.831f,2.548f,.333f,1.122f,0xb2a18b);
    streetRound(-3.537f,.603f,4.043f,1.982f,1.058f,1.471f,0x3b915b);
    streetRound(3.663f,.531f,3.804f,1.235f,.875f,1.154f,0x789d3d);
}
static void streetVilla(float x,float z){
    const uint cream=0xf9edcf,warm=0xbc794a,glass=0x45839a;
    streetItem("テラスハウス",x,3.693f,z,6.26f,8.38f,1540);
    streetBox(0,1.811f,0,9.14f,3.511f,6.744f,cream);
    streetBox(0,3.507f,0,9.683f,.304f,7.018f,0x9d836d);
    streetBox(1.29f,5.123f,-.31f,6.285f,3.112f,5.641f,cream);
    streetBox(1.253f,6.739f,-.216f,6.811f,.392f,6.435f,cream);
    streetBox(1.243f,6.941f,-.209f,6.293f,.164f,5.935f,0x879ca0);
    streetBox(-2.122f,3.579f,3.172f,1.805f,6.978f,.793f,warm);
    for(int j=0;j<6;j++)
        streetBox(-2.836f+j*.281f,3.61f,3.596f,.094f,6.936f,.093f,0x92543a);
    streetWindow(1.595f,5.156f,2.567f,4.514f,2.129f,0);
    streetWindow(2.686f,1.911f,3.397f,2.592f,2.532f,0);
    streetBox(.116f,1.695f,3.409f,1.878f,2.946f,.144f,warm);
    streetBox(.693f,1.582f,3.526f,.068f,1.194f,.093f,0xffc571);
    streetBox(-3.626f,1.864f,3.393f,1.256f,2.383f,.083f,glass);
    streetBox(1.736f,3.593f,3.336f,5.929f,.211f,1.508f,cream);
    streetBox(1.736f,4.19f,4.034f,5.929f,.98f,.124f,0x7dbbc1);
    streetBox(1.736f,4.73f,4.034f,6,.092f,.137f,0x35495d);
    for(int j=-2;j<=2;j++)
        streetBox(1.743f+j*1.433f,4.198f,4.103f,.066f,1.088f,.074f,0x35495d);
    for(int s=-1;s<=1;s+=2){
        streetBox(4.589f*s,1.827f,0,.102f,1.819f,3.881f,glass);
        streetBox(-3.138f,3.998f,2.037f*s,2.197f,.662f,.497f,0x789f4c);
    }
    streetBox(-3.267f,.489f,4.337f,2.096f,.747f,.628f,0x739a48);
    for(int j=0;j<3;j++)streetBox(.121f,.342f-j*.079f,3.648f+j*.401f,2.216f,.171f,.437f,0xdad6c7);
}

static void streetCafe(float x,float z){
    streetItem("カフェ",x,3.9f,z,8.5f,9.68f,1530);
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

/* Two low shops with signs readable by silhouette at street level. */
static void streetBakery(float x,float z){
    const uint teal=0x28796d,brown=0x95532f;
    streetItem("パン屋",x,2.929f,z,6.76f,7.25f,1340);
    streetBox(0,2.13f,0,8.633f,4.097f,6.218f,0xffe3a9);
    streetBox(0,4.203f,0,9.135f,.376f,6.794f,brown);
    streetGable(0,5.39f,0,9.347f,2.312f,6.977f,0xc55a3b);
    for(int s=-1;s<=1;s+=2){
        streetWindow(2.321f*s,1.788f,3.167f,2.419f,2.12f,0);
        streetBox(2.321f*s,.617f,3.461f,2.634f,.348f,.696f,brown);
        for(int j=0;j<4;j++)
            streetRound(2.321f*s+.58f*(j-1.5f),.935f,3.577f,.517f,.338f,.413f,j%2?0xeabd62:0xd78a3b);
    }
    streetBox(0,1.671f,3.171f,1.74f,3.146f,.189f,teal);
    streetBox(0,2.129f,3.269f,1.241f,1.666f,.123f,0x95c3bc);
    streetBox(0,3.339f,3.544f,8.9f,.214f,.963f,teal);
    streetBox(0,3.176f,4.006f,8.9f,.187f,.145f,0xf7d082);
    streetBox(0,4.736f,3.614f,4.287f,1.645f,.274f,teal);
    streetSoft(0,4.729f,3.861f,2.36f,.981f,.391f,.19f,0xffc269);
    for(int j=-1;j<=1;j++)
        streetPole(.54f*j-.13f,4.942f,4.058f,.54f*j+.09f,4.568f,4.058f,.064f,.073f,brown);
    streetBox(3.621f,5.011f,-1.197f,.809f,2.323f,.798f,0xa25b46);
}
static void streetGelato(float x,float z){
    const uint mint=0x3db6a4;
    streetItem("アイス屋",x,2.967f,z,5.55f,6.123f,1160);
    streetSoft(0,1.872f,0,6.36f,3.567f,5.418f,.426f,mint);
    streetBox(0,1.947f,2.74f,5.539f,1.717f,.159f,0x274658);
    streetBox(0,1.084f,3.037f,5.938f,.221f,.922f,0xffecc4);
    streetBox(0,3.341f,2.92f,6.52f,.207f,1.266f,0xfff1da);
    for(int j=-4;j<=4;j++){
        streetBox(.711f*j,3.182f,3.477f,.707f,.319f,.286f,j%2?0xf6e5bd:0xf37280);
        streetBox(.572f*j,1.338f,2.964f,.498f,.302f,.399f,j%2?0xffdec7:0xec98ac);
    }
    streetSoft(0,3.698f,0,6.785f,.37f,5.938f,.18f,0xffefcb);
    streetPole(0,3.884f,.079f,0,5.584f,.079f,.206f,.931f,0xe29240);
    streetPole(0,5.464f,.079f,0,5.639f,.079f,.983f,.986f,0xffca79);
    streetRound(-.351f,5.917f,.079f,1.472f,1.345f,1.661f,0xff88a5);
    streetRound(.412f,6.076f,.053f,1.39f,1.499f,1.558f,0xffedbd);
    streetRound(.209f,6.857f,.054f,.412f,.427f,.436f,0xe84142);
}

/* White clipped corner entrance, alternating wards, and red cross signs. */
static void streetClinic(float x,float z){
    const uint stone=0xf7f2de, blue=0x6fa5b6,red=0xd94849;
    streetItem("病院",x,9.54f,z,13.74f,17.45f,1840);
    streetBox(0,8.64f,0,12.149f,17.124f,8.48f,stone);
    streetBox(-4.257f,9.38f,.568f,3.726f,18.628f,8.924f,0xd2e5de);
    streetBox(1.69f,17.391f,-.181f,8.98f,.459f,8.931f,stone);
    streetBox(1.69f,17.619f,-.187f,8.417f,.243f,8.463f,0x8ca4a2);
    for(int j=0;j<5;j++){
        float y=2.132f+3.383f*j;
        for(int i=0;i<4;i++){
            streetBox(-1.254f+1.983f*i,y,4.274f,1.383f,1.92f,.142f,blue);
            streetBox(-1.254f+1.983f*i,y+.273f,4.369f,1.489f,.104f,.104f,stone);
        }
        for(int s=-1;s<=1;s+=2){
            streetBox(6.126f*s,y,.061f,.148f,1.776f,5.939f,blue);
            streetBox(6.191f*s,y-.889f,.061f,.339f,.141f,6.22f,0x9db7b9);
        }
    }
    streetBox(-4.275f,8.421f,5.032f,1.973f,11.476f,.227f,blue);
    streetBox(-4.274f,16.418f,5.042f,.851f,2.892f,.371f,red);
    streetBox(-4.274f,16.418f,5.051f,2.892f,.851f,.384f,red);
    streetBox(0,3.457f,5.451f,6.481f,.396f,2.786f,0x259995);
    streetBox(0,1.74f,4.463f,3.61f,3.291f,.34f,0x45768e);
    for(int s=-1;s<=1;s+=2)streetBox(s*2.711f,1.766f,6.412f,.24f,3.352f,.26f,stone);
    streetPole(1.53f,17.762f,0,1.53f,17.923f,0,3.487f,3.487f,0x596c78);
    for(int s=-1;s<=1;s+=2)streetBox(1.53f+s,17.939f,0,.372f,.05f,3.595f,0xffffff);
    streetBox(1.53f,17.943f,0,2.327f,.058f,.384f,0xffffff);
}

static void streetHotel(float x,float z){
    const uint ivory=0xffebca,glass=0x377892;
    streetItem("円形ホテル",x,13.911f,z,19.956f,23.037f,2120);
    streetPole(0,.069f,0,0,26.667f,0,5.626f,5.114f,glass);
    for(int j=1;j<=8;j++){
        float r=5.946f-j*.058f;
        streetPole(0,3.301f*j-.291f,0,0,3.301f*j,0,r,r,ivory);
    }
    for(int j=0;j<12;j++){
        float a=j*TAU/12,u=sn(a),w=cs(a);
        streetPole(u*5.633f,.076f,w*5.633f,u*5.131f,26.76f,w*5.131f,.116f,.111f,ivory);
    }
    streetPole(0,26.629f,0,0,27.288f,0,6.136f,6.313f,0xc98551);
    streetPole(0,27.292f,0,0,29.973f,0,3.071f,3.491f,0x5595a1);
    streetPole(0,29.97f,0,0,30.499f,0,4.11f,4.07f,ivory);
    streetPole(0,30.496f,0,0,33.307f,0,.222f,.097f,ivory);
    streetBox(.693f,32.711f,0,1.336f,1.109f,.113f,0xf05849);
    streetBox(0,3.671f,5.527f,5.558f,.431f,2.39f,0xc8824e);
    streetBox(0,1.767f,5.532f,3.111f,3.447f,.418f,0x3e5264);
    streetBox(0,.137f,6.381f,3.688f,.103f,1.557f,0xc97352);
}

static void streetResidences(float x,float z){
    streetItem("マンション",x,14.052f,z,21.472f,25.2f,2140);
    streetBox(0,13.776f,-.58f,12.097f,27.397f,9.166f,0xdfb182);
    streetBox(0,14.267f,-3.732f,4.642f,28.379f,4.177f,0xa56747);
    for(int j=0;j<9;j++){
        float y=.537f+3.008f*j;
        streetBox(0,y+1.038f,4.073f,11.48f,2.167f,.275f,0x487382);
        streetBox(0,y-.098f,4.634f,12.518f,.269f,1.703f,0xffebcb);
        streetBox(0,y+.428f,5.448f,12.511f,.976f,.168f,0xd59064);
        streetBox(0,y+.97f,5.448f,12.586f,.134f,.212f,0x5c5153);
        for(int s=-1;s<=1;s+=2){
            streetBox(s*6.061f,y+.987f,-.219f,.151f,1.29f,6.632f,0x6e8e9d);
            if((j+s+1)%3==0)streetBox(s*3.977f,y+1.13f,5.153f,2.179f,.56f,.469f,0x67a34d);
        }
    }
    for(int j=-2;j<=2;j++)
        streetBox(3.021f*j,13.872f,4.629f,.268f,27.485f,1.608f,0xf9dbb3);
    streetBox(0,27.638f,0,12.79f,.492f,11.471f,0xffefd8);
    streetPole(1.431f,28.066f,.09f,1.431f,30.52f,.09f,1.653f,1.654f,0xc4d2d3);
    for(int j=-1;j<=1;j++)streetBox(-3.078f,28.278f,2.947f*j,2.026f,.836f,1.362f,0xd0cdc3);
}

/* Ribbon glazing wraps each storey. Horizontal parapets and vertical
   mullions are continuous elements rather than collections of cubes. */
static void streetOffice(float x,float z,float h,float w,int floors,int variant){
    int tall=h>20;
    streetItem(tall?"高層ビル":"オフィスビル",x,h*.505f,z,tall?20:11.5f,tall?27:15.6f,tall?2120:1790);
    uint wall=variant?0xe8dfcb:0xd1e0e2;
    uint sky=variant?0x62909e:0x517e9e;
    uint deep=variant?0x34576e:0x315673;
    float d=w*.834f,pitch=h/floors;
    streetBox(0,h*.5f+.063f,0,w,h,d,wall);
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
    int style=floors%4;
    uint trim=style==0?0x93aeba:style==1?0xf4e2d1:style==2?0xc5d4d6:0xeaba74;
    streetBox(x,h*.5f+.089f,z,w,h,d,glass);
    for(int j=1;j<=floors;j++){
        float y=h*j/floors;
        if(style!=3||j%3==0||j==floors)
            streetBox(x,y,z,w+.287f,style==1?.66f:.374f,d+.286f,trim);
        if(style==1||style==0)
            streetBox(x,y-.934f,z,w+.115f,.346f,d+.115f,0x82adc1);
    }
    if(style==3||style==0)for(int i=-2;i<=2;i++)
        streetBox(x+i*w*.22f,h*.501f,z,.172f,h,d+.478f,trim);
    if(style!=3)for(int s=-1;s<=1;s+=2)
        streetBox(x+w*.432f*s,h*.5f,z,.342f,h,d+.302f,0xf2ead7);
    streetBox(x,h+.234f,z,w-.213f,.317f,d-.213f,0x92a2ad);
    streetBox(x+.104f*w,h+.736f,z-.065f*d,.442f*w,1.397f,.346f*d,0xb4bec2);
    if(style==1)streetPole(x-.205f*w,h+.317f,z,x-.205f*w,h+2.145f,z,.848f,.847f,0xe4ddd7);
    if(style==3)streetBox(x,h+1.573f,z,.533f*w,.237f,.546f*d,trim);
}
static void streetDistrict(int center){
    if(center){
        streetItem("都心街区",0,24,-49,48,53,2580);
        hub=total-1;
        streetBox(0,.229f,0,18.873f,.328f,28.71f,0xbac4c3);
        streetBlock(0,-.555f,12.773f,10.713f,32,0x3e738a,10);
        streetBlock(0,-.583f,9.815f,8.708f,42,0x689eae,14);
        streetBlock(0,-.76f,6.882f,5.99f,48.615f,0x82b3bc,16);
        /* The top span steps out to form a glazed observation deck. */
        streetPole(0,47.391f,-.76f,0,48.553f,-.76f,4.822f,5.69f,0xd8a052);
        streetPole(0,48.553f,-.76f,0,50.332f,-.76f,5.433f,5.157f,0x37718f);
        streetPole(0,50.332f,-.76f,0,51.069f,-.76f,5.682f,4.309f,0xffdb88);
        streetPole(0,51.069f,-.76f,0,52.039f,-.76f,4.295f,1.293f,0xf4eee5);
        streetPole(0,48.9f,-.76f,0,55.778f,-.76f,.583f,.126f,0xf0e7d5);
        streetRound(0,55.945f,-.76f,.594f,.594f,.594f,0xff5843);
        for(int s=-1;s<=1;s+=2){
            streetBlock(s*5.03f,9.146f,6.72f,6.479f,s<0?18:22,0x668595,s<0?6:7);
            streetBlock(s*4.485f,-10.078f,7.312f,7.133f,s<0?31:26,0x638eac,s<0?10:8);
        }
    }else{
        streetItem("中心街",31.5f,17.5f,-43,32,39,2380);
        streetBox(0,.228f,0,26.17f,.316f,28.876f,0xabbbb5);
        streetBlock(-5.737f,.71f,11.421f,10.783f,34.4f,0x496e92,11);
        streetBlock(6.085f,-1.325f,8.881f,10.923f,24.8f,0x5d9c9b,8);
        streetBlock(-5.541f,10.675f,10.48f,5.817f,11.5f,0xb4755c,4);
        /* A clock hall and pointed copper spire in the older quarter. */
        streetBlock(6.441f,9.131f,9.12f,8.387f,16.5f,0xb9765d,5);
        streetBox(6.441f,12.433f,12.397f,4.68f,24.821f,4.07f,0xebbd86);
        streetBox(6.441f,24.727f,12.397f,5.079f,.59f,4.556f,0xffeac1);
        streetPole(6.441f,24.991f,12.397f,6.441f,30.365f,12.397f,2.709f,.25f,0x328676);
        streetPole(6.441f,21.355f,14.384f,6.441f,21.355f,14.578f,1.764f,1.755f,0x5a5051);
        streetPole(6.441f,21.355f,14.578f,6.441f,21.355f,14.64f,1.503f,1.501f,0xffedc8);
        streetPole(6.441f,21.355f,14.719f,6.061f,22.55f,14.719f,.092f,.084f,0x354254);
        streetPole(6.441f,21.355f,14.719f,7.417f,21.833f,14.719f,.123f,.112f,0x354254);
        streetBlock(-5.685f,-9.5f,10.086f,7.423f,24.5f,0x718599,8);
        streetBlock(5.477f,-10.144f,9.966f,5.411f,29.5f,0x487e9e,10);
    }
}

static void buildCity(void){
    streetGrid();
    streetCoupe(4,-.15f);
    streetBus(-4.804f,2.967f);
    streetTaxi(19.301f,-17.13f);
    streetDelivery(-29.873f,-.21f);
    streetTree(-4.971f,-3.107f,4.678f,0);
    streetTree(5.934f,-3.15f,5.083f,1);
    streetTree(-7.674f,6.29f,5.174f,2);
    streetTree(7.824f,6.22f,6.051f,3);
    streetTree(18.98f,-3.174f,4.97f,4);
    streetTree(-18.94f,-3.36f,4.98f,5);
    streetTree(23.81f,-22.96f,6.231f,6);
    streetTree(-21.36f,-22.98f,5.24f,7);
    streetPath();
    streetStop();
    streetLamp(-7.964f,-3.048f,1,1);
    streetLamp(7.993f,-3.044f,1,0);
    streetLamp(-16.969f,5.511f,-1,0);
    streetLamp(16.984f,-14.37f,-1,1);
    streetHouse(-24.775f,-8.702f,0xe6eee5,0x387b87);
    streetCottage(-35.573f,-8.646f);
    streetVilla(35.941f,-8.597f);
    streetCafe(24.977f,-8.979f);
    streetBakery(-46.541f,-8.813f);
    streetGelato(46.462f,-8.167f);
    streetOffice(0,-28.357f,16.2f,10.716f,5,0);
    streetClinic(-24.913f,-29.243f);
    streetResidences(-25.398f,-43.272f);
    streetHotel(-40.824f,-31.827f);
    streetDistrict(0);
    streetDistrict(1);
}
#endif
