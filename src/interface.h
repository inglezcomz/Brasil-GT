/* 640x480, opaque UI. Reading order follows the pad, with a consistent
   confirmation line and explicit unavailable states. */
#define ICE 0xff93c5e5u
#define TEAL 0xff55eed1u
#define INK 0xff08152bu
#define TILE 0xff142f50u
#define SNOW 0xfff3fbffu
static pvr_poly_hdr_t portraits_hdr;
static pvr_ptr_t portraits;
static void load_portraits(void){
    FILE *fp=fopen("/cd/faces.dat","rb");
    if(!fp)return;
    uint16_t *pixels=malloc(262144);
    if(pixels && fread(pixels,1,262144,fp)==262144){
        portraits=pvr_mem_malloc(262144);
        if(portraits){
            pvr_poly_cxt_t ctx;
            pvr_txr_load(pixels,portraits,262144);
            pvr_poly_cxt_txr(&ctx,PVR_LIST_OP_POLY,PVR_TXRFMT_RGB565|PVR_TXRFMT_NONTWIDDLED,
                             512,256,portraits,PVR_FILTER_BILINEAR);
            ctx.gen.culling=PVR_CULLING_NONE;ctx.txr.env=PVR_TXRENV_MODULATE;
            pvr_poly_compile(&portraits_hdr,&ctx);
        }
    }
    free(pixels);fclose(fp);
}
static void portrait(int n,int x,int y,int size,int bright){
    if(!portraits){
        char s[4];snprintf(s,sizeof s,"%02d",n+1);
        lettering(x+6,y+6,2,s,GOLD);return;
    }
    float u=(n%4)*.25f+.002f,v0=(n/4)*.5f+.004f;
    uint32_t c=bright?0xffffffff:0xff92a9c6;
    pvr_prim(&portraits_hdr,sizeof(header));active_header=-2;
    tv(x,y,.92f,u,v0,c,0);tv(x+size,y,.92f,u+.246f,v0,c,0);
    tv(x,y+size,.92f,u,v0+.492f,c,0);tv(x+size,y+size,.92f,u+.246f,v0+.492f,c,1);
    use_flat();
}
static void mid(int x,int y,int n,const char *s,uint32_t col){
    lettering(x-width_chars(s)*3*n,y,n,s,col);
}
static void pane(int x,int y,int w,int h,uint32_t col){
    band(x,y,w,h,0,.82f,col,col);
}
static void accent(int x,int y,int w,int h,int selected_row){
    if(selected_row){
        band(x-3,y+4,w,h,-10,.839f,INK,INK);
        band(x,y,w,h,-10,.85f,0xffffdc60,GOLD);
        band(x-8,y,5,h,-10,.86f,FIRE,0xfff45728);
    }else band(x,y,w,h,-10,.84f,0xff203f62,0xff122745);
}
static void footer(const char *s){
    band(0,425,640,55,0,.86f,0xff051127,0xff091b32);
    band(0,425,640,2,0,.87f,0xff387293,0xff326079);
    center_label(445,width_chars(s)<=49?2:1,s,SNOW);
}
static void backdrop(const char *title,const char *tag){
    band(0,0,640,480,0,.02f,0xff184275,INK);
    for(int j=0;j<8;j++)
        band(162+j*86+(ui_ticks%180)*.47f,0,42,480,-206,.04f,0xff204873,0xff0b1a36);
    band(0,0,640,86,0,.70f,0xff061124,0xff0d213d);
    band(0,82,640,4,0,.74f,0xff39b6df,TEAL);
    band(0,82,185,4,-8,.76f,GOLD,FIRE);
    band(17,19,7,47,-13,.79f,TEAL,0xff169cda);
    lettering(38,17,1,"BRASIL GT   /   1999 EDITION",TEAL);
    lettering(34,37,4,title,SNOW);
    int len=width_chars(tag)*6;
    for(int r=0;r<2;r++)for(int j=0;j<7;j++)
        if((j+r)%2==0)band(547+10*j-r*3,17+9*r,10,9,-3,.76f,GOLD,0xfffb9032);
    lettering(610-len,54,1,tag,ICE);
}
static void licence_page(void){
    char s[64];
    backdrop("CRIAR PILOTO","PRIMEIRO ACESSO");
    for(int j=0;j<8;j++){
        int x=34+j%4*80,y=119+j/4*80,sel=j==edit.face;
        pane(x-3,y-3,77,77,sel?GOLD:0xff30496b);
        portrait(j,x,y,71,sel);
        if(sel)band(x-3,y+71,77,4,0,.93f,FIRE,FIRE);
    }
    pane(31,290,311,111,INK);
    portrait(edit.face,39,298,95,1);
    snprintf(s,sizeof s,"PILOTO  %02d",edit.face+1);
    lettering(150,314,2,s,GOLD);
    lettering(150,349,1,"APARÊNCIA LIVRE",SNOW);
    lettering(150,370,1,"SEM BÔNUS DE DESEMPENHO",ICE);
    const char *desc[]={"RETRATO","NOME","IDADE","NACIONALIDADE",""};
    for(int j=0;j<5;j++){
        int y=110+60*j,on=field==j;
        accent(374,y,238,52,on);
        if(j<4)lettering(387,y+9,1,desc[j],on?0xff344263:ICE);
        if(!j)snprintf(s,sizeof s,"-  %02d / 08  -",edit.face+1);
        if(j==1)snprintf(s,sizeof s,"%s",*edit.name?edit.name:"DIGITAR NOME");
        if(j==2)snprintf(s,sizeof s,"%d ANOS",edit.age);
        if(j==3)snprintf(s,sizeof s,"%s",countries[edit.nation]);
        if(j==4)strcpy(s,"CONFIRMAR PILOTO");
        lettering(384,y+(j==4?18:26),2,s,on?INK:j==4?TEAL:SNOW);
    }
    footer(field==1?"A  DIGITAR     START  CONFIRMAR     B  VOLTAR":
        "DIRECIONAL  EDITAR    A  AVANÇAR    START  SALVAR");
}
static void keyboard_page(void){
    backdrop("NOME DO PILOTO","ATÉ 12 CARACTERES");
    portrait(edit.face,37,102,62,1);
    pane(106,102,499,62,INK);
    lettering(127,118,4,edit.name,SNOW);
    if(strlen(edit.name)<12 && ui_ticks%50<36)rect(127+24*strlen(edit.name),148,18,3,TEAL);
    lettering(473,128,1,alert?"VERIFIQUE O NOME":"X   APAGAR",alert?FIRE:ICE);
    for(int i=0;i<40;i++){
        int x=44+(i%8)*71,y=181+(i/8)*47;
        accent(x,y,60,39,i==letter);
        char k[2]={i<38?keys[i]:0,0};
        const char *str=i==39?"OK":i==38?"DEL":i==36?"ESP":k;
        mid(x+25,y+(i>=36?13:9),i>=36?2:3,str,i==letter?INK:i>=36?TEAL:SNOW);
    }
    footer("A  INSERIR     X  APAGAR     START  CONCLUIR");
}
static void main_page(void){
    const Driver *d=&profile.driver;
    char s[64];
    backdrop("MENU PRINCIPAL","ESCOLHA O MODO");
    pane(32,110,192,297,INK);
    portrait(d->face,40,118,176,1);
    band(40,291,176,3,0,.93f,GOLD,FIRE);
    mid(128,311,2,d->name,GOLD);
    snprintf(s,sizeof s,"%d ANOS   /   %s",d->age,countries[d->nation]);
    mid(128,344,1,s,SNOW);
    mid(128,378,1,save_note,ICE);
    for(int j=0;j<6;j++){
        int y=108+51*j,sel=j==mode_cursor;
        accent(254,y,355,43,sel);
        lettering(263,y+15,2,options[j],sel?INK:mode_ready(j)?SNOW:ICE);
        if(!mode_ready(j))lettering(538,y+18,1,"EM BREVE",sel?INK:GOLD);
        else{
            if(j==1)snprintf(s,sizeof s,"%d/4 COPAS",open_tracks()/4);
            if(j==2)snprintf(s,sizeof s,"%02d PISTAS",open_tracks());
            if(j==3)strcpy(s,"SEM LIMITE");
            lettering(533,y+18,1,s,sel?INK:TEAL);
        }
    }
    if(!mode_ready(mode_cursor)){
        if(mode_cursor==4)footer("EM BREVE    /    ATÉ 4 JOGADORES LOCAIS");
        else footer("EM BREVE    /    ESCOLHA OUTRO MODO");
    }else footer("A  SELECIONAR                    B  TÍTULO");
}
static void difficulty_page(void){
    backdrop("DIFICULDADE",modes[race_mode]);
    const char *pace[]={"RIVAIS CAUTELOSOS NAS CURVAS","RITMO FORTE E DISPUTAS MAIS PRÓXIMAS","FRENAGEM TARDIA E RETOMADAS RÁPIDAS"};
    const char *trial[]={"META DE OURO ACESSÍVEL","META DE OURO INTERMEDIÁRIA","META DE OURO MAIS EXIGENTE"};
    for(int j=0;j<3;j++){
        int y=124+91*j,on=j==difficulty;
        accent(57,y,535,75,on);
        lettering(74,y+18,3,levels[j],on?INK:SNOW);
        lettering(72,y+52,1,race_mode==TRIAL?trial[j]:pace[j],on?INK:ICE);
        for(int k=0;k<3;k++){
            uint32_t color=k<=j?(on?INK:TEAL):on?0xffd8952a:0xff354968;
            band(494+k*24,y+41-9*k,17,15+9*k,-5-2*k,.88f,color,color);
        }
    }
    footer("A  ESCOLHER CARRO                B  VOLTAR");
}
static void place_title(int x,int y,int index,int size){
    mid(x,y,size,tracks[index],SNOW);
    mid(x,y+size*7+11,size>2?2:1,subtitle(index),ICE);
}
static void course_page(void){
    int championship=menu==SERIES;
    char s[64],time[24];
    backdrop(championship?"CAMPEONATOS":"ESCOLHA A PISTA",levels[difficulty]);
    pane(287,107,325,300,INK);
    int row=championship?cup:single_route%4;
    if(championship){
        lettering(35,114,2,"REGIÕES",ICE);
    }else{
        snprintf(s,sizeof s,"%02d  %s",route/4+1,cups[route/4]);
        lettering(35,114,2,s,TEAL);
    }
    for(int j=0;j<4;j++){
        int y=146+j*64;
        int r=(route/4)*4+j,on=j==row;
        accent(40,y,221,55,on);
        if(championship){
            snprintf(s,sizeof s,"%02d %s",j+1,cups[j]);
            lettering(49,y+11,2,s,on?INK:SNOW);
            const char *mark=!cup_open(j)?"BLOQUEADO":profile.podium[j]?awards[profile.podium[j]]:"DISPONÍVEL";
            lettering(49,y+36,1,mark,on?INK:cup_open(j)?TEAL:GOLD);
        }else{
            lettering(50,y+12,2,tracks[r],on?INK:SNOW);
            lettering(48,y+36,1,subtitle(r),on?INK:ICE);
        }
    }
    if(championship)snprintf(s,sizeof s,"ETAPA  %d / 4",map_stage+1);
    else snprintf(s,sizeof s,"%s   /   %02d DE %02d",modes[race_mode],single_route+1,open_tracks());
    mid(450,120,1,s,TEAL);
    place_title(450,145,route,3);
    route_map(450,268,1.79f);
    if(race_mode==TRIAL){
        format_time(time,sizeof time,gold_ticks);
        snprintf(s,sizeof s,"OURO   %s",time);
        mid(450,354,2,s,GOLD);
        if(profile.records[route]){
            format_time(time,sizeof time,profile.records[route]);
            snprintf(s,sizeof s,"RECORDE   %s",time);
        }else strcpy(s,"PRIMEIRA VOLTA   /   SEM FANTASMA");
    }else{
        snprintf(s,sizeof s,"%d M   /   %d VOLTAS",(int)(course_m+.5f),track_laps());
        mid(450,354,2,s,GOLD);
        if(championship&&!cup_open(cup))snprintf(s,sizeof s,"BRONZE NECESSÁRIO   /   %s",cups[cup-1]);
        else if(championship)snprintf(s,sizeof s,"CHEFE   /   %s",names[6+cup]);
        else snprintf(s,sizeof s,"%s   /   12 NO GRID",names[selected]);
    }
    mid(450,385,1,s,alert?FIRE:ICE);
    if(championship&&!cup_open(cup))footer("BLOQUEADO    /    PÓDIO NA COPA ANTERIOR");
    else if(championship)footer("ESQ DIR  VER ETAPAS     START  INICIAR COPA");
    else if(open_tracks()>4)footer("ESQ DIR  REGIÃO     CIMA BAIXO  PISTA    A  IR");
    else footer("CIMA BAIXO  PISTA     START  CORRER     B  VOLTAR");
}
static void front_frame(void){
    pvr_wait_ready();pvr_scene_begin();pvr_list_begin(PVR_LIST_OP_POLY);
    pvr_prim(&header,sizeof header);active_header=-1;
    if(menu==LICENCE)licence_page();
    else if(menu==LETTERS)keyboard_page();
    else if(menu==MAIN_MENU)main_page();
    else if(menu==LEVELS)difficulty_page();
    else course_page();
    pvr_list_finish();pvr_scene_finish();
}
static void showroom(void){
    char s[64];int open=available(selected);
    band(27,21,347,68,-18,.84f,NIGHT,0xff203651);
    band(379,21,8,68,-18,.85f,GOLD,FIRE);
    band(392,21,225,68,-18,.84f,NIGHT,TILE);
    lettering(42,33,3,"GARAGEM",MILK);
    lettering(41,68,1,"BRASIL GT   /   1999 EDITION   /   0.9.7",TEAL);
    portrait(profile.driver.face,307,28,53,1);
    lettering(409,37,2,modes[race_mode],SNOW);
    lettering(406,65,2,levels[difficulty],GOLD);
    band(27,373,598,90,-18,.84f,NIGHT,TILE);
    band(27,373,598,3,-1,.85f,GOLD,FIRE);
    lettering(33,389,width_chars(names[selected])>10?2:3,names[selected],SNOW);
    lettering(33,415,1,series[selected],GOLD);
    snprintf(s,sizeof s,"%02d/10",slot+1);lettering(167,415,1,s,ICE);
    for(int i=0;i<CARS;i++){
        int id=garage[i],x=31+i*17+(i>=4?5:0)+(i>=8?5:0);
        uint32_t col=available(id)||id==selected?palette[id]:0xff52657a;
        band(x,434,13,id==selected?12:7,-3,.88f,col,col);
        if(i==slot)band(x-3,448,14,2,0,.9f,GOLD,GOLD);
    }
    if(open){
        const float stats[]={top_speed[selected]/62,acceleration[selected]/13,grip[selected]/1.08f};
        const char *labels[]={"VELOCIDADE","ARRANCADA","ADERÊNCIA"};
        for(int i=0;i<3;i++){
            lettering(230,394+i*20,1,labels[i],MILK);
            band(302,394+i*20,84,8,-3,.87f,0xff425672,0xff425672);
            band(302,394+i*20,84*stats[i],8,-3,.89f,GOLD,FIRE);
        }
        lettering(407,390,2,race_mode==CUP?"A  VER COPAS":"A  VER PISTAS",GOLD);
        lettering(407,416,1,"ESQ / DIR   TROCAR CARRO",SNOW);
        lettering(407,431,1,"ANALÓGICO GIRA   L ELEVA",ICE);
        lettering(407,445,1,"B   VOLTAR",ICE);
    }else{
        lettering(234,390,2,"BLOQUEADO",alert?FIRE:GOLD);
        if(selected==3)snprintf(s,sizeof s,"GANHE COPAS COM OS 4 INICIAIS   %d/4",count_bits(profile.starters));
        else if(selected==5)snprintf(s,sizeof s,"OURO EM 4 PISTAS NO GHOST MODE   %d/4",count_bits(profile.gold));
        else snprintf(s,sizeof s,"OURO NA COPA %s",cups[selected-6]);
        lettering(233,418,1,s,SNOW);lettering(233,439,1,"ESQ / DIR   TROCAR CARRO     B   VOLTAR",ICE);
    }
}
static void cockpit(int rank){
    char s[64],t[24];
    int ghost=race_mode==TRIAL;
    band(17,16,166,49,-10,.83f,NIGHT,TILE);
    band(17,16,5,49,-10,.85f,GOLD,FIRE);
    if(ghost){
        snprintf(s,sizeof s,"VOLTA %d",lap+1);lettering(29,25,2,s,SNOW);
        format_time(t,sizeof t,gold_ticks);snprintf(s,sizeof s,"OURO  %s",t);
        lettering(29,49,1,s,GOLD);
    }else{
        snprintf(s,sizeof s,"%02d",rank);lettering(30,27,4,s,GOLD);
        lettering(86,24,1,"POSIÇÃO",MILK);
        snprintf(s,sizeof s,"%d/%d",lap<laps?lap+1:laps,laps);
        lettering(85,41,2,s,MILK);lettering(126,44,1,"VOLTA",MILK);
    }
    band(464,16,161,49,-10,.83f,NIGHT,TILE);
    format_time(t,sizeof t,ghost?race_ticks-split_start:race_ticks);
    lettering(479,24,2,t,MILK);
    if(best_ticks){
        format_time(t,sizeof t,best_ticks);snprintf(s,sizeof s,"MELHOR %s",t);
    }else strcpy(s,ghost?"VOLTA ATUAL":levels[difficulty]);
    lettering(477,48,1,s,GOLD);
    band(199,16,247,49,-10,.83f,NIGHT,TILE);
    if(last_ticks&&race_ticks-split_start<200){
        format_time(t,sizeof t,last_ticks);
        center_label(24,2,t,last_ticks==best_ticks?TEAL:SNOW);
        if(ghost)snprintf(s,sizeof s,"%s   /   %s",new_best?"NOVO RECORDE":"ÚLTIMA VOLTA",awards[medal]);
        else strcpy(s,"ÚLTIMA VOLTA");
        center_label(48,1,s,GOLD);
    }else place_title(319,25,route,2);
    if(race_mode==CUP){
        band(234,68,177,22,-6,.84f,NIGHT,TILE);
        snprintf(s,sizeof s,"ETAPA %d/4   %d PONTOS",stage+1,points[0]);
        center_label(76,1,s,TEAL);
    }
    band(471,389,158,75,-19,.83f,NIGHT,0xff1d3652);
    for(int i=0;i<20;i++)
        band(475+i*7,395,5,9,-3,.88f,i<velocity*18/top_speed[selected]?(i<15?GOLD:FIRE):0xff465674,NIGHT);
    snprintf(s,sizeof s,"%03d",(int)(velocity*3.6f));lettering(478,414,5,s,MILK);
    lettering(572,434,1,"KM/H",GOLD);
    band(15,411,170,53,-10,.83f,NIGHT,TILE);
    if(!ghost){
        lettering(24,421,1,"NITRO",MILK);
        for(int i=0;i<3;i++)band(66+i*26,419,22,10,-4,.88f,i<nitro?TEAL:0xff485677,NIGHT);
        lettering(21,445,1,"TANQUE",MILK);
        band(62,445,77,6,-2,.86f,0xff45536a,0xff45536a);
        band(62,445,.77f*fuel,6,-2,.88f,fuel<20?FIRE:GOLD,fuel<20?FIRE:GOLD);
    }else{
        lettering(25,422,1,"RECORDE DA PISTA",TEAL);
        if(profile.records[route])format_time(t,sizeof t,profile.records[route]);
        else strcpy(t,"SEM TEMPO");
        lettering(23,439,2,t,MILK);
        if(new_cars&&race_ticks-split_start<200){
            pane(202,410,232,42,INK);center_label(423,2,"FIESTA LIBERADO",GOLD);
        }
    }
}
static void results(int rank){
    char s[80],t[24];
    band(61,51,535,371,-24,.83f,NIGHT,TILE);
    band(61,51,535,5,-1,.87f,GOLD,FIRE);
    place_title(320,78,route,3);
    format_time(t,sizeof t,race_ticks);
    snprintf(s,sizeof s,"POSIÇÃO %02d/12    %s",rank,t);
    center_label(148,2,s,ICE);
    if(race_mode==CUP){
        if(final_round())snprintf(s,sizeof s,"%s   /   %s",cups[cup],awards[medal]);
        else snprintf(s,sizeof s,"ETAPA %d/4    %d PONTOS",stage+1,points[0]);
        center_label(181,3,s,GOLD);
        snprintf(s,sizeof s,"%s   /   %02d NA GERAL   /   %d PTS",profile.driver.name,overall,points[0]);
        center_label(221,2,s,SNOW);
        if(final_round()){
            if(new_cup)snprintf(s,sizeof s,"COPA %s LIBERADA",cups[cup+1]);
            else if(medal)snprintf(s,sizeof s,"PÓDIO NA COPA %s",cups[cup]);
            else strcpy(s,"TERMINE A COPA NO TOP 3");
            center_label(260,2,s,TEAL);
            int y=287;
            for(int i=0;i<CARS;i++)if(new_cars&(1<<garage[i])){
                snprintf(s,sizeof s,"LIBERADO   %s",names[garage[i]]);
                center_label(y,2,s,GOLD);y+=22;
            }
        }else{
            center_label(259,1,"PRÓXIMA ETAPA",TEAL);
            place_title(320,284,route+1,2);
        }
    }else{
        center_label(202,3,"FIM DE PROVA",GOLD);
        format_time(t,sizeof t,best_ticks);
        snprintf(s,sizeof s,"MELHOR VOLTA  %s",t);center_label(260,2,s,TEAL);
    }
    center_label(337,1,save_note,ICE);
    center_label(362,2,race_mode==CUP&&!final_round()?"START   PRÓXIMA ETAPA":"START   VOLTAR",GOLD);
    if(race_mode==CUP&&!final_round())center_label(393,1,"B   ABANDONAR CAMPEONATO",ICE);
}
static void pause_panel(void){
    char s[64],t[24];
    band(116,99,430,274,-24,.85f,NIGHT,TILE);
    center_label(119,3,"PAUSA",GOLD);
    place_title(320,161,route,2);
    if(race_mode==TRIAL){
        if(last_ticks){format_time(t,sizeof t,last_ticks);snprintf(s,sizeof s,"ÚLTIMA VOLTA  %s",t);}
        else strcpy(s,"GHOST MODE   /   VOLTAS LIVRES");
        center_label(214,2,s,TEAL);center_label(240,1,save_note,ICE);
    }else center_label(221,2,levels[difficulty],ICE);
    center_label(265,2,"START   CONTINUAR",MILK);
    center_label(297,2,"A   REINICIAR",MILK);
    center_label(334,2,race_mode==CUP?"B   SAIR DA COPA":"B   ENCERRAR SESSÃO",GOLD);
}
