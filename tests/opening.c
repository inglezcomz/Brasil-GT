/* No-op host graphics. Validate the reel layout, time line and game state. */
#include <assert.h>
#define BRASIL_GT_HOST 1
#define main dreamcast_main
#include "../src/main.c"
#undef main
int main(void){
    int count=0;
    for(int f=0;f<TITLE_IN;f++){
        int id=shot_frame(f);
        if(f>=MIRROR_IN && f<HEART_IN)assert(id==shot_frame(f-MIRROR_IN+WAVE_IN));
        else if((f>=HEART_IN && f<TUNNEL_IN) || (f>=BADGE_N && f<PALIO_IN) || f>=LOGO_IN)
            assert(id==-1);
        else assert(id==count++);
        if(f>=HEART_IN && f<TUNNEL_IN)assert(cue_at(f)==4);
    }
    assert(count==REEL_N);
    reset_grid();
    reel=calloc(1,FRAME_BYTES);
    assert(reel);
    for(int j=0;j<4;j++)((uint16_t *)reel)[j]=j+6;
    unpack_movie(reel);
    assert(frame_rgb[0]==6&&frame_rgb[1]==7&&frame_rgb[512]==8&&frame_rgb[513]==9);
    assert(frame_rgb[512*(RH-1)+RW-1]==9);
    screen_start=0;
    title_input(21999999,0);assert(screen==FILM);
    title_input(22000000,0);assert(screen==ATTRACT&&!reel);
    int mask=0;
    for(int i=0;i<90*60;i++){
        float a=drive_demo(i/60.f,1.f/60);
        mask|=1<<route;
        assert(isfinite(a)&&demo_p>=0&&demo_p<TRACK);
        float x,z,h;sample(demo_p,&x,&z,&h);
        assert(hypotf(cam_x-x,cam_z-z)<4);
    }
    assert(mask==65535&&!started&&!race_ticks&&!profile.starters);
    title_input(112000000,CONT_START);
    assert(screen==GAME&&menu==LICENCE&&!started&&route==0&&selected==0);
    screen=FILM;reel=malloc(1);screen_start=0;
    profile.driver=(Driver){"PILOTO",25,0,4};
    title_input(1,CONT_START);assert(screen==ATTRACT&&!reel);
    drive_demo(6,0);assert(route==4);
    title_input(2,CONT_START);assert(screen==GAME&&route==0&&menu==MAIN_MENU&&!started);
    for(int i=0;i<4;i++)simulate(NULL,CONT_START,CONT_START);
    assert(started && race_mode==CUP && cup==0);
    puts("OK: reel, blackouts, all 16 routes, skip, first-run and returning driver");
}
