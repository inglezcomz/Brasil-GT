/* Career state transitions. A qualifying run has its own timer, no traffic,
   no boost and no connection to Ghost Mode records. */
static void begin_race(void);
static void reset_grid(void);
static const char *pilot_name(int i){return i?drivers[i-1]:profile.driver.name;}
static int stand_order(int i){
    int pos=1;
    for(int k=0;k<12;k++)
        if(tour.totals[k]>tour.totals[i]||(tour.totals[k]==tour.totals[i]&&k<i))pos++;
    return pos;
}
static int ranked_pilot(int position){
    for(int k=0;k<12;k++)if(stand_order(k)==position)return k;
    return 0;
}
static int ai_seed(int k){
    /* Persistent driver personalities with a deterministic form change
       from one weekend to another. Same order after a VMU reload. */
    int pair=k/2;
    return k==10?10:pair*2+((k+tour.round+tour.season+pair)%2);
}
static int qual_target(int k){
    /* Per-layout rolling-lap factors calibrated with normal steering,
       unboosted. The second lap starts at racing speed. */
    static const float pace[]={.934f,.974f,.989f};
    static const float bend[]={.983f,.945f,.976f,.938f,.984f,.971f,.975f,.981f,
        .980f,.981f,.984f,.986f,.950f,.985f,.975f,.979f,.961f};
    float factor=(pace[difficulty]+.00065f*tour.round-.0086f*ai_seed(k));
    return (int)ceilf(course_m*60/(58.2f*factor*bend[route]));
}
static void grid_slot(int n,float *p,int *count,float *off){
    float delta=-3.8f-5.35f*(n-1);
    int j=TRACK-1;
    while(j>0 && delta< -span_m[j])delta+=span_m[j--];
    *p=j+1+delta/span_m[j];*count=-1;*off=(n%2?-1:1)*3.28f*road_scale;
}
static void position_grid(void){
    float h;
    grid_slot(tour.grid,&progress,&circuit,&sideways);
    sample(progress,&player_x,&player_z,&h);
    player_x+=sideways*cosf(h);player_z-=sideways*sinf(h);
    kd.x=sideways/(8*road_scale);travel_heading=cam_heading=player_heading=h;
    for(int i=0;i<11;i++){
        int pos=ai_seed(i)+1;
        if(pos>=tour.grid)pos++;
        grid_slot(pos,&rivals[i],&rival_laps[i],&rival_lane[i]);
    }
}
static void choose_model(int car){
    selected=car;
    for(int i=0;i<CARS;i++)if(garage[i]==car)slot=i;
}
static void resume_career(void){
    started=paused=finished=playing_qualifier=flyover=0;menu=PADDOCK;
    difficulty=tour.strength;career_cursor=0;
    choose_model(tour.car);
    route=calendar[tour.round];init_track();
    if(tour.screen==MARKET)while(career_cursor<4&&!(tour.offer_mask&(1<<career_cursor)))career_cursor++;
}
static void enter_tryout(void){
    unsigned year=tour.season;
    memset(&tour,0,sizeof tour);tour.season=year?year:1;
    tour.strength=difficulty;tour.screen=PREVIEW;tour.car=selected;tour.morale=55;
    resume_career();save_profile();
}
static int race_goal(void){return tour.team==0?3:tour.team==1?5:7;}
static int season_goal(void){return tour.team==0?4:tour.team==1?6:8;}
static void career_finish(void){
    if(qualifying()){
        tour.first_lap=(uint16_t)fminf(65535,race_ticks-last_ticks);
        tour.qualifying_time=(uint16_t)fminf(65535,last_ticks);
        tour.grid=1;
        for(int k=0;k<11;k++)if(qual_target(k)<last_ticks)tour.grid++;
        tour.screen=GRID;
        if(tour.round&&tour.grid==1)tour.poles++;
    }else{
        tour.screen=REPORT;tour.rank=finish_rank;tour.winner=finish_order[0];tour.second=finish_order[1];tour.third=finish_order[2];tour.last_model=selected;
        if(tour.round){
            const unsigned award[]={25,18,15,12,10,8,6,4,2,1,0,0};
            for(int i=0;i<12;i++)tour.totals[finish_order[i]]+=award[i];
            if(finish_rank==1)tour.wins++;
            int goal=race_goal();
            tour.morale=(int)clamp(tour.morale+(finish_rank<=goal?3:-4),0,100);
        }else if(finish_rank<=3){
            tour.team=finish_rank-1;tour.car=team_car[tour.team];tour.morale=60;
        }
        tour.question=!tour.round?0:tour.round==16?7:finish_rank==1?1:
           finish_rank+2<=tour.grid?2:finish_rank>tour.grid+2?3:4+tour.round%3;
    }
    save_profile();
}
static void marketplace(void){
    int pos=stand_order(0),m=tour.morale,current=tour.team;
    int target=season_goal();
    unsigned mask=0;
    if(m>=48 && (pos<=target || (pos<=target+2&&m>=78)))mask=1u<<current;
    if(pos<=3&&m>=42 && current!=0)mask|=1;
    if(pos<=5&&m>=32 && current!=1)mask|=2;
    if(pos<=7&&m>=28 && current!=2)mask|=4;
    if((tour.wins||pos<=9)&&current!=3)mask|=8;
    if(m>=66&&current!=4)mask|=16;
    tour.offer_mask=mask;tour.screen=MARKET;
}
typedef struct {const char *ask,*option[3];int delta[3];} Interview;
static const Interview interviews[]={
 {"COMO VOCÊ RECEBEU A PROPOSTA?",{"QUERO CRESCER COM A EQUIPE.","VOU BRIGAR POR VITÓRIAS.","É UM TRAMPOLIM PARA ALGO MAIOR."},{8,3,-8}},
 {"QUEM DECIDIU ESTA VITÓRIA?",{"EU TIREI TUDO DESSE CARRO.","O ACERTO DOS BOXES FOI DECISIVO.","A DISPUTA ME FEZ ANDAR MAIS."},{-6,7,2}},
 {"COMO GANHOU TANTAS POSIÇÕES?",{"TIVE PACIÊNCIA NAS CURVAS.","EU SALVEI O FIM DE SEMANA.","FOI A ESTRATÉGIA DO NOSSO BOX."},{3,-7,8}},
 {"O QUE DEU ERRADO NA CORRIDA?",{"PRECISO REVER MINHAS FREADAS.","ESSE CARRO NÃO AJUDA.","VAMOS ANALISAR OS DADOS JUNTOS."},{4,-10,7}},
 {"VOCÊ CONCORDA COM O ACERTO?",{"O TIME OUVIU MINHAS SUGESTÕES.","NINGUÉM ESCUTA O PILOTO.","AINDA QUERO TESTAR OUTRA OPÇÃO."},{7,-9,2}},
 {"COMO É A PRESSÃO POR PONTOS?",{"COBREM A DIRETORIA.","A META É DIFÍCIL E POSSÍVEL.","VOU AJUDAR A EQUIPE A EVOLUIR."},{-9,2,6}},
 {"O QUE FALTA PARA ANDAR NA FRENTE?",{"PRECISAMOS TREINAR AS LARGADAS.","UM CARRO DE VERDADE.","ESTAMOS NO CAMINHO CERTO."},{4,-9,6}},
 {"VOCÊ FICA PARA A PRÓXIMA TEMPORADA?",{"A PRIORIDADE É RENOVAR.","VOU OUVIR TODAS AS PROPOSTAS.","JÁ DEI O QUE PODIA AQUI."},{8,0,-9}}
};
static void next_round(void){
    tour.round++;tour.grid=0;tour.first_lap=tour.qualifying_time=0;tour.screen=PREVIEW;
}
static void career_input(int ok,int back,int move){
    if(back){menu=MAIN_MENU;return;}
    if(tour.screen==MEDIA)career_cursor=(career_cursor+3+move)%3;
    if(tour.screen==MARKET&&tour.offer_mask&&move){
        int step=move>0?1:-1;
        do career_cursor=(career_cursor+5+step)%5;while(!(tour.offer_mask&(1<<career_cursor)));
    }
    if(!ok)return;
    switch(tour.screen){
        case PREVIEW:case GRID:
            playing_qualifier=tour.screen==PREVIEW;begin_race();return;
        case REPORT:
            tour.screen=!tour.round&&tour.rank>3?RETRY:MEDIA;break;
        case MEDIA:
            tour.answer=career_cursor;tour.before=tour.morale;
            tour.morale=(int)clamp(tour.morale+interviews[tour.question].delta[career_cursor],0,100);
            tour.screen=ANSWER;break;
        case ANSWER:
            if(!tour.round)tour.screen=SIGN;
            else if(tour.round==16)marketplace();
            else next_round();
            break;
        case SIGN:next_round();break;
        case MARKET:{
            int season=tour.season,old=tour.team,level=tour.strength,offers=tour.offer_mask;
            int mood=career_cursor==old?tour.morale:58;
            memset(&tour,0,sizeof tour);
            tour.strength=level;tour.season=season<65535?season+1:65535;
            if(offers){
                tour.team=career_cursor;tour.car=team_car[career_cursor];tour.morale=mood;
                next_round();
            }else tour.screen=RETRY;
            if(offers)break;
            /* A free agent without a seat can re-enter the trials. */
        }
        /* fall through */
        case RETRY:
            tour.round=0;tour.screen=TRYOUT;choose_model(4);reset_grid();menu=GARAGE;save_profile();return;
        default:return;
    }
    resume_career();save_profile();
}
