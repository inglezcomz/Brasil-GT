/* Stable vehicle ids, independent of the two rows of driver portraits. */
enum { GP, CUP, TRIAL, CAREER, MODES };
enum { BACK_TO_TITLE, GARAGE, LICENCE, LETTERS, MAIN_MENU, LEVELS, SERIES, CIRCUITS, PADDOCK };
enum { EASY, MEDIUM, HARD };
static int race_mode=CUP, cup, stage, single_route, slot, paused, opp_count=11, laps=4;
#include "career.h"
static const int garage[CARS]={0,1,4,2,6,7,8,9,3,5};
static const char *const series[CARS]={
    "1987   1.8","1959   1200","1996   1.0","1994   1.0","1994   1.0",
    "1995   1.3","1974  1.4  TUBARAO","1981   1.4","1990/91   1.8","1998/99   1.8"
};
static const char *const modes[MODES]={"ARCADE","CAMPEONATOS","GHOST MODE","CARREIRA"};
static const char *const levels[]={"FÁCIL","MÉDIO","DIFÍCIL"};
static const char *const awards[]={"SEM MEDALHA","BRONZE","PRATA","OURO"};
static const char *const countries[]={
    "BRASIL","ARGENTINA","URUGUAI","PARAGUAI","BOLÍVIA","CHILE","COLÔMBIA","EQUADOR",
    "PERU","VENEZUELA","MÉXICO","ESTADOS UNIDOS","CANADÁ","PORTUGAL","ESPANHA","FRANÇA",
    "ITÁLIA","ALEMANHA","REINO UNIDO","IRLANDA","PAÍSES BAIXOS","BÉLGICA","SUÍÇA","ÁUSTRIA",
    "POLÔNIA","UCRÂNIA","RÚSSIA","FINLÂNDIA","SUÉCIA","DINAMARCA","NORUEGA","GRÉCIA",
    "JAPÃO","CHINA","COREIA DO SUL","ÍNDIA","TAILÂNDIA","INDONÉSIA","MALÁSIA","SINGAPURA",
    "AUSTRÁLIA","NOVA ZELÂNDIA","ÁFRICA DO SUL","ANGOLA","MOÇAMBIQUE","MARROCOS","NIGÉRIA","EGITO"
};
enum { NATIONS=sizeof countries/sizeof *countries };
typedef struct { char name[13]; uint8_t age,nation,face; } Driver;
typedef struct {
    uint16_t when[TRACK];
    int8_t lane[TRACK];
    uint8_t car,valid;
} Ghost;
typedef struct {
    uint32_t format,titles,starters,gold,records[ROUTES];
} Legacy;
typedef struct {
    uint32_t format,titles,starters,gold,records[ROUTES];
    Driver driver;
    uint8_t podium[CUPS];
    Ghost ghosts[ROUTES];
    uint32_t past_gold;
    Career career;
} Profile;
#define PREVIOUS_ID 0x32475442u
#define V98_ID 0x33475442u
#define V99_ID 0x34475442u
#define PROFILE_ID 0x35475442u
static Profile profile={.format=PROFILE_ID};
#define tour (profile.career)
static float boost_duration,fuel_cost;
static int new_cars, new_best, medal, difficulty=MEDIUM, overall, new_cup;
static int points[12],placing[STAGES][12],live_order[12];
static int count_bits(unsigned bits){
    int n=0;for(;bits;bits&=bits-1)n++;
    return n;
}
static int cup_open(int c){
    if(c<0 || c>=CUPS)return 0;
    for(int j=0;j<c;j++)if(!profile.podium[j])return 0;
    return 1;
}
static int open_tracks(void){
    int n=1;while(n<CUPS && cup_open(n))n++;
    return n*STAGES;
}
static int time_gold(void){return count_bits(profile.gold)+profile.past_gold;}
static int available(int id){
    if(id==3)return profile.starters==15;
    if(id==5)return time_gold()>=4;
    if(id>=6)return !!(profile.titles&(1u<<(id-6)));
    return 1;
}
static int garage_mask(void){
    int mask=0;
    for(int id=0;id<CARS;id++)if(available(id))mask|=1<<id;
    return mask;
}
static int final_round(void){return race_mode==CUP && stage==STAGES-1;}
static void set_target_time(void){
    const float gold_speed[]={44,50,55};
    gold_ticks=6*(int)ceilf(10*(.65f+course_m/gold_speed[difficulty]));
}
static void configure_event(void){
    route=race_mode==CAREER?calendar[tour.round]:race_mode==CUP?cup*STAGES+stage:single_route;
    opp_count=(race_mode==TRIAL||qualifying())?0:11;
    init_track();
    laps=race_mode==TRIAL?0:qualifying()?2:route==CURITIBA?6:track_laps();
    float distance=course_m*(route==CURITIBA?6:track_laps());
    boost_duration=clamp(distance*.000365f,1.95f,7.3f);
    fuel_cost=distance>0?fminf(.0058f,55.f/distance):0;
    set_target_time();
}
static int rival_model(int k){
    if(race_mode==CAREER)return tour.round?garage[(k*3+1)%4]:(k%2?4:2);
    if(k==0 && final_round())return 6+cup;
    return garage[(k+(race_mode==CUP?cup:route%4))%4];
}
static float distance_on_course(int id){
    return id?rival_laps[id-1]*TRACK+rivals[id-1]:circuit*TRACK+progress;
}
static int position(void){
    int rank=1;
    for(int id=1;id<=opp_count;id++)
        if(distance_on_course(id)>distance_on_course(0))rank++;
    return rank;
}
static void start_series(void){
    stage=0;
    memset(points,0,sizeof points);memset(placing,0,sizeof placing);
    overall=0;
}
/* One persistent grid id per rival. Break ties by counts of best finishes
   and, if still tied, by the most recent result. */
static int higher(int a,int b){
    if(points[a]!=points[b])return points[a]>points[b];
    for(int rank=1;rank<=12;rank++){
        int d=0;
        for(int j=0;j<=stage;j++)d+=(placing[j][a]==rank)-(placing[j][b]==rank);
        if(d)return d>0;
    }
    return placing[stage][a]<placing[stage][b];
}
static void score_round(void){
    const int value[]={25,18,15,12,10,8,6,4,2,1,0,0};
    int before=garage_mask();
    for(int i=0;i<12;i++){
        int rank=1;
        for(int j=0;j<12;j++){
            float delta=distance_on_course(j)-distance_on_course(i);
            if(delta>0 || (delta==0 && j<i))rank++;
        }
        placing[stage][i]=rank;
        points[i]+=value[rank-1];
    }
    for(int i=0;i<12;i++){
        int place=0;for(int j=0;j<12;j++)place+=higher(j,i);
        live_order[place]=i;
        if(!i)overall=place+1;
    }
    if(!final_round()||overall>3||!cup_open(cup))return;
    int next_was_open=cup_open(cup+1);
    medal=4-overall;
    if(medal>profile.podium[cup])profile.podium[cup]=medal;
    new_cup=!next_was_open && cup_open(cup+1);
    if(overall==1){
        profile.titles|=1u<<cup;
        for(int i=0;i<4;i++)if(selected==garage[i])profile.starters|=1u<<i;
    }
    new_cars=garage_mask()&~before;
}
static void format_time(char *buf,size_t size,unsigned ticks){
    snprintf(buf,size,"%02u:%02u.%02u",ticks/3600,(ticks/60)%60,ticks%60*100/60);
}
