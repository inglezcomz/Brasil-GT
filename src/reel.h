/* Shared shot list. The second grandstand uses the first shot in reverse U. */
enum { REEL_FPS=24, RW=384, RH=216, CODE_BYTES=2048, FRAME_BYTES=CODE_BYTES+RW*RH/4,
       BADGE_N=70, PALIO_IN=96, CORSA_IN=162, WAVE_IN=228, MIRROR_IN=276,
       HEART_IN=324, TUNNEL_IN=408, LOGO_IN=486, TITLE_IN=528,
       REEL_N=BADGE_N+MIRROR_IN-PALIO_IN+LOGO_IN-TUNNEL_IN };
static int shot_frame(int f) {
    if(f<0 || f>=LOGO_IN) return -1;
    if(f<BADGE_N) return f;
    if(f<PALIO_IN) return -1;
    if(f<MIRROR_IN) return BADGE_N+f-PALIO_IN;
    if(f<HEART_IN) return BADGE_N+f-PALIO_IN-(MIRROR_IN-WAVE_IN);
    if(f<TUNNEL_IN) return -1;
    return BADGE_N+MIRROR_IN-PALIO_IN+f-TUNNEL_IN;
}
