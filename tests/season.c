/* cc -std=c11 -O2 tests/season.c -lm -o /tmp/brgt-test && /tmp/brgt-test */
#include <assert.h>
#define BRASIL_GT_HOST 1
#define main dreamcast_main
#include "../src/main.c"
#undef main

static void press(unsigned b){simulate(NULL,b,b);}

/* Follow the road using normal player inputs, without moving the car
   directly, to check that all starters can finish each championship. */
static void drive(int limit,int boost){
    cont_state_t pad={.rtrig=255};
    for(int k=0;k<650*60 && !finished && lap<limit;k++){
        float h0,h1,x,z;
        sample(progress,&x,&z,&h0);
        sample(fmodf(progress+1,TRACK),&x,&z,&h1);
        float curve=1.32f*tanhf(angle_wrap(h1-h0)*80/segment_length((int)progress));
        float speed=velocity/52;
        float wish=(curve*.395f*speed*speed-.29f*(sideways-1.35f))/(grip[selected]*1.44f);
        if(fabsf(wish)<.035f||velocity<24)pad.joyx=0;
        else pad.joyx=(int)clamp(copysignf(.15f+.92f*fabsf(wish),wish)*128,-127,127);
        simulate(&pad,0,boost && k%500==100 && race_mode!=TRIAL?CONT_A:0);
        assert(isfinite(progress) && progress>=0 && progress<TRACK);
        assert(fabsf(sideways)<9.2f);
    }
    assert(lap==limit && best_ticks>0 && finished==(race_mode!=TRIAL));
}

static void login(void){
    enter_front();
    assert(menu==LICENCE && !profile.driver.name[0]);
    press(CONT_START);press(CONT_START);
    assert(menu==LETTERS && !profile.driver.name[0]);
    press(CONT_B);press(CONT_DPAD_UP);
    for(int i=0;i<8;i++){
        assert(edit.face==i);press(CONT_DPAD_RIGHT);
    }
    press(CONT_DPAD_LEFT);press(CONT_A);press(CONT_A);
    press(CONT_A);press(CONT_DPAD_RIGHT);press(CONT_A);
    press(CONT_X);press(CONT_DPAD_RIGHT);press(CONT_A);press(CONT_START);
    assert(!strcmp(edit.name,"AC")&&field==2);
    press(CONT_DPAD_LEFT);press(CONT_A);press(CONT_DPAD_RIGHT);press(CONT_A);
    assert(menu==LICENCE);press(CONT_A);
    assert(menu==MAIN_MENU && valid_profile(&profile) && profile.driver.age==24);
    assert(profile.driver.face==7 && profile.driver.nation==1);
    press(CONT_B);assert(!menu);enter_front();assert(menu==MAIN_MENU);
    for(int i=0;i<6;i++){
        mode_cursor=i;press(CONT_A);
        if(mode_ready(i)){assert(menu==LEVELS);press(CONT_B);}
        else assert(menu==MAIN_MENU && !started);
    }
    mode_cursor=1;
}
static void award_fixture(int id,int finish){
    cup=id;race_mode=CUP;start_series();
    for(int j=0;j<4;j++){
        stage=j;reset_grid();progress=64;circuit=0;
        for(int k=0;k<11;k++){
            rival_laps[k]=0;rivals[k]=(k<finish-1?112:43)-k;
        }
        score_round();assert(overall==finish);
        if(j<3)assert(!profile.podium[id]);
    }
}
int main(void){
    Legacy old={.format=0x31475442,.titles=1,.starters=5,.gold=25,.records={55,0,0,0,1234}};
    Profile migrated;
    migrate_profile(&old,&migrated);
    assert(migrated.records[4]==1234&&!migrated.records[0]&&migrated.gold==25);
    assert(migrated.podium[0]==3 && migrated.starters==5 && !migrated.driver.name[0]);
    reset_grid();login();assert(open_tracks()==4 && garage_mask()==23);
    press(CONT_A);assert(menu==LEVELS);press(CONT_DPAD_UP);assert(difficulty==EASY);
    press(CONT_A);assert(menu==GARAGE);
    for(int i=1;i<CARS;i++){
        press(CONT_DPAD_RIGHT);assert(selected==garage[i]);
        if(i>=4){press(CONT_START);assert(!started&&menu==GARAGE);}
    }
    press(CONT_DPAD_RIGHT);press(CONT_START);assert(menu==SERIES);
    const int lengths[]={3000,1250,3145,905},turns[]={4,5,4,6};
    for(int j=0;j<4;j++){
        assert(route==j&&fabsf(course_m-lengths[j])<.5f&&turns[j]==track_laps());
        press(CONT_DPAD_RIGHT);
    }
    press(CONT_DPAD_DOWN);press(CONT_START);assert(!started&&menu==SERIES);
    press(CONT_B);press(CONT_B);press(CONT_B);assert(menu==MAIN_MENU);
    press(CONT_DPAD_DOWN);press(CONT_A);press(CONT_A);press(CONT_A);
    assert(menu==CIRCUITS && race_mode==GP);
    press(CONT_DPAD_UP);assert(route==3);press(CONT_DPAD_RIGHT);assert(route==3);
    press(CONT_DPAD_DOWN);press(CONT_START);assert(started&&laps==4&&opp_count==11);
    press(CONT_START);int frozen=race_ticks;
    press(0);assert(paused&&race_ticks==frozen);
    press(CONT_A);assert(!paused&&!race_ticks);
    drive(laps,1);press(CONT_START);assert(!started);
    award_fixture(0,4);assert(open_tracks()==4&&!profile.podium[0]);
    for(int i=0;i<4;i++){
        award_fixture(i,3);assert(open_tracks()==(i<3?8+4*i:16));
        assert(profile.podium[i]==1 && !available(6+i));
    }
    memset(profile.podium,0,sizeof profile.podium);
    award_fixture(0,2);assert(profile.podium[0]==2 && !available(6));
    for(int starter=0;starter<4;starter++){
        selected=garage[starter];slot=starter;
        for(int c=0;c<4;c++){
            cup=c;menu=SERIES;race_mode=CUP;press(CONT_START);
            for(int r=0;r<4;r++){
                assert(started&&stage==r&&route==c*4+r&&opp_count==11);
                if(r==3)assert(rival_model(0)==6+c);
                drive(laps,1);assert(finished);
                press(CONT_START);
            }
            assert(!started && profile.podium[c]==3 && available(6+c));
        }
    }
    assert(available(3)&&!available(5));
    race_mode=TRIAL;slot=selected=0;
    for(int r=0;r<ROUTES;r++){
        single_route=r;begin_race();
        assert(!opp_count&&!nitro&&!laps);
        drive(1,0);
        assert(new_best && profile.records[r]==(unsigned)last_ticks && profile.ghosts[r].valid);
        unsigned first=profile.records[r];
        float at,off;assert(ghost_pose(&at,&off)&&at==0);
        drive(2,0);assert(profile.records[r]<=first&&fuel==100);
        assert(profile.records[r]==(unsigned)best_ticks && profile.records[r]<(unsigned)race_ticks);
        assert(medal==3&&available(5)==(r>=3));
        if(!r){
            drive(10,0);assert(!finished&&lap==10&&fuel==100);
            unsigned pb=profile.records[r];last_ticks=pb+1;score_lap();
            assert(!new_best && profile.records[r]==pb);
        }
        press(CONT_START);press(CONT_B);assert(menu==CIRCUITS&&!started);
    }
    assert(garage_mask()==1023 && count_bits(profile.gold)==16);
    int prev=0;
    for(int j=0;j<3;j++){
        difficulty=j;configure_event();
        if(j)assert(prev>gold_ticks);
        prev=gold_ticks;
        float speed=rival_target(0,.45f);
        if(j){difficulty--;assert(rival_target(0,.45f)<speed);difficulty++;}
    }
    puts("OK: profiles, locks, bronze/silver/gold, 64 races, replay, 40 timed laps and AI");
}
