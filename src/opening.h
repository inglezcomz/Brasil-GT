/* Cold start, cinematic and live title camera. The race clock is stopped
   until the garage is reached, even on discs with slow optical seeks. */
#include "reel.h"
enum { FILM, ATTRACT, GAME };
static int screen=FILM, last_shot=-1, title_sector=-1;
static uint64_t screen_start;
static float demo_p;
static uint8_t *reel;
static uint16_t frame_rgb[512*RH] __attribute__((aligned(32)));
static pvr_ptr_t cinema_tex[2], logo_tex;
static pvr_poly_hdr_t cinema_header[2], logo_header;
static int page, shown=-1;
static const int cue_start[]={0,PALIO_IN,CORSA_IN,WAVE_IN,HEART_IN,TUNNEL_IN,LOGO_IN};
static const char *const cue_path[]={"/cd/rev.wav","/cd/road.wav","/cd/sand.wav",
    "/cd/stands.wav","/cd/heart.wav","/cd/tunnel.wav","/cd/mark.wav"};
enum { CUES=sizeof(cue_start)/sizeof(cue_start[0]) };
static sfxhnd_t cues[CUES];

static float dissolve(float t){
    t=clamp(t,0,1);
    return t*t*(3-2*t);
}
static int cue_at(int f){
    int j=CUES-1;
    while(j>0&&f<cue_start[j])j--;
    return j;
}
static void still_loading(float ratio){
    pvr_wait_ready();pvr_scene_begin();pvr_list_begin(PVR_LIST_OP_POLY);
    pvr_prim(&header,sizeof(header));active_header=-1;
    rect(0,0,640,480,0xff000000);
    band(249,402,145,3,-1,.97f,0xff242532,0xff242532);
    band(249,402,145*ratio,3,-1,.98f,GOLD,GOLD);
    pvr_list_finish();pvr_scene_finish();
}
static void boot_movie(void){
    pvr_poly_cxt_t ctx;
    FILE *fp=fopen("/cd/title.dat","rb");
    if(fp){
        if(fread(frame_rgb,1,512*128*2,fp)==512*128*2){
            logo_tex=pvr_mem_malloc(512*128*2);
            if(logo_tex){
                pvr_txr_load(frame_rgb,logo_tex,512*128*2);
                pvr_poly_cxt_txr(&ctx,PVR_LIST_TR_POLY,PVR_TXRFMT_ARGB4444|PVR_TXRFMT_NONTWIDDLED,
                                 512,128,logo_tex,PVR_FILTER_BILINEAR);
                ctx.gen.culling=PVR_CULLING_NONE;
                pvr_poly_compile(&logo_header,&ctx);
            }
        }
        fclose(fp);
    }
    /* Allocate two pages. Never upload on top of the frame still drawing. */
    for(int j=0;j<2;j++){
        cinema_tex[j]=pvr_mem_malloc(512*256*2);
        if(!cinema_tex[j])return;
        pvr_poly_cxt_txr(&ctx,PVR_LIST_OP_POLY,PVR_TXRFMT_RGB565|PVR_TXRFMT_NONTWIDDLED,
                         512,256,cinema_tex[j],PVR_FILTER_BILINEAR);
        ctx.gen.culling=PVR_CULLING_NONE;ctx.txr.env=PVR_TXRENV_MODULATE;
        pvr_poly_compile(&cinema_header[j],&ctx);
    }
    fp=fopen("/cd/intro.dat","rb");
    if(!fp)return;
    const size_t total=REEL_N*FRAME_BYTES;
    reel=malloc(total);
    if(reel){
        for(size_t pos=0;pos<total;){
            size_t n=total-pos;
            if(n>262144)n=262144;
            if(fread(reel+pos,1,n,fp)!=n){free(reel);reel=NULL;break;}
            pos+=n;
            if(pos%1048576==0)still_loading((float)pos/total);
        }
    }
    fclose(fp);
    if(reel)for(int i=0;i<CUES;i++)cues[i]=snd_sfx_load(cue_path[i]);
}
static void unpack_movie(const uint8_t *src){
    const uint32_t *book=(const uint32_t *)src;
    const uint8_t *p=src+CODE_BYTES;
    for(int y=0;y<RH;y+=2){
        uint32_t *dst=(uint32_t *)(frame_rgb+y*512);
        for(int x=0;x<RW/2;x++){
            int i=2*(*p++);
            dst[x]=book[i];dst[x+256]=book[i+1];
        }
    }
}
static void draw_movie(int f){
    int id=shot_frame(f);
    band(0,0,640,480,0,.001f,0xff000000,0xff000000);
    if(id<0||!reel)return;
    if(id!=shown){
        unpack_movie(reel+id*FRAME_BYTES);
        page^=1;
        pvr_txr_load(frame_rgb,cinema_tex[page],sizeof(frame_rgb));
        shown=id;
    }
    int mirrored=f>=MIRROR_IN && f<HEART_IN;
    float iris=mirrored?1-dissolve((f-311)/13.f):1;
    float zoom=mirrored?1+.62f*dissolve((f-301)/23.f):1;
    float u=(mirrored?-1:1)*(RW-1)/(1024.f*zoom),v1=iris*(RH-1)/(512.f*zoom);
    float uc=RW/1024.f,vc=RH/512.f;
    uint32_t color=0xff000000u+0x010101u*(int)(255*iris);
    pvr_prim(&cinema_header[page],sizeof(header));active_header=-2;
    tv(0,240-180*iris,.5f,uc-u,vc-v1,color,0);
    tv(640,240-180*iris,.5f,uc+u,vc-v1,color,0);
    tv(0,240+180*iris,.5f,uc-u,vc+v1,color,0);
    tv(640,240+180*iris,.5f,uc+u,vc+v1,color,1);
}
static void enter_title(uint64_t now){
    screen=ATTRACT;screen_start=now;title_sector=-1;lift=0;
    snd_sfx_stop_all();
    pvr_wait_ready();
    for(int i=0;i<2;i++)if(cinema_tex[i]){
        pvr_mem_free(cinema_tex[i]);cinema_tex[i]=NULL;
    }
    if(reel){
        free(reel);reel=NULL;
        crowd_fx=cues[3];cues[3]=0;
        for(int j=0;j<CUES;j++)if(cues[j]){snd_sfx_unload(cues[j]);cues[j]=0;}
    }
    load_landscape();
}
static void title_input(uint64_t now,uint32_t pressed){
    if(pressed&CONT_X){muted=!muted;if(muted)snd_sfx_stop_all();}
    if(screen==FILM){
        if(!reel || (pressed&CONT_START) || now-screen_start>=TITLE_IN*1000000ULL/REEL_FPS)
            enter_title(now);
    }else if(screen==ATTRACT && (pressed&CONT_START)){
        screen=GAME;enter_front();
        reset_grid();
    }
}
static float drive_demo(float time,float step){
    /* Four families, then the next circuit from each family. Distance, not
       vertex number, determines speed on the non-uniform first route. */
    int segment=(int)(time/5.5f)%ROUTES;
    if(segment!=title_sector){
        title_sector=segment;
        route=4*(segment%4)+segment/4;init_track();
        const int entry[]={110,33,7,72};
        demo_p=(entry[route/4]+13*(route%4))%TRACK;
    }else{
        float metres=step*39.f;
        while(metres>0){
            int i=(int)demo_p;
            float len=segment_length(i),remain=(1-(demo_p-i))*len;
            if(metres<remain){demo_p+=metres/len;break;}
            demo_p=(i+1)%TRACK;metres-=remain;
        }
        if(demo_p>=TRACK)demo_p-=TRACK;
    }
    float a,b,x,z;
    sample(demo_p,&cam_x,&cam_z,&a);
    sample(fmodf(demo_p+1.1f,TRACK),&x,&z,&b);
    float lead=atan2f(x-cam_x,z-cam_z);
    float off=1.64f+.65f*sinf(.97f*time)+.63f*sinf(2.5f*angle_wrap(b-a));
    cam_x+=cosf(a)*off;cam_z-=sinf(a)*off;
    camera_height=1.37f+.018f*sinf(time*8);
    float view=a+angle_wrap(lead-a)*.92f;
    sin_dir=sinf(view);cos_dir=cosf(view);
    return view;
}
static void front_list(int f){
    if(screen==ATTRACT){
        band(185,378,282,47,-12,.91f,0xff07182c,0xff0e2034);
        band(177,378,5,47,-12,.92f,GOLD,FIRE);
        band(470,378,5,47,-12,.92f,GOLD,FIRE);
        band(179,424,276,2,-1,.92f,GOLD,FIRE);
        lettering(214,391,3,"APERTE START",0xfffff6d8);
    }
    if(!logo_tex && (f>=LOGO_IN||screen==ATTRACT)){
        band(128,75,404,85,-24,.87f,NIGHT,NIGHT);
        lettering(159,98,6,"BRASIL GT",GOLD);
    }
    pvr_list_finish();
    if(!logo_tex || (screen==FILM&&f<LOGO_IN)){
        if(screen==ATTRACT&&plant_count){pvr_list_begin(PVR_LIST_TR_POLY);draw_plants();pvr_list_finish();}
        return;
    }
    float u=screen==FILM?(f-LOGO_IN)/24.f:2;
    float move=dissolve((u-1.12f)/.63f);
    float w=555+285*(1-dissolve(u/.21f))-65*move;
    float h=w*.25f,top=240-125*move-h*.5f;
    float l=320-w*.5f,r=320+w*.5f;
    uint32_t col=0xffffffu+((uint32_t)(255*dissolve(u/.14f))<<24);
    pvr_list_begin(PVR_LIST_TR_POLY);
    if(screen==ATTRACT)draw_plants();
    pvr_prim(&logo_header,sizeof(header));
    tv(l,top,1.1f,.001f,.004f,col,0);tv(r,top,1.1f,.999f,.004f,col,0);
    tv(l,top+h,1.1f,.001f,.996f,col,0);tv(r,top+h,1.1f,.999f,.996f,col,1);
    pvr_list_finish();
}
static void opening(uint64_t now,float step){
    uint64_t elapsed=now-screen_start;
    int f=screen==FILM?(int)(elapsed*REEL_FPS/1000000ULL):TITLE_IN;
    if(screen==FILM && cue_at(f)!=last_shot){
        last_shot=cue_at(f);play(cues[last_shot],250);
    }
    pvr_wait_ready();
    float eye=0;
    if(screen==ATTRACT){eye=drive_demo(elapsed*.000001f,step);select_panorama();}
    pvr_scene_begin();pvr_list_begin(PVR_LIST_OP_POLY);
    pvr_prim(&header,sizeof(header));active_header=-1;
    if(screen==FILM)draw_movie(f);
    else draw_course(eye);
    front_list(f);
    pvr_scene_finish();
}
