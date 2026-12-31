/* The original room and the rest of the cutaway share one centimetre
   grid. Front walls are cut low so that the staircase and both floors
   remain visible at phone size. */
#include "washroom.h"
static int interior,shell,upstairs,street,shore,home;
static float houseClock,falls[MAX_ITEMS];
static void houseWindow(float x,float y,float z,float width,float height){
    box(x,y,z,width,height,6,0xfffbeb);
    box(x,y,z+4,width-10,height-10,4,0x77c5de);
    box(x,y,z+6,5,height,3,0xfffbeb);
    box(x,y-2,z+6,width,4,4,0xfffbeb);
    box(x,y-height*.5f,z+5,width+10,6,16,0xe7b57e);
}
static void address(void){
    shell=total;
    item("キッチン",0,0,0,0,24,690);
    items[total-1].sound=FX_METAL;
    box(457,-74,-32,398,4,375,0xf2c693);
    box(457,45,-221,400,237,6,0xe9ecd3);
    box(654,45,-130,6,237,180,0xdba778);
    box(654,-12,56,6,125,192,0xf2d29d);
    houseWindow(508,80,-215,146,97);
    for(int j=0;j<6;j++)for(int i=0;i<5;i++){
        box(378+59*i,-71.7f,-185+61*j,58.5f,.8f,60.5f,(i+j)%2?0xe9dbc0:0xfff7e1);
    }
    box(488,-31,-27,241,82,74,0x158886);
    for(int i=0;i<4;i++){
        box(399+i*59,-31,11,56,76,4,0x38afa6);
        box(399+i*59,-7,15,23,4,5,0xeecc8e);
    }
    box(487,14,-27,249,9,81,0xffeed8);
    roundbox(447,19,-26,65,4,45,2,0x879fa5);
    roundbox(447,21,-26,51,3,33,1,0x425969);
    rod(447,17,-57,447,48,-57,3,3,0xbfcfd4);
    rod(447,48,-57,447,48,-33,3,3,0xf2f7f1);
    box(555,20,-24,76,4,60,0x23323c);
    for(int j=-1;j<2;j+=2){
        rod(555+18*j,22,-24,555+18*j,24,-24,14,14,0x8093a2);
        rod(555+18*j,24,-24,555+18*j,26,-24,10,10,0x171d27);
    }
    rod(574,24,-24,574,47,-24,14,17,0xea5231);
    rod(574,47,-24,574,50,-24,18,15,0xff9152);
    ball(574,52,-24,11,7,11,0x3b3025);
    roundbox(618,22,-147,65,185,73,6,0xc9e6e3);
    box(618,64,-109,65,5,3,0x72909b);
    box(596,22,-106,5,46,5,0x657b87);
    rod(474,-71,97,474,-7,97,12,9,0x985924);
    roundbox(474,-5,97,131,10,73,4,0xbf6b32);
    for(int i=-1;i<=1;i+=2){
        rod(474+32*i,0,96,474+32*i,3,96,19,19,0xfdfdf9);
        rod(474+96*i,-70,94,474+96*i,-31,94,7,7,0x804a34);
        roundbox(474+96*i,-30,94,41,10,44,4,0xe5633c);
    }
    item("階段",0,0,0,0,19,440);
    items[total-1].sound=FX_WOOD;
    for(int j=0;j<14;j++){
        float y=-72+250.f*(j+1)/14,z=129-19*j;
        box(304,y-10,z,84,21,19.3f,0xb76931);
        box(304,y-2,z+1,87,4,22,0xf6c17f);
        if(j%2==0)rod(345,y,z,345,y+59,z,2,2,0x735141);
    }
    rod(345,3,132,345,239,-121,4,4,0x985632);
    item("玄関",0,0,0,0,19,480);
    items[total-1].sound=FX_WOOD;
    box(-192,38,152,123,220,7,0xffe0b1);
    box(-192,27,158,94,199,6,0x217477);
    houseWindow(-192,64,162,59,66);
    ball(-160,20,166,9,9,9,0xf6c250);
    box(-192,-77,167,142,10,57,0xcf9f81);
    box(203,-83,-33,919,13,378,0xb77c5a);
    box(-256,44,146,11,240,12,0xb46439);
    box(653,44,146,11,240,12,0xb46439);
    upstairs=total;
    item("2階の床",0,0,0,0,24,770);
    items[total-1].sound=FX_WOOD;
    box(1,170,-78,522,14,280,0xb07b47);
    box(504,170,-78,307,14,280,0xb07b47);
    box(306,170,-173,90,14,90,0xc18d52);
    box(1,171,62,522,18,5,0xffebc6);
    box(504,171,62,307,18,5,0xffebc6);
    item("寝室",0,0,0,0,26,670);
    items[total-1].sound=FX_CLOTH;
    box(-66,178,-78,382,2,280,0xf0b98b);
    box(-66,297,-217,382,236,7,0xf6d5bd);
    box(-256,297,-133,8,236,172,0xeba36c);
    box(-256,220,8,8,82,110,0xf9d3a8);
    box(121,297,-146,8,236,142,0xedb58a);
    box(121,209,-7,8,62,136,0xffdeb0);
    houseWindow(-63,343,-211,183,90);
    for(int s=-1;s<=1;s+=2){
        box(-63+93*s,342,-200,31,116,12,0x466da1);
        box(-65+135*s,203,-154,59,48,58,0xbb7143);
        rod(-65+135*s,228,-154,-65+135*s,267,-154,5,4,0xb28e43);
        rod(-65+135*s,247,-154,-65+135*s,276,-154,26,15,0xffcf5c);
    }
    roundbox(-65,181,-45,311,4,184,2,0xad5554);
    box(-65,227,-173,184,97,11,0x87462f);
    roundbox(-65,206,-64,180,49,218,8,0x985432);
    roundbox(-65,233,-64,180,25,213,11,0xfff7dd);
    roundbox(-65,248,-31,186,24,149,9,0x2f679e);
    for(int j=-1;j<=1;j+=2)
        roundbox(-65+42*j,255,-137,76,24,44,11,0xfff8ee);
    box(-65,260,-83,184,5,18,0x86cfdf);
    item("踊り場",0,0,0,0,13,320);
    items[total-1].sound=FX_WOOD;
    box(236,297,-216,224,236,7,0xd8e6d3);
    houseWindow(234,335,-210,127,108);
    for(int i=0;i<5;i++){
        box(210,180,-192+56*i,95,4,55,0xe6b87a);
        rod(259,178,52-43*i,259,239,52-43*i,2,2,0x9c6127);
    }
    rod(259,239,52,259,239,-120,4,4,0x7b582f);
    washrooms();
    item("屋根",0,0,0,0,49,1060);
    /* Sloping tiles on the rear roof plane. The front is cut away. */
    for(int j=0;j<9;j++){
        float z=-245+14*j,y=410+8*j;
        box(200,y,z,964,11,17,j%2?0xce5436:0xde6541);
        for(int k=0;k<12;k++)box(-246+k*80,y+6,z,2,3,16,0xb9462e);
    }
    rod(-285,477,-131,685,477,-131,8,8,0x902e1e);
    box(-172,470,-189,49,103,42,0x973e2c);
    box(-172,525,-189,62,12,55,0x613d39);
    street=total;
    for(int i=interior;i<shell;i++){
        int k=i-interior;
        Item *o=&items[i];
        o->gain=k<6?9:k==13?18:10;
        o->pieces=k<6?150:k==13?470:k==14?380:197;
        falls[i]=k<6?1.31f+.21f*k:k==6?1.8f:k<13?1.4f+.19f*(k-7):k==13?2.63f:k==14?2.45f:2.29f;
    }
    for(int i=shell;i<street;i++)falls[i]=2.85f+.081f*(i-shell);
}
