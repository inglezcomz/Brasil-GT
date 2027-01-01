/* Low-cost strips for opaque, bevelled lamps in the 640 x 480 HUD. */
static void lens(float x,float y,float radius,float depth,uint32_t hi,uint32_t lo){
    const float hw[]={0,.56f,.745f,.866f,.943f,.986f,1,.986f,.943f,.866f,.745f,.56f,0};
    for(int i=0;i<=12;i++){
        float half=hw[i]*radius,yy=y-radius+radius*i/6;
        uint32_t col=i<6?hi:lo;
        v(x-half,yy,depth,col,0);v(x+half,yy,depth,col,i==12);
    }
}
static void start_lights(void){
    int phase=light_state();
    const uint32_t glow[]={0xffec392e,0xffffa325,0xff00cc82};
    const uint32_t lit[]={0xffff6250,0xffffdf4a,0xff55ff95};
    const uint32_t dim[]={0xff632e39,0xff605035,0xff155550};
    const uint32_t dark[]={0xff351d31,0xff393334,0xff133843};
    band(293,96,54,143,0,.844f,0xff96acbb,0xff516882);
    band(295,98,50,139,0,.851f,0xff172940,0xff050b18);
    for(int k=0;k<3;k++){
        int y=123+44*k,on=phase-RED==k;
        band(289,y-13,62,7,0,.858f,0xff384d67,INK);
        lens(320,y,20,.86f,on?glow[k]:0xff050916,on?glow[k]:0xff374967);
        lens(320,y,17.5f,.87f,INK,INK);
        lens(320,y,15,.88f,on?lit[k]:dim[k],on?glow[k]:dark[k]);
        if(on){
            lens(315,y-7,4,.89f,SNOW,lit[k]);
            for(int d=-1;d<=1;d+=2)for(int i=0;i<2;i++){
                int x=316+d*(38+i*9);
                band(x,y-8,6,16,d*5,.87f,lit[k],glow[k]);
            }
        }
    }
    if(phase==GREEN){
        band(361,194,87,31,-8,.885f,TEAL,0xff09da77);
        mid(401,199,3,"VAI!",INK);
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
static void pip(int x,int y,int size,float z,uint32_t col){
    band(x-size-1,y-size+1,2*size+2,2*size-2,0,z,INK,INK);
    band(x-size+1,y-size-1,2*size-2,2*size+2,0,z,INK,INK);
    band(x-size,y-size+1,2*size,2*size-2,0,z+.001f,col,col);
    band(x-size+1,y-size,2*size-2,2*size,0,z+.001f,col,col);
}
static void minimap(void){
    /* Exact interpolated positions except at the grid and tight packs.
       Separate touching pips by just enough to retain all 12 markers. */
    int x[12],y[12];float px,py;
    band(16,293,164,113,-5,.82f,NIGHT,INK);
    band(16,293,164,2,0,.83f,TEAL,ICE);
    route_map(96,346,1.f);
    map_point(progress,&px,&py);x[0]=(int)(px+.5f);y[0]=(int)(py+.5f);
    for(int id=1;id<=opp_count;id++){
        map_point(rivals[id-1],&px,&py);
        int sx=(int)(px+.5f),sy=(int)(py+.5f);
        /* Nearest-free slot, with a fixed tie-break for repeated frames. */
        static const int8_t move[][2]={{0,0},{0,-7},{7,0},{0,7},{-7,0},
            {6,-6},{6,6},{-6,6},{-6,-6},{0,12},{0,-12},{12,0},{-12,0},
            {11,6},{11,-6},{-11,6},{-11,-6},{6,-11},{-6,-11},{6,11},{-6,11},
            {11,11},{11,-11},{-11,11},{-11,-11}};
        for(int m=0;m<(int)PTS(move);m++){
            int good=1;
            x[id]=sx+move[m][0];y[id]=sy+move[m][1];
            for(int j=0;j<id;j++){
                int dx=x[id]-x[j],dy=y[id]-y[j];
                if(dx*dx+dy*dy<(j==0?60:30)){good=0;break;}
            }
            if(good)break;
        }
        int boss=id==1 && final_round();
        pip(x[id],y[id],boss?4:2,boss?.936f:.921f,boss?FIRE:0xff62c2ff);
    }
    float at,off;
    if(race_mode==TRIAL&&ghost_pose(&at,&off)){
        map_point(at,&px,&py);
        pip((int)px,(int)py,4,.935f,TEAL);
    }
    pip(x[0],y[0],5,.958f,GOLD);
    band(x[0]-2,y[0]-2,4,4,0,.961f,0xfffff6c5,0xfffff6c5);
    pip(28,397,3,.922f,GOLD);lettering(36,394,1,"VOCÊ",GOLD);
    if(race_mode==TRIAL){
        if(profile.ghosts[route].valid){
            pip(84,397,3,.922f,TEAL);lettering(92,394,1,"FANTASMA",TEAL);
        }
    }else{
        pip(76,397,3,.922f,0xff62c2ff);lettering(84,394,1,"GRID",ICE);
        if(final_round()){
            pip(122,397,3,.922f,FIRE);lettering(130,394,1,"CHEFE",FIRE);
        }
    }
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
        const char *name=id?names[rival_model(id-1)]:profile.driver.name;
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
    mid(112,430,1,series&&!final_round()?"START   PRÓXIMA ETAPA":"START    VOLTAR",GOLD);
    mid(112,447,1,series&&!final_round()?"B   ABANDONAR A COPA":save_note,ICE);
}
