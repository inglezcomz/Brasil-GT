/* Physical mesh ids are stable. The carousel groups starters, champions,
   and bonus cars in that order. No locked car can start from the selector. */
enum { GP, CUP, TRIAL, MODES };
static const int garage[CARS]={0,1,4,2,6,7,8,9,3,5};
static const char *const series[CARS]={
    "1987   1.8","1959   1200","1996   1.0","1994   1.0","1994   1.0",
    "1995   1.3","1974  1.4  TUBARAO","1981   1.4","1990/91   1.8","1998/99   1.8"
};
static const char *const modes[MODES]={"GRANDE PREMIO","CAMPEONATO","CONTRA O RELOGIO"};
static int race_mode, cup, stage, single_route, slot, paused, opp_count=11, laps=8;
static int stage_clear, new_cars, new_best, medal;
typedef struct {
    uint32_t format, titles, starters, gold;
    uint32_t records[ROUTES];
} Profile;
#define PROFILE_ID 0x31475442u
static Profile profile={.format=PROFILE_ID};
static int count_bits(unsigned bits){
    int n=0;
    for(;bits;bits&=bits-1)n++;
    return n;
}
static int available(int id){
    if(id==3)return profile.starters==15;
    if(id==5)return count_bits(profile.gold)>=4;
    if(id>=6)return !!(profile.titles&(1u<<(id-6)));
    return 1;
}
static int garage_mask(void){
    int mask=0;
    for(int id=0;id<CARS;id++)if(available(id))mask|=1<<id;
    return mask;
}
static int duel(void){return race_mode==CUP && stage==3;}
static void configure_event(void){
    route=race_mode==CUP ? cup*STAGES+stage : single_route;
    opp_count=race_mode==TRIAL?0:duel()?1:11;
    laps=race_mode==TRIAL?1:race_mode==GP?8:duel()?3:2;
    init_track();
}
static int rival_model(int k){
    if(duel())return 6+cup;
    return garage[(k+(route%4))%4];
}
static int position(void){
    int rank=1;
    for(int k=0;k<opp_count;k++)
        if(rival_laps[k]*TRACK+rivals[k]>circuit*TRACK+progress)rank++;
    return rank;
}
/* A win in each *starter*, regardless of which cup, counts for the 106.
   Gold medals and vehicle titles are idempotent, including on retries. */
static void score_event(int rank){
    int before=garage_mask();
    stage_clear=race_mode==CUP && rank<=(duel()?1:3);
    new_best=medal=0;
    if(duel() && stage_clear){
        profile.titles|=1u<<cup;
        for(int i=0;i<4;i++)if(selected==garage[i])profile.starters|=1u<<i;
    }
    if(race_mode==TRIAL){
        if(!profile.records[route] || (unsigned)race_ticks<profile.records[route]){
            new_best=1;
            profile.records[route]=race_ticks;
        }
        medal=race_ticks<=gold_ticks?3:race_ticks*100<=gold_ticks*108?2:
              race_ticks*100<=gold_ticks*116?1:0;
        if(medal==3)profile.gold|=1u<<route;
    }
    new_cars=garage_mask()&~before;
}
static void format_time(char *buf,size_t size,unsigned ticks){
    snprintf(buf,size,"%02u:%02u.%02u",ticks/3600,(ticks/60)%60,ticks%60*100/60);
}
