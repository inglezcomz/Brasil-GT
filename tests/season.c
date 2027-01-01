/* cc -std=c11 -O2 tests/season.c -lm -o /tmp/brgt-test && /tmp/brgt-test */
#include <assert.h>
#define BRASIL_GT_HOST 1
#define main dreamcast_main
#include "../src/main.c"
#undef main

static void press(unsigned b){simulate(NULL,b,b);}

/* Follow the road using normal player inputs, without moving the car
   directly, to check that all starters can finish each championship. */
static void drive(void){
    cont_state_t pad={.rtrig=255};
    for(int k=0;k<350*60 && !finished;k++){
        float h0,h1,x,z;
        sample(progress,&x,&z,&h0);
        sample(fmodf(progress+1,TRACK),&x,&z,&h1);
        float curve=1.32f*tanhf(angle_wrap(h1-h0)*80/segment_length((int)progress));
        float speed=velocity/52;
        float wish=(curve*.395f*speed*speed-.29f*(sideways-1.35f))/(grip[selected]*1.44f);
        if(fabsf(wish)<.035f||velocity<24)pad.joyx=0;
        else pad.joyx=(int)clamp(copysignf(.15f+.92f*fabsf(wish),wish)*128,-127,127);
        simulate(&pad,0,k%500==100 && race_mode!=TRIAL?CONT_A:0);
        assert(isfinite(progress) && progress>=0 && progress<TRACK);
        assert(fabsf(sideways)<9.2f);
    }
    assert(finished && lap==laps && best_ticks>0);
}

int main(void){
    reset_grid();
    assert(garage_mask()==23 && selected==0);
    press(CONT_START);
    for(int i=1;i<CARS;i++){
        press(CONT_DPAD_RIGHT);
        assert(selected==garage[i]);
        if(i>=4){press(CONT_START);assert(!started);}
    }
    press(CONT_DPAD_RIGHT);assert(selected==0);
    press(CONT_A);assert(menu==2);
    press(CONT_DPAD_UP);assert(race_mode==TRIAL);
    press(CONT_DPAD_LEFT);assert(route==15);
    press(CONT_DPAD_RIGHT);press(CONT_DPAD_DOWN);
    press(CONT_B);press(CONT_START);
    assert(started && laps==8 && opp_count==11);
    press(CONT_START);int frozen=race_ticks;
    press(0);assert(paused && race_ticks==frozen);
    press(CONT_A);assert(!paused && race_ticks==0);
    drive();press(CONT_START);assert(!started);
    press(CONT_DPAD_DOWN);assert(race_mode==CUP);
    for(int starter=0;starter<4;starter++){
        assert(garage[starter]==selected);
        for(int c=0;c<4;c++){
            assert(c==cup);
            press(CONT_START);
            for(int r=0;r<4;r++){
                assert(started && stage==r && route==c*4+r);
                assert(opp_count==(r==3?1:11));
                if(duel())assert(rival_model(0)==6+c);
                drive();
                assert(stage_clear);
                if(starter==0 && r==3)assert(available(6+c));
                if(starter==3 && c==0 && r==3)assert(new_cars==(1<<3));
                press(CONT_START);
            }
            assert(!started);
            press(CONT_A);press(CONT_DPAD_RIGHT);press(CONT_B);
        }
        assert(available(3)==(starter==3));
        press(CONT_DPAD_RIGHT);
    }
    assert(profile.titles==15 && profile.starters==15 && !available(5));
    for(int i=0;i<4;i++)press(CONT_DPAD_LEFT);
    press(CONT_DPAD_DOWN);assert(race_mode==TRIAL);
    for(int r=0;r<ROUTES;r++){
        press(CONT_START);
        assert(laps==1 && opp_count==0 && !nitro && route==r);
        drive();
        assert(medal==3 && new_best && profile.records[r]==(unsigned)race_ticks);
        assert(available(5)==(r>=3));
        press(CONT_START);drive();
        assert(!new_best && !new_cars && count_bits(profile.gold)==r+1);
        press(CONT_B);press(CONT_A);press(CONT_DPAD_RIGHT);
    }
    assert(garage_mask()==1023 && count_bits(profile.gold)==16);
    profile=(Profile){.format=PROFILE_ID};
    race_mode=CUP;cup=3;stage=3;configure_event();
    score_event(2);assert(!stage_clear && garage_mask()==23);
    stage=0;configure_event();score_event(4);assert(!stage_clear);
    score_event(3);assert(stage_clear);
    race_mode=TRIAL;configure_event();
    race_ticks=gold_ticks+1;score_event(1);assert(medal==2 && !profile.gold);
    race_ticks=gold_ticks;score_event(1);assert(medal==3 && profile.gold==1);
    puts("OK: GP, 64 cup stages, 32 time trials, locks, medals, retries and pause");
    return 0;
}
