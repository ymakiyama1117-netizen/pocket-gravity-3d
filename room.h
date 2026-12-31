/* A furnished room in centimetres. Coordinates after each item() call are
   local to the object, including the details that break off with it. */
static void roomRod(V a,V b,float ra,float rb,uint color){
    rod(a.x,a.y,a.z,b.x,b.y,b.z,ra,rb,color);
}

/* Horizontal pencil, rotated across the desktop. The stamp lies tangent
   to the painted barrel on the side facing the viewer. */
static V pencilPoint(float along,float down,float radius){
    float side=.78f*radius+.626f*down;
    return v(.97f*along+.243f*side,.626f*radius-.78f*down,-.243f*along+.97f*side);
}
static void pencilBand(float a,float b,float r,float s,uint color){
    roomRod(pencilPoint(a,0,0),pencilPoint(b,0,0),r,s,color);
}
static void roomPencil(void){
    item("鉛筆",-.6f,.41f,-4.2f,1,2.7f,900);
    items[total-1].sound=FX_PENCIL;
    pencilBand(-8.5f,-8.08f,.012f,.104f,0x282739);
    pencilBand(-8.08f,-6.48f,.104f,.393f,0xf6c689|WOOD);
    pencilBand(-6.48f,6.40f,.394f,.394f,0xffb20a);
    pencilBand(5.97f,6.07f,.397f,.397f,0x263d49);
    pencilBand(6.13f,6.18f,.397f,.397f,0x263d49);
    pencilBand(6.39f,7.61f,.406f,.406f,0xc3ced6);
    for(int i=0;i<4;i++){
        float a=6.46f+.15f*i+.52f*(i>=2);
        pencilBand(a,a+.052f,.416f,.416f,0x728698);
        pencilBand(a+.052f,a+.084f,.416f,.416f,0xf6f7ee);
    }
    pencilBand(7.6f,8.34f,.36f,.36f,0xff8284);
    pencilBand(8.34f,8.45f,.36f,.29f,0xff9793);
    static const signed char hb[][4]={
        {0,-4,0,4},{5,-4,5,4},{0,0,5,0},
        {9,-4,9,4},{9,-4,13,-4},{13,-4,14,-3},{14,-3,14,-1},
        {14,-1,13,0},{13,0,9,0},{13,0,14,1},{14,1,14,3},{14,3,13,4},{13,4,9,4}
    };
    for(int i=0;i<13;i++){
        const signed char *p=hb[i];
        roomRod(pencilPoint(4.88f+.041f*p[0],.038f*p[1],.393f),
                pencilPoint(4.88f+.041f*p[2],.038f*p[3],.393f),.021f,.021f,0x493723);
    }
}

static V markerPoint(float along,float up){
    return v(.892f*along,up,.452f*along);
}
static void roomStationery(void){
    item("消しゴム",6,.65f,4,2,2.3f,720);
    items[total-1].sound=FX_RUBBER;
    roundbox(0,0,0,5.2f,1.22f,2.35f,.22f,0xfffbeb);
    roundbox(.36f,0,0,3.45f,1.30f,2.44f,.12f,0x2c62cc);
    box(.64f,.653f,0,1.85f,.023f,2.28f,0xfaf5eb);
    box(.64f,0,1.223f,1.85f,1.12f,.02f,0xfaf5eb);
    for(int k=0;k<3;k++){
        float x=-1.06f+.18f*k;
        box(x,.65f,0,.082f,.028f,2.35f,0x91e2fb);
        box(x,0,1.22f,.082f,1.18f,.018f,0x91e2fb);
    }
    box(.64f,.68f,-.38f,1.16f,.015f,.38f,0x233662);
    box(.64f,.68f,.15f,1.16f,.015f,.09f,0x233662);
    box(.53f,.68f,.38f,.94f,.015f,.09f,0x233662);

    item("マーカー",-8.5f,.7f,5,2.5f,3.5f,800);
    items[total-1].sound=FX_PLASTIC;
    roomRod(markerPoint(-6.22f,0),markerPoint(-5.84f,0),.5f,.63f,0x13b2b2);
    roomRod(markerPoint(-5.84f,0),markerPoint(2.32f,0),.63f,.64f,0xfffcf4);
    roomRod(markerPoint(-5.48f,0),markerPoint(-5.15f,0),.64f,.64f,0x1eaeae);
    roomRod(markerPoint(-3.9f,0),markerPoint(-1.1f,0),.639f,.645f,0x96e4de);
    roomRod(markerPoint(2.22f,0),markerPoint(2.48f,0),.68f,.68f,0x19667c);
    roomRod(markerPoint(2.46f,0),markerPoint(6.02f,0),.70f,.70f,0x18bab4);
    roomRod(markerPoint(6.02f,0),markerPoint(6.22f,0),.70f,.51f,0x13959d);
    roomRod(markerPoint(5.62f,.64f),markerPoint(5.5f,.97f),.16f,.16f,0x0c9a9b);
    roomRod(markerPoint(5.5f,.96f),markerPoint(2.65f,.91f),.16f,.10f,0x0c9a9b);

    item("ノート",-20,.65f,-13,3.5f,5.7f,1000);
    items[total-1].sound=FX_PAPER;
    roundbox(0,-.565f,0,20.6f,.17f,26,.08f,0x175d70);
    roundbox(0,0,0,20.22f,1.04f,25.62f,.28f,0xfff8dd);
    roundbox(0,.565f,0,20.6f,.17f,26,.08f,0x25819b);
    roundbox(-9.98f,0,0,.78f,1.31f,26,.34f,0x164065);
    box(8.15f,.66f,0,.66f,.06f,25.92f,0x123b59);
    box(8.15f,0,13,.66f,1.33f,.06f,0x123b59);
    box(.45f,.66f,-3,11.55f,.05f,7.1f,0xfcebd0);
    for(int i=0;i<3;i++) box(.45f,.7f,-3+1.42f*i,8.8f,.048f,.083f,0x68878a);
    box(.45f,.70f,-4.8f,5.8f,.06f,.5f,0x27586e);
    for(int i=0;i<3;i++){
        static const uint tabs[]={0xf96969,0xfcb633,0x7ec976};
        roundbox(10.17f,.27f-.23f*i,2.2f+3.15f*i,2.9f,.084f,2.26f,.038f,tabs[i]);
    }

    item("マグカップ",15.5f,4.8f,-15.5f,4.8f,8.8f,1200);
    items[total-1].sound=FX_CHINA;
    rod(0,-4.8f,0,0,-4.48f,0,5.25f,5.25f,0xa77647|WOOD);
    rod(0,-4.48f,0,0,-4.12f,0,3.4f,3.94f,0xc74736);
    rod(0,-4.12f,0,0,4.42f,0,3.94f,4.23f,0xed674c);
    rod(0,4.4f,0,0,4.78f,0,4.24f,4.22f,0xfff5db);
    rod(0,4.774f,0,0,4.8f,0,3.77f,3.77f,0xa55b35);
    rod(0,4.8f,0,0,4.826f,0,3.56f,3.56f,0x583124);
    ball(-1.8f,4.83f,-1.94f,1.4f,.035f,.22f,0xffd7ab);
    ball(-2.47f,4.83f,-1.4f,.3f,.04f,.3f,0xffd7ab);
    for(int i=0;i<12;i++){
        float a=i*PI/12,b=(i+1)*PI/12;
        V p=v(3.75f+2.97f*sn(a),.3f+2.88f*cs(a),0);
        V q=v(3.75f+2.97f*sn(b),.3f+2.88f*cs(b),0);
        roomRod(p,q,.57f,.57f,0xed674c);
        if(i)ball(p.x,p.y,p.z,1.14f,1.14f,1.14f,0xed674c);
    }
}

static void roomBook(float x,float y,float z,float w,float h,float d,uint cover){
    roundbox(x,y+.16f,z,w,.32f,d,.15f,cover);
    roundbox(x,y+h*.5f,z,w-.54f,h-.56f,d-.54f,.2f,0xfff0cf);
    roundbox(x,y+h-.16f,z,w,.32f,d,.15f,cover);
    roundbox(x-w*.5f+.4f,y+h*.5f,z,.89f,h,d,.42f,cover);
}

/* Four splayed legs. Positions are measured at the narrow top footprint. */
static void roomLegs(float x,float z,float y,float floorY,float spread,float r,uint c){
    for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
        rod((x+spread)*i,floorY,(z+spread)*j,x*i,y,z*j,r*.68f,r,c);
}
static void roomDesk(void){
    item("本の山",41,4.5f,-18,7.3f,11.8f,1300);
    items[total-1].sound=FX_PAPER;
    roomBook(0,-4.5f,0,22,3.1f,28,0x376794);
    roomBook(1,-1.4f,.2f,20,2.55f,26,0xe46145);
    roomBook(-.8f,1.15f,.7f,17,3.35f,23,0xf8b642);
    box(-1,4.51f,-2,11,.05f,6,0xfff3d8);
    box(-1,4.55f,-2.95f,7.3f,.06f,.85f,0x753b32);
    box(-1,4.55f,-1,4.8f,.06f,.4f,0xa25d41);
    box(2,2.87f,12.7f,1.35f,.08f,3.28f,0xd85349);

    item("デスクライト",-42,18,-20,10,15,1400);
    items[total-1].sound=FX_METAL;
    rod(0,-18,0,0,-16.3f,0,8.3f,7.8f,0x277f86);
    rod(0,-16.3f,0,0,-15.5f,0,7.8f,5.4f,0x38a4aa);
    rod(0,-15.5f,0,0,-13,0,1.62f,1.62f,0x264557);
    rod(4,-16,0,4,-15.2f,0,1,1,0xfff1c8);
    for(int s=-1;s<=1;s+=2){
        rod(0,-14,s,-7,5,s,.64f,.64f,0x435a6c);
        rod(-7,5,s,1,20,s,.64f,.64f,0x435a6c);
    }
    rod(-7,5,-2,-7,5,2,1.68f,1.68f,0x20757d);
    rod(-7,5,2,-7,5,2.35f,.85f,.85f,0xffbd53);
    rod(.9f,19.8f,0,4,16,0,2.5f,2.5f,0x225264);
    rod(3,17,0,9.2f,9.4f,0,3.42f,8.22f,0x28a6ac);
    rod(9.2f,9.4f,0,9.45f,9.1f,0,8.26f,8.26f,0x22666e);
    rod(9.45f,9.1f,0,9.55f,9,0,7.86f,7.86f,0xffdf88);
    ball(9.53f,9,0,6.5f,6.5f,6.5f,0xfff7c7);

    item("椅子",21,-25,49,15,23,1400);
    items[total-1].sound=FX_WOOD;
    roomLegs(17,15,-4,-47,3.3f,2.55f,0xa87046|WOOD);
    roundbox(0,-4,0,43,4.8f,40,2.4f,0xbe8251|WOOD);
    roundbox(0,-.5f,-1,41,5.2f,36,2.55f,0x619c89);
    for(int i=-1;i<=1;i+=2){
        rod(i*18,-4,16,i*18,34,21,2.1f,1.9f,0xb4794b|WOOD);
        rod(i*17,-28,-16,i*17,-28,16,1.1f,1.1f,0x955a35|WOOD);
    }
    roundbox(0,30,20,44,16,5,2.4f,0xbd8350|WOOD);
    roundbox(0,30,17,40,12,4,1.95f,0x619c89);
    for(int i=-1;i<=1;i+=2)ball(i*18,30,22.5f,1.7f,1.7f,.55f,0x814d2d|WOOD);

    item("机",0,-36,0,22,34,1800);
    items[total-1].sound=FX_WOOD;
    roundbox(0,34,0,130,4,72,1.6f,0xe7b778|WOOD);
    roomLegs(57,28,32,-36,3.4f,3.35f,0xb7804b|WOOD);
    for(int i=-1;i<=1;i+=2)box(57*i,27,0,3,10,56,0xb97e47|WOOD);
    box(0,27,-28,114,10,3,0xb97e47|WOOD);
    box(0,27,28,112,10,3,0x855a3c|WOOD);
    for(int i=-1;i<=1;i+=2){
        roundbox(i*27,27,30.5f,53.5f,9.35f,3,.81f,0xd79c60|WOOD);
        rod(i*27,27,32,i*27,27,34,.84f,.84f,0x8e6138);
        ball(i*27,27,34,4,4,2.1f,0xd49844);
    }
}

static void roomPlant(void){
    item("観葉植物",-150,-19,-143,27,29,1700);
    items[total-1].sound=FX_LEAF;
    rod(0,-53,0,0,-50,0,17,19,0xc76644);
    rod(0,-50,0,0,-23,0,13,18.5f,0xe78158);
    rod(0,-25,0,0,-21,0,19,19,0xf1a06b);
    rod(0,-21,0,0,-20.8f,0,17.25f,17.25f,0x59432c);
    rod(0,-21,0,2,46,0,1.52f,.65f,0x658343);
    static const uint leaves[]={0x318563,0x569947,0x22836e,0x7ab548};
    for(int i=0;i<22;i++){
        float a=i*2.399f,t=i/22.f,dist=23-12*t;
        V dir=v(cs(a),0,sn(a));
        V root=v(2*t,-12+t*53,0);
        V start=add(root,add(mul(dir,dist*.53f),v(0,12,0)));
        V mid=add(start,add(mul(dir,11),v(0,5+2*sn(i*4),0)));
        V tip=add(mid,add(mul(dir,11),v(0,-6+11*t,0)));
        roomRod(root,start,.69f,.47f,0x638d3a);
        roomRod(start,mid,.54f,4.65f,leaves[i%4]);
        roomRod(mid,tip,4.65f,.36f,leaves[i%4]);
    }
}

static void roomFurniture(void){
    item("スツール",-108,-50,-38,26,25,1300);
    items[total-1].sound=FX_WOOD;
    roomLegs(11,11,1,-22,4,2.4f,0xac703e|WOOD);
    rod(0,-2,0,0,2,0,21,22,0x995832|WOOD);
    rod(0,1,0,0,16,0,23,23,0xe59936);
    rod(0,13,0,0,14,0,23.5f,23.5f,0xffc353);
    ball(0,16,0,46,11.5f,46,0xffb949);
    ball(0,21.39f,0,4,1.5f,4,0xc87629);

    roomPlant();

    item("フロアライト",97,9,-149,35,32,1300);
    items[total-1].sound=FX_METAL;
    rod(0,-81,0,0,-77,0,18,16,0x475a56);
    rod(0,-77,0,0,-71,0,8,3,0xb68036);
    rod(0,-71,0,0,62,0,1.66f,1.66f,0xb77d38);
    rod(0,38,0,0,51,0,4,4,0x725437);
    rod(0,46,0,0,81,0,22,15,0xffe4a4);
    rod(0,45,0,0,46,0,22.3f,22.3f,0xe5aa54);
    rod(0,80,0,0,81,0,15.4f,15.4f,0xe5aa54);
    rod(0,44.8f,0,0,45,0,21.4f,21.4f,0xfff2c2);
    rod(8,45,0,8,23,0,.36f,.36f,0x996732);
    ball(8,23,0,3.2f,4.4f,3.2f,0xd1a955);

    item("ローテーブル",-5,-52,-79,39,42,1500);
    items[total-1].sound=FX_WOOD;
    roomLegs(38,14,14,-19,4.8f,3.2f,0x965b33|WOOD);
    roundbox(0,16,0,99,5.7f,48,2.8f,0xc38b53|WOOD);
    roundbox(0,-5,0,80,3,31,1.44f,0xae7043|WOOD);
    rod(17,18.85f,0,17,20,0,7,7.4f,0xfef4d8);
    rod(17,20,0,17,25,0,7.4f,14,0xe7f5ee);
    rod(17,25,0,17,25.3f,0,13,13,0x8ab9b3);
    for(int i=0;i<5;i++){
        float a=i*TAU/5,x=17+7*cs(a),z=7*sn(a);
        ball(x,26,z,8.2f,7.9f,8.2f,i==1?0x94bb49:0xff9724);
        rod(x,29,z,x+.68f,30.66f,z,.37f,.31f,0x684d28);
    }
    ball(17,29,0,8.6f,8.3f,8.6f,0xdf493e);
    rod(17,32,0,17,34.3f,0,.32f,.32f,0x595232);
    roomBook(-24,18.85f,2,24,2.55f,31,0x345c7a);
}

static void roomShelf(void){
    item("本棚",175,0,-186,50,51,2100);
    items[total-1].sound=FX_WOOD;
    const uint oak=0xb77d4a|WOOD, birch=0xd29d64|WOOD;
    box(0,1,-17,94,141,2,0x895737|WOOD);
    for(int i=-1;i<=1;i+=2)roundbox(45.5f*i,0,0,3,144,37,.7f,oak);
    for(int i=0;i<5;i++)roundbox(0,-69+34.8f*i,0,91,3.2f,37,.7f,birch);
    for(int i=-1;i<=1;i+=2){
        roundbox(21.85f*i,-51.6f,16,42.75f,30.2f,4,.98f,birch);
        ball(7*i,-51.6f,19,3.7f,3.7f,3.28f,0x634630);
    }
    static const uint bindings[]={
        0x375f77,0xf8bc51,0xe9dbb6,0xcc5343,0x699487,0xf9f0df,0x427da0,0xee894f
    };
    for(int row=0;row<3;row++){
        float x=-42;
        for(int j=0;j<(row==0?14:7);j++){
            float w=4+(j*3+row)%5,h=21+(j*5+3*row)%10,y=-32.6f+row*34.8f;
            float z=.72f*((j+row)%3);
            if(x+w>43)break;
            roundbox(x+w/2,y+h/2,z,w,h,26,.54f,bindings[(3*j+5*row)%8]);
            box(x+w/2,y+h-4,13.1f+z,w-.48f,1,.25f,0xffe4bb);
            box(x+w/2,y+3,13.1f+z,w-1,.6f,.25f,0xeac182);
            x+=w+.21f;
        }
    }
    roomBook(25,2.2f,0,28,5,22,0xa34f44);
    roomBook(23,7.2f,0,27,4,22,0xf2b953);
    roomBook(24,11.2f,0,22,5,21,0x4e8e80);
    /* Small vintage tabletop radio */
    roundbox(24,47,3,34,20,15,2.8f,0x304f56);
    roundbox(24,47,9,32,18,5,1.8f,0xffe2aa);
    rod(17,47,11.5f,17,47,12.2f,7,7,0x425d61);
    for(int i=-2;i<=2;i++){
        float w=6.5f-.65f*i*i;
        rod(17-w,47+i*2.4f,12.4f,17+w,47+i*2.4f,12.4f,.29f,.29f,0x849995);
    }
    box(31.6f,50,12,11,5,1,0x47565a);
    box(33,50,12.65f,.6f,4,.5f,0xff8d4d);
    for(int i=0;i<2;i++)rod(29+i*6,43,11.4f,29+i*6,43,13.3f,2,2,0xb87b3f);
}

static void roomSofa(void){
    item("ソファ",-18,-30,-155,80,90,2400);
    items[total-1].sound=FX_CLOTH;
    roomLegs(79,29,-30,-41,2.9f,3.55f,0x73482e|WOOD);
    roundbox(0,-22,0,180,19,82,7,0x287977);
    roundbox(0,7,-32,180,66,21,9.5f,0x317f7e);
    for(int s=-1;s<=1;s+=2){
        roundbox(80*s,-3,1,20,45,82,8,0x3a8c87);
        roundbox(35*s,-5,11,69.75f,17,59,7.3f,0x57ada1);
        roundbox(35*s,18,-14,69.75f,46,23,10,0x489c96);
        for(int j=-1;j<=1;j+=2)
            ball(s*35+13*j,23,-2.35f,2.75f,2.75f,1.28f,0x2e837e);
        uint c=s<0?0xffbf49:0xe8815e;
        roundbox(s*50,18,5,34,33,17,8.34f,c);
        ball(s*50,18,13.5f,3,3,.9f,s<0?0xe1932d:0xcc5e42);
    }
    /* Linen throw over the arm */
    roundbox(80,20,12,23,3.5f,31,1.7f,0xffe8c7);
    roundbox(91,3,12,3.5f,35,31,1.7f,0xffe8c7);
    for(int i=0;i<2;i++)box(92.7f,-9+3*i,12,.5f,1.4f,30.3f,0xbc5848);
    for(int i=0;i<9;i++)rod(91,-13,-1+3.25f*i,91,-19,-1+3.25f*i,.67f,.45f,0xffe6c1);
}

static void roomInterior(void){
    for(int j=0;j<6;j++){
        item("床板",0,-74,123.75f-62.5f*j,0,0,0);
        items[total-1].sound=FX_WOOD;
        box(0,0,0,510,4,62.48f,0xcf9765|WOOD);
    }
    /* Woven rug with a double border. */
    item("ラグ",-5,-71,-93,0,0,0);
    items[total-1].sound=FX_CLOTH;
    roundbox(0,0,0,222,1.8f,145,.87f,0xf2d4a1);
    for(int s=-1;s<=1;s+=2){
        for(int i=0;i<2;i++){
            box(0,1,s*(66-5*i),219,.28f,3-i,i?0xc77450:0x428887);
            box(s*(107-4*i),1,0,2-i,.29f,143,i?0xc77450:0x428887);
        }
        for(int i=-12;i<=12;i++)
            box(113*s,.3f,5.4f*i,5.9f,.71f,1.74f,0xf8e5c4);
    }
    for(int j=0;j<3;j++)for(int s=-1;s<=1;s+=2){
        item("壁",257*s,45.5f,92.5f-j*125,0,0,0);
        box(0,0,0,4,235,125,0xe5eddd);
        box(-4*s,-112.5f,0,4,10,125,0xfff4db);
    }
    item("奥の壁",0,45.5f,-222,0,0,0);
    box(0,0,0,518,235,4,0xc2dcd5);
    box(0,-112.5f,4,510,10,4,0xfff4db);

    item("窓",-149,67,-216,0,0,0);
    items[total-1].sound=FX_GLASS;
    const uint cream=0xfff6df;
    box(0,0,-2.5f,145,138,3,cream);
    box(0,0,-.5f,135,129,1.3f,0xa6e6f9);
    for(int i=0;i<2;i++){
        int s=2*i-1;
        ball(31*s,30+13*s,.29f,47,9,1,0xf5ffff);
        ball(28*s,34+13*s,.32f,24,14,1,0xf5ffff);
        ball(29*s,-49,.61f,72,30,1,0x9ed777);
        ball(32*s,-56,1.1f,63,16,1,0x64ae79);
    }
    box(0,0,2.3f,4,133,4,cream);
    box(0,4,2.3f,137,4,4,cream);
    box(0,-69,2,154,5,16,cream);
    rod(-94,78,8,94,78,8,1.6f,1.6f,0x925a35|WOOD);
    for(int s=-1;s<=1;s+=2){
        ball(94*s,78,8,7,7,7,0xaa7141|WOOD);
        for(int k=0;k<6;k++){
            float x=s*(53+5.5f*k);
            rod(x,76,8,x+4*s,-72,9,3.8f,5.5f,k%2?0xe49e55:0xffc167);
            rod(x,78,8,x,74,8,1.45f,1.45f,cream);
        }
    }

    item("額縁",-11,75,-217,0,0,0);
    items[total-1].sound=FX_WOOD;
    box(0,0,0,101,75,4,0x9a6844|WOOD);
    box(0,0,2,96,70,.5f,cream);
    box(0,0,2.33f,84,58,.41f,0xffd8a4);
    ball(14,10,2.72f,21,21,.43f,0xf37a45);
    ball(-12,-5,3,60,32,.48f,0x8bc7bd);
    ball(12,-12,3.42f,60,29,.5f,0x38928b);
    box(0,-20,3.93f,84,18,.62f,0x28667b);
    box(12,-16,4.4f,22,1.6f,.49f,0xffd689);
    box(9,-20,4.4f,12,1.6f,.49f,0xffd689);

    item("時計",164,113,-215,0,0,0);
    items[total-1].sound=FX_WOOD;
    rod(0,0,-4,0,0,0,20,20,0x8e643f|WOOD);
    rod(0,0,0,0,0,1,17.6f,17.6f,cream);
    for(int i=0;i<12;i++){
        float a=i*PI/6;
        rod(14*sn(a),14*cs(a),1,16*sn(a),16*cs(a),1,.68f,.68f,0x634d3d);
    }
    rod(0,0,1,9,8,1,.66f,.66f,0x3b5860);
    rod(0,0,1,-7,4,1,.95f,.95f,0x3b5860);
    ball(0,0,1.35f,3,3,2,0xf07947);
}

static void buildRoom(void){
    roomPencil();
    roomStationery();
    roomDesk();
    roomFurniture();
    roomShelf();
    roomSofa();
    hub=total-1;
    roomInterior();
}
