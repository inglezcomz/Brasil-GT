/* AICA streams the motor independently from one-shot lights/tyres/hits.
   RPM and throttle follow the car at 60 Hz. Pitch and gain interpolate
   per sample so a slow frame never restarts the recording. */
typedef struct {
    float rpm,load,wind;
    int gear,shift,skid,contact;
} Engine;
static Engine motor;
static void reset_motor(void){
    motor=(Engine){.gear=1,.rpm=950};
}
static void contact_sound(float force){
    if(motor.contact){motor.contact=38;return;}
    play(hit_fx,(int)clamp(116.f+force*4,120,248));
    motor.contact=38;
}
static void revs(float speed,float throttle,float pedal,float turn,float slip){
    static const float ratio[]={0,13.4f,24.8f,36.5f,48.7f,64.6f};
    if(motor.skid)motor.skid--;
    if(motor.contact)motor.contact--;
    if(motor.shift)motor.shift--;
    int g=motor.gear;
    if(g<5 && speed>ratio[g]){motor.gear++;motor.shift=7;}
    else if(g>1&&speed<ratio[g-1]*.84f){motor.gear--;motor.shift=3;}
    float accel=throttle*(1-.85f*pedal);
    float rpm=clamp(6010.f*speed/ratio[motor.gear]+260*accel,935,6880);
    motor.rpm+=(rpm-motor.rpm)*.28f;
    motor.load+=((motor.shift?.14f:accel)-motor.load)*.29f;
    motor.wind=clamp(speed/77.f,0,1);
    float skid=speed*(fabsf(turn)*.69f+fabsf(slip)*2.0f+pedal*.93f);
    if(!finished && !motor.skid && speed>19 && skid>33.5f && (fabsf(turn)>.37f || pedal>.57f)){
        play(skid_fx,(int)clamp(115.f+(skid-33)*2.7f,118,207));
        motor.skid=72;
    }
}
#ifndef BRASIL_GT_HOST
#include <dc/sound/stream.h>
enum { WAVE_N=16384, SAMPLE_RATE=16000 };
static int16_t motor_bank[2][WAVE_N], mix[WAVE_N] __attribute__((aligned(32)));
static snd_stream_hnd_t stream=-1;
static int sounding;
static float phase,rate,gain,road_air,other_phase,other_rate,other_gain;
static float neighbour_rate,neighbour_gain;
/* One additional voice follows the closest engine, including relative
   speed as it passes. Never use an AI voice in a solo session. */
static void closest_engine(void){
    float nearest=36*36,rel=0;
    int near=-1;
    for(int k=0;k<opp_count;k++){
        float d=rivals[k]-progress;
        if(d>TRACK*.5f)d-=TRACK;
        if(d< -TRACK*.5f)d+=TRACK;
        float along=d*segment_length((int)progress),side=rival_lane[k]-sideways;
        float r2=along*along+side*side;
        if(r2<nearest){near=k;nearest=r2;rel=along;}
    }
    neighbour_gain=0;
    if(near<0)return;
    float speed=rival_speed[near],distance=sqrtf(nearest);
    float shift=speed<14?14:speed<26?26:speed<39?39:speed<50?50:65;
    float rpm=clamp(6350.f*speed/shift,1020,7050);
    float radial=(velocity-speed)*rel/(distance+1);
    neighbour_rate=rpm*(.88f+.022f*(near%7))*(1+clamp(radial*.0027f,-.16f,.16f));
    neighbour_rate/=selected==1?1816.4f:3281.25f;
    neighbour_gain=(1-distance/36)*(.24f+.16f/(1+.12f*nearest));
}
static inline float voice(const int16_t *pcm,float pos){
    int j=(int)pos;
    return pcm[j]+(pcm[(j+1)&(WAVE_N-1)]-pcm[j])*(pos-j);
}
static uint32_t wind_seed=1543;
static void *motor_mix(snd_stream_hnd_t h,int n,int *received){
    (void)h;
    if(n<=0 || n>WAVE_N){*received=0;return NULL;}
    static const float character[CARS]={1.f,1.f,1.068f,1.085f,1.10f,1.04f,.969f,.987f,.91f,.954f};
    int boxer=selected==1;
    const int16_t *wave=motor_bank[boxer];
    float target=motor.rpm*character[selected]/(boxer?3281.25f:1816.4f);
    float volume=(.27f+.45f*motor.load+.13f*motor.wind)*(boxer?1.14f:1.f);
    float dr=(target-rate)/n,dv=(volume-gain)/n;
    float dr2=(neighbour_rate-other_rate)/n,dv2=(neighbour_gain-other_gain)/n;
    float rush=motor.wind*motor.wind*.225f;
    const int16_t *opponent=motor_bank[1-boxer];
    for(int i=0;i<n;i++){
        float sample=voice(wave,phase)*gain;
        if(other_gain>.0001f)sample+=voice(opponent,other_phase)*other_gain;
        other_rate+=dr2;other_gain+=dv2;
        other_phase+=other_rate;
        if(other_phase>=WAVE_N)other_phase-=WAVE_N;
        wind_seed=wind_seed*1664525u+1013904223u;
        road_air+=.23f*(((int)(wind_seed>>16)-32768)-road_air);
        mix[i]=(int16_t)clamp(sample+rush*road_air,-31500,31500);
        rate+=dr;gain+=dv;
        phase+=rate;
        if(phase>=WAVE_N)phase-=WAVE_N;
    }
    *received=n;
    return mix;
}
static void init_engine(void){
    FILE *f=fopen("/cd/power.dat","rb");
    if(!f)return;
    size_t bytes=fread(motor_bank,1,sizeof motor_bank,f);
    fclose(f);
    if(bytes!=sizeof motor_bank)return;
    snd_stream_init();
    stream=snd_stream_alloc(motor_mix,8192);
}
static void engine_frame(int enabled){
    if(stream<0)return;
    if(enabled)closest_engine();
    if(enabled && !sounding){
        other_gain=other_phase=0;other_rate=neighbour_rate;
        phase=gain=road_air=0;
        rate=motor.rpm/(selected==1?3281.25f:1816.4f);
        snd_stream_start(stream,SAMPLE_RATE,0);
        snd_stream_volume(stream,228);
        sounding=1;
    }else if(!enabled && sounding){
        snd_stream_stop(stream);
        sounding=0;
    }
    if(sounding)snd_stream_poll(stream);
}
#else
static void init_engine(void){}
static void engine_frame(int enabled){(void)enabled;}
#endif
