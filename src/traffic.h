/* Re-score three lines at 10 Hz per car. Commit to a pass unless the
   corridor closes. Track distances wrap even for a lapped opponent. */
static float chosen_lane[11],blocked_speed[11],draft;
static int hold_line[11];
static float gap_m(float a,float b){
    float t=a-b;
    if(t>TRACK*.5f)t-=TRACK;
    if(t< -TRACK*.5f)t+=TRACK;
    return t*(course_m/TRACK);
}
static void reset_traffic(void){
    draft=0;
    for(int k=0;k<11;k++){
        chosen_lane[k]=rival_lane[k];hold_line[k]=0;blocked_speed[k]=99;
    }
}
static void choose_line(int k,float turn){
    float lane=rival_lane[k],step=4.35f*road_scale;
    float apex=clamp(turn*1.84f,-1,1)*step;
    float score[3],cap[3]={99,99,99};
    for(int c=0;c<3;c++){
        float target=(c-1)*step;
        score[c]=fabsf(target-apex)*.58f+fabsf(target-lane)*.53f;
        if(hold_line[k]&&fabsf(target-chosen_lane[k])>1.5f)score[c]+=9;
        if(k%3==c)score[c]-=1;
    }
    for(int j=-1;j<opp_count;j++)if(j!=k){
        float d=gap_m(j<0?progress:rivals[j],rivals[k]);
        if(d< -7||d>25)continue;
        float x=j<0?sideways:rival_lane[j],v=j<0?velocity:rival_speed[j];
        for(int c=0;c<3;c++){
            float b=(c-1)*step;
            if(d> -5 && d<5 && x>fminf(lane,b)-2.08f && x<fmaxf(lane,b)+2.08f)
                score[c]+=35;
            if(fabsf(x-b)>2.32f)continue;
            score[c]+=d<0?11:(25-d)*.78f;
            if(d>=0&&d<10)cap[c]=fminf(cap[c],fmaxf(1,v+(d-5.2f)*2));
        }
    }
    int pick=score[0]<score[1]?0:1;
    if(score[2]<score[pick])pick=2;
    float y=(pick-1)*step;
    if(fabsf(y-chosen_lane[k])>1.1f)hold_line[k]=31;
    chosen_lane[k]=y;blocked_speed[k]=cap[pick];
}
static void slipstream(void){
    float best=0;
    if(!wrong_way&&velocity>14)for(int k=0;k<opp_count;k++){
        float d=gap_m(rivals[k],progress);
        if(d<4.3f||d>29||rival_speed[k]<13)continue;
        float offset=fabsf(rival_lane[k]-sideways);
        best=fmaxf(best,(1-offset/2.1f)*fminf(1,(29-d)/12));
    }
    draft+=(best-draft)*(best>draft?.038f:.059f);
}
/* Acceleration is limited by the power curve, not an exponential snap
   to maximum speed. Gravity-free arcade scale. Speeds in m/s. */
static float traction(float speed,float limit,float throttle,float brake,float power,float boost,float dirt,float dt){
    float ratio=clamp(speed/60,0,1);
    float coast=2.8f+3.25f*ratio*ratio;
    float drive=power*(1.13f-.50f*ratio*ratio)+boost*10.4f;
    float accel=throttle*(drive+coast)-coast;
    float demand=clamp((speed-limit)*3.1f,0,21+9*dirt);
    if(speed>limit)accel=fminf(accel,-demand);
    accel-=brake*(23.f+fmaxf(0,accel))+(dirt*5.3f);
    if(speed<limit&&accel>0)return fminf(limit,speed+dt*accel);
    return fmaxf(0,speed+dt*accel);
}
