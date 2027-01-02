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
        /* Follow the racing line using only controller input. */
        float wish=(road_turn(progress,velocity)-.22f*(sideways-.85f)-1.15f*kd.yaw)
                    /fmaxf(.25f,steering_rate(velocity,grip[selected],0));
        wish=clamp(wish,-1,1);
        float stick=(sqrtf(.72f*.72f+1.12f*fabsf(wish))-.72f)/.56f;
        if(fabsf(wish)<.018f||velocity<12)pad.joyx=0;
        else pad.joyx=(int)clamp(copysignf(.12f+.86f*stick,wish)*128,-127,127);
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
    static const int expected[]={3,5,3,6,2,3,3,2,3,2,2,2,5,4,3,3};
    static const int charges[]={2,5,3,4};
    static const int metres[]={3000,1250,3145,905,5000,3200,3500,4310,3430,4450,3820,5476,1650,2580,3425,2830};
    assert(laps_for(3500)==3&&laps_for(3501)==2&&laps_for(5250)==2);
    assert(laps_for(5251)==2&&laps_for(5476)==2&&laps_for(10500)==2);
    assert(!laps_for(0)&&!laps_for(-100));
    for(int m=1;m<=16000;m++){
        int n=laps_for(m);
        assert(n>=2&&n<=6&&(m*n<=MAX_RACE_M||(n==2&&m>5250)));
    }
    for(int i=0;i<ROUTES;i++){
        route=i;init_track();
        assert(track_laps()>=2 && (course_m*track_laps()<=MAX_RACE_M||i==11));
        {
            assert(track_laps()==expected[i] && mapped_n[i]<=96 && course_m==metres[i]);
            float length=0;
            for(int j=0;j<TRACK;j++)length+=segment_length(j);
            assert(fabsf(length-metres[i])<.05f);
        }
    }
    /* Every section under a forward-facing camera must stay visible.
       Sweep both ends of all sectors, across all three cameras. */
    for(int r=0;r<ROUTES;r++){
        route=r;init_track();
        for(int i=0;i<TRACK;i++){
            assert(ribbon_v[i]<ribbon_v[i+1]);
            for(int t=0;t<20;t++){
                float p=i+.05f*t,x,z,h,mx,my;
                sample(p,&x,&z,&h);map_point(p,&mx,&my);
                assert(fabsf(mx-96-(x-map_x)*map_scale)<.001f);
                assert(fabsf(my-346+(z-map_z)*map_scale)<.001f);
                sin_dir=sinf(h);cos_dir=cosf(h);
                for(int cam=0;cam<3;cam++){
                    float offset=cam?-.18f:4.8f;
                    cam_x=x-offset*sin_dir;cam_z=z-offset*cos_dir;
                    assert(visible_sector(i,555));
                    assert(visible_sector((i+1)%TRACK,555));
                }
            }
        }
    }
    race_mode=GP;single_route=0;
    for(int i=0;i<4;i++){
        selected=garage[i];begin_race();assert(nitro==charges[i]);
        if(i)assert(top_speed[0]>top_speed[selected] && top_speed[selected]>.97f*top_speed[0]);
    }
    selected=0;begin_race();
    assert(flyover==INTRO_SHOT);
    for(int i=0;i<119;i++)simulate(NULL,CONT_DPAD_UP,0);
    assert(flyover==INTRO_SHOT-119 && !progress && !race_ticks && start_ticks==PRE_GRID);
    press(CONT_START);
    assert(!flyover && light_state()==RED && !camera);
    press(CONT_Y);assert(camera==1);press(CONT_Y);assert(camera==2);press(CONT_Y);assert(!camera);
    press(CONT_START);int left=start_ticks;
    press(CONT_A);assert(flyover==INTRO_SHOT);press(CONT_A);assert(!paused && start_ticks==PRE_GRID && start_ticks>left);
    press(CONT_START);press(0);assert(paused&&start_ticks==PRE_GRID);
    press(CONT_START);assert(!paused);
    float gap=rivals[0];
    for(int t=0;t<PRE_GRID;t++){
        assert(light_state()==RED&&lit_columns()==1+t/LIGHT_STEP);
        simulate(NULL,CONT_DPAD_UP,CONT_A);
        assert(!race_ticks&&!velocity&&!progress&&nitro==2&&rivals[0]==gap);
    }
    assert(light_state()==GREEN);
    assert(motor.rpm==950 && motor.gear==1);
    for(int i=0;i<60;i++)revs(30,1,0,0,0);
    assert(motor.gear==3&&motor.rpm>4600&&!motor.skid);
    revs(50,1,0,1,.15f);assert(motor.skid>0);
    contact_sound(25);assert(motor.contact>0);
    reset_motor();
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
    assert(!migrated.records[4]&&!migrated.records[0]&&!migrated.records[8]&&migrated.past_gold==3);
    assert(migrated.podium[0]==3 && migrated.starters==5 && !migrated.driver.name[0]);
    migrated.format=PREVIOUS_ID;migrated.driver=(Driver){"BIA",26,0,6};
    migrated.records[1]=2300;migrated.records[4]=1155;migrated.ghosts[4].valid=1;
    migrated.gold=0x131;migrated.ghosts[1].valid=1;
    assert(import_97(&migrated)&&!import_97(&migrated));
    assert(!migrated.records[4]&&!migrated.ghosts[4].valid&&migrated.records[1]==2300);
    assert(migrated.ghosts[1].valid&&migrated.past_gold==3&&migrated.gold==1);
    assert(!migrated.records[8]&&migrated.podium[0]==3);
    migrated.format=V98_ID;migrated.past_gold=7;migrated.gold=0xa811;
    migrated.records[4]=2000;migrated.ghosts[4].valid=1;
    migrated.records[8]=2300;migrated.ghosts[8].valid=1;
    migrated.records[12]=2100;migrated.ghosts[12].valid=1;
    assert(import_98(&migrated)&&!import_98(&migrated));
    assert(!migrated.records[8]&&!migrated.ghosts[8].valid&&migrated.past_gold==10);
    assert(migrated.gold==0x11&&migrated.records[4]==2000&&migrated.ghosts[4].valid);
    assert(migrated.podium[0]==3&&!migrated.records[12]&&!migrated.ghosts[12].valid);
    migrated.format=V99_ID;migrated.gold=0xb811;migrated.past_gold=7;
    migrated.records[11]=3550;migrated.ghosts[11].valid=1;
    migrated.records[15]=2150;migrated.ghosts[15].valid=1;
    assert(import_99(&migrated)&&!import_99(&migrated));
    assert(migrated.gold==0x811&&migrated.past_gold==10);
    assert(migrated.records[11]==3550&&migrated.ghosts[11].valid);
    assert(!migrated.records[15]&&!migrated.ghosts[15].valid);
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
    press(CONT_START);assert(!flyover&&!paused);press(CONT_START);int frozen=race_ticks;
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
    assert(traction(40,58,0,1,11,0,0,1.f/60)<traction(40,58,0,0,11,0,0,1.f/60));
    assert(traction(40,58,0,0,11,0,0,1.f/60)<40);
    assert(traction(40,58,1,0,11,0,0,1.f/60)<traction(40,70,1,0,11,1,0,1.f/60));
    /* A held accelerator with a centred stick must run wide. */
    single_route=4;race_mode=GP;selected=1;begin_race();
    for(int t=0;t<60*30 && fabsf(sideways)<7.8f;t++)simulate(NULL,CONT_DPAD_UP,0);
    assert(fabsf(sideways)>=7.8f);
    leave_race();race_mode=TRIAL;
    assert(garage_mask()==1023 && count_bits(profile.gold)==16);
    int prev=0;
    for(int j=0;j<3;j++){
        difficulty=j;configure_event();
        if(j)assert(prev>gold_ticks);
        prev=gold_ticks;
        float speed=rival_target(0,.45f);
        if(j){difficulty--;assert(rival_target(0,.45f)<speed);difficulty++;}
    }
    puts("OK: track mesh, map, 10.5 km cap with 2 lap minimum, countdown, cameras, callouts, nitro, rolling finish");
    puts("OK: profiles, locks, bronze/silver/gold, 64 races, replay, 40 timed laps and AI");
}
