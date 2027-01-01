/* Store arrival time and lateral offset at each of the 128 road nodes.
   Normalized times keep long laps and all sixteen replays compact on VMU. */
static int gate,next_node,node_ticks[TRACK],ghost_index;
static int8_t node_lane[TRACK];
static void begin_split(void){
    gate=1;next_node=1;ghost_index=0;
    node_ticks[0]=0;node_lane[0]=(int8_t)(sideways*10);
}
static void record_nodes(float was){
    if(progress<=was || wrong_way || circuit!=lap)return;
    if(gate<4 && was<gate*(TRACK/4) && progress>=gate*(TRACK/4))gate++;
    if(race_mode!=TRIAL)return;
    while(next_node<TRACK && progress>=next_node){
        node_ticks[next_node]=race_ticks-split_start;
        node_lane[next_node]=(int8_t)(sideways*10);
        next_node++;
    }
}
static void score_lap(void){
    int before=garage_mask();
    unsigned best=profile.records[route];
    int had_gold=!!(profile.gold&(1u<<route));
    new_best=(!best || (unsigned)last_ticks<best);
    medal=last_ticks<=gold_ticks?3:last_ticks<=gold_ticks*1.08f?2:
          last_ticks<=gold_ticks*1.16f?1:0;
    if(medal==3)profile.gold|=1u<<route;
    if(new_best){
        profile.records[route]=last_ticks;
        Ghost *g=profile.ghosts+route;g->valid=next_node==TRACK;g->car=selected;
        for(int i=0;i<TRACK;i++){
            g->when[i]=(uint16_t)(65535.f*((float)node_ticks[i]/last_ticks));
            g->lane[i]=node_lane[i];
        }
    }
    new_cars=garage_mask()&~before;
    if(new_best||(!had_gold&&medal==3))save_profile();
}
static int ghost_pose(float *at,float *off){
    Ghost *g=profile.ghosts+route;
    int t=race_ticks-split_start;
    if(!g->valid||!profile.records[route]||(unsigned)t>=profile.records[route])return 0;
    float f=65535.f*((float)t/profile.records[route]);
    while(ghost_index+1<TRACK && g->when[ghost_index+1]<=f)ghost_index++;
    int i=ghost_index,j=(i+1)%TRACK;
    float end=j?g->when[j]:65535;
    float k=clamp((f-g->when[i])/fmaxf(1,end-g->when[i]),0,1);
    *at=i+k;*off=.1f*(g->lane[i]+k*(g->lane[j]-g->lane[i]));
    return 1;
}
