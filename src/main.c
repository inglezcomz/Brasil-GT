#ifdef BRASIL_GT_HOST
#include "../tests/host.h"
#else
#include <kos.h>
#include <stdlib.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include <dc/maple.h>
#include <dc/maple/controller.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <dc/sound/sound.h>
#include <dc/sound/sfxmgr.h>
#endif

KOS_INIT_FLAGS(INIT_DEFAULT);

#define TRACK 128
#define CARS 10
#define PI 3.14159265358979323846f
static float tx[TRACK], tz[TRACK], nx[TRACK], nz[TRACK];
enum { PAPER, ROAD, GRASS, ROCK, CONCRETE, GLASS, RUBBER, METAL, STANDS, CAR0, MATERIALS=CAR0+CARS };
static pvr_poly_hdr_t header, pencil_headers[MATERIALS];
static pvr_ptr_t pencil_textures[MATERIALS];
static int ui_ticks;
static int material=PAPER, active_header=-1;
static void use_material(int m){
    if(!pencil_textures[m])m=-1;
    if(active_header!=m){pvr_prim(m<0?&header:&pencil_headers[m],sizeof(header));active_header=m;}
}
static void use_flat(void){
    if(active_header!=-1){pvr_prim(&header,sizeof(header));active_header=-1;}
}
static uint16_t pencil_pixels[64*64] __attribute__((aligned(32)));
static const uint32_t palette[CARS] = {
    0xfff23b32,0xff59adcb,0xffffc72a,0xff2677ec,0xfff6f0e4,
    0xff388884,0xfff28227,0xff939da7,0xff962638,0xffd0d8d9
};
static const float top_speed[CARS] = {58.8f,57.35f,57.8f,57.4f,58.2f,57.7f,58.5f,58.8f,59,60};
static const float acceleration[CARS] = {11.5f,10.95f,11.75f,13,11.3f,11,11.4f,12,11,11.5f};
static float progress=0, sideways=0, velocity=0, fuel=100, turbo_left=0;
static float cam_x, cam_z, sin_dir, cos_dir;
static float player_x,player_z,player_heading,cam_heading;
/* Stable model IDs. Extra shots offset the lower cruising speed. */
static const int bottles[CARS]={2,5,4,5,3,4,3,3,2,2};
static int ghost_render, circuit=0, split_start=0, best_ticks=0, last_ticks=0;
static float orbit, lift;
static int orbit_pause;
static int braking,hero;
static int rival_wait[11],rival_shots[11],rival_boost[11];
static int rival_laps[11], race_ticks=0, fps=0, frames=0, menu=0, muted=0;
static sfxhnd_t crowd_fx,ready_fx,green_fx,hit_fx,boost_fx,skid_fx;
static float travel_heading, rival_lane[11], rival_speed[11];
static int selected=0, started=0, finished=0, lap=0, nitro=3;
static float rivals[11], lateral_speed=0, steer=0, camera_height=4;
static int camera=0, impact=0;
static const float grip[CARS]={.90f,1.025f,.98f,1.08f,.94f,.99f,.92f,.94f,.88f,.91f};
static float clamp(float v,float lo,float hi){return fmaxf(lo,fminf(hi,v));}
#include "kart_drive.h"
static KartDrive kd;
static int free_turn=0,wrong_way=0;
static float turn_hold=0;
static float span_m[TRACK];
static float segment_length(int i){return span_m[i];}
static float measure_segment(int i){return hypotf(tx[(i+1)%TRACK]-tx[i],tz[(i+1)%TRACK]-tz[i]);}
static void reset_rivals(void){
    for(int k=0;k<11;k++){
    float grid=(k<6?1+k/2:-(1+(k-6)/2))*10.8f/segment_length(0);
    rivals[k]=grid<0?TRACK+grid:grid;rival_lane[k]=(k%2?1:-1)*3.6f;rival_speed[k]=0;rival_laps[k]=grid<0?-1:0;}}

static void v(float x,float y,float z,uint32_t c,int end) {
    pvr_vertex_t pt; memset(&pt,0,sizeof(pt));
    pt.flags=end ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
    pt.x=x;pt.y=y-(!started && z<.002f ?lift*159:0);pt.z=z;pt.argb=c;
    pvr_prim(&pt,sizeof(pt));
}
/* Opaque RGB565 paper/pencil modulation; generated once, no external assets. */
static void init_pencil(void){
    for(int m=0;m<MATERIALS;m++){
        if(m==STANDS)continue;
        uint32_t rng=0x7351a91u+(uint32_t)m*7919u;
        for(int y=0;y<64;y++)for(int x=0;x<64;x++){
            rng=rng*1664525u+1013904223u;
            int n=(rng>>24)&31, value=255-n;
            int stroke=(x+2*y+(n>>3))&15;
            switch(m){
                case PAPER: value=255-n/2-((x+y)%13==0?12:0);break;
                case ROAD: value=233-n-(stroke<3?10:0);break;
                case GRASS: value=250-n-( (x*3+y+(n>>2))%13<3?60:0);break;
                case ROCK: value=250-n-(stroke<3?55:0)-((2*x-y+64)%11==0?22:0);break;
                case CONCRETE: value=250-n-(y%16==0?32:0);break;
                case GLASS: value=250-n/2-((x+y)%32<4?45:0);break;
                case RUBBER: value=230-n-( (x+y*2)%8<2?40:0);break;
                case METAL: value=255-n/2-(y%8==0?22:0);break;
                default: value=255-n/2-( (x+(m-CAR0+1)*y+n/8)%13<3?31:0);
                    if((rng&31)==0)value=255;
                break;
            }
            if(value<0)value=0;
            pencil_pixels[y*64+x]=((value>>3)<<11)|((value>>2)<<5)|(value>>3);
        }
        pencil_textures[m]=pvr_mem_malloc(sizeof(pencil_pixels));
        if(!pencil_textures[m])continue;
        pvr_txr_load(pencil_pixels,pencil_textures[m],sizeof(pencil_pixels));
        pvr_poly_cxt_t ctx;
        pvr_poly_cxt_txr(&ctx,PVR_LIST_OP_POLY,PVR_TXRFMT_RGB565|PVR_TXRFMT_NONTWIDDLED,
                         64,64,pencil_textures[m],PVR_FILTER_BILINEAR);
        ctx.gen.culling=PVR_CULLING_NONE;ctx.txr.env=PVR_TXRENV_MODULATE;
        pvr_poly_compile(&pencil_headers[m],&ctx);
    }
}
static void tv(float x,float y,float z,float u,float vv,uint32_t col,int end){
    pvr_vertex_t pt;memset(&pt,0,sizeof(pt));
    pt.flags=end?PVR_CMD_VERTEX_EOL:PVR_CMD_VERTEX;
    pt.x=x;pt.y=y-(!started && z<.002f ?lift*159:0);pt.z=z;pt.u=u;pt.v=vv;pt.argb=col;
    pvr_prim(&pt,sizeof(pt));
}
static void paper_rect(float x,float y,float w,float h,float depth,uint32_t col){
    if(!pencil_textures[material])return;
    use_material(material);
    tv(x,y,depth,0,0,col,0);tv(x+w,y,depth,w/64,0,col,0);
    tv(x,y+h,depth,0,h/64,col,0);tv(x+w,y+h,depth,w/64,h/64,col,1);
    use_flat();
}
static void rect(float x,float y,float w,float h,uint32_t col) {
    use_flat();
    v(x,y,0.95f,col,0);v(x+w,y,0.95f,col,0);
    v(x,y+h,0.95f,col,0);v(x+w,y+h,0.95f,col,1);
}
static const unsigned char glyph[36][7]={{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{15,16,16,23,17,17,15},{17,17,17,31,17,17,17},{31,4,4,4,4,4,31},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,27,17},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}};
static const char *const names[CARS]={"GOL GTS","FUSCA","PALIO ED","PEUGEOT 106 XN","CORSA WIND",
    "FIESTA 95","CHEVETTE 74","CHEVETTE HATCH","DEL REY GHIA","COROLLA SE-G"};
#include "routes.h"
#include "championship.h"
#include "progress.h"
#include "ghost.h"
static int width_chars(const char *s){
    int n=0;while(*s){if((*s&0xc0)!=0x80)n++;s++;}return n;
}
static void lettering(int x,int y,int scale,const char *str,uint32_t col){
    for(;*str;str++,x+=6*scale){
        int c=(unsigned char)*str;
        if(c==195&&str[1]){
            int m=(unsigned char)*++str;
            c=m<=133?'A':m==135?'C':m<=139?'E':m<=143?'I':m<=150?'O':'U';
            if(m==135)rect(x+2*scale,y+7*scale,scale,scale,col);
            else if(m==131||m==149){
                rect(x+scale,y-2*scale,2*scale,scale,col);rect(x+3*scale,y-scale,scale,scale,col);
            }else if(m==130||m==138||m==148){
                rect(x+scale,y-2*scale,3*scale,scale,col);rect(x+2*scale,y-3*scale,scale,scale,col);
            }else{
                rect(x+2*scale,y-2*scale,scale,scale,col);rect(x+3*scale,y-3*scale,scale,scale,col);
            }
        }
        int idx=c>='A'&&c<='Z'?c-'A':c>='0'&&c<='9'?c-'0'+26:-1;
        if(idx>=0)for(int r=0;r<7;r++){
            int bits=glyph[idx][r];
            for(int k=0;k<5;){if(!(bits&(16>>k))){k++;continue;}
                int j=k+1;while(j<5&&(bits&(16>>j)))j++;
                rect(x+k*scale,y+r*scale,(j-k)*scale,scale,col);k=j;}
        }else if(c==':'||c=='.'){rect(x+2*scale,y+5*scale,scale,scale,col);if(c==':')rect(x+2*scale,y+2*scale,scale,scale,col);}
        else if(c=='!'){
            rect(x+2*scale,y,scale,5*scale,col);
            rect(x+2*scale,y+6*scale,scale,scale,col);
        }else if(c=='?'){
            rect(x+scale,y,3*scale,scale,col);
            rect(x,y+scale,scale,scale,col);rect(x+4*scale,y+scale,scale,2*scale,col);
            rect(x+3*scale,y+3*scale,scale,scale,col);rect(x+2*scale,y+4*scale,scale,scale,col);
            rect(x+2*scale,y+6*scale,scale,scale,col);
        }else if(c=='-')rect(x,y+3*scale,5*scale,scale,col);
        else if(c=='/')for(int k=0;k<5;k++)rect(x+(4-k)*scale,y+(k+1)*scale,scale,scale,col);
    }
}
static void play(sfxhnd_t h,int vol){if(h&&!muted)snd_sfx_play(h,vol,128);}
#include "motor.h"
static void audio_init(void){
    snd_init();
    init_engine();
    ready_fx=snd_sfx_load("/cd/ready.wav");green_fx=snd_sfx_load("/cd/go.wav");
    hit_fx=snd_sfx_load("/cd/hit.wav");boost_fx=snd_sfx_load("/cd/boost.wav");
    skid_fx=snd_sfx_load("/cd/skid.wav");
}
static void sample(float p,float *x,float *z,float *heading) {
    int i=((int)p)%TRACK,j=(i+1)%TRACK;
    float f=p-floorf(p);
    *x=tx[i]+(tx[j]-tx[i])*f;
    *z=tz[i]+(tz[j]-tz[i])*f;
    /* Interpolate the same normals used to build the road. */
    *heading=headings[i]+heading_step[i]*f;
}
static float angle_wrap(float a){while(a>PI)a-=2*PI;while(a<-PI)a+=2*PI;return a;}
#include "serra.h"
#include "race.h"
/* Limit only the tightest kart hairpins. At road-circuit radii this is
   the actual road angular velocity, computed on either side of the car. */
static float road_turn(float p,float speed){
    float ax,az,before,after;
    sample(fmodf(p+TRACK-.42f,TRACK),&ax,&az,&before);
    sample(fmodf(p+.42f,TRACK),&ax,&az,&after);
    float omega=angle_wrap(after-before)*speed/(.84f*segment_length((int)p));
    float limit=fminf(1.80f,.50f+.0189f*speed)*fminf(1.f,speed/15);
    return clamp(omega,-limit,limit);
}
static void place_player(void){
    memset(&kd,0,sizeof(kd));free_turn=wrong_way=0;turn_hold=0;
    sample(0,&player_x,&player_z,&player_heading);cam_heading=player_heading;travel_heading=player_heading;circuit=split_start=best_ticks=last_ticks=braking=0;
}
static void nearest_track(float x,float z,float *p,float *off,float *heading){
    float best=1e30f;
    for(int i=0;i<TRACK;i++){
        int j=(i+1)%TRACK;
        float dx=tx[j]-tx[i],dz=tz[j]-tz[i],l2=dx*dx+dz*dz;
        float t=clamp(((x-tx[i])*dx+(z-tz[i])*dz)/l2,0,1);
        float ex=x-tx[i]-t*dx,ez=z-tz[i]-t*dz,d2=ex*ex+ez*ez;
        if(d2<best){best=d2;*p=i+t;if(*p>=TRACK)*p-=TRACK;
            *off=(ex*dz-ez*dx)/sqrtf(l2);*heading=atan2f(dx,dz);}
    }
}
typedef struct {float x,y,z,u,vv;} ClipVertex;
static float edge_length(float *a,float *b){
    float x=b[0]-a[0],y=b[1]-a[1],z=b[2]-a[2];
    return sqrtf(x*x+y*y+z*z);
}
static void emit_clip(ClipVertex p,uint32_t col,int end,int textured){
    float iz=1.0f/p.z;
    float x=320+405*p.x*iz,y=235+pitch_offset-(started?0:lift*159)+405*p.y*iz;
    if(textured)tv(x,y,iz,p.u,p.vv,col,end);
    else v(x,y,iz,col,end);
}
static void textured_quad(float *a,float *b,float *c,float *d,uint32_t col,float u,float start,float end){
    float *points[4]={a,b,d,c};
    ClipVertex in[4],out[8];
    float us[4]={0,u,u,0},vs[4]={start,start,end,end};
    int inside=0;
    const float near_z=1.24f;
    for(int i=0;i<4;i++){
        float dx=points[i][0]-cam_x,dz=points[i][2]-cam_z;
        in[i]=(ClipVertex){dx*cos_dir-dz*sin_dir,camera_height-points[i][1],
                          dx*sin_dir+dz*cos_dir,us[i],vs[i]};
        inside+=in[i].z>=near_z;
    }
    if(!inside)return;
    int left=0,right=0,below=0,above=0;
    for(int j=0;j<4;j++){
        left+=in[j].x<-.80f*in[j].z;right+=in[j].x>.80f*in[j].z;
        below+=in[j].y>(started?.61f:.94f)*in[j].z;above+=in[j].y<-.79f*in[j].z;
    }
    if(left==4||right==4||below==4||above==4)return;
    int textured=!ghost_render && pencil_textures[material]!=NULL;
    if(ghost_render)col=(col&255)>100?0x4a85ffff:0x351073bf;
    else if(textured)use_material(material);else use_flat();
    if(inside==4){
        emit_clip(in[0],col,0,textured);emit_clip(in[1],col,0,textured);
        emit_clip(in[3],col,0,textured);emit_clip(in[2],col,1,textured);
        return;
    }
    int n=0;
    for(int i=0;i<4;i++){
        ClipVertex p=in[(i+3)%4],q=in[i];
        int pin=p.z>=near_z,qin=q.z>=near_z;
        if(pin!=qin){
            float t=(near_z-p.z)/(q.z-p.z);
            out[n++]=(ClipVertex){p.x+(q.x-p.x)*t,p.y+(q.y-p.y)*t,near_z,
                                 p.u+(q.u-p.u)*t,p.vv+(q.vv-p.vv)*t};
        }
        if(qin)out[n++]=q;
    }
    for(int i=1;i+1<n;i++){
        emit_clip(out[0],col,0,textured);
        emit_clip(out[i],col,0,textured);
        emit_clip(out[i+1],col,1,textured);
    }
}
static void quad(float *a,float *b,float *c,float *d,uint32_t col){
    textured_quad(a,b,c,d,col,fmaxf(.12f,edge_length(a,b)*.65f),0,fmaxf(.12f,edge_length(a,c)*.65f));
}
static void wall(int i,float off) {
    off*=road_scale;
    material=METAL;
    int j=(i+1)%TRACK;
    float a[3]={tx[i]+nx[i]*off,0,tz[i]+nz[i]*off};
    float b[3]={tx[j]+nx[j]*off,0,tz[j]+nz[j]*off};
    float c[3]={a[0],0.85f,a[2]},d[3]={b[0],0.85f,b[2]};
    const uint32_t accent[]={0xff265469,0xff087b9e,0xff8c4332,0xff553478};
    quad(a,b,c,d,(i/3)%2?accent[environment_zone()]:0xfff6dfa7);
    a[1]=b[1]=.73f;quad(a,b,c,d,0xffffb53d);
}
#include "asphalt.h"
static float mesh_x,mesh_z,mesh_s,mesh_c;
static void face(float a[3],float b[3],float c[3],float d[3],uint32_t color){
    float p[4][3];float *q[4]={a,b,c,d};
    for(int i=0;i<4;i++){
      p[i][0]=mesh_x+q[i][0]*mesh_c+q[i][2]*mesh_s;
      p[i][1]=q[i][1];p[i][2]=mesh_z-q[i][0]*mesh_s+q[i][2]*mesh_c;
    }
    textured_quad(p[0],p[1],p[2],p[3],color,.32f,0,.33f);
}
typedef struct {uint32_t color; int16_t mm[4][3];} BodyFace;
#include "fleet.h"
#include "bonnet.h"
/* Each rim surface owns its triangle strip. Avoid overlaying wheel caps at
   equal depth, where PowerVR can keep the dark centres instead of the caps. */
static void wheel(float x,float z,int model){
    const float radius=wheels[model][3],half=wheels[model][4];
    const float sign=x>0?1.f:-1.f,outer=x+sign*half;
    const int steps=hero&&!started?(model==0?24:model==1?20:24):8;
    const float rim=radius*(model==1?.62f:model==0?.61f:.59f);
    const float cap=rim*(model==1?.78f:model==6?.71f:model==7?.54f:model==8?.76f:model==9?.43f:model==0?.55f:model==5?.71f:model==4?.64f:model==3?.64f:.46f);
    float a=1,b=0;
    for(int i=0;i<steps;i++){
        float t=(i+1)*2*PI/steps,c=cosf(t),d=sinf(t);
        float p[]={x-sign*half,radius*(1+b),z+radius*a};
        float q[]={x-sign*half,radius*(1+d),z+radius*c};
        float u[]={outer,p[1],p[2]},v[]={outer,q[1],q[2]};
        float h[]={outer+.005f*sign,radius+rim*b,z+rim*a};
        float j[]={h[0],radius+rim*d,z+rim*c};
        float center[]={outer+.017f*sign,radius,z};
        material=RUBBER;
        face(p,q,u,v,0xff242531);
        face(u,v,h,j,b>0?0xff272834:0xff353440);
        if(hero&&!started){
            float k[]={outer+.012f*sign,radius+cap*b,z+cap*a};
            float l[]={k[0],radius+cap*d,z+cap*c};
            float e[]={outer+.009f*sign,radius+.87f*rim*b,z+.87f*rim*a};
            float f[]={e[0],radius+.87f*rim*d,z+.87f*rim*c};
            uint32_t shine=b>.25f?0xffeef2f3:b<-.35f?0xff94a6b7:0xffc9d5dc;
            uint32_t metal=model==1?0xffe6dcc9u:model==2?0xffa8b5bdu:0xffc4cfd7u;
            uint32_t holes=0xff303642;
            face(h,j,e,f,shine);
            if(model==1)face(k,l,e,f,metal);
            else if(model==6)face(k,l,e,f,i%4==0?0xff646675u:0xff393839u);
            else if(model==7)face(k,l,e,f,i%4==0?holes:0xff969da1u);
            else if(model==8)face(k,l,e,f,i%2?0xff828489u:0xffe8e4d9u);
            else if(model==9)face(k,l,e,f,i%4<2?holes:shine);
            else if(model==0 && i%3!=0)face(k,l,e,f,metal);
            else if(model==3 && i%3!=0)face(k,l,e,f,metal);
            else if(model!=0 && model!=3 && i%2==0)face(k,l,e,f,metal);
            else {
                float hole[]={k[0],radius+(k[1]+l[1]-2*radius)*.49f,z+(k[2]+l[2]-2*z)*.49f};
                face(k,l,e,f,holes);
                if(model==0||model==4||model==5||model==3){
                    hole[0]+=.004f*sign;
                    hole[1]=radius+1.28f*(hole[1]-radius);hole[2]=z+1.28f*(hole[2]-z);
                    face(k,l,hole,hole,metal);
                }
            }
            face(k,l,center,center,model==2?0xff636c73:model==8?0xffd6d2c5:model==7?0xff474953:shine);
        }else face(h,j,center,center,i%2?0xffa1abb7:0xffd1dadd);
        a=c;b=d;
    }
}
#include "farcar.h"
static void car(float x,float z,float angle,int model){
    mesh_x=x;mesh_z=z;mesh_s=sinf(angle);mesh_c=cosf(angle);
    float dx=x-cam_x,dz=z-cam_z;
    float dist=dx*dx+dz*dz;
    if(!hero && fabsf(dx*cos_dir-dz*sin_dir)>.8f*(dx*sin_dir+dz*cos_dir)+3)return;
    int index=model+(hero?0:CARS);
    const float reach=model==3?1.76f:model==8?2.26f:model==9?2.19f:2.f;
    float a[]={-.90f,.025f,-reach},b[]={.90f,.025f,-reach},c[]={-.90f,.025f,reach},d[]={.90f,.025f,reach};
    material=ROAD;if(!ghost_render)face(a,b,c,d,0xff40394b);
    material=CAR0+model;
    if(!hero && dist>16.f*16.f){farcar(model,reach);return;}
    for(int i=ranges[index];i<ranges[index+1];i++){
        const BodyFace *f=&panels[i];
        float p[4][3];
        for(int j=0;j<4;j++)for(int k=0;k<3;k++)p[j][k]=f->mm[j][k]*.001f;
        uint32_t col=f->color;
        if(hero && braking && col==0xffd21526u)col=0xffff8362;
        face(p[0],p[1],p[2],p[3],col);
    }
    if(dist<2500)for(int side=-1;side<=1;side+=2){
        if(hero&&started&&fabsf(kd.yaw)<.16f&&!free_turn&&!finished){
            /* Only the dark contact patch of the rear tyre is visible. */
            float u=side*wheels[model][0],back=wheels[model][1]-.14f;
            float a[]={u-.089f,0,back},b[]={u+.089f,0,back},c[]={u-.089f,.42f,back},d[]={u+.089f,.42f,back};
            material=RUBBER;face(a,b,c,d,0xff181928);continue;
        }
        wheel(side*wheels[model][0],wheels[model][1],model);
        wheel(side*wheels[model][0],wheels[model][2],model);
    }
}

static pvr_poly_hdr_t ghost_header;
static void draw_replay(void){
    float at,off;
    if(!ghost_pose(&at,&off))return;
    float x,z,h;sample(at,&x,&z,&h);
    x+=off*cosf(h);z-=off*sinf(h);
    float dx=x-player_x,dz=z-player_z;
    if(dx*dx+dz*dz>135*135 || dx*dx+dz*dz<7.5f)return;
    pvr_prim(&ghost_header,sizeof ghost_header);
    ghost_render=1;
    car(x,z,h,profile.ghosts[route].car);
    ghost_render=0;
}
static float scene_x,scene_z,scene_s,scene_c;
static void scene_origin(int i){
    float heading;sample((float)i,&scene_x,&scene_z,&heading);
    scene_s=sinf(heading);scene_c=cosf(heading);
}
static void scenery_face(float a[3],float b[3],float c[3],float d[3],uint32_t col){
    float p[4][3];float *q[]={a,b,c,d};
    for(int j=0;j<4;j++){p[j][0]=scene_x+q[j][0]*scene_c+q[j][2]*scene_s;
      p[j][1]=q[j][1];p[j][2]=scene_z-q[j][0]*scene_s+q[j][2]*scene_c;}
    quad(p[0],p[1],p[2],p[3],col);
}
static void block(float l,float r,float b,float t,float z0,float z1,uint32_t col){
    float p[8][3]={{l,b,z0},{r,b,z0},{l,t,z0},{r,t,z0},{l,b,z1},{r,b,z1},{l,t,z1},{r,t,z1}};
    scenery_face(p[0],p[1],p[2],p[3],col);
    scenery_face(p[4],p[5],p[6],p[7],col);
    scenery_face(p[0],p[4],p[2],p[6],col);
    scenery_face(p[1],p[5],p[3],p[7],col);
    scenery_face(p[2],p[3],p[6],p[7],col);
}
#include "trackside.h"
#include "traffic.h"
#include "season.h"
#include "events.h"
#include "interface.h"
static void simulate(cont_state_t *state,uint32_t buttons,uint32_t pressed){
    if(++ui_ticks>=3600)ui_ticks=0;
    if(alert>0)alert--;
    if((pressed&CONT_X)&&(started||menu!=LETTERS)){
        muted=!muted;
        if(muted)snd_sfx_stop_all();
    }
    if(started&&flyover){
        if(pressed&(CONT_A|CONT_START))flyover=0;
        else flyover--;
        if(flyover==GRID_SHOT)play(crowd_fx,154);
        if(!flyover)play(ready_fx,205);
        return;
    }
    if(started && !paused && (pressed&CONT_Y))camera=(camera+1)%3;
    if(impact>0) impact--;
    if(!started){
        front_input(buttons,pressed);
    }else if(finished){
        coast();revs(velocity,.31f,0,0,0);
        results_input(pressed);
    }else if(paused){
        if(pressed&CONT_B)leave_race();
        else if(pressed&CONT_A)begin_race();
        else if(pressed&CONT_START)paused=0;
    }else if(pressed&CONT_START){
        paused=1;
    }else if(start_ticks){
        start_ticks--;
        if(start_ticks && start_ticks%LIGHT_STEP==0)play(ready_fx,190);
        if(!start_ticks)play(green_fx,216);
    }else{
        tick_signals();
        race_ticks++;
        float gas=state?state->rtrig/255.0f:0;
        float brake=state?state->ltrig/255.0f:0;
        if(buttons & CONT_DPAD_UP) gas=1;
        if(buttons & CONT_DPAD_DOWN) brake=1;
        if((pressed&CONT_A) && nitro && turbo_left<=0) {
            nitro--;turbo_left=boost_duration;play(boost_fx,192);shout(BOOST_CALL);
        }
        turbo_left=fmaxf(0,turbo_left-1.0f/60);
        float input=state?state->joyx/128.0f:0;
        braking=brake>.12f;
        input=copysignf(clamp((fabsf(input)-.12f)/.86f,0,1),input);
        input*=.72f+.28f*fabsf(input);
        if(buttons&CONT_DPAD_LEFT)input=-1;
        if(buttons&CONT_DPAD_RIGHT)input=1;
        float old_progress=progress,px,pz,h0;
        sample(progress,&px,&pz,&h0);
        float bend=road_turn(progress,velocity);
        slipstream();
        float target=top_speed[selected]*(1+.047f*draft)*(1-.047f*fabsf(kd.turn))*(1-.23f*kc_shoulder(kd.x));
        if(race_mode!=TRIAL && fuel<=0)target=gas*7;
        /* Sustained wall contact costs more than an isolated tap. */
        float half=8*road_scale, limit=10.1f*road_scale-.98f;
        float edge=clamp((fabsf(sideways)/road_scale-7.44f)*.61f,0,1);
        target*=1-.44f*edge;
        target*=1-.034f*fabsf(bend);
        target*=1-.32f*fabsf(kd.yaw);
        float boost=clamp(turbo_left*2.5f,0,1)*clamp((boost_duration-turbo_left)*4,0,1);
        target*=1+.30f*boost;
        kd.x=sideways/half;
        float track_heading=h0;
        /* Preserve approved KartCore handling at race speed. Low-speed
           sustained steering enters unrestricted heading mode for U-turns. */
        if(!free_turn){
            if(velocity>1 && velocity<11 && gas<.08f && fabsf(input)>.73f)turn_hold+=1.0f/60;
            else turn_hold=0;
            if(turn_hold>.30f || (velocity>1 && velocity<12 && gas<.08f && brake>.5f && fabsf(input)>.86f)){free_turn=1;travel_heading=player_heading;turn_hold=0;}
        }
        for(int sub=0;sub<2;sub++){
            const float dt=1.0f/120;
            velocity=traction(velocity,target,gas,brake,acceleration[selected]*(motor.shift?.72f:1)*(1+.13f*draft),
                              boost,edge,dt);
            if(free_turn){
                kd.turn+=(input-kd.turn)*(1-expf(-13*dt));
                player_heading=angle_wrap(player_heading+kd.turn*2.65f*fminf(1,velocity/5)*dt);
                travel_heading=angle_wrap(travel_heading+angle_wrap(player_heading-travel_heading)*(1-expf(-10*dt)));
                player_x+=sinf(travel_heading)*velocity*dt;player_z+=cosf(travel_heading)*velocity*dt;
                nearest_track(player_x,player_z,&progress,&sideways,&track_heading);
                if(fabsf(sideways)>limit){
                    float excess=sideways-clamp(sideways,-limit,limit);
                    player_x-=excess*cosf(track_heading);player_z+=excess*sinf(track_heading);
                    sideways=clamp(sideways,-limit,limit);
                    if(impact==0){velocity*=.85f;impact=18;contact_sound(velocity*.55f);}
                }
                if(fabsf(angle_wrap(player_heading-track_heading))<.18f && fabsf(input)<.12f && velocity>3){
                    free_turn=0;kd.x=sideways/half;kd.side=0;kd.yaw=0;
                }
            }else{
                kc_drive(&kd,input,brake>.1f,velocity,half,bend,grip[selected],dt);
                progress+=velocity*cosf(kd.yaw)*dt/segment_length((int)progress);
                if(progress>=TRACK)progress-=TRACK;
                sideways=kd.x*half;
                if(fabsf(sideways)>limit){sideways=copysignf(limit,sideways);kd.x=sideways/half;kd.side=0;kd.yaw*=.16f;if(impact==0){velocity*=.85f;impact=18;contact_sound(velocity*.55f);}}
                sample(progress,&player_x,&player_z,&track_heading);
                player_x+=sideways*cosf(track_heading);player_z-=sideways*sinf(track_heading);
                player_heading=angle_wrap(track_heading+kd.yaw);travel_heading=track_heading;
            }
        }
        wrong_way=cosf(player_heading-track_heading)<-.35f;steer=kd.turn;
        if(old_progress<5 && progress>TRACK-5)circuit--;
        if(old_progress>TRACK-5 && progress<5)circuit++;
        record_nodes(old_progress);
        if(old_progress>TRACK-5 && progress<5 && circuit>lap && !wrong_way){
            if(gate==4){
                lap++;
                last_ticks=race_ticks-split_start;
                if(!best_ticks||last_ticks<best_ticks)best_ticks=last_ticks;
                if(race_mode==TRIAL)score_lap();
                else if(lap>=laps)finished=1;
            }else circuit=lap;
            split_start=race_ticks;
            begin_split();
        }
        float len=segment_length((int)progress);
        if(race_mode!=TRIAL){
            fuel=fmaxf(0,fuel-velocity*fuel_cost/60);
            if(progress<10&&sideways>6&&velocity<8)fuel=fminf(100,fuel+.5f);
        }
        for(int k=0;k<opp_count;k++) {
            float ax,az,h0,bx,bz,h1;
            sample(rivals[k],&ax,&az,&h0);
            float span=segment_length((int)rivals[k]);
            sample(fmodf(rivals[k]+26/ span,TRACK),&bx,&bz,&h1);
            float curve=fabsf(angle_wrap(h1-h0));
            float desired=rival_target(k,curve);
            /* Rivals spend their own charges on straights independently
               of the player's gap. The strongest cars pick cleaner exits. */
            if(rival_boost[k])rival_boost[k]--;
            if(rival_wait[k])rival_wait[k]--;
            if(!rival_wait[k] && rival_shots[k] && curve<.21f && rival_speed[k]>37){
                rival_boost[k]=(int)(boost_duration*60);
                rival_wait[k]=(int)(course_m*laps*.21f)+95+17*k;
                rival_shots[k]--;
            }
            if(rival_boost[k] && curve<.5f)desired*=1.115f+.032f*difficulty;
            if(hold_line[k])hold_line[k]--;
            if((race_ticks+k)%6==0)choose_line(k,angle_wrap(h1-h0));
            float steer_to=chosen_lane[k]-rival_lane[k];
            float drift=clamp(steer_to*.049f,-.106f,.106f);
            rival_lane[k]=clamp(rival_lane[k]+drift,-limit+.3f,limit-.3f);
            desired=fminf(desired,blocked_speed[k]);
            float power=10.4f+.65f*difficulty+.05f*(5-k);
            rival_speed[k]=traction(rival_speed[k],desired,1,0,power,
                                   rival_boost[k]&&curve<.5f?.76f:0,0,1.f/60);
            rivals[k]+=rival_speed[k]/(60*segment_length((int)rivals[k]));
            if(rivals[k]>=TRACK){rivals[k]-=TRACK;rival_laps[k]++;}
            float delta=rivals[k]-progress;
            if(delta>TRACK/2)delta-=TRACK;
            if(delta<-TRACK/2)delta+=TRACK;
            detect_pass(k,(distance_on_course(k+1)-distance_on_course(0))*len);
            float longitudinal=delta*len;
            float off=rival_lane[k];
            if(fabsf(longitudinal)<4.1f && fabsf(sideways-off)<1.9f){
                contact_sound(fabsf(velocity-rival_speed[k])+fabsf(kd.side)*4.f);
                if(impact==0&&longitudinal>1.8f&&velocity>rival_speed[k]){
                    velocity*=wrong_way?.68f:.943f;impact=18;
                    kd.yaw+=sideways>=off?.042f:-.042f;
                }
                float away=sideways>=off?1:-1;
                float newoff=clamp(sideways+away*fminf(.24f,1.95f-fabsf(sideways-off)),-limit,limit);
                rival_lane[k]=clamp(off-away*.13f,-limit,limit);
                player_x+=(newoff-sideways)*cosf(track_heading);
                player_z-=(newoff-sideways)*sinf(track_heading);
                sideways=newoff;
            }
        }
        revs(velocity,gas,brake,steer,kd.yaw);
        if(finished){classify();if(!qualifying())play(crowd_fx,146);}
        if(finished&&race_mode==CAREER)career_finish();
        if(finished && race_mode==CUP){
            score_round();
            if(final_round()&&medal)save_profile();
        }
    }
    if(!started && menu==GARAGE){
        float raise=state?state->ltrig/255.0f:0;
        lift+=.12f*(raise-lift);
        float spin=state?state->joyx/128.0f:0;
        if(fabsf(spin)>.14f){orbit+=spin*.047f;orbit_pause=180;}
        else if(orbit_pause>0)orbit_pause--;
        else orbit+=.006f;
        orbit=angle_wrap(orbit);
    }
    float lead=0;
    if(!free_turn&&started&&velocity>5){
        float u=progress+clamp(velocity*.22f,0,13)/span_m[(int)progress];
        if(u>=TRACK)u-=TRACK;
        float h=headings[(int)u]+heading_step[(int)u]*(u-(int)u);
        lead=clamp(angle_wrap(h-travel_heading)*.51f,-.135f,.135f);
    }
    cam_heading=angle_wrap(cam_heading+angle_wrap(travel_heading+lead-cam_heading)*(free_turn?.24f:.17f));
}
static void draw_course(float view){
    plant_count=fan_count=0;panorama(view);
    track_surface();
    for(int i=0;i<TRACK;i++) {
        float dx=tx[i]-cam_x,dz=tz[i]-cam_z;
        float depth=dx*sin_dir+dz*cos_dir;
        if(depth>=-48 && depth<222 && fabsf(dx*cos_dir-dz*sin_dir)<depth*.82f+58)scenery(i);
    }
}
#include "vistas.h"
#include "opening.h"
int main(int argc,char **argv) {
    (void)argc;(void)argv;
    /* Dense starting grids exceed the default 512 KiB vertex buffer. */
    pvr_init_params_t params={
        .opb_sizes={PVR_BINSIZE_32,0,PVR_BINSIZE_16,0,0},
        .vertex_buf_size=1536*1024
    };
    if(pvr_init(&params)<0)return 1;
    pvr_poly_cxt_t ctx;
    pvr_poly_cxt_col(&ctx,PVR_LIST_OP_POLY);
    ctx.gen.culling=PVR_CULLING_NONE;
    pvr_poly_compile(&header,&ctx);
    pvr_poly_cxt_col(&ctx,PVR_LIST_TR_POLY);
    ctx.gen.culling=PVR_CULLING_NONE;
    pvr_poly_compile(&ghost_header,&ctx);
    still_loading(.03f);
    audio_init();
    init_pencil();
    load_portraits();
    load_profile();
    reset_grid();
    boot_movie();
    uint32_t previous=0,pending=0;
    uint64_t last_us=timer_us_gettime64();
    screen_start=last_us;
    double accumulator=0;
    uint64_t fps_start=last_us;
    while(1) {
        maple_device_t *dev=maple_enum_type(0,MAPLE_FUNC_CONTROLLER);
        cont_state_t *state=dev?(cont_state_t*)maple_dev_status(dev):NULL;
        uint32_t buttons=state?state->buttons:0;
        pending |= buttons & ~previous;
        previous=buttons;
        uint64_t now=timer_us_gettime64();
        double elapsed=(double)(now-last_us)/1000000.0;
        last_us=now;
        frames++;if(now-fps_start>=1000000){fps=(int)(frames*1000000ULL/(now-fps_start));frames=0;fps_start=now;}
        if(elapsed>.25)elapsed=.25;
        if(screen!=GAME){
            title_input(now,pending);pending=0;
            if(screen!=GAME){
                opening(now,(float)elapsed);
                continue;
            }
            accumulator=0;elapsed=0;
        }
        accumulator+=elapsed;
        int steps=0;
        while(accumulator>=1.0/60.0 && steps<15){
            accumulator-=1.0/60.0;steps++;
            uint32_t pressed=pending;pending=0;
            simulate(state,buttons,pressed);
            if(saved_this_frame){
                /* The blocking VMU write is not part of the next flying lap. */
                saved_this_frame=0;last_us=timer_us_gettime64();
            }
        }
        engine_frame(started&&!paused&&!muted&&flyover<=GRID_SHOT);
        if(flyover){show_vista();continue;}
        if(!started && !menu){
            enter_title(now);accumulator=0;
            opening(now,0);
            continue;
        }
        if(!started && menu!=GARAGE){
            front_frame();
            continue;
        }
        float x=player_x,z=player_z,dir=player_heading;
        /* Camera 0 is the former close chase. From the driver's eye,
           blend a small amount of yaw into the damped track heading. */
        float view=started?cam_heading:player_heading+.85f+orbit;
        if(started && camera)view=angle_wrap(view+.40f*angle_wrap(player_heading-view));
        float bump=started&&!paused?impact*impact/324.f:0;
        view+=bump*.012f*sinf(ui_ticks*1.7f);
        sin_dir=sinf(view);cos_dir=cosf(view);
        float distance=!started?5.68f+(selected>=8?.46f:0)+lift*1.20f:camera?-.18f:4.8f;
        camera_height=!started?1.415f+lift*2.315f:camera==1?bonnet_eye():camera==2?1.29f:1.8f;
        camera_height+=bump*.067f*cosf(ui_ticks*1.3f);
        if(started&&!camera&&turbo_left>0)distance+=.34f*clamp(turbo_left*2,0,1)*clamp((boost_duration-turbo_left)*4,0,1);
        cam_x=x-distance*sin_dir;cam_z=z-distance*cos_dir;
        pvr_wait_ready();select_panorama();pvr_scene_begin();pvr_list_begin(PVR_LIST_OP_POLY);
        pvr_prim(&header,sizeof(header));active_header=-1;
        draw_course(view);
        for(int k=0;k<opp_count;k++) {
            float ax,az,aa;
            sample(rivals[k],&ax,&az,&aa);
            float off=rival_lane[k];
            float dx=ax-cam_x,dz=az-cam_z;
            if(started && dx*dx+dz*dz<140*140 && dx*sin_dir+dz*cos_dir>0)
                car(ax+off*cosf(aa),az-off*sinf(aa),aa,rival_model(k));
        }
        if(!started||!camera){hero=1;car(x,z,dir,selected);hero=0;}
        else if(camera==1)bonnet();
        if(impact>0){rect(0,0,640,5,0xffb84b3c);for(int j=0;j<5;j++){rect(8+j*5,180+j*13,12,2,0xff665044);rect(620-j*5,180+j*13,12,2,0xff665044);}}
        if(turbo_left>0){for(int j=0;j<6;j++){rect(8,100+j*43,18+j*3,2,0xffa69b83);rect(614-j*3,100+j*43,18+j*3,2,0xffa69b83);}}
        material=PAPER;
        if(!started)showroom();
        else if(finished&&qualifying())qualify_results();
        else if(finished)results(finish_rank);
        else if(paused)pause_panel();
        else{
            cockpit(position());
            race_overlay();
            if(wrong_way){
                band(200,99,248,36,-10,.9f,NIGHT,NIGHT);
                lettering(241,106,3,"CONTRAMAO",FIRE);
            }
        }
        pvr_list_finish();
        if(plant_count||fan_count|| (started&&race_mode==TRIAL&&!paused)){
            pvr_list_begin(PVR_LIST_TR_POLY);draw_plants();
            if(started&&race_mode==TRIAL&&!paused)draw_replay();
            pvr_list_finish();
        }
        pvr_scene_finish();
    }
    return 0;
}
