/* Upstairs cutaway. The back walls reach the eaves. Shorter returns keep
   both fixtures visible from a high camera on the front of the house. */
static void washrooms(void){
    const uint porcelain=0xfffdf6, steel=0x77949e, pearl=0xe0edf0;
    item("浴室",0,0,0,0,18,460);
    items[total-1].sound=FX_CHINA;
    box(439,177.5f,-78,178,1,280,0x74bfc8);
    box(439,296.5f,-214,178,237,8,0xa6e4e4);
    for(int k=0;k<2;k++){
        float x=k?525:353;
        box(x,296.5f,-174,6,237,72,0x8acbd2);
        box(x,241,-95,6,126,86,0x78bac4);
        box(x,195,5,6,34,114,0x77aebd);
        box(x,213,5,6,2,114,pearl);
    }
    /* White grout, blue tile frieze and frosted window. */
    for(int i=1;i<6;i++){
        box(350+29.6f*i,178.2f,-78,1.4f,.4f,280,0xd8eff0);
        box(350+29.6f*i,233,-209.5f,1.4f,110,1,0xd8eff0);
    }
    for(int i=1;i<9;i++)box(439,178.2f,-218+31*i,166,.4f,1.4f,0xd8eff0);
    for(int i=1;i<=3;i++)box(439,178+29*i,-209.5f,166,1.4f,1,0xd8eff0);
    box(439,293,-209,166,11,2,0x349cae);
    box(450,352,-207,105,62,6,porcelain);
    box(450,352,-203,95,52,3,0x6bbcd9);
    box(450,352,-201,4,54,3,porcelain);
    box(450,320,-202,113,5,14,porcelain);

    /* Tub apron, thick rolled lip and recessed blue water. */
    roundbox(439,208,-132,150,59,106,17,0xc8e6ec);
    roundbox(439,225,-132,156,33,112,16,porcelain);
    roundbox(439,230,-132,133,24,89,12,0x358eae);
    roundbox(439,232,-132,128,21,84,10,0x21ceeb|WATER);
    ball(456,242.8f,-113,31,1.4f,3.4f,0xbef9ff);
    ball(475,242.8f,-124,17,1,2.9f,0xe0fafa);
    for(int i=0;i<6;i++)
        ball(390+8.1f*i,243,-155+5*sn(2.2f*i),12,7+3*cs(i),13,porcelain);
    /* Bath duck */
    ball(415,247,-124,24,15,17,0xffbf20);
    ball(421,256,-121,14,14,14,0xffd52c);
    ball(427,254,-116,9,4,7,0xff7018);
    ball(423,258,-114,2.8f,2.8f,2.8f,0x202833);
    /* Mixer, overhead shower and bottles */
    rod(376,248,-204,376,370,-204,2.4f,2.4f,steel);
    rod(376,369,-204,376,369,-156,2.5f,2.5f,steel);
    rod(376,369,-156,376,363,-156,5,13,steel);
    rod(376,363,-156,376,360,-156,13,13,pearl);
    rod(364,253,-198,395,253,-198,4.5f,4.5f,steel);
    rod(389,253,-198,389,253,-170,3,3,steel);
    rod(389,253,-170,389,248,-170,3,3,steel);
    box(491,258,-198,49,4,23,porcelain);
    for(int i=0;i<3;i++){
        float x=476+i*15,h=18+4*i;
        roundbox(x,260+h/2,-198,12,h,11,3,i==0?0xff8c65:i==1?0x16818e:0xf7ce45);
        box(x,262+h,-198,6,5,6,porcelain);
    }
    roundbox(438,179.5f,-18,98,3,55,1.48f,0x277989);
    for(int s=-1;s<=1;s+=2)box(438+38*s,181.2f,-18,4,.5f,53,0x77ded5);

    item("トイレ",0,0,0,0,14,330);
    items[total-1].sound=FX_CHINA;
    box(591,177.5f,-78,126,1,280,0xe9aa72);
    box(591,296.5f,-214,126,237,8,0xffe7bd);
    box(650,296.5f,-174,8,237,72,0xf3cea3);
    box(650,241,-95,8,126,86,0xf4c79d);
    box(650,195,5,8,34,114,0xeaae83);
    box(650,213,5,8,2,114,porcelain);
    box(587,234,-208,118,112,4,0xf2b083);
    box(587,291,-205,118,6,8,porcelain);
    box(588,353,-206,75,62,8,porcelain);
    box(588,353,-201,65,52,3,0x8ccae1);
    box(588,354,-199,66,4,3,porcelain);
    box(588,321,-202,83,5,14,porcelain);
    for(int i=1;i<=8;i++)box(587,178.18f,-218+31*i,118,.38f,1.2f,0xf7d2a7);
    for(int i=1;i<=3;i++)box(528+30*i,178.18f,-78,1.2f,.38f,280,0xf7d2a7);
    /* Cistern and open lid above the oval seat. */
    roundbox(588,223,-182,56,89,33,7,pearl);
    roundbox(588,267,-182,60,8,37,3.9f,porcelain);
    rod(588,271,-182,588,272.5f,-182,5,5,steel);
    roundbox(588,196,-128,40,35,63,14,0xd3e3e7);
    ball(588,209,-117,59,41,78,porcelain);
    ball(588,256,-156,61,72,11,0xd0e2e5);
    ball(588,256,-153,56,66,10,porcelain);
    box(588,224,-151,49,9,11,steel);
    ball(588,228,-115,65,11,82,porcelain);
    ball(588,231,-115,45,6,59,0x557887);
    ball(588,233,-115,36,3.4f,48,0x85dbe1);
    /* Side-mounted paper roll and a striped coral mat. */
    box(641,255,-93,12,5,23,steel);
    rod(633,246,-102,633,246,-84,8,8,porcelain);
    rod(633,246,-84,633,246,-83,3.1f,3.1f,0xba8b55);
    box(625,238,-93,1.1f,17,17,porcelain);
    roundbox(588,179.5f,-36,77,3,52,1.48f,0xd75f48);
    for(int j=-1;j<=1;j+=2)box(588,181.2f,-36+18*j,75,.55f,3,0xffdeb4);
}
