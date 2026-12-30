/* A single building. The living room is drawn as a cutaway until
   outward travel reveals the structure that enclosed it. */
static int interior,shell,street,shore,home;
static float houseClock;
static float falls[MAX_ITEMS];
static void address(void){
    shell=total;
    item("玄関",0,1.49f,-6.94f,0,.245f,610);
    box(0,0,0,5.34f,2.61f,.13f,0xf3d29f);
    for(int j=0;j<10;j++)box(0,-1.19f+.253f*j,.071f,5.32f,.022f,.021f,0xd4a880);
    box(.65f,-.23f,.10f,1.12f,2.13f,.08f,0xffedcc);
    box(.65f,-.26f,.17f,.93f,2.04f,.065f,0x336665);
    box(.65f,.22f,.218f,.68f,.74f,.027f,0x87cacf);
    box(.65f,.22f,.24f,.042f,.74f,.03f,0xeacf9a);
    box(.65f,.22f,.24f,.68f,.045f,.03f,0xeacf9a);
    ball(.98f,-.24f,.28f,.09f,.09f,.10f,0xfbcc55);
    box(.65f,-1.24f,.35f,1.61f,.17f,.79f,0xd7bbbb);
    box(.65f,-1.32f,.72f,1.8f,.11f,.45f,0xf6dbbd);
    box(.65f,.96f,.33f,1.6f,.1f,.78f,0xa44430);
    for(int s=0;s<2;s++){
        float x=s?1.86f:-1.28f;
        float w=s?.81f:1.75f;
        box(x,.15f,.12f,w,1.24f,.07f,0xfffaeb);
        box(x,.15f,.16f,w-.12f,1.09f,.055f,0x5694b1);
        box(x,.15f,.2f,.05f,1.1f,.04f,0xf9e7ca);
        box(x,.15f,.2f,w,.051f,.04f,0xf9e7ca);
        box(x,-.51f,.2f,w+.18f,.11f,.22f,0xf5e0bb);
    }
    item("外壁",0,1.52f,-8.87f,0,.36f,1030);
    box(0,-1.29f,0,5.3f,.22f,3.87f,0xb49c84);
    for(int s=-1;s<=1;s+=2){
        box(2.624f*s,0,0,.08f,2.57f,3.9f,0xf4d29a);
        box(2.68f*s,0,0,.04f,1.15f,1.6f,0x93bfcc);
        for(int j=-1;j<=1;j++)box(s*2.69f,0,j*1.82f,.1f,2.65f,.105f,0xfff1cf);
    }
    box(0,0,-1.96f,5.28f,2.57f,.09f,0xf3d19a);
    item("小屋裏",0,3.27f,-8.875f,0,.29f,540);
    roof(0,0,0,5.36f,1.25f,4.1f,0xfbe1b0);
    rod(0,-.075f,2.04f,0,-.075f,2.12f,.355f,.355f,0xfffae1);
    rod(0,-.075f,2.12f,0,-.075f,2.14f,.278f,.278f,0x405672);
    box(0,-.075f,2.16f,.55f,.038f,.03f,0xfef4db);
    box(0,-.075f,2.16f,.038f,.55f,.03f,0xfef4db);
    item("屋根",0,3.24f,-8.865f,0,.62f,1450);
    roof(0,.04f,0,6.08f,1.52f,4.68f,0xad3e28);
    rod(0,.81f,-2.37f,0,.81f,2.37f,.092f,.092f,0xd45233);
    for(int s=-1;s<=1;s+=2){
        box(s*3.02f,-.715f,0,.13f,.16f,4.72f,0x712f29);
        for(int j=0;j<13;j++){
            float x=.20f+j*.223f;
            rod(x*s,.81f-.5f*x,-2.32f,x*s,.81f-.5f*x,2.32f,.039f,.039f,0xcf5335);
        }
        for(int j=0;j<19;j++){
            float z=-2.335f+.259f*j;
            rod(0,.81f,z,3.045f*s,-.703f,z,.045f,.045f,j%3?0xe16742:0xcc4831);
        }
    }
    box(-1.48f,.49f,-.84f,.56f,1.41f,.6f,0x985346);
    box(-1.48f,1.25f,-.84f,.7f,.15f,.73f,0x6a4843);
    box(-1.48f,1.33f,-.84f,.42f,.02f,.47f,0x382930);
    street=total;
    for(int i=interior;i<shell;i++){
        int k=i-interior;
        Item *o=&items[i];
        o->gain=k<6?.106f:k==13?.25f:.118f;
        o->pieces=k<6?190:k==13?640:k==14?510:280;
        /* Floorboards from front to back, then sidewalls and fittings. */
        falls[i]=k<6?.15f+.235f*k:k==6?.68f:k<13?.57f+.22f*(k-7):k==13?2.44f:k==14?2.09f:1.81f;
    }
    falls[shell]=5.93f;falls[shell+1]=6.27f;falls[shell+2]=6.64f;falls[shell+3]=7.04f;
}
