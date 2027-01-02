/* Low-cost strips for opaque, bevelled lamps in the 640 x 480 HUD. */
static void lens(float x,float y,float radius,float depth,uint32_t hi,uint32_t lo){
    const float hw[]={0,.56f,.745f,.866f,.943f,.986f,1,.986f,.943f,.866f,.745f,.56f,0};
    for(int i=0;i<=12;i++){
        float half=hw[i]*radius,yy=y-radius+radius*i/6;
        uint32_t col=i<6?hi:lo;
        v(x-half,yy,depth,col,0);v(x+half,yy,depth,col,i==12);
    }
}
/* Centre bar above the driving line. Red columns build left to right,
   all five greens light on the very tick the grid is released. */
static void start_lights(void){
    const int go=light_state()==GREEN, cols=lit_columns();
    const uint32_t glow[]={0xfff0172b,0xff00d481};
    const uint32_t lit[]={0xffff624a,0xff75ff95};
    const uint32_t dim[]={0xff522333,0xff143e3b};
    const uint32_t dark[]={0xff271529,0xff0d252e};
    band(161,107,318,5,0,.843f,ICE,0xff394958);
    band(161,119,318,4,0,.843f,ICE,0xff475665);
    for(int j=0;j<15;j++)
        band(162+21*j+(j%2?18:0),111,3,9,j%2?-18:18,.844f,ICE,0xff677a8d);
    band(203,103,234,95,0,.846f,0xffb5c9d3,0xff384e62);
    band(205,105,230,91,0,.85f,0xff111a25,0xff080d15);
    for(int j=0;j<5;j++){
        int x=232+44*j;
        band(x-21,108,42,85,0,.852f,0xff374454,0xff1b2631);
        for(int k=0;k<2;k++){
            int y=130+41*k, on=k?go:!go&&j<cols;
            lens(x,y,19,.86f,0xff060915,on?glow[k]:0xff586371);
            lens(x,y,16,.87f,on?lit[k]:dim[k],on?glow[k]:dark[k]);
            if(on){
                lens(x-4,y-7,4,.88f,SNOW,lit[k]);
                lens(x+3,y+5,5,.88f,glow[k],lit[k]);
            }else lens(x-4,y-7,3,.88f,0xff59606a,dim[k]);
        }
    }
    if(go){
        band(268,199,111,29,-8,.88f,TEAL,0xff05c974);
        mid(320,203,3,"VAI!",INK);
    }
}
static void reaction(void){
    if(!cue_ttl || wrong_way || !callout)return;
    const char *tags[]={"NITRO","ULTRAPASSAGEM","CHEFE SUPERADO","DUELO"};
    uint32_t color=cue_kind==BOSS_CALL?FIRE:cue_kind==BOOST_CALL?GOLD:TEAL;
    int y=101-(cue_ttl<8?8-cue_ttl:0);
    int w=6*width_chars(callout)+45;
    band(320-w,y+3,w*2,54,-9,.841f,INK,INK);
    band(323-w,y,w*2,53,-9,.852f,color,color);
    band(377-w,y+2,w*2-56,49,-8,.86f,NIGHT,INK);
    portrait(profile.driver.face,322-w,y+3,47,1);
    lettering(387-w,y+9,1,tags[cue_kind],color);
    lettering(383-w,y+26,2,callout,SNOW);
}
static void map_point(float p,float *x,float *y){
    int i=(int)p%TRACK,j=(i+1)%TRACK;
    float q=p-floorf(p);
    *x=96+(tx[i]+(tx[j]-tx[i])*q-map_x)*map_scale;
    *y=346-(tz[i]+(tz[j]-tz[i])*q-map_z)*map_scale;
}
static void pip(float x,float y,float size,float z,uint32_t col){
    lens(x,y,size+.85f,z,INK,INK);
    lens(x,y,size,z+.001f,col,col);
}
static void minimap(void){
    /* Preserve the physical racing line, even when a pack overlaps. */
    float px,py;
    route_map(96,346,1.f);
    for(int id=opp_count;id>0;id--){
        map_point(rivals[id-1],&px,&py);
        int boss=id==1&&final_round();
        pip(px,py,boss?3.7f:2.35f,boss?.936f:.921f,boss?FIRE:0xff25aeff);
    }
    float at,off;
    if(race_mode==TRIAL&&ghost_pose(&at,&off)){
        map_point(at,&px,&py);
        pip(px,py,3.7f,.935f,TEAL);
    }
    map_point(progress,&px,&py);
    pip(px,py,3.9f,.958f,GOLD);
    lens(px,py,1.8f,.961f,MILK,MILK);
}
static void race_overlay(void){
    minimap();
    if(start_ticks || race_ticks<42)start_lights();
    else reaction();
}
static void results(int rank){
    /* The left column is fixed at the checkered flag. Leave the middle of
       the screen and the player car visible as the field rolls past. */
    char s[96],t[24];int series=race_mode==CUP;
    band(19,18,187,40,0,.842f,0xffffdf63,GOLD);
    lettering(30,32,2,"CLASSIFICAÇÃO",INK);
    for(int i=0;i<12;i++){
        int id=finish_order[i],y=60+i*24;
        int isboss=id==1&&final_round();
        uint32_t col=id?i%2?NIGHT:TILE:GOLD;
        band(19,y,187,23,0,.84f,col,col);
        if(!id || isboss)band(19,y,4,23,0,.85f,FIRE,FIRE);
        snprintf(s,sizeof s,"%02d",i+1);
        lettering(29,y+5,2,s,id?ICE:INK);
        const char *name=race_mode==CAREER?pilot_name(id):id?names[rival_model(id-1)]:profile.driver.name;
        int small=width_chars(name)>11;
        lettering(63,y+(small?8:5),small?1:2,name,!id?INK:isboss?GOLD:SNOW);
    }
    band(227,18,398,117,-11,.841f,NIGHT,INK);
    band(227,18,398,4,0,.851f,GOLD,FIRE);
    place_title(419,34,route,3);
    format_time(t,sizeof t,race_ticks);
    snprintf(s,sizeof s,"POSIÇÃO  %02d/12    %s",rank,t);
    mid(417,106,2,s,GOLD);
    band(219,139,395,31,-6,.841f,INK,NIGHT);
    if(series){
        snprintf(s,sizeof s,"GERAL %02d/12   %d PTS   %s",overall,points[0],final_round()?awards[medal]:cups[cup]);
    }else{
        format_time(t,sizeof t,best_ticks);
        snprintf(s,sizeof s,"MELHOR VOLTA   %s",t);
    }
    mid(412,148,width_chars(s)>31?1:2,s,TEAL);
    int y=178;
    if(series && final_round()){
        if(new_cup)snprintf(s,sizeof s,"COPA %s LIBERADA",cups[cup+1]);
        else if(medal)snprintf(s,sizeof s,"PÓDIO NA COPA %s",cups[cup]);
        else strcpy(s,"TERMINE A COPA NO TOP 3");
        band(219,y,392,26,-6,.85f,INK,NIGHT);mid(412,y+6,2,s,SNOW);y+=28;
        for(int i=0;i<CARS;i++)if(new_cars&(1<<garage[i])){
            snprintf(s,sizeof s,"LIBERADO  %s",names[garage[i]]);
            band(219,y,392,24,-6,.85f,INK,NIGHT);mid(412,y+6,2,s,GOLD);y+=26;
        }
    }
    if(series&&!final_round()){
        pane(19,355,187,62,INK);
        mid(112,362,1,"PRÓXIMA ETAPA",TEAL);
        place_title(112,376,route+1,2);
    }
    pane(19,424,187,38,INK);
    mid(112,430,1,race_mode==CAREER?"A   LER JORNAL":series&&!final_round()?"START   PRÓXIMA ETAPA":"START    VOLTAR",GOLD);
    mid(112,447,1,series&&!final_round()?"B   ABANDONAR A COPA":save_note,ICE);
}
