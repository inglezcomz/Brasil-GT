#include <kos.h>
#include <dc/pvr.h>
#include <dc/maple.h>
#include <dc/maple/controller.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

KOS_INIT_FLAGS(INIT_DEFAULT);

#define TRACK 128
#define PI 3.14159265358979323846f
static float tx[TRACK], tz[TRACK], nx[TRACK], nz[TRACK];
static pvr_poly_hdr_t header;
static uint32_t palette[6] = {
    0xffb82830, 0xff286eb7, 0xffe9b522,
    0xffa7b5c0, 0xffe8e8df, 0xff34814a
};
static const float top_speed[6] = {60, 46, 55, 49, 57, 52};
static const float acceleration[6] = {11, 8, 10, 12, 11, 9};
static float progress=0, sideways=0, velocity=0, fuel=100, turbo_left=0;
static float cam_x, cam_z, sin_dir, cos_dir;
static int selected=0, started=0, finished=0, lap=0, nitro=3;
static float rivals[11], lateral_speed=0, steer=0, camera_height=4;
static int camera=0, impact=0;
static const float grip[6]={0.85f,0.65f,0.95f,1.0f,0.92f,0.88f};
static float clamp(float v,float lo,float hi){return fmaxf(lo,fminf(hi,v));}
static float segment_length(int i){return hypotf(tx[(i+1)%TRACK]-tx[i],tz[(i+1)%TRACK]-tz[i]);}
static void reset_rivals(void){for(int k=0;k<11;k++)rivals[k]=TRACK-4-k*1.5f;}

static void v(float x,float y,float z,uint32_t c,int end) {
    pvr_vertex_t pt; memset(&pt,0,sizeof(pt));
    pt.flags=end ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
    pt.x=x;pt.y=y;pt.z=z;pt.argb=c;
    pvr_prim(&pt,sizeof(pt));
}
static void rect(float x,float y,float w,float h,uint32_t col) {
    v(x,y,0.95f,col,0);v(x+w,y,0.95f,col,0);
    v(x,y+h,0.95f,col,0);v(x+w,y+h,0.95f,col,1);
}
static void init_track(void) {
    for(int i=0;i<TRACK;i++) {
        float t=(2*PI*i)/TRACK;
        tx[i]=150*cosf(t)+18*cosf(2*t);
        tz[i]=90*sinf(t)+12*sinf(3*t);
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
    *heading=atan2f(tx[j]-tx[i],tz[j]-tz[i]);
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
static void quad(float *a,float *b,float *c,float *d,uint32_t col) {
    float q[4][3];
    if(!project(a[0],a[1],a[2],q[0]) ||
       !project(b[0],b[1],b[2],q[1]) ||
       !project(c[0],c[1],c[2],q[2]) ||
       !project(d[0],d[1],d[2],q[3])) return;
    v(q[0][0],q[0][1],q[0][2],col,0);
    v(q[1][0],q[1][1],q[1][2],col,0);
    v(q[2][0],q[2][1],q[2][2],col,0);
    v(q[3][0],q[3][1],q[3][2],col,1);
}
static void strip(int i,float l,float r,uint32_t col) {
    int j=(i+1)%TRACK;
    float a[3]={tx[i]+nx[i]*l,0,tz[i]+nz[i]*l};
    float b[3]={tx[i]+nx[i]*r,0,tz[i]+nz[i]*r};
    float c[3]={tx[j]+nx[j]*l,0,tz[j]+nz[j]*l};
    float d[3]={tx[j]+nx[j]*r,0,tz[j]+nz[j]*r};
    quad(a,b,c,d,col);
}
static void wall(int i,float off) {
    int j=(i+1)%TRACK;
    float a[3]={tx[i]+nx[i]*off,0,tz[i]+nz[i]*off};
    float b[3]={tx[j]+nx[j]*off,0,tz[j]+nz[j]*off};
    float c[3]={a[0],0.85f,a[2]},d[3]={b[0],0.85f,b[2]};
    quad(a,b,c,d,(i&1)?0xffa9adb1:0xffd0d3d6);
}
static void car(float x,float z,float angle,int model) {
    float sn=sinf(angle),cs=cosf(angle);
    float width=model==1?0.86f:0.94f;
    float roof=model==1?1.5f:1.32f;
    float p[8][3];
    for(int i=0;i<8;i++) {
        float a=(i&1)?width:-width,b=(i&2)?2.0f:-2.0f;
        p[i][0]=x+a*cs+b*sn;
        p[i][2]=z-a*sn+b*cs;
        p[i][1]=(i&4)?0.85f:0.18f;
    }
    quad(p[0],p[1],p[4],p[5],palette[model]);
    quad(p[2],p[3],p[6],p[7],palette[model]);
    quad(p[0],p[2],p[4],p[6],palette[model]);
    quad(p[1],p[3],p[5],p[7],palette[model]);
    quad(p[4],p[5],p[6],p[7],palette[model]);
    float r[4][3];
    for(int i=0;i<4;i++) {
        float a=(i&1)?width*0.75f:-width*0.75f;
        float b=(i&2)?0.8f:-0.9f;
        r[i][0]=x+a*cs+b*sn;
        r[i][2]=z-a*sn+b*cs;
        r[i][1]=roof;
    }
    quad(p[4],p[5],r[0],r[1],0xff283b49);
    quad(p[6],p[7],r[2],r[3],0xff283b49);
    quad(p[4],p[6],r[0],r[2],0xff283b49);
    quad(p[5],p[7],r[1],r[3],0xff283b49);
    quad(r[0],r[1],r[2],r[3],palette[model]);
}
static void reset(void) {
    progress=0; sideways=0;velocity=0;fuel=100;nitro=3;
    lap=0;started=0;finished=0;turbo_left=0; lateral_speed=0; steer=0; impact=0; reset_rivals();
}
int main(int argc,char **argv) {
    (void)argc;(void)argv;
    pvr_init_defaults();
    pvr_poly_cxt_t ctx;
    pvr_poly_cxt_col(&ctx,PVR_LIST_OP_POLY);
    ctx.gen.culling=PVR_CULLING_NONE;
    pvr_poly_compile(&header,&ctx);
    init_track();
    reset_rivals();
    uint32_t previous=0;
    while(1) {
        maple_device_t *dev=maple_enum_type(0,MAPLE_FUNC_CONTROLLER);
        cont_state_t *state=dev?(cont_state_t*)maple_dev_status(dev):NULL;
        uint32_t buttons=state?state->buttons:0;
        uint32_t pressed=buttons & ~previous;
        previous=buttons;
        if(pressed & CONT_Y) camera=(camera+1)%3;
        if(impact>0) impact--;
        if(!started) {
            if(pressed & CONT_DPAD_LEFT) selected=(selected+5)%6;
            if(pressed & CONT_DPAD_RIGHT) selected=(selected+1)%6;
            if(pressed & CONT_START) started=1;
        } else if(!finished) {
            float gas=state?state->rtrig/255.0f:0;
            float brake=state?state->ltrig/255.0f:0;
            if(buttons & CONT_DPAD_UP) gas=1;
            if(buttons & CONT_DPAD_DOWN) brake=1;
            if((pressed & CONT_A) && nitro) {nitro--;turbo_left=2.0f;}
            turbo_left=fmaxf(0,turbo_left-1.0f/60);
            velocity+=((fuel>0?gas*acceleration[selected]:0)-brake*22-2+
                         (turbo_left>0?18:0))/60;
            velocity=fmaxf(0,fminf(top_speed[selected]+(turbo_left>0?15:0),velocity));
            float input=state?state->joyx/128.0f:0;
            if(fabsf(input)<0.12f)input=0;
            if(buttons & CONT_DPAD_LEFT)input=-1;
            if(buttons & CONT_DPAD_RIGHT)input=1;
            steer+=(input-steer)*0.18f;
            float target=steer*velocity*0.16f;
            lateral_speed+=(target-lateral_speed)*0.12f*grip[selected];
            sideways+=lateral_speed/60;
            if(fabsf(sideways)>7.0f) velocity*=0.987f;
            if(fabsf(sideways)>9.1f){
                sideways=clamp(sideways,-9.1f,9.1f);
                if(impact==0){velocity*=0.68f;impact=18;}
                lateral_speed=-lateral_speed*0.45f;
            }
            int i=(int)progress;
            float len=hypotf(tx[(i+1)%TRACK]-tx[i],tz[(i+1)%TRACK]-tz[i]);
            progress+=velocity/(60*len);
            if(progress>=TRACK) {progress-=TRACK;lap++;if(lap>=8) finished=1;}
            fuel=fmaxf(0,fuel-gas*0.012f);
            if(progress<10 && sideways>6 && velocity<8) fuel=fminf(100,fuel+0.5f);
            for(int k=0;k<11;k++) {
                rivals[k]+=(36.0f+k*1.5f)/(60*segment_length((int)rivals[k]));
                if(rivals[k]>=TRACK)rivals[k]-=TRACK;
                float delta=rivals[k]-progress;
                if(delta>TRACK/2)delta-=TRACK;
                if(delta<-TRACK/2)delta+=TRACK;
                float longitudinal=delta*len;
                float off=(k%3-1)*4;
                if(fabsf(longitudinal)<4.1f && fabsf(sideways-off)<1.9f){
                    if(impact==0){velocity*=0.72f;impact=18;}
                    sideways=clamp(off+(sideways>=off?1.95f:-1.95f),-9.1f,9.1f);
                    lateral_speed=(sideways>=off?1:-1)*2.0f;
                }
            }
        } else if(pressed & CONT_START) reset();
        float x,z,dir;
        sample(progress,&x,&z,&dir);
        sin_dir=sinf(dir);cos_dir=cosf(dir);
        x+=sideways*cos_dir;z-=sideways*sin_dir;
        float distance=camera==0?10:camera==1?15:3.5f;
        camera_height=camera==0?4:camera==1?7:2.2f;
        cam_x=x-distance*sin_dir;cam_z=z-distance*cos_dir;
        pvr_wait_ready();pvr_scene_begin();pvr_list_begin(PVR_LIST_OP_POLY);
        pvr_prim(&header,sizeof(header));
        v(0,0,0.00001f,0xff70b9e9,0);v(640,0,0.00001f,0xff70b9e9,0);
        v(0,235,0.00001f,0xff70b9e9,0);v(640,235,0.00001f,0xff70b9e9,1);
        v(0,235,0.00001f,0xff487b37,0);v(640,235,0.00001f,0xff487b37,0);
        v(0,480,0.00001f,0xff487b37,0);v(640,480,0.00001f,0xff487b37,1);
        for(int i=0;i<TRACK;i++) {
            strip(i,-10.1f,-9,0xff73777a);
            strip(i,9,10.1f,0xff73777a);
            strip(i,-8,8,(i&1)?0xff45484c:0xff494c50);
            if(i%4<2)strip(i,-0.08f,0.08f,0xffd0d0c8);
            wall(i,-10.1f);wall(i,10.1f);
            strip(i,-9,-8,(i&1)?0xffeeeeee:0xffbb3333);
            strip(i,8,9,(i&1)?0xffeeeeee:0xffbb3333);
        }
        for(int k=0;k<11;k++) {
            float ax,az,aa;
            sample(rivals[k],&ax,&az,&aa);
            float off=(k%3-1)*4;
            car(ax+off*cosf(aa),az-off*sinf(aa),aa,k%6);
        }
        car(x,z,dir+steer*0.12f,selected);
        if(impact>0)rect(0,0,640,5,0xffe64432);
        rect(20,20,204,12,0xff222222);
        rect(22,22,fuel*2,8,0xff33cc55);
        rect(20,40,velocity*3,8,0xffeeeeee);
        for(int i=0;i<nitro;i++)rect(20+i*22,56,18,8,0xff33aaff);
        for(int i=0;i<8;i++)rect(440+i*22,20,18,10,i<lap?0xff33cc55:0xff444444);
        if(!started)for(int i=0;i<6;i++)rect(150+i*58,420,50,i==selected?30:18,palette[i]);
        if(finished)rect(220,180,200,20,0xffffcc00);
        pvr_list_finish();pvr_scene_finish();
    }
    return 0;
}
