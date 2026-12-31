#include <kos.h>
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

KOS_INIT_FLAGS(INIT_DEFAULT);

#define TRACK 128
#define PI 3.14159265358979323846f
static float tx[TRACK], tz[TRACK], nx[TRACK], nz[TRACK];
enum { PAPER, ROAD, GRASS, ROCK, CONCRETE, GLASS, RUBBER, METAL, CAR0, MATERIALS=14 };
static pvr_poly_hdr_t header, pencil_headers[MATERIALS];
static pvr_ptr_t pencil_textures[MATERIALS];
static int material=PAPER, active_header=-1;
static void use_material(int m){
    if(!pencil_textures[m])m=-1;
    if(active_header!=m){pvr_prim(m<0?&header:&pencil_headers[m],sizeof(header));active_header=m;}
}
static void use_flat(void){
    if(active_header!=-1){pvr_prim(&header,sizeof(header));active_header=-1;}
}
static uint16_t pencil_pixels[64*64] __attribute__((aligned(32)));
static uint32_t palette[6] = {
    0xffff4931, 0xff5185b3, 0xffdfb94d,
    0xffa5adb0, 0xffe8dfce, 0xff608c59
};
static const float top_speed[6] = {60, 46, 55, 49, 57, 52};
static const float acceleration[6] = {11, 8, 10, 12, 11, 9};
static float progress=0, sideways=0, velocity=0, fuel=100, turbo_left=0;
static float cam_x, cam_z, sin_dir, cos_dir;
static float player_x,player_z,player_heading,cam_heading;
static int lap_gate=0, circuit=0, split_start=0, best_ticks=0, last_ticks=0;
static float orbit, speed_zoom;
static int braking,hero;
static int rival_laps[11], race_ticks=0, fps=0, frames=0, menu=0, muted=0;
static sfxhnd_t music_fx, hit_fx, boost_fx, engine_fx;
static int audio_tick=0;
static float travel_heading, rival_lane[11], rival_speed[11];
static int selected=0, started=0, finished=0, lap=0, nitro=3;
static float rivals[11], lateral_speed=0, steer=0, camera_height=4;
static int camera=0, impact=0;
static const float grip[6]={0.85f,0.65f,0.95f,1.0f,0.92f,0.88f};
static float clamp(float v,float lo,float hi){return fmaxf(lo,fminf(hi,v));}
#include "kart_drive.h"
static KartDrive kd;
static int free_turn=0,wrong_way=0;
static float turn_hold=0;
static float segment_length(int i){return hypotf(tx[(i+1)%TRACK]-tx[i],tz[(i+1)%TRACK]-tz[i]);}
static void reset_rivals(void){for(int k=0;k<11;k++){float grid=(k<6?1+k/2:-(1+(k-6)/2))*1.55f;
    rivals[k]=grid<0?TRACK+grid:grid;rival_lane[k]=(k%2?1:-1)*3.6f;rival_speed[k]=0;rival_laps[k]=grid<0?-1:0;}}

static void v(float x,float y,float z,uint32_t c,int end) {
    pvr_vertex_t pt; memset(&pt,0,sizeof(pt));
    pt.flags=end ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
    pt.x=x;pt.y=y;pt.z=z;pt.argb=c;
    pvr_prim(&pt,sizeof(pt));
}
/* Opaque RGB565 paper/pencil modulation; generated once, no external assets. */
static void init_pencil(void){
    for(int m=0;m<MATERIALS;m++){
        uint32_t rng=0x7351a91u+(uint32_t)m*7919u;
        for(int y=0;y<64;y++)for(int x=0;x<64;x++){
            rng=rng*1664525u+1013904223u;
            int n=(rng>>24)&31, value=255-n;
            int stroke=(x+2*y+(n>>3))&15;
            switch(m){
                case PAPER: value=255-n/2-((x+y)%13==0?12:0);break;
                case ROAD: value=235-n*2-(stroke<3?32:0);break;
                case GRASS: value=250-n-( (x*3+y+(n>>2))%13<3?60:0);break;
                case ROCK: value=250-n-(stroke<3?55:0)-((2*x-y+64)%11==0?22:0);break;
                case CONCRETE: value=250-n-(y%16==0?32:0);break;
                case GLASS: value=250-n/2-((x+y)%32<4?45:0);break;
                case RUBBER: value=230-n-( (x+y*2)%8<2?40:0);break;
                case METAL: value=255-n/2-(y%8==0?22:0);break;
                default: value=255-n-( (x+(m-CAR0+1)*y+n/8)%13<3?42:0);
                    if((rng&31)==0)value=255;break;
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
    pt.x=x;pt.y=y;pt.z=z;pt.u=u;pt.v=vv;pt.argb=col;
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
static const char *names[]={"GOL GTS","FUSCA","PALIO","CELTA","CORSA","FIESTA"};
static void lettering(int x,int y,int scale,const char *str,uint32_t col){
    for(;*str;str++,x+=6*scale){
        int c=*str,idx=c>='A'&&c<='Z'?c-'A':c>='0'&&c<='9'?c-'0'+26:-1;
        if(idx>=0)for(int r=0;r<7;r++){
            int bits=glyph[idx][r];
            for(int k=0;k<5;){if(!(bits&(16>>k))){k++;continue;}
                int j=k+1;while(j<5&&(bits&(16>>j)))j++;
                rect(x+k*scale,y+r*scale,(j-k)*scale,scale,col);k=j;}
        }else if(c==':'||c=='.'){rect(x+2*scale,y+5*scale,scale,scale,col);if(c==':')rect(x+2*scale,y+2*scale,scale,scale,col);}
        else if(c=='/')for(int k=0;k<5;k++)rect(x+(4-k)*scale,y+(k+1)*scale,scale,scale,col);
    }
}
static void audio_init(void){
    snd_init();
    music_fx=snd_sfx_load("/cd/music.wav");hit_fx=snd_sfx_load("/cd/hit.wav");
    boost_fx=snd_sfx_load("/cd/boost.wav");engine_fx=snd_sfx_load("/cd/engine.wav");
}
static void play(sfxhnd_t h,int vol){if(h&&!muted)snd_sfx_play(h,vol,128);}
static void init_track(void) {
    for(int i=0;i<TRACK;i++) {
        float t=(2*PI*i)/TRACK;
        /* Rounded triangular speedway with a long main straight. */
        tx[i]=175*cosf(t)+29*cosf(2*t);
        tz[i]=105*sinf(t)-14*sinf(2*t)+8*sinf(3*t);
    }
    for(int i=0;i<TRACK;i++) {
        int a=(i+1)%TRACK,b=(i+TRACK-1)%TRACK;
        float x=tx[a]-tx[b],z=tz[a]-tz[b];
        float len=sqrtf(x*x+z*z);
        nx[i]=z/len;nz[i]=-x/len;
    }
}
static void sample(float p,float *x,float *z,float *heading) {
    int i=((int)p)%TRACK,j=(i+1)%TRACK;
    float f=p-floorf(p);
    *x=tx[i]+(tx[j]-tx[i])*f;
    *z=tz[i]+(tz[j]-tz[i])*f;
    /* Interpolate the same normals used to build the road. */
    *heading=atan2f(-nz[i]+(nz[i]-nz[j])*f,nx[i]+(nx[j]-nx[i])*f);
}
static float angle_wrap(float a){while(a>PI)a-=2*PI;while(a<-PI)a+=2*PI;return a;}
#include "serra.h"
static void place_player(void){
    memset(&kd,0,sizeof(kd));free_turn=wrong_way=0;turn_hold=0;
    sample(0,&player_x,&player_z,&player_heading);cam_heading=player_heading;travel_heading=player_heading;lap_gate=circuit=split_start=best_ticks=last_ticks=braking=0;speed_zoom=0;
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
static int project(float x,float y,float z,float *out) {
    float dx=x-cam_x,dz=z-cam_z;
    float depth=dx*sin_dir+dz*cos_dir;
    if(depth<2.0f) return 0;
    out[0]=320+405*(dx*cos_dir-dz*sin_dir)/depth;
    out[1]=235+405*(camera_height-y)/depth;
    out[2]=1.0f/depth;
    return 1;
}
typedef struct {float x,y,z,u,vv;} ClipVertex;
static float edge_length(float *a,float *b){
    float x=b[0]-a[0],y=b[1]-a[1],z=b[2]-a[2];
    return sqrtf(x*x+y*y+z*z);
}
static void emit_clip(ClipVertex p,uint32_t col,int end,int textured){
    float iz=1.0f/p.z;
    float x=320+405*p.x*iz,y=235+405*p.y*iz;
    if(textured)tv(x,y,iz,p.u,p.vv,col,end);
    else v(x,y,iz,col,end);
}
static void quad(float *a,float *b,float *c,float *d,uint32_t col){
    float *points[4]={a,b,d,c};
    ClipVertex in[4],out[8];
    float u=fmaxf(.12f,edge_length(a,b)*.65f);
    float vv=fmaxf(.12f,edge_length(a,c)*.65f);
    float us[4]={0,u,u,0},vs[4]={0,0,vv,vv};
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
        below+=in[j].y>.61f*in[j].z;above+=in[j].y<-.59f*in[j].z;
    }
    if(left==4||right==4||below==4||above==4)return;
    int textured=pencil_textures[material]!=NULL;
    if(textured)use_material(material);else use_flat();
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
static void strip(int i,float l,float r,uint32_t col) {
    material=ROAD;
    int j=(i+1)%TRACK;
    float a[3]={tx[i]+nx[i]*l,0,tz[i]+nz[i]*l};
    float b[3]={tx[i]+nx[i]*r,0,tz[i]+nz[i]*r};
    float c[3]={tx[j]+nx[j]*l,0,tz[j]+nz[j]*l};
    float d[3]={tx[j]+nx[j]*r,0,tz[j]+nz[j]*r};
    quad(a,b,c,d,col);
}
static void wall(int i,float off) {
    material=METAL;
    int j=(i+1)%TRACK;
    float a[3]={tx[i]+nx[i]*off,0,tz[i]+nz[i]*off};
    float b[3]={tx[j]+nx[j]*off,0,tz[j]+nz[j]*off};
    float c[3]={a[0],0.85f,a[2]},d[3]={b[0],0.85f,b[2]};
    quad(a,b,c,d,(i/3)%2?0xff265469:0xfff6dfa7);
    a[1]=b[1]=.73f;quad(a,b,c,d,0xffffb53d);
}
/* Original low-poly profiles, rear to front. Each ring defines the
   body shoulder and cabin silhouette, rather than a shared box. */
typedef struct {float z,w,base,top;} Ring;
static const Ring bodies[6][6]={
 {{-2.04,.78,.38,.88},{-1.82,.88,.30,.99},{-.88,.89,.30,1.02},{.68,.89,.30,.98},{1.65,.87,.31,.84},{2.02,.77,.38,.78}},
 {{-1.98,.55,.42,.70},{-1.62,.79,.32,.94},{-.80,.82,.31,1.03},{.72,.82,.31,1.03},{1.52,.76,.34,.88},{1.96,.46,.43,.66}},
 {{-1.86,.73,.38,.88},{-1.60,.85,.30,.99},{-.74,.87,.30,1.01},{.65,.87,.30,.96},{1.50,.83,.32,.81},{1.88,.68,.39,.73}},
 {{-1.77,.67,.38,.88},{-1.52,.80,.30,.99},{-.65,.83,.30,1.01},{.58,.83,.30,.96},{1.42,.78,.32,.80},{1.78,.65,.39,.73}},
 {{-1.88,.70,.38,.87},{-1.60,.83,.30,.99},{-.75,.85,.30,1.00},{.66,.85,.30,.96},{1.51,.80,.32,.81},{1.87,.65,.39,.72}},
 {{-1.91,.70,.38,.86},{-1.62,.84,.30,.98},{-.72,.86,.30,1.01},{.65,.86,.30,.95},{1.54,.81,.32,.79},{1.90,.64,.39,.71}}
};
static const Ring cabins[6][4]={
 {{-1.63,.79,.99,.99},{-1.13,.68,1.02,1.43},{.39,.67,.98,1.43},{1.03,.79,.94,.94}},
 {{-1.54,.66,.95,.95},{-.74,.59,1.03,1.60},{.48,.60,1.03,1.57},{1.17,.67,.97,.97}},
 {{-1.51,.76,.99,.99},{-.99,.65,1.01,1.45},{.28,.64,.98,1.43},{1.03,.75,.92,.92}},
 {{-1.46,.71,.99,.99},{-.91,.61,1.01,1.46},{.24,.60,.98,1.42},{.97,.72,.92,.92}},
 {{-1.47,.74,.99,.99},{-.91,.62,1.00,1.43},{.30,.63,.98,1.41},{1.04,.73,.92,.92}},
 {{-1.51,.75,.98,.98},{-1.02,.63,1.01,1.46},{.20,.63,.98,1.44},{1.03,.74,.91,.91}}
};
static float mesh_x,mesh_z,mesh_s,mesh_c;
static uint32_t shade(uint32_t c,float f){
    return 0xff000000u|((uint32_t)(((c>>16)&255)*f)<<16)|
      ((uint32_t)(((c>>8)&255)*f)<<8)|(uint32_t)((c&255)*f);
}
static void ink_edge(float *a,float *b){
    float p[3],q[3];if(!project(a[0],a[1],a[2],p)||!project(b[0],b[1],b[2],q))return;
    float dx=q[0]-p[0],dy=q[1]-p[1],len=hypotf(dx,dy);
    if(len<5||len>900)return;
    float nx=-dy/len*.65f,ny=dx/len*.65f;
    use_flat();
    v(p[0]+nx,p[1]+ny,p[2]*1.001f,0xff514a43,0);
    v(p[0]-nx,p[1]-ny,p[2]*1.001f,0xff514a43,0);
    v(q[0]+nx,q[1]+ny,q[2]*1.001f,0xff514a43,0);
    v(q[0]-nx,q[1]-ny,q[2]*1.001f,0xff514a43,1);
}
static void face(float a[3],float b[3],float c[3],float d[3],uint32_t color){
    float p[4][3];float *q[4]={a,b,c,d};
    for(int i=0;i<4;i++){
      p[i][0]=mesh_x+q[i][0]*mesh_c+q[i][2]*mesh_s;
      p[i][1]=q[i][1];p[i][2]=mesh_z-q[i][0]*mesh_s+q[i][2]*mesh_c;
    }
    quad(p[0],p[1],p[2],p[3],color);
    if(material>=CAR0||material==GLASS){float dx=mesh_x-cam_x,dz=mesh_z-cam_z;if(dx*dx+dz*dz<900){ink_edge(p[0],p[1]);ink_edge(p[2],p[3]);}}
}
#define F(a,b,c,d,col) face((float[3])a,(float[3])b,(float[3])c,(float[3])d,col)
static void panel(float x1,float x2,float y1,float y2,float z,uint32_t color){
    float a[]={x1,y1,z},b[]={x2,y1,z},c[]={x1,y2,z},d[]={x2,y2,z};face(a,b,c,d,color);
}
static void rings(const Ring *r,int n,uint32_t color,int glass){
    for(int i=0;i<n-1;i++){
        Ring a=r[i],b=r[i+1];
        float p[4][3]={{-a.w,a.base,a.z},{a.w,a.base,a.z},{-a.w*(glass?.91f:1),a.top,a.z},{a.w*(glass?.91f:1),a.top,a.z}};
        float q[4][3]={{-b.w,b.base,b.z},{b.w,b.base,b.z},{-b.w*(glass?.91f:1),b.top,b.z},{b.w*(glass?.91f:1),b.top,b.z}};
        face(p[0],q[0],p[2],q[2],glass?0xff344b59:shade(color,.72f));
        face(p[1],q[1],p[3],q[3],glass?0xff496371:shade(color,.87f));
        face(p[2],p[3],q[2],q[3],glass&&(i==0||i==n-2)?0xff263d4b:color);
        if(i==0)face(p[0],p[1],p[2],p[3],shade(color,.8f));
        if(i==n-2)face(q[0],q[1],q[2],q[3],shade(color,.9f));
    }
}
static void wheel(float x,float z,float radius){
    material=RUBBER;
    int steps=hero?16:hypotf(mesh_x-cam_x,mesh_z-cam_z)<18?10:6;
    for(int i=0;i<steps;i++){
      float a=i*2*PI/steps,b=(i+1)*2*PI/steps;
      float ya=radius+radius*sinf(a),za=z+radius*cosf(a);
      float yb=radius+radius*sinf(b),zb=z+radius*cosf(b);
      float p[]={x-.12f,ya,za},q[]={x+.12f,ya,za},r[]={x-.12f,yb,zb},t[]={x+.12f,yb,zb};
      material=RUBBER;face(p,q,r,t,0xff393738);
      float outer=x+(x>0?.121f:-.121f);
      float center[]={outer,radius,z},u[]={outer,ya,za},v[]={outer,yb,zb};
      face(center,u,center,v,0xff303236);
      float h[]={outer+(x>0?.002f:-.002f),radius+(ya-radius)*.58f,z+(za-z)*.58f};
      float j[]={h[0],radius+(yb-radius)*.58f,z+(zb-z)*.58f};
      material=METAL;center[0]=h[0];face(center,h,center,j,(i&1)?0xffa9adb0:0xff686e75);
    }
}
typedef struct {float x,y,z,u,v;} AssetVertex;
typedef struct {int material;AssetVertex p[3];} AssetTri;
#include "gol_mesh.h"
static void draw_gol(void){
    static const int mats[]={CAR0,GLASS,RUBBER,METAL,METAL,METAL,METAL,RUBBER};
    static const uint32_t colors[]={0xffff4931,0xff54869e,0xff363433,0xffa8a39a,0xff831429,0xffdc9436,0xffeee3bf,0xff393633};
    for(unsigned i=0;i<sizeof(gol_mesh)/sizeof(gol_mesh[0]);i++){
        const AssetTri *t=&gol_mesh[i];float p[3][3],q[3][3];
        for(int j=0;j<3;j++){AssetVertex a=t->p[j];p[j][0]=mesh_x+a.x*mesh_c+a.z*mesh_s;p[j][1]=a.y;p[j][2]=mesh_z-a.x*mesh_s+a.z*mesh_c;}
        float ax=p[1][0]-p[0][0],ay=p[1][1]-p[0][1],az=p[1][2]-p[0][2];
        float bx=p[2][0]-p[0][0],by=p[2][1]-p[0][1],bz=p[2][2]-p[0][2];
        float nx=ay*bz-az*by,ny=az*bx-ax*bz,nz=ax*by-ay*bx;
        float len=sqrtf(nx*nx+ny*ny+nz*nz);
        float light=len>.00001f?.65f+.35f*fabsf((nx*.35f+ny*.85f+nz*.39f)/len):1;
        uint32_t col=shade(hero&&braking&&t->material==4?0xffff7355:colors[t->material],t->material==4?1:light);material=mats[t->material];
        if(project(p[0][0],p[0][1],p[0][2],q[0])&&project(p[1][0],p[1][1],p[1][2],q[1])&&project(p[2][0],p[2][1],p[2][2],q[2])){
            use_material(material);
            for(int j=0;j<3;j++)tv(q[j][0],q[j][1],q[j][2],t->p[j].u,t->p[j].v,col,j==2);
        }else quad(p[0],p[1],p[2],p[2],col);
    }
}
static void car(float x,float z,float angle,int model){
    mesh_x=x;mesh_z=z;mesh_s=sinf(angle);mesh_c=cosf(angle);
    material=ROAD;
    float a[]={-1.02f,.025f,-2.18f},b[]={1.02f,.025f,-2.18f},c[]={-1.02f,.025f,2.18f},d[]={1.02f,.025f,2.18f};face(a,b,c,d,0xff393647);
    if(model==0 && (hero || hypotf(x-cam_x,z-cam_z)<35)){draw_gol();
        if(hero){
            material=METAL;
            panel(-.78f,.78f,.585f,.82f,-2.045f,0xff191c2a);
            panel(-.76f,.76f,.795f,.817f,-2.064f,0xffffad73);
            panel(-.80f,.80f,.44f,.465f,-2.126f,0xffcd3833);
            panel(-.18f,.18f,.595f,.617f,-2.074f,0xff454258);
            panel(-.77f,.77f,1.02f,1.08f,-1.74f,0xff1a2131);
            panel(-.74f,.74f,1.08f,1.094f,-1.74f,0xffff8562);
            for(int side=-1;side<=1;side+=2){
                float x=.55f*side;
                panel(x-.2f,x+.2f,.695f,.747f,-2.065f,braking?0xffffe7ad:0xffff463d);
                panel(x-.02f,x+.02f,.602f,.79f,-2.069f,0xff411e2e);
                panel(x-.2f,x+.2f,.655f,.671f,-2.068f,0xff331627);
            }
            panel(-.63f,-.47f,.24f,.34f,-2.13f,0xff191828);
        }
        for(int side=-1;side<=1;side+=2){wheel(side*.88f,-1.25f,.34f);wheel(side*.88f,1.28f,.34f);}return;}
    uint32_t color=palette[model];
    material=CAR0+model;rings(bodies[model],6,color,0);material=GLASS;rings(cabins[model],4,color,1);material=METAL;
    Ring rear=bodies[model][0],front=bodies[model][5];
    float rz=rear.z-.015f,fz=front.z+.015f;
    panel(-rear.w,rear.w,.40f,.53f,rz,0xff25282a);
    panel(-front.w,front.w,.40f,.52f,fz,0xff25282a);
    panel(-.19f,.19f,.56f,.67f,rz-.004f,0xffdeded1);
    panel(-.25f,.25f,.56f,.67f,fz+.004f,0xff20252a);
    float lamp=model==0?.30f:model==1?.13f:.23f;
    for(int side=-1;side<=1;side+=2){
      float cx=side*(rear.w-lamp*.55f);
      panel(cx-lamp*.5f,cx+lamp*.5f,.68f,model==1?.79f:.84f,rz-.008f,hero&&braking?0xffff7355:0xffc92d25);
      panel(cx-lamp*.5f,cx+lamp*.5f,.64f,.68f,rz-.009f,0xffe8a43d);
      cx=side*(front.w-lamp*.55f);
      panel(cx-lamp*.5f,cx+lamp*.5f,.65f,.77f,fz+.008f,0xfff5edbd);
      wheel(side*bodies[model][2].w, rear.z+.66f,.32f);
      wheel(side*bodies[model][3].w, front.z-.66f,.32f);
    }
}
#undef F
/* Track-local scenery coordinates: lateral, height, longitudinal. */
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
static void tree(float x,float z){
    material=ROCK;
    block(x-.22f,x+.22f,0,2,z-.22f,z+.22f,0xff72543b);
    material=GRASS;
    float a[]={x-1.7f,1.4f,z},b[]={x+1.7f,1.4f,z},c[]={x,5.6f,z};
    scenery_face(a,b,c,c,0xff2f6639);
    float d[]={x,1.4f,z-1.7f},e[]={x,1.4f,z+1.7f};
    scenery_face(d,e,c,c,0xff3c8244);
}
static void scenery(int i){
    scene_origin(i);
    material=CONCRETE;
    if(i%4==0 && (i<20||i>112)){
        for(int j=0;j<4;j++)
            block(-13-j*1.6f,-11.4f-j*1.6f,0,1.1f+j*.9f,-5,5,
                  j%2?0xffc4c8cb:0xff54779a);
        block(-19,-11,5.2f,5.45f,-5,5,0xffe6e4dc);
        block(-18.7f,-18.4f,0,5.2f,-4.7f,-4.4f,0xff747e85);
    }
    if(i%4==0 && i<20){
        block(12,20,0,3.4f,-5,5,0xffc5c7c3);
        for(int j=-1;j<=1;j++){
            float z=j*3;
            block(11.91f,12.05f,.04f,2.6f,z-1.3f,z+1.3f,0xff24364b);
            block(11.88f,12,2.35f,2.58f,z-1.3f,z+1.3f,0xffffc244);
        }
        block(12.2f,19,3.8f,5,-4,4,0xff39607c);
        block(12,19,5,5.2f,-4.3f,4.3f,0xffffefd4);
        block(11.5f,20.5f,3.4f,3.8f,-5.2f,5.2f,0xffc43a35);
    }
    if(i%3==0 && i>18 && i<113){
        tree(16+(i%5)*2,0);tree(-17,2);
    }
    if(i%8==0 && i>=40 && i<=88){
        material=ROCK;
        float a[]={-26,0,-12},b[]={-48,0,0},c[]={-37,19+(i%3)*5,0},d[]={-26,0,12};
        scenery_face(a,b,c,c,0xff807d6d);scenery_face(b,d,c,c,0xff666d60);
        scenery_face(a,d,c,c,0xff96917d);
    }
    if(i>=58 && i<=66 && i%2==0){
        material=CONCRETE;
        block(-12,-10.3f,0,6,-4,4,0xff777c80);
        block(10.3f,12,0,6,-4,4,0xff777c80);
        block(-12,12,5.8f,6.5f,-4,4,0xff62696f);
    }
    if(i%16==0 && i>20){
        material=METAL;
        block(11.5f,11.8f,0,3.5f,-2.8f,-2.5f,0xff62696e);
        block(11.5f,11.8f,0,3.5f,2.5f,2.8f,0xff62696e);
        block(11.3f,11.6f,2,4,-3,3,(i%32)?0xff176a45:0xffd4a72b);
    }
    if(i%3==0 && (i<24||i>110)){
        material=METAL;
        block(10.6f,10.69f,0,6,-.05f,.05f,0xff32465b);
        float a[]={10.6f,4,0},b[]={10.6f,6,0},c[]={10.6f,4.6f,2.2f};
        scenery_face(a,b,c,c,i%2?0xffffbd32:0xff009778);
    }
    if(i==0){
        material=METAL;
        block(-10.5f,-10.1f,0,6,-.4f,.4f,0xffa9b0b6);
        block(10.1f,10.5f,0,6,-.4f,.4f,0xffa9b0b6);
        block(-10.5f,10.5f,5,6,-.5f,.5f,0xff183e60);
        block(-10.5f,10.5f,5,5.08f,-.53f,.53f,0xffffb522);
        for(int j=-4;j<=4;j++){
            float x=j*.66f;
            block(x-.25f,x+.25f,5.24f,5.79f,-.55f,.55f,0xff132437);
            block(x-.16f,x+.16f,5.34f,5.69f,-.57f,.57f,started?0xff52ffab:0xffff564e);
        }
        for(int j=0;j<10;j++)for(int k=0;k<2;k++){
            float x=-8+j*1.6f,z=k*.7f;
            float a[]={x,.015f,z},b[]={x+1.6f,.015f,z},c[]={x,.015f,z+.7f},d[]={x+1.6f,.015f,z+.7f};
            scenery_face(a,b,c,d,(j+k)%2?0xff222222:0xffeeeeee);
        }
    }
}
static void reset(void) {
    progress=0; sideways=0;velocity=0;fuel=100;nitro=3;
    lap=0;started=0;finished=0;race_ticks=0;menu=0;turbo_left=0; lateral_speed=0; steer=0; impact=0; reset_rivals();place_player();
}
int main(int argc,char **argv) {
    (void)argc;(void)argv;
    pvr_init_defaults();
    pvr_poly_cxt_t ctx;
    pvr_poly_cxt_col(&ctx,PVR_LIST_OP_POLY);
    ctx.gen.culling=PVR_CULLING_NONE;
    pvr_poly_compile(&header,&ctx);
    audio_init();
    init_pencil();
    init_track();
    place_player();
    reset_rivals();
    uint32_t previous=0,pending=0;
    uint64_t last_us=timer_us_gettime64();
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
        accumulator+=elapsed;
        int steps=0;
        while(accumulator>=1.0/60.0 && steps<15){
        accumulator-=1.0/60.0;steps++;
        uint32_t pressed=pending;pending=0;
        if(pressed & CONT_X)muted=!muted;
        if(++audio_tick>=480){audio_tick=0;play(music_fx,85);}
        if(pressed & CONT_Y) camera=(camera+1)%3;
        if(impact>0) impact--;
        if(!started) {
            if(pressed & CONT_DPAD_LEFT) selected=(selected+5)%6;
            if(pressed & CONT_DPAD_RIGHT) selected=(selected+1)%6;
            if(pressed & CONT_START){if(menu==0)menu=1;else{started=1;play(music_fx,85);audio_tick=0;}}
        } else if(!finished) {
            race_ticks++;
            if(race_ticks%30==0 && velocity>3)play(engine_fx,(int)(25+velocity));
            float gas=state?state->rtrig/255.0f:0;
            float brake=state?state->ltrig/255.0f:0;
            if(buttons & CONT_DPAD_UP) gas=1;
            if(buttons & CONT_DPAD_DOWN) brake=1;
            if((pressed & CONT_A) && nitro) {nitro--;turbo_left=2.0f;play(boost_fx,180);}
            turbo_left=fmaxf(0,turbo_left-1.0f/60);
            float input=state?state->joyx/128.0f:0;
            braking=brake>.12f;
            input=copysignf(clamp((fabsf(input)-.12f)/.86f,0,1),input);
            input*=.72f+.28f*fabsf(input);
            if(buttons&CONT_DPAD_LEFT)input=-1;
            if(buttons&CONT_DPAD_RIGHT)input=1;
            float old_progress=progress,px,pz,h0,h1;
            sample(progress,&px,&pz,&h0);
            sample(fmodf(progress+1,TRACK),&px,&pz,&h1);
            float bend=1.32f*tanhf(angle_wrap(h1-h0)*80/segment_length((int)progress));
            float pace=1, target=top_speed[selected]*gas*(1-.06f*fabsf(kd.turn))*(1-.64f*brake)*(1-.23f*kc_shoulder(kd.x));
            if(fuel<=0)target=gas*7;
            if(turbo_left>0)target*=1.25f;
            kd.x=sideways/8.0f;
            float track_heading=h0;
            /* Preserve approved KartCore handling at race speed. Low-speed
               sustained steering enters unrestricted heading mode for U-turns. */
            if(!free_turn){
                if(velocity>1 && velocity<top_speed[selected]*.48f && fabsf(input)>.65f)turn_hold+=1.0f/60;
                else turn_hold=0;
                if(turn_hold>.30f || (velocity>1 && velocity<22 && brake>.2f && fabsf(input)>.78f)){free_turn=1;travel_heading=player_heading;turn_hold=0;}
            }
            for(int sub=0;sub<2;sub++){
                const float dt=1.0f/120;
                velocity+=(target-velocity)*fminf(1,(target<velocity?4:1.66f*acceleration[selected]/11)*dt);
                if(free_turn){
                    kd.turn+=(input-kd.turn)*(1-expf(-13*dt));
                    player_heading=angle_wrap(player_heading+kd.turn*2.65f*fminf(1,velocity/5)*dt);
                    travel_heading=angle_wrap(travel_heading+angle_wrap(player_heading-travel_heading)*(1-expf(-10*dt)));
                    player_x+=sinf(travel_heading)*velocity*dt;player_z+=cosf(travel_heading)*velocity*dt;
                    nearest_track(player_x,player_z,&progress,&sideways,&track_heading);
                    if(fabsf(sideways)>9.1f){
                        float excess=sideways-clamp(sideways,-9.1f,9.1f);
                        player_x-=excess*cosf(track_heading);player_z+=excess*sinf(track_heading);
                        sideways=clamp(sideways,-9.1f,9.1f);
                        if(impact==0){velocity*=.85f;impact=18;play(hit_fx,150);}
                    }
                    if(fabsf(angle_wrap(player_heading-track_heading))<.18f && fabsf(input)<.12f && velocity>3){
                        free_turn=0;kd.x=sideways/8;kd.side=0;kd.yaw=0;
                    }
                }else{
                    kc_drive(&kd,input,brake>.1f,velocity,pace,bend,grip[selected],dt);
                    progress+=velocity*dt/segment_length((int)progress);
                    if(progress>=TRACK)progress-=TRACK;
                    sideways=kd.x*8;
                    if(fabsf(sideways)>9.1f){sideways=copysignf(9.1f,sideways);kd.x=sideways/8;kd.side=0;if(impact==0){velocity*=.85f;impact=18;play(hit_fx,150);}}
                    sample(progress,&player_x,&player_z,&track_heading);
                    player_x+=sideways*cosf(track_heading);player_z-=sideways*sinf(track_heading);
                    player_heading=angle_wrap(track_heading+kd.yaw*.35f);travel_heading=track_heading;
                }
            }
            wrong_way=cosf(player_heading-track_heading)<-.35f;steer=kd.turn;
            if(old_progress<5 && progress>TRACK-5)circuit--;
            if(old_progress>TRACK-5 && progress<5)circuit++;
            if(!wrong_way && progress>TRACK*.4f && progress<TRACK*.6f)lap_gate=1;
            if(old_progress>TRACK-5 && progress<5 && lap_gate && circuit>lap &&
               cosf(player_heading-track_heading)>0){lap++;lap_gate=0;
                   last_ticks=race_ticks-split_start;split_start=race_ticks;
                   if(!best_ticks||last_ticks<best_ticks)best_ticks=last_ticks;
                   if(lap>=8)finished=1;}
            if(old_progress<5 && progress>TRACK-5)lap_gate=0;
            float len=segment_length((int)progress);
            fuel=fmaxf(0,fuel-gas*0.005f);
            if(progress<10 && sideways>6 && velocity<8) fuel=fminf(100,fuel+0.5f);
            for(int k=0;k<11;k++) {
                float ax,az,h0,bx,bz,h1;
                sample(rivals[k],&ax,&az,&h0);
                sample(fmodf(rivals[k]+3,TRACK),&bx,&bz,&h1);
                float desired=(56.0f-k*.82f)/(1+fabsf(angle_wrap(h1-h0))*.86f);
                if(race_ticks<105)desired=61-k*.9f;
                float lane_target=(k%3-1)*3.6f;
                for(int j=0;j<11;j++)if(j!=k){
                    float gap=rivals[j]-rivals[k];if(gap<0)gap+=TRACK;
                    if(gap<1.35f && fabsf(rival_lane[j]-rival_lane[k])<2.2f){
                        lane_target=rival_lane[k]>0?-3.6f:3.6f;desired*=.85f;
                    }
                }
                rival_lane[k]+=(lane_target-rival_lane[k])*.018f;
                rival_speed[k]+=(desired-rival_speed[k])*(race_ticks<100?.030f:.025f);
                rivals[k]+=rival_speed[k]/(60*segment_length((int)rivals[k]));
                if(rivals[k]>=TRACK){rivals[k]-=TRACK;rival_laps[k]++;}
                float delta=rivals[k]-progress;
                if(delta>TRACK/2)delta-=TRACK;
                if(delta<-TRACK/2)delta+=TRACK;
                float longitudinal=delta*len;
                float off=rival_lane[k];
                if(fabsf(longitudinal)<4.1f && fabsf(sideways-off)<1.9f){
                    if(impact==0){velocity*=wrong_way?.68f:.90f;impact=18;play(hit_fx,150);}
                    float away=sideways>=off?1:-1;
                    float newoff=clamp(sideways+away*fminf(.24f,1.95f-fabsf(sideways-off)),-9.1f,9.1f);
                    rival_lane[k]=clamp(off-away*.13f,-7,7);
                    player_x+=(newoff-sideways)*cosf(track_heading);
                    player_z-=(newoff-sideways)*sinf(track_heading);
                    sideways=newoff;
                }
            }
        } else if(pressed & CONT_START) reset();
        if(!started)orbit+=.006f;
        speed_zoom+=((velocity/top_speed[selected]+(turbo_left>0?.36f:0))-speed_zoom)*.075f;
        cam_heading=angle_wrap(cam_heading+angle_wrap(travel_heading-cam_heading)*(free_turn?.24f:.17f));
        }
        float x=player_x,z=player_z,dir=player_heading;
        float view=started?cam_heading:player_heading+.85f+.47f*sinf(orbit);
        sin_dir=sinf(view);cos_dir=cosf(view);
        float distance=!started?6.25f:camera==0?8.1f+speed_zoom*1.25f:camera==1?14:4.8f;
        camera_height=!started?1.53f:camera==0?3.05f+speed_zoom*.24f:camera==1?6:1.8f;
        cam_x=x-distance*sin_dir;cam_z=z-distance*cos_dir;
        pvr_wait_ready();pvr_scene_begin();pvr_list_begin(PVR_LIST_OP_POLY);
        pvr_prim(&header,sizeof(header));active_header=-1;
        panorama(view);
        for(int i=0;i<TRACK;i++) {
            float dx=tx[i]-cam_x,dz=tz[i]-cam_z;
            if(dx*dx+dz*dz>180.0f*180.0f)continue;
            if(dx*sin_dir+dz*cos_dir < -30)continue;
            if(dx*dx+dz*dz<135.0f*135.0f)scenery(i);
            strip(i,-10.1f,-9,0xff73777a);
            strip(i,9,10.1f,0xff73777a);
            strip(i,-8,8,(i&1)?0xff686d7d:0xff6b6f80);
            if(i%3==0)strip(i,-.085f,.085f,0xfff5eac8);
            strip(i,-8,-7.83f,0xfffff7dc);strip(i,7.83f,8,0xfffff7dc);
            wall(i,-10.1f);wall(i,10.1f);
            strip(i,-9,-8,(i&1)?0xffeeeeee:0xffff5035);
            strip(i,8,9,(i&1)?0xffeeeeee:0xffff5035);
        }
        for(int k=0;k<11;k++) {
            float ax,az,aa;
            sample(rivals[k],&ax,&az,&aa);
            float off=rival_lane[k];
            float dx=ax-cam_x,dz=az-cam_z;
            if(started && dx*dx+dz*dz<140*140 && dx*sin_dir+dz*cos_dir>0)
                car(ax+off*cosf(aa),az-off*sinf(aa),aa,k%6);
        }
        hero=1;car(x,z,dir,selected);hero=0;
        if(impact>0){rect(0,0,640,5,0xffb84b3c);for(int j=0;j<5;j++){rect(8+j*5,180+j*13,12,2,0xff665044);rect(620-j*5,180+j*13,12,2,0xff665044);}}
        if(turbo_left>0){for(int j=0;j<6;j++){rect(8,100+j*43,18+j*3,2,0xffa69b83);rect(614-j*3,100+j*43,18+j*3,2,0xffa69b83);}}
        material=PAPER;
        char buf[64];uint32_t ink=0xff514a43;
        int rank=1;
        for(int k=0;k<11;k++)if(rival_laps[k]*TRACK+rivals[k]>circuit*TRACK+progress)rank++;
        if(started)cockpit(rank);else showroom();
        if(started && !finished && wrong_way){paper_rect(190,100,260,35,.90f,0xfff4e9ce);lettering(206,110,3,"CONTRAMAO",0xffa83229);}
        if(finished){paper_rect(100,150,440,155,.90f,0xfff4e9ce);snprintf(buf,sizeof buf,"POSICAO %02d/12",rank);lettering(158,170,4,buf,ink);
            snprintf(buf,sizeof(buf),"TEMPO %02d:%02d",race_ticks/3600,(race_ticks/60)%60);lettering(160,230,3,buf,ink);lettering(155,275,2,"START PARA VOLTAR",ink);}
        pvr_list_finish();pvr_scene_finish();
    }
    return 0;
}

