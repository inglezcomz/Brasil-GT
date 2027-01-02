static Driver edit={.age=25};
static int mode_cursor=1, field, letter, held_ticks, alert, map_stage;
static const char keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -";
static const char *const options[]={"MODO CARREIRA","CAMPEONATOS","ARCADE","GHOST MODE","TELA DIVIDIDA","MULTIPLAYER ONLINE"};
static int mode_ready(int i){return i>=0&&i<4;}
static void reset_grid(void){
    progress=0;sideways=0;velocity=0;fuel=100;nitro=(race_mode==TRIAL||qualifying())?0:bottles[selected];
    flyover=0;
    lap=finished=race_ticks=paused=0;turbo_left=lateral_speed=steer=0;impact=0;
    new_cars=new_best=medal=new_cup=0;
    configure_event();reset_rivals();reset_motor();
    for(int k=0;k<opp_count;k++){
        rival_boost[k]=0;
        rival_shots[k]=1+difficulty+(k==0&&final_round());
        rival_wait[k]=(difficulty==HARD?94:158)+k*47+stage*17;
    }
    place_player();
    if(race_mode==CAREER&&!qualifying())position_grid();
    reset_traffic();begin_split();race_signals();
}
static void leave_race(void){
    if(race_mode==CAREER){
        playing_qualifier=started=paused=finished=flyover=0;menu=MAIN_MENU;return;
    }
    started=0;menu=race_mode==CUP?SERIES:CIRCUITS;stage=map_stage=0;reset_grid();
}
static void begin_race(void){
    if(!available(selected)||(race_mode!=CAREER&&!cup_open(race_mode==CUP?cup:single_route/4)))return;
    reset_grid();
    if(race_mode!=TRIAL && !laps){alert=90;return;}
    started=1;menu=GARAGE;flyover=INTRO_SHOT;
}
static void enter_front(void){
    orbit_pause=held_ticks=alert=0;orbit=lift=0;field=letter=0;
    menu=profile.driver.name[0]?MAIN_MENU:LICENCE;
}
static void erase_letter(void){
    int len=strlen(edit.name);if(len)edit.name[len-1]=0;
}
static void name_done(void){
    int n=strlen(edit.name);
    while(n>0 && edit.name[n-1]==' ')edit.name[--n]=0;
    if(!n){alert=85;return;}
    menu=LICENCE;field=2;
}
static void register_driver(void){
    if(!edit.name[0]){menu=LETTERS;letter=0;return;}
    profile.driver=edit;save_profile();
    menu=MAIN_MENU;mode_cursor=1;alert=0;
}
static void preview_course(void){
    route=race_mode==CUP?cup*4+map_stage:single_route;
    init_track();
    set_target_time();
}
static void front_input(uint32_t buttons,uint32_t pressed){
    uint32_t dirs=buttons&(CONT_DPAD_UP|CONT_DPAD_DOWN|CONT_DPAD_LEFT|CONT_DPAD_RIGHT);
    if(!dirs||(pressed&dirs))held_ticks=0;
    else if(++held_ticks>24 && held_ticks%6==0)pressed|=dirs;
    int dx=!!(pressed&CONT_DPAD_RIGHT)-!!(pressed&CONT_DPAD_LEFT);
    int dy=!!(pressed&CONT_DPAD_DOWN)-!!(pressed&CONT_DPAD_UP);
    int ok=!!(pressed&(CONT_A|CONT_START)),back=!!(pressed&CONT_B);
    if(pressed)alert=0;
    if(menu==PADDOCK){
        career_input(ok,back,dx+dy);
    }else if(menu==LETTERS){
        int row=(letter/8+5+dy)%5,col=(letter%8+8+dx)%8;
        letter=row*8+col;
        if(back){menu=LICENCE;field=1;return;}
        if(pressed&CONT_START){name_done();return;}
        if((pressed&CONT_X) || (ok&&letter==38)){erase_letter();return;}
        if(ok&&letter==39){name_done();return;}
        if(ok&&letter<38){
            int n=strlen(edit.name);
            if(n<12&&(n||letter<36)){edit.name[n]=keys[letter];edit.name[n+1]=0;}
            else alert=75;
        }
    }else if(menu==LICENCE){
        if(back){menu=BACK_TO_TITLE;return;}
        field=(field+dy+5)%5;
        if(!field)edit.face=(edit.face+8+dx)%8;
        if(field==2)edit.age=1+(edit.age-1+dx+99)%99;
        if(field==3)edit.nation=(edit.nation+dx+NATIONS)%NATIONS;
        if((pressed&CONT_START)||(field==4&&ok)){register_driver();return;}
        if(ok&&field==1){menu=LETTERS;letter=0;}
        else if(ok)field++;
    }else if(menu==MAIN_MENU){
        if(back){menu=BACK_TO_TITLE;return;}
        mode_cursor=(mode_cursor+6+dy+dx)%6;
        if(!ok)return;
        if(!mode_ready(mode_cursor)){alert=65;return;}
        race_mode=mode_cursor==0?CAREER:mode_cursor==1?CUP:mode_cursor==2?GP:TRIAL;
        playing_qualifier=0;
        if(race_mode==CAREER&&tour.screen!=TRYOUT){resume_career();return;}
        menu=LEVELS;
    }else if(menu==LEVELS){
        if(back){menu=MAIN_MENU;return;}
        difficulty=(difficulty+3+dy+dx)%3;
        if(ok){
            if(!cup_open(cup))cup=0;
            if(single_route>=open_tracks())single_route=0;
            if(race_mode==CAREER){slot=2;selected=garage[slot];}
            stage=0;reset_grid();menu=GARAGE;orbit=lift=0;
        }
    }else if(menu==GARAGE){
        if(back){menu=LEVELS;return;}
        if(dx){slot=race_mode==CAREER?5-slot:(slot+CARS+dx)%CARS;selected=garage[slot];}
        if(ok&&race_mode==CAREER){enter_tryout();return;}
        if(!ok)return;
        if(!available(selected)){alert=70;return;}
        map_stage=stage=0;
        menu=race_mode==CUP?SERIES:CIRCUITS;
        lift=0;preview_course();
    }else if(menu==SERIES){
        if(back){menu=GARAGE;stage=0;if(!cup_open(cup))cup=0;reset_grid();return;}
        if(dy){cup=(cup+CUPS+dy)%CUPS;map_stage=0;}
        if(dx)map_stage=(map_stage+4+dx)%4;
        if(dx||dy)preview_course();
        if(ok&&!cup_open(cup)){alert=90;return;}
        if(ok){start_series();begin_race();}
    }else if(menu==CIRCUITS){
        if(back){menu=GARAGE;reset_grid();return;}
        int n=open_tracks();
        if(dx||dy){
            if(dy)single_route=(single_route+n+dy)%n;
            if(dx)single_route=(single_route+n+4*dx)%n;
            preview_course();
        }
        if(ok)begin_race();
    }
}
static void results_input(uint32_t pressed){
    if(race_mode==CAREER){
        if(pressed&CONT_B)leave_race();
        else if(pressed&(CONT_START|CONT_A))resume_career();
        return;
    }
    if(pressed&CONT_B){leave_race();return;}
    if(!(pressed&(CONT_START|CONT_A)))return;
    if(race_mode==CUP && !final_round()){stage++;begin_race();}
    else leave_race();
}
/* Pace is tied to the selected class, never to the player's current gap.
   Stronger rivals carry more speed through a turn and get back on the
   throttle earlier. A cold start still respects acceleration. */
static float rival_target(int k,float bend){
    static const float pace[]={.952f,.984f,.995f};
    static const float corner[]={.108f,.086f,.080f};
    float speed=58.15f+.28f*(top_speed[selected]-58.15f);
    float consistency=.0052f*(race_mode==CAREER?ai_seed(k):k);
    float form=.0035f*sinf(4.27f*k+3.44f*stage);
    float level=pace[difficulty]-consistency+form;
    if(race_mode==CUP)level+=cup*.00055f+stage*.0003f;
    if(final_round()&&k==0)level+=.001f;
    if(race_mode==CAREER)level+=.00085f*tour.round-.008f;
    return speed*level/(1+corner[difficulty]*bend);
}
