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
static float phase,rate,gain,road_air;
static uint32_t wind_seed=1543;
static void *motor_mix(snd_stream_hnd_t h,int n,int *received){
    (void)h;
    if(n<=0 || n>WAVE_N){*received=0;return NULL;}
    static const float character[CARS]={1.f,1.f,1.068f,1.085f,1.10f,1.04f,.969f,.987f,.91f,.954f};
    int boxer=selected==1;
    const int16_t *wave=motor_bank[boxer];
    float target=motor.rpm*character[selected]/(boxer?3281.25f:1816.4f);
    float volume=(.30f+.53f*motor.load+.18f*motor.wind)*(boxer?1.14f:1.f);
    float dr=(target-rate)/n,dv=(volume-gain)/n;
    float rush=motor.wind*motor.wind*.115f;
    for(int i=0;i<n;i++){
        int j=(int)phase;
        float sample=wave[j]+(wave[(j+1)&(WAVE_N-1)]-wave[j])*(phase-j);
        wind_seed=wind_seed*1664525u+1013904223u;
        road_air+=.23f*(((int)(wind_seed>>16)-32768)-road_air);
        mix[i]=(int16_t)clamp(sample*gain+rush*road_air,-31500,31500);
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
    if(enabled && !sounding){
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
