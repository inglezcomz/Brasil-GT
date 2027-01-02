#include "south.h"
enum { CUPS=4, STAGES=4, ROUTES=CUPS*STAGES, CURITIBA=ROUTES, LAYOUTS=ROUTES+1 };
static const char *const cups[CUPS]={"SUL","SUDESTE","CENTRO-OESTE","NORDESTE"};
static const char *const tracks[LAYOUTS]={
    "PORTO ALEGRE","PENHA","LONDRINA","FLORIANÓPOLIS",
    "JACAREPAGUÁ","LIMA DUARTE","MOGI GUAÇU","INTERLAGOS",
    "CAMPO GRANDE","CUIABÁ","GOIÂNIA","BRASÍLIA",
    "RECIFE","MACEIÓ","SALVADOR","FORTALEZA","CURITIBA"
};
static const char *const states[]={"RIO GRANDE DO SUL","SANTA CATARINA","PARANÁ","SANTA CATARINA",
    "RIO DE JANEIRO","MINAS GERAIS","SÃO PAULO","SÃO PAULO",
    "MATO GROSSO DO SUL","MATO GROSSO","GOIÁS","DISTRITO FEDERAL",
    "PERNAMBUCO","ALAGOAS","BAHIA","CEARÁ","PARANÁ"};
static const char *subtitle(int r){return states[r];}
static int route;
static int environment_zone(void){static const uint8_t zone[]={0,1,2,1,1,0,2,3,0,2,0,3,1,1,1,1,0};
    return zone[route];}
static float headings[TRACK],heading_step[TRACK];
static int gold_ticks;
static float course_m, map_x, map_z, map_scale;
/* Kart courses have tighter hairpins and closer parallel straights. Scale
   the barriers, surface and playable lateral range together. */
static float road_scale;
static unsigned char clear_side[TRACK][2];
static void verges(void){
    road_scale=route==1?.70f:route==3?.635f:route==12?.86f:1.f;
    for(int i=0;i<TRACK;i++)for(int j=0;j<2;j++){
        float lateral=j?16:-16;
        float x=tx[i]+lateral*nx[i],z=tz[i]+lateral*nz[i];
        int clear=1;
        for(int q=0;q<TRACK;q++){
            int d=abs(i-q);
            if(d<3||d>TRACK-3)continue;
            int r=(q+1)%TRACK;
            float ax=x-tx[q],az=z-tz[q],vx=tx[r]-tx[q],vz=tz[r]-tz[q];
            float t=clamp((ax*vx+az*vz)/(vx*vx+vz*vz),0,1);
            ax-=vx*t;az-=vz*t;
            if(ax*ax+az*az<17*17){clear=0;break;}
        }
        clear_side[i][j]=clear;
    }
}
static void build_surface(void);
static void init_track(void){
    build_mapped(route);
    course_m=0;
    float x0=tx[0],x1=x0,z0=tz[0],z1=z0;
    for(int i=0;i<TRACK;i++){
        int a=(i+1)%TRACK,b=(i+TRACK-1)%TRACK;
        float x=tx[a]-tx[b],z=tz[a]-tz[b],len=hypotf(x,z);
        nx[i]=z/len;nz[i]=-x/len;
        span_m[i]=measure_segment(i);
        headings[i]=atan2f(-nz[i],nx[i]);
        x0=fminf(tx[i],x0);x1=fmaxf(tx[i],x1);z0=fminf(tz[i],z0);z1=fmaxf(tz[i],z1);
    }
    for(int i=0;i<TRACK;i++){
        float a=headings[(i+1)%TRACK]-headings[i];
        heading_step[i]=a>PI?a-2*PI:a< -PI?a+2*PI:a;
    }
    course_m=mapped_metres[route];
    verges();
    build_surface();
    map_x=.5f*(x0+x1);map_z=.5f*(z0+z1);map_scale=fminf(130/(x1-x0),72/(z1-z0));
}
/* Race length is expressed in whole metres, exactly as on the card.
   Two complete laps take precedence when the circuit exceeds 5.25 km. */
enum { MAX_RACE_M=10500, MIN_LAPS=2 };
static int laps_for(int metres){
    if(metres<1)return 0;
    int preferred=metres>=2000?4:metres>=1100?5:6;
    int limit=MAX_RACE_M/metres;
    if(limit<MIN_LAPS)return MIN_LAPS;
    return preferred<limit?preferred:limit;
}
static int track_laps(void){return laps_for((int)ceilf(course_m));}
