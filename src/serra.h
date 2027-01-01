/* Serra Dourada. Opaque layers, far to near. */
#define NIGHT 0xff102439u
#define MILK 0xfffff2d2u
#define GOLD 0xffffc443u
#define FIRE 0xffff623bu
static void band(float x,float y,float w,float h,float slant,float z,uint32_t a,uint32_t b){
    use_flat();
    v(x,y,z,a,0);v(x+w,y,z,a,0);
    v(x+slant,y+h,z,b,0);v(x+w+slant,y+h,z,b,1);
}
static void panorama(float view){
    int zone=route/4;
    const uint32_t sky[]={0xff23568b,0xff0379bd,0xff576eac,0xff17183d};
    const uint32_t middle[]={0xff8fcbd8,0xff76d6f0,0xfff8b474,0xff7c5a98};
    const uint32_t horizon[]={0xffffc27b,0xfff4ffe6,0xffffde99,0xffff8966};
    const uint32_t soil[]={0xffabb75a,0xffeace97,0xffb1784e,0xff525266};
    band(0,0,640,158,0,.0010f,sky[zone],middle[zone]);
    band(0,158,640,77,0,.0010f,middle[zone],horizon[zone]);
    float sun=320+435*angle_wrap(.47f+.44f*(route%4)-view);
    if(sun>-40&&sun<680){
        for(int j=-16;j<16;j++){
            float w=sqrtf(1024-(2*j+1)*(2*j+1));
            band(sun-w,170+2*j,2*w,2,0,.0012f,0xffffe29d,0xffffefba);
        }
    }
    for(int i=0;i<(zone==3?0:19);i++){
        float x=320+435*angle_wrap(i*2*PI/19-view);
        if(x<-170||x>700)continue;
        float y=64+(i*71)%103;
        band(x,y,48+(i*37)%94,3,-8,.0013f,0xfffff3da,0xffffceab);
        band(x+27,y-5,32+i,5,-10,.0013f,0xfffffcde,0xffffebcd);
        band(x-25,y+6,49,1,-4,.0013f,0xfffbe0c5,0xfffbe0c5);
    }
    for(int layer=0;layer<3;layer++){
        const uint32_t ridge[]={0xff9984a0,0xff51658a,0xff21475a};
        const uint32_t valley[]={0xffffbf91,0xffbc9193,0xff53766f};
        float step=2*PI/128,phase=view/step;
        int start=(int)floorf(phase)-16;
        for(int i=start;i<=start+33;i++){
            unsigned k=(i+128+13*layer)%128;
            float x=320+(i-phase)*435*step;
            float y=178+layer*20+14*sinf(k*step*6)+6*sinf(k*step*13)+(int)((k*73)%11);
            if(zone==1)y=223+layer*5+sinf(k*.32f)*4;
            if(zone==2)y=197+layer*13+11*sinf(k*step*4);
            if(zone==3)y=169+layer*19+((k*263)%29);
            v(x,fminf(234,y),(.0014f+.0001f*layer),ridge[layer],0);
            v(x,236,(.0014f+.0001f*layer),valley[layer],i==start+33);
        }
    }
    band(0,235,640,420,0,.0010f,0xff779252,0xffcfc66b);
    material=GRASS;paper_rect(0,235,640,420,.0011f,soil[zone]);
}
static void center_label(int y,int scale,const char *str,uint32_t col){
    lettering(320-(int)strlen(str)*3*scale,y,scale,str,col);
}
static void route_map(int x,int y,float zoom){
    for(int i=0;i<TRACK;i++){
        int j=(i+1)%TRACK;
        float a=x+(tx[i]-map_x)*map_scale*zoom,b=y-(tz[i]-map_z)*map_scale*zoom;
        float c=x+(tx[j]-map_x)*map_scale*zoom,d=y-(tz[j]-map_z)*map_scale*zoom;
        float u=nx[i]*2.1f,w=-nz[i]*2.1f,p=nx[j]*2.1f,q=-nz[j]*2.1f;
        v(a-u,b-w,.90f,MILK,0);v(a+u,b+w,.90f,MILK,0);
        v(c-p,d-q,.90f,MILK,0);v(c+p,d+q,.90f,MILK,1);
    }
    rect(x+(tx[0]-map_x)*map_scale*zoom-5,y-(tz[0]-map_z)*map_scale*zoom-5,10,10,FIRE);
}
static void cockpit(int rank){
    char s[64],t[24];
    band(16,16,166,46,-10,.83f,NIGHT,0xff213653);
    band(16,16,6,46,-10,.85f,GOLD,FIRE);
    if(race_mode==TRIAL){
        lettering(31,24,1,"TEMPO PARA OURO",GOLD);
        format_time(t,sizeof t,gold_ticks);
        lettering(29,38,2,t,MILK);
    }else{
        snprintf(s,sizeof s,"%02d",rank);lettering(29,24,4,s,GOLD);
        lettering(85,24,1,duel()?"DUELO FINAL":"POSICAO",MILK);
        snprintf(s,sizeof s,"%d/%d",lap<laps?lap+1:laps,laps);lettering(85,39,2,s,MILK);
        lettering(126,43,1,"VOLTA",MILK);
    }
    band(464,16,161,46,-10,.83f,NIGHT,0xff213653);
    format_time(t,sizeof t,race_ticks);
    lettering(480,23,2,t,MILK);
    if(best_ticks){
        format_time(t,sizeof t,best_ticks);
        snprintf(s,sizeof s,"MELHOR %s",t);
        lettering(477,46,1,s,GOLD);
    }else lettering(477,46,1,tracks[route],GOLD);
    band(471,389,158,75,-19,.83f,NIGHT,0xff1d3652);
    for(int i=0;i<20;i++)
        band(475+i*7,395,5,9,-3,.88f,i<velocity*18/top_speed[selected]?(i<15?GOLD:FIRE):0xff465674,NIGHT);
    snprintf(s,sizeof s,"%03d",(int)(velocity*3.6f));lettering(478,414,5,s,MILK);
    lettering(572,434,1,"KM/H",GOLD);
    band(15,417,151,47,-10,.83f,NIGHT,0xff203753);
    if(race_mode!=TRIAL){
        lettering(24,427,1,"NITRO",MILK);
        for(int i=0;i<3;i++)band(66+i*26,425,22,10,-4,.88f,i<nitro?0xff67ffef:0xff485677,NIGHT);
        lettering(21,446,1,"TANQUE",MILK);
        band(62,446,77,6,-2,.86f,0xff45536a,0xff45536a);
        band(62,446,.77f*fuel,6,-2,.88f,fuel<20?FIRE:GOLD,fuel<20?FIRE:GOLD);
    }else{
        lettering(25,427,1,"RECORDE DA PISTA",GOLD);
        if(profile.records[route])format_time(t,sizeof t,profile.records[route]);
        else strcpy(t,"SEM TEMPO");
        lettering(23,441,2,t,MILK);
    }
    if(last_ticks&&race_ticks-split_start<150){
        band(219,20,205,31,-8,.83f,NIGHT,NIGHT);
        format_time(t,sizeof t,last_ticks);
        snprintf(s,sizeof s,"VOLTA %s",t);
        lettering(232,28,2,s,last_ticks==best_ticks?GOLD:MILK);
    }else if(race_mode==CUP){
        band(205,20,226,32,-8,.83f,NIGHT,NIGHT);
        if(duel())snprintf(s,sizeof s,"VS %s",names[6+cup]);
        else snprintf(s,sizeof s,"ETAPA %d/4  TOP 3",stage+1);
        center_label(29,2,s,GOLD);
    }
}
static void event_card(void){
    char s[64],t[24];
    band(66,105,538,261,-23,.84f,NIGHT,0xff1c3653);
    band(66,105,538,4,-1,.87f,GOLD,FIRE);
    lettering(86,129,1,"CIMA / BAIXO     MODO DE JOGO",0xff8ecbe0);
    lettering(83,150,3,modes[race_mode],MILK);
    for(int i=0;i<MODES;i++)band(481+i*30,131,24,6,-3,.89f,
        i==race_mode?GOLD:0xff4b6481,i==race_mode?FIRE:0xff4b6481);
    band(78,187,488,1,0,.87f,0xff4a6375,0xff4a6375);
    lettering(78,206,1,race_mode==CUP?"ESQ / DIR     COPA":"ESQ / DIR     PISTA",0xff8ecbe0);
    if(race_mode==CUP){
        snprintf(s,sizeof s,"%02d  %s",cup+1,cups[cup]);
        lettering(77,226,2,s,GOLD);
        lettering(74,253,1,"TRES PODIOS E UM DUELO FINAL",MILK);
        snprintf(s,sizeof s,"CHEFE   %s",names[6+cup]);lettering(71,271,1,s,MILK);
        lettering(69,289,1,profile.titles&(1u<<cup)?"CAMPEAO   /   CARRO LIBERADO":"TITULO EM DISPUTA",GOLD);
        for(int i=0;i<4;i++){
            snprintf(s,sizeof s,"%02d   %s",i+1,tracks[4*cup+i]);
            lettering(352,213+24*i,1,s,i==3?GOLD:MILK);
        }
    }else{
        snprintf(s,sizeof s,"%02d  %s",route+1,tracks[route]);lettering(77,226,2,s,GOLD);
        snprintf(s,sizeof s,"%d M   /   %s",(int)(course_m+.5f),race_mode==GP?"8 VOLTAS   /   12 CARROS":"1 VOLTA   /   SEM NITRO");
        lettering(74,253,1,s,MILK);
        if(race_mode==TRIAL){
            format_time(t,sizeof t,gold_ticks);
            snprintf(s,sizeof s,"OURO      %s",t);lettering(72,271,1,s,GOLD);
            if(profile.records[route])format_time(t,sizeof t,profile.records[route]);
            else strcpy(t,"SEM TEMPO");
            snprintf(s,sizeof s,"RECORDE   %s",t);lettering(70,289,1,s,MILK);
        }else lettering(72,277,1,cups[route/4],0xff8ecbe0);
        route_map(444,256,1.32f);
    }
    band(59,314,494,1,0,.87f,0xff4a6375,0xff4a6375);
    snprintf(s,sizeof s,"TITULOS %d/4     OUROS %02d/16     %s",
             count_bits(profile.titles),count_bits(profile.gold),save_note);
    lettering(65,333,1,s,MILK);
}
static void showroom(void){
    char s[64];
    int open=available(selected);
    band(25,25,348,70,-18,.81f,NIGHT,0xff203651);
    band(379,25,13,70,-18,.81f,GOLD,FIRE);
    band(398,25,7,70,-18,.81f,FIRE,FIRE);
    lettering(40,36,6,"BRASIL",MILK);lettering(275,36,6,"GT",GOLD);
    lettering(34,82,1,"1999 EDITION    /    MOMENTUM LAB    /    0.9.5",0xffadcddf);
    band(429,31,194,54,-13,.82f,NIGHT,0xff203651);
    lettering(442,42,1,race_mode==CUP?cups[cup]:tracks[route],GOLD);
    lettering(439,60,1,modes[race_mode],MILK);
    if(menu==2)event_card();
    band(28,379,597,86,-18,.82f,NIGHT,0xff203651);
    band(28,379,597,3,-1,.84f,GOLD,FIRE);
    lettering(38,392,strlen(names[selected])>10?2:3,names[selected],MILK);
    lettering(37,418,1,series[selected],GOLD);
    snprintf(s,sizeof s,"%02d/10",slot+1);
    lettering(171,418,1,s,0xff90bcd2);
    for(int i=0;i<CARS;i++){
        int id=garage[i],x=34+i*17+(i>=4?5:0)+(i>=8?5:0);
        uint32_t col=available(id)||id==selected?palette[id]:0xff52657a;
        band(x,437,13,id==selected?12:7,-3,.88f,col,col);
        if(i==slot)band(x-3,451,14,2,0,.9f,GOLD,GOLD);
    }
    if(open){
        const float stats[]={top_speed[selected]/62,acceleration[selected]/13,grip[selected]/1.08f};
        const char *labels[]={"VELOCIDADE","ARRANCADA","ADERENCIA"};
        for(int i=0;i<3;i++){
            lettering(231,399+i*19,1,labels[i],MILK);
            band(300,399+i*19,88,8,-3,.85f,0xff425672,0xff425672);
            band(300,399+i*19,88*stats[i],8,-3,.87f,GOLD,FIRE);
        }
        lettering(411,395,2,menu?"START CORRER":"START GARAGEM",GOLD);
        lettering(410,421,1,menu==2?"B   VOLTAR A GARAGEM":"A   MODOS E PISTAS",MILK);
        lettering(409,436,1,menu==2?"ESQ / DIR   ESCOLHER":"ESQ / DIR   TROCAR CARRO",MILK);
        if(menu!=2)lettering(408,449,1,"ANALOGICO GIRA   L ELEVA",0xff95b8d0);
    }else{
        lettering(235,394,2,"BLOQUEADO",GOLD);
        if(selected==3)snprintf(s,sizeof s,"VENCER COM OS 4 INICIAIS    %d/4",count_bits(profile.starters));
        else if(selected==5)snprintf(s,sizeof s,"OURO EM 4 PISTAS DISTINTAS    %d/4",count_bits(profile.gold));
        else snprintf(s,sizeof s,"VENCER A COPA %s",cups[selected-6]);
        lettering(235,419,1,s,MILK);
        lettering(234,440,1,menu==2?"B   VOLTAR A GARAGEM":"ESQ / DIR   TROCAR CARRO      A   MODOS E PISTAS",0xff91c8df);
    }
}
static void results(int rank){
    char s[64],t[24];
    const char *title="FIM DE PROVA",*go="START   GARAGEM";
    if(race_mode==CUP){
        title=stage_clear?(duel()?"CAMPEAO":"CLASSIFICADO"):"TENTE DE NOVO";
        if(!stage_clear)go="START   REPETIR";
        else if(!duel())go=stage==2?"START   DUELO FINAL":"START   PROXIMA ETAPA";
    }else if(race_mode==TRIAL){
        const char *rating[]={"VOLTA CONCLUIDA","BRONZE","PRATA","OURO"};
        title=rating[medal];go="START   REPETIR";
    }
    band(69,104,529,273,-26,.83f,NIGHT,0xff203651);
    band(69,104,529,5,-2,.85f,GOLD,FIRE);
    center_label(129,2,tracks[route],MILK);
    center_label(160,4,title,GOLD);
    format_time(t,sizeof t,race_ticks);
    if(race_mode==TRIAL)snprintf(s,sizeof s,"%s    %s",new_best?"NOVO RECORDE":"TEMPO",t);
    else snprintf(s,sizeof s,"POSICAO %02d/%02d    %s",rank,opp_count+1,t);
    center_label(206,2,s,MILK);
    int y=240;
    for(int i=0;i<CARS;i++)if(new_cars&(1<<garage[i])){
        snprintf(s,sizeof s,"LIBERADO   %s",names[garage[i]]);
        center_label(y,2,s,0xff6ff5d8);y+=21;
    }
    if(!new_cars){
        if(race_mode==TRIAL){
            format_time(t,sizeof t,gold_ticks);snprintf(s,sizeof s,"OURO   %s    /    %d DE 16",t,count_bits(profile.gold));
        }else if(race_mode==CUP && stage_clear && !duel())snprintf(s,sizeof s,"A SEGUIR   %s",tracks[route+1]);
        else if(race_mode==CUP && !stage_clear)snprintf(s,sizeof s,"%s",duel()?"VENCE QUEM CHEGAR PRIMEIRO":"TERMINE ENTRE OS 3 PRIMEIROS");
        else {format_time(t,sizeof t,best_ticks);snprintf(s,sizeof s,"MELHOR VOLTA   %s",t);}
        center_label(245,2,s,MILK);
    }
    center_label(291,1,save_note,0xff9bc4dd);
    center_label(318,2,go,GOLD);
    if(race_mode==TRIAL||(race_mode==CUP&&(!stage_clear||!duel())))center_label(348,1,"B   VOLTAR A GARAGEM",MILK);
}
static void pause_panel(void){
    band(115,132,429,205,-25,.85f,NIGHT,0xff263e59);
    center_label(157,4,"PAUSA",GOLD);
    center_label(202,2,tracks[route],0xff9dcbdf);
    center_label(237,2,"START   CONTINUAR",MILK);
    center_label(265,2,"A   REINICIAR PROVA",MILK);
    center_label(298,1,"B   SAIR DA PROVA E VOLTAR A GARAGEM",GOLD);
}
