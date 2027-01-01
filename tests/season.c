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
        simulate(&pad,0,boost && race_ticks%500==100 && race_mode!=TRIAL?CONT_A:0);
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
static void check_rules(void){
    static const int expected[]={3,5,3,6,2,3,3,2};
    static const int charges[]={2,5,3,4};
    static const int metres[]={3000,1250,3145,905,5000,3200,3500,4310};
    assert(laps_for(3500)==3&&laps_for(3501)==2&&laps_for(5250)==2);
    assert(laps_for(5251)==1&&laps_for(10500)==1&&!laps_for(10501));
    for(int i=0;i<ROUTES;i++){
        route=i;init_track();
        assert(track_laps()>0 && course_m*track_laps()<=MAX_RACE_M);
        if(i<8){
            assert(track_laps()==expected[i] && mapped_n[i]<=96 && course_m==metres[i]);
            float length=0;
            for(int j=0;j<TRACK;j++)length+=segment_length(j);
            assert(fabsf(length-metres[i])<.05f);
        }
    }
    race_mode=GP;single_route=0;
    for(int i=0;i<4;i++){
        selected=garage[i];begin_race();assert(nitro==charges[i]);
        if(i)assert(top_speed[0]>top_speed[selected] && top_speed[selected]>.97f*top_speed[0]);
    }
    selected=0;begin_race();
    assert(light_state()==RED && !camera);
    press(CONT_Y);assert(camera);press(CONT_Y);assert(!camera);
    press(CONT_START);int left=start_ticks;
    press(CONT_A);assert(!paused && start_ticks==PRE_GRID && start_ticks>left);
    press(CONT_START);press(0);assert(paused&&start_ticks==PRE_GRID);
    press(CONT_START);assert(!paused);
    float gap=rivals[0];
    for(int t=0;t<PRE_GRID;t++){
        assert(light_state()==(t<60?RED:AMBER));
        simulate(NULL,CONT_DPAD_UP,CONT_A);
        assert(!race_ticks&&!velocity&&!progress&&nitro==2&&rivals[0]==gap);
    }
    assert(light_state()==GREEN);
    simulate(NULL,CONT_DPAD_UP,CONT_A);
    assert(race_ticks==1&&velocity>0&&nitro==1&&cue_kind==BOOST_CALL&&cue_ttl);
    press(CONT_A);assert(nitro==1);
    begin_race();
    detect_pass(0,-3);assert(!cue_ttl);
    velocity=30;detect_pass(1,-3);assert(cue_kind==PASS_CALL&&cue_ttl);
    int count=cue_no;detect_pass(1,-4);assert(cue_no==count);
    race_mode=CUP;stage=3;begin_race();velocity=35;
    shout(BOOST_CALL);detect_pass(0,-3);
    for(int n=0;n<55;n++)tick_signals();
    assert(cue_ttl&&cue_kind==BOSS_CALL);
    race_signals();pass_rival(1,1);assert(cue_kind==PEER_CALL);
    leave_race();stage=0;race_mode=CUP;reset_grid();menu=MAIN_MENU;
}
static void check_rollout(void){
    assert(finished && finish_rank==position());
    int rank=finish_rank,time=race_ticks,score=points[0],order[12],before=lap;
    float start=progress,other=rivals[1],reserve=fuel;
    Profile copy=profile;
    memcpy(order,finish_order,sizeof order);
    assert(reserve>25 && reserve<=100);
    for(int j=0;j<240;j++)simulate(NULL,CONT_DPAD_DOWN|CONT_DPAD_LEFT,0);
    assert(progress!=start && rivals[1]!=other && velocity>20);
    assert(rank==finish_rank&&time==race_ticks&&score==points[0]&&before==lap);
    assert(fuel==reserve && !memcmp(&profile,&copy,sizeof profile));
    assert(!memcmp(order,finish_order,sizeof order));
}
int main(void){
    Legacy old={.format=0x31475442,.titles=1,.starters=5,.gold=25,.records={55,0,0,0,1234,0,0,0,3456}};
    Profile migrated;
    migrate_profile(&old,&migrated);
    assert(!migrated.records[4]&&!migrated.records[0]&&migrated.records[8]==3456&&migrated.past_gold==3);
    assert(migrated.podium[0]==3 && migrated.starters==5 && !migrated.driver.name[0]);
    migrated.format=PREVIOUS_ID;migrated.driver=(Driver){"BIA",26,0,6};
    migrated.records[1]=2300;migrated.records[4]=1155;migrated.ghosts[4].valid=1;
    migrated.gold=0x131;migrated.ghosts[1].valid=1;
    assert(import_97(&migrated)&&!import_97(&migrated));
    assert(!migrated.records[4]&&!migrated.ghosts[4].valid&&migrated.records[1]==2300);
    assert(migrated.ghosts[1].valid&&migrated.past_gold==2&&migrated.gold==0x101);
    assert(migrated.records[8]==3456&&migrated.podium[0]==3);
    reset_grid();login();check_rules();assert(open_tracks()==4 && garage_mask()==23);
    press(CONT_A);assert(menu==LEVELS);press(CONT_DPAD_UP);assert(difficulty==EASY);
    press(CONT_A);assert(menu==GARAGE);
    for(int i=1;i<CARS;i++){
        press(CONT_DPAD_RIGHT);assert(selected==garage[i]);
        if(i>=4){press(CONT_START);assert(!started&&menu==GARAGE);}
    }
    press(CONT_DPAD_RIGHT);press(CONT_START);assert(menu==SERIES);
    const int lengths[]={3000,1250,3145,905},turns[]={3,5,3,6};
    for(int j=0;j<4;j++){
        assert(route==j&&fabsf(course_m-lengths[j])<.5f&&turns[j]==track_laps());
        press(CONT_DPAD_RIGHT);
    }
    press(CONT_DPAD_DOWN);press(CONT_START);assert(!started&&menu==SERIES);
    press(CONT_B);press(CONT_B);press(CONT_B);assert(menu==MAIN_MENU);
    press(CONT_DPAD_DOWN);press(CONT_A);press(CONT_A);press(CONT_A);
    assert(menu==CIRCUITS && race_mode==GP);
    press(CONT_DPAD_UP);assert(route==3);press(CONT_DPAD_RIGHT);assert(route==3);
    press(CONT_DPAD_DOWN);press(CONT_START);assert(started&&laps==3&&opp_count==11);
    press(CONT_START);int frozen=race_ticks;
    press(0);assert(paused&&race_ticks==frozen);
    press(CONT_A);assert(!paused&&!race_ticks);
    drive(laps,1);check_rollout();press(CONT_START);assert(!started);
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
                drive(laps,1);check_rollout();assert(finished);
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
    puts("OK: 10.5 km cap, countdown, cameras, callouts, nitro, rolling finish");
    puts("OK: profiles, locks, bronze/silver/gold, 64 races, replay, 40 timed laps and AI");
}
