/* Live dolly beside a river, lagoon, ocean or field. Reuse the circuit's
   horizon and textured geometry. This is a different camera, not a movie. */
static void sail(float x,float z,float h,int blue){
    float base=.18f+.09f*sinf(2.4f*ui_ticks/60+x*.3f);
    float a[]={x-h*.36f,base,z},b[]={x+h*.37f,base,z};
    float c[]={x-h*.44f,base+h*.08f,z},d[]={x+h*.50f,base+h*.08f,z};
    float e[]={x,base+h,z},f[]={x-h*.39f,base+.13f*h,z},g[]={x,base+.13f*h,z};
    float j[]={x+.025f*h,base+h*.85f,z},k[]={x+.03f*h,base+.13f*h,z},l[]={x+.42f*h,base+.15f*h,z};
    material=METAL;quad(a,b,c,d,blue?0xffab3b26:0xff0d314c);
    material=PAPER;quad(f,g,e,e,blue?0xffffd365:0xfffff7d4);
    quad(k,l,j,j,blue?0xffdc3d27:0xff26b3bd);
    float m[]={x-h*.31f,0,z-.14f},n[]={x+h*.32f,0,z-.14f};
    float o[]={x-h*.59f,0,z-.24f},p[]={x+h*.51f,0,z-.24f};
    quad(o,p,m,n,0xffc5f4e4);
}
static void ferry(float x,float z,float size){
    float s=size;
    float a[]={x-s*.4f,.06f,z},b[]={x+s*.4f,.06f,z};
    float c[]={x-s*.54f,.83f,z},d[]={x+s*.51f,.83f,z};
    material=PAPER;quad(a,b,c,d,0xffba3527);
    float left=x-s*.33f;
    float e[]={left,.8f,z},f[]={x+s*.31f,.8f,z},g[]={left,2.5f,z},h[]={x+s*.27f,2.5f,z};
    quad(e,f,g,h,0xfffff3d9);
    for(int k=0;k<6;k++){
        float u=left+s*.10f*k+.21f;
        float w[]={u,1.35f,z-.08f},v[]={u+.08f*s,1.35f,z-.08f};
        float q[]={u,2.15f,z-.08f},r[]={u+.08f*s,2.15f,z-.08f};
        quad(w,v,q,r,0xff204767);
    }
    float i[]={left-.56f,2.49f,z},j[]={x+s*.33f,2.49f,z},m[]={i[0],2.72f,z},n[]={j[0],2.72f,z};
    quad(i,j,m,n,0xff1e5167);
    float o[]={x-s*1.2f,0,z-.42f};quad(o,a,b,b,0xffeffff9);
}
static void postcard(float time){
    int dry=route==5||route==6||route==8||route==9;
    int beach=route==1||route==3||route==4||route==13||route==14||route==15;
    float sweep=(route%3==1?1-time:time),heading=headings[0]+(sweep-.5f)*.25f;
    float zoom=1.39f+.16f*time;
    pitch_offset=36;
    camera_height=3.95f-1.1f*time;cam_x=14*sweep-7;cam_z=0;sin_dir=0;cos_dir=1;
    plant_count=fan_count=0;skyline(heading,271,zoom);
    uint32_t water=water_tone[route];
    if(dry){
        band(0,271,640,220,0,.0014f,land_tone[route],0xff594127);
        for(int j=0;j<19;j++){
            float y=271+(.44f*j)*j;
            band(0,y,640,1+j*.14f,0,.00145f,0xffa79a52,0xff858438);
            if(j<13)plant_at(j*9-53,79+(j%5)*3,6+j%4,route==9?1:route==8?3:5);
        }
    }else{
        uint32_t deep=(route==14||route==15||route==7||route==3)?0xff35264e:route==13?0xff3ce4d3:0xff164963;
        band(0,270,640,215,0,.0014f,water,deep);
        // Ripples move at different angular velocities along the shoreline.
        float sun=320+(915+route*31%52-1024-(sweep-.5f)*81.5f)*zoom;
        for(unsigned j=0;j<144;j++){
            unsigned a=(j+1)*212435u;
            float g=(a%137)*.0073f;
            float y=272+171*g*g;
            float x=((int)((a/113)%830+time*(36+g*242))%830)-108;
            float w=6+(a/117)%31+51*g;
            int light=fabsf(x+w*.5f-sun)<24+g*46;
            if(j%4==0){x=sun+(int)(a%84)-47-w*.4f;light=1;}
            uint32_t hi=light?(route==7||route==15?0xfff3a392:0xffffdb94):j%2?water:deep;
            band(x,y,w,.7f+1.8f*g,-3,.00155f,hi,water);
        }
        if(route==12||route==7||route==3||route==0||route==11)
            ferry(-9+time*16,26,8);
        else if(route!=CURITIBA&&route!=10)sail(-5+time*3,29,6,0);
        if(beach&&route!=3)sail(12-4*time,46,4.9f,1);
        if(route==CURITIBA||route==10||route==2){
            for(int i=0;i<9;i++)plant_at(i*5-22,26+i%2,4+i%2,7);
        }
    }
    // Dolly past a foreground bank. Multiple depths give true parallax.
    float z=route==CURITIBA?18:beach?13:11;
    float a[]={-39,0,2},b[]={39,0,2},c[]={-39,0,z+2},d[]={39,0,z};
    material=GRASS;
    textured_quad(a,b,c,d,beach?0xffffdf9a:land_tone[route],8,0,3);
    if(beach){
        float e[]={-39,0,z+2.32f},f[]={39,0,z+.32f};
        quad(c,d,e,f,0xfff6f7cf);
    }
    int tree=route==16||route==0?4:beach||route==12?0:route==10||route==8?3:1;
    for(int j=0;j<4;j++){
        float x=(j&1?1:-1)*((route==CURITIBA?10.5f:8.f)+7*(j/2));
        plant_at(x,10+(j%3),9+(j%3),tree);
        plant_at(x*.87f,8,3.55f,7);
    }
    for(int j=0;j<7;j++){
        float x=32+68*j+116*time,y=105+(j*17)%49;
        float h=3.25f*sinf(28*time+j);
        band(x,y,1.8f,h+1,6,.008f,NIGHT,NIGHT);
        band(x+6,y+h,1.8f,1-h,6,.008f,NIGHT,NIGHT);
    }
}
static void vista_labels(void){
    char label[80];
    int city=flyover>GRID_SHOT;
    int y=city?339:378;
    band(0,0,640,32,0,.83f,INK,INK);band(0,438,640,42,0,.83f,INK,INK);
    if(city){
        int w=width_chars(tracks[route])*24+40;
        if(w<248)w=248;
        band(0,y-6,w,82,-18,.865f,NIGHT,INK);
        band(w-2,y-6,6,82,-18,.88f,GOLD,FIRE);
        lettering(29,y+9,4,tracks[route],MILK);
        lettering(29,y+51,2,subtitle(route),TEAL);
    }
    if(route==CURITIBA)strcpy(label,"SELETIVA   /   CURITIBA");
    else snprintf(label,sizeof label,"BRASIL GT   /   %s",cups[route/4]);
    lettering(25,13,1,label,GOLD);
    if(qualifying())strcpy(label,"CLASSIFICAÇÃO    /    VOLTA 2 VÁLIDA");
    else if(race_mode==TRIAL)strcpy(label,"GHOST MODE   /   VOLTAS LIVRES");
    else snprintf(label,sizeof label,"%d M    /    %d VOLTAS    /    %s",(int)course_m,laps,levels[difficulty]);
    lettering(26,451,1,label,SNOW);lettering(527,451,1,"START  PULAR",GOLD);
    int edge=flyover>GRID_SHOT?flyover-GRID_SHOT:flyover;
    if(edge<10){
        float b=(10-edge)*22.1f;
        band(0,0,640,b,0,.98f,INK,INK);
        band(0,480-b,640,b,0,.98f,INK,INK);
    }
}
static void fly_camera(void){
    float t=1-flyover/(float)GRID_SHOT;
    float offset=-5.f*(1-t),back=47-35*t;
    pitch_offset=-86+54*t;camera_height=9.3f-6.3f*t;
    float a=headings[0];
    cam_x=tx[0]-back*sinf(a)+offset*cosf(a);cam_z=tz[0]-back*cosf(a)-offset*sinf(a);
    float dir=a+.099f*(1-t);sin_dir=sinf(dir);cos_dir=cosf(dir);
    draw_course(dir);
    for(int k=0;k<opp_count;k++){
        float x,z,h;sample(rivals[k],&x,&z,&h);
        car(x+rival_lane[k]*cosf(h),z-rival_lane[k]*sinf(h),h,rival_model(k));
    }
    car(player_x,player_z,player_heading,selected);
}
static void show_vista(void){
    pvr_wait_ready();select_panorama();pvr_scene_begin();pvr_list_begin(PVR_LIST_OP_POLY);
    pvr_prim(&header,sizeof(header));active_header=-1;
    if(flyover>GRID_SHOT)postcard((INTRO_SHOT-flyover)/(float)(INTRO_SHOT-GRID_SHOT));
    else fly_camera();
    vista_labels();pvr_list_finish();
    if(plant_count||fan_count){pvr_list_begin(PVR_LIST_TR_POLY);draw_plants();pvr_list_finish();}
    pvr_scene_finish();pitch_offset=0;
}
