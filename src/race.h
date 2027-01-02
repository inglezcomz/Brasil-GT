/* Live race state. The timing and scoring systems only run between the
   green light and the finish stripe. 60 simulation ticks per second. */
enum { RED, GREEN, LIGHT_STEP=32, PRE_GRID=5*LIGHT_STEP };
enum { BOOST_CALL, PASS_CALL, BOSS_CALL, PEER_CALL };
enum { GRID_SHOT=138, INTRO_SHOT=378 };
static int flyover;
static int start_ticks,finish_rank,finish_order[12];
static int cue_kind,cue_ttl,cue_rest,cue_no,pass_armed,queued_cue;
static const char *callout;
static int light_state(void){
    return start_ticks?RED:GREEN;
}
static int lit_columns(void){return start_ticks?1+(PRE_GRID-start_ticks)/LIGHT_STEP:5;}
static void shout(int event){
    static const char *const words[][4]={
        {"AGORA VAI!","SEGURA ESSA!","PÉ EMBAIXO!","FOGO NA PISTA!"},
        {"TÔ PASSANDO!","VALEU PELO VÁCUO!","DÁ LICENÇA!","ATÉ A PRÓXIMA!"},
        {"E AÍ, CHEFE?","CADÊ O CHEFE?","A VEZ É MINHA!","TCHAU, PATRÃO!"},
        {"TE VEJO NA FAIXA!","BORA, PILOTO!","VEM ME PEGAR!","ESSA FOI BOA!"}
    };
    /* Queue overlapping nitro and boss events. Collapse a whole pack of
       passes into one reaction, ignoring ordinary re-passes for a moment. */
    if(event==PASS_CALL && (cue_rest||cue_ttl))return;
    if(cue_ttl && (cue_kind==BOOST_CALL||cue_kind==BOSS_CALL)){
        queued_cue=event;
        if(cue_ttl>52)cue_ttl=52;
        return;
    }
    cue_kind=event;
    callout=words[event][(route+selected+cue_no++)%4];
    cue_ttl=event==BOSS_CALL?108:82;
    cue_rest=event==PASS_CALL?175:104;
}
static void pass_rival(int k,int human){
    shout(human?PEER_CALL:final_round()&&k==0?BOSS_CALL:PASS_CALL);
}
static void race_signals(void){
    start_ticks=PRE_GRID;finish_rank=0;callout=NULL;
    cue_rest=cue_ttl=cue_no=pass_armed=0;queued_cue=-1;
    for(int k=0;k<opp_count;k++)if(distance_on_course(k+1)>0)pass_armed|=1<<k;
}
static void tick_signals(void){
    if(cue_rest)cue_rest--;
    if(cue_ttl && !--cue_ttl && queued_cue>=0){
        int next=queued_cue;queued_cue=-1;shout(next);
    }
}
static void detect_pass(int k,float metres){
    int bit=1<<k;
    if(metres>2.4f)pass_armed|=bit;
    if(metres < -1.8f && (pass_armed&bit)){
        pass_armed&=~bit;
        if(!wrong_way && velocity>6 && !finished)pass_rival(k,0);
    }
}
static void classify(void){
    for(int i=0;i<=opp_count;i++){
        int n=0;
        for(int j=0;j<=opp_count;j++){
            float gap=distance_on_course(j)-distance_on_course(i);
            if(gap>0 || (gap==0 && j<i))n++;
        }
        finish_order[n]=i;
        if(!i)finish_rank=n+1;
    }
    braking=0;impact=0;turbo_left=0;steer=0;free_turn=wrong_way=0;
    cue_ttl=0;
}
/* Roll on after the stripe. Advance render positions only. No input,
   consumption, lap, score, collision, medal or save during the parade. */
static float coast_step(float p,float speed){
    p+=speed/(60.f*segment_length((int)p));
    return p>=TRACK?p-TRACK:p;
}
static void coast(void){
    velocity+=(33.f-velocity)*.021f;
    sideways*=.979f;
    progress=coast_step(progress,velocity);
    float h;
    sample(progress,&player_x,&player_z,&h);
    player_heading=angle_wrap(player_heading+angle_wrap(h-player_heading)*.26f);
    travel_heading=h;
    player_x+=sideways*cosf(h);
    player_z-=sideways*sinf(h);
    for(int k=0;k<opp_count;k++){
        float lane=((k&1)?1:-1)*3.9f*road_scale;
        rival_lane[k]+=(lane-rival_lane[k])*.035f;
        rival_speed[k]+=(33.8f-.16f*k-rival_speed[k])*.03f;
        rivals[k]=coast_step(rivals[k],rival_speed[k]);
    }
}
