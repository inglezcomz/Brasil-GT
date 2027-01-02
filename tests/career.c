#define BRASIL_GT_HOST 1
#define main dreamcast_main
#include "../src/main.c"
#undef main
#include <assert.h>
static void press(unsigned key){simulate(NULL,key,key);}
static void lap_test(int total){
    cont_state_t pad={.rtrig=255};
    for(int k=0;k<600*60&&!finished;k++){
        float wish=clamp((road_turn(progress,velocity)-.22f*(sideways-.8f)-1.15f*kd.yaw)
                  /fmaxf(.25f,steering_rate(velocity,grip[selected],0)),-1,1);
        float stick=(sqrtf(.72f*.72f+1.12f*fabsf(wish))-.72f)/.56f;
        pad.joyx=fabsf(wish)<.018f||velocity<12?0:(int)clamp(copysignf(.12f+.86f*stick,wish)*128,-127,127);
        simulate(&pad,0,!qualifying()&&race_ticks%500==100?CONT_A:0);
        assert(isfinite(sideways)&&progress>=0&&progress<128);
    }
    assert(finished&&lap==total&&valid_profile(&profile));
}
int main(void){
    profile.driver=(Driver){"PILOTO",22,0,4};reset_grid();enter_front();
    press(CONT_DPAD_UP);press(CONT_A);assert(menu==LEVELS&&race_mode==CAREER);
    press(CONT_DPAD_UP);press(CONT_A);assert(menu==GARAGE&&selected==4&&difficulty==0);
    press(CONT_DPAD_RIGHT);assert(selected==2);press(CONT_DPAD_RIGHT);assert(selected==4);
    press(CONT_A);assert(menu==PADDOCK&&route==16&&tour.screen==PREVIEW);
    press(CONT_B);press(CONT_A);assert(route==16&&tour.screen==PREVIEW);
    int mask=0,prev=-1;
    for(int r=0;r<=16;r++){
        assert(tour.round==r&&tour.screen==PREVIEW&&route==calendar[r]);
        assert(prev!=route/4);prev=route/4;
        mask|=1<<route;
        press(CONT_A);assert(qualifying()&&laps==2&&!opp_count&&!nitro);
        for(int i=0;i<INTRO_SHOT;i++)simulate(NULL,CONT_DPAD_UP,0);
        assert(!flyover&&!velocity&&!race_ticks&&start_ticks==PRE_GRID);
        lap_test(2);
        assert(tour.qualifying_time==last_ticks&&race_ticks==last_ticks+tour.first_lap);
        assert(tour.screen==GRID&&tour.grid>=1&&tour.grid<=12);
        press(CONT_A);assert(!started&&menu==PADDOCK);
        press(CONT_B);press(CONT_A);assert(tour.screen==GRID);
        press(CONT_A);assert(!qualifying()&&position()==tour.grid&&opp_count==11);
        assert(r||laps==6);press(CONT_START);assert(!flyover&&!paused);
        lap_test(laps);
        assert(tour.screen==REPORT&&tour.rank==finish_rank);
        printf("%02d %s P%d -> P%d (%d) %.2f\n",r,tracks[route],tour.grid,tour.rank,tour.totals[0],tour.qualifying_time/60.f);
        assert(r||tour.rank<=3);
        press(CONT_A);press(CONT_A);assert(tour.screen==MEDIA);
        int best=0;for(int j=1;j<3;j++)if(interviews[tour.question].delta[j]>interviews[tour.question].delta[best])best=j;
        for(int j=0;j<best;j++)press(CONT_DPAD_DOWN);
        press(CONT_A);assert(tour.screen==ANSWER&&tour.morale>=tour.before);
        int m=tour.morale;press(CONT_B);press(CONT_A);assert(tour.screen==ANSWER&&tour.morale==m);
        press(CONT_A);
        if(!r){assert(tour.screen==SIGN&&selected==team_car[finish_rank-1]);press(CONT_A);}
    }
    assert(mask==131071&&tour.screen==MARKET&&count_bits(tour.offer_mask)>=2);
    press(CONT_DPAD_DOWN);int team=career_cursor;press(CONT_A);
    assert(tour.season==2&&tour.round==1&&tour.team==team&&!tour.totals[0]);
    assert(!profile.gold&&!profile.titles&&open_tracks()==4);
    for(int i=0;i<16;i++)assert(!profile.records[i]);
    /* The entire field, including row six, must actually start on the
       assigned side of the line. A slower timed lap overrides warm-up. */
    tour.round=0;tour.car=4;
    for(int k=1;k<=12;k++){
        tour.screen=GRID;tour.grid=k;tour.qualifying_time=2400;
        resume_career();press(CONT_A);assert(position()==k&&circuit==-1);
        int ranks=0;
        for(int j=0;j<12;j++){
            int rank=1;
            for(int m=0;m<12;m++)rank+=distance_on_course(m)>distance_on_course(j);
            ranks|=1<<(rank-1);
        }
        assert(ranks==4095);
    }
    playing_qualifier=1;last_ticks=3100;race_ticks=4800;best_ticks=1700;
    career_finish();assert(tour.grid==12&&tour.qualifying_time==3100&&tour.first_lap==1700);
    memset(&tour,0,sizeof tour);tour.season=1;tour.car=4;tour.strength=0;playing_qualifier=0;
    for(int i=1;i<=4;i++){
        finish_rank=i;career_finish();resume_career();press(CONT_A);
        if(i==4){
            assert(tour.screen==RETRY);press(CONT_A);assert(menu==GARAGE&&selected==4);
        }else{
            assert(tour.car==team_car[i-1]&&tour.team==i-1);
            press(CONT_DPAD_UP);press(CONT_A);assert(tour.morale<tour.before);
        }
    }
    tour.round=16;tour.team=1;tour.morale=10;for(int i=1;i<12;i++)tour.totals[i]=50;
    marketplace();assert(tour.screen==MARKET&&!tour.offer_mask);
    resume_career();press(CONT_A);assert(menu==GARAGE&&!tour.round&&tour.season==2);
    tour.round=16;tour.morale=80;tour.team=0;tour.totals[0]=300;
    marketplace();assert(tour.offer_mask&1);tour.morale=5;marketplace();assert(!(tour.offer_mask&1));
    printf("OK: classification, 17 events, press, morale, contracts, no offer, migration size %zu\n",sizeof(Profile));
}
