#include "south.h"
enum { CUPS=4, STAGES=4, ROUTES=CUPS*STAGES };
static const char *const cups[CUPS]={"SUL","NORDESTE","CENTRO-OESTE","SUDESTE"};
static const char *const tracks[ROUTES]={
    "PORTO ALEGRE","PENHA","LONDRINA","FLORIANÓPOLIS",
    "PRAIA BRAVA","ILHA DO MEL","COSTA AZUL","FAROL DA BARRA",
    "TERRA ROXA","RUA DO CAFE","VALE DO IPE","ROTA DO SOL",
    "LINHA VERDE","VIA EXPRESSA","MARGINAL","ANEL PAULISTA"
};
static const char *const states[]={"RIO GRANDE DO SUL","SANTA CATARINA","PARANÁ","SANTA CATARINA"};
static const char *subtitle(int r){return r<4?states[r]:cups[r/4];}
static int route;
static int environment_zone(void){return route==1||route==3?1:route==2?2:route/4;}
static const int16_t knots[ROUTES-4][12][2]={
    {{265,0},{265,103},{121,118},{-9,118},{-169,118},{-270,87},{-270,-34},{-233,-124},{-97,-127},{45,-103},{209,-136},{265,-92}},
    {{187,0},{187,102},{89,217},{-71,216},{-73,70},{-209,43},{-206,-70},{-115,-190},{8,-201},{66,-99},{164,-159},{187,-90}},
    {{199,0},{184,113},{74,121},{-34,205},{-184,160},{-106,29},{-218,-67},{-169,-181},{-74,-133},{72,-197},{149,-155},{210,-90}},
    {{225,0},{217,154},{116,200},{13,178},{-116,67},{-195,130},{-264,7},{-154,-81},{-173,-176},{59,-185},{-1,-43},{210,-86}},
    {{197,0},{197,164},{103,164},{-26,129},{-150,175},{-227,91},{-184,10},{-222,-113},{-94,-157},{5,-32},{117,-188},{197,-115}},
    {{249,0},{206,104},{-41,195},{-215,155},{-125,79},{-224,0},{-146,-75},{-208,-179},{-49,-187},{70,-93},{202,-182},{251,-90}},
    {{189,0},{189,180},{43,193},{-21,109},{-201,179},{-207,56},{-37,40},{-165,-115},{-65,-185},{27,-126},{185,-185},{189,-84}},
    {{281,0},{266,117},{142,136},{47,83},{-74,203},{-250,145},{-224,-8},{-275,-91},{-136,-202},{61,-173},{114,-57},{256,-128}},
    {{135,0},{136,215},{39,231},{-45,206},{-34,102},{-176,89},{-197,-73},{-113,-208},{-4,-218},{7,-112},{133,-112},{135,-51}},
    {{302,0},{282,106},{93,94},{42,180},{-127,166},{-305,97},{-292,-55},{-145,-157},{-57,-51},{93,-113},{279,-160},{298,-61}},
    {{223,0},{204,154},{110,188},{68,42},{-124,139},{-207,82},{-235,-71},{-189,-198},{-41,-154},{0,-53},{160,-229},{243,-105}},
    {{260,0},{260,130},{46,217},{-55,62},{-181,199},{-279,102},{-233,7},{-305,-111},{-124,-218},{-2,-49},{155,-208},{269,-175}}
};
static int gold_ticks;
static float course_m, map_x, map_z, map_scale;
/* Kart courses have tighter hairpins and closer parallel straights. Scale
   the barriers, surface and playable lateral range together. */
static float road_scale;
static unsigned char clear_side[TRACK][2];
static void verges(void){
    road_scale=route==1?.70f:route==3?.635f:1.f;
    if(route>=4)return;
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
static void init_track(void){
    if(route<4){
        build_south(route);
    }else{
        enum { N=192 };
        static float line[N+1][2],dist[N+1];
        const int16_t (*p)[2]=knots[route-4];
        for(int j=0;j<=N;j++){
            int i=j/16;
            float t=(j%16)/16.f,u=1-t;
            for(int k=0;k<2;k++)line[j][k]=(u*u*u*p[(i+11)%12][k]+
                (4-6*t*t+3*t*t*t)*p[i%12][k]+(4-6*u*u+3*u*u*u)*p[(i+1)%12][k]+
                t*t*t*p[(i+2)%12][k])/6;
            if(j)dist[j]=dist[j-1]+hypotf(line[j][0]-line[j-1][0],line[j][1]-line[j-1][1]);
        }
        for(int i=0,j=1;i<TRACK;i++){
            float d=dist[N]*i/TRACK;
            while(j<N && dist[j]<d)j++;
            float t=(d-dist[j-1])/(dist[j]-dist[j-1]);
            tx[i]=line[j-1][0]*(1-t)+line[j][0]*t;
            tz[i]=line[j-1][1]*(1-t)+line[j][1]*t;
        }
    }
    course_m=0;
    float x0=tx[0],x1=x0,z0=tz[0],z1=z0;
    for(int i=0;i<TRACK;i++){
        int a=(i+1)%TRACK,b=(i+TRACK-1)%TRACK;
        float x=tx[a]-tx[b],z=tz[a]-tz[b],len=hypotf(x,z);
        nx[i]=z/len;nz[i]=-x/len;
        course_m+=segment_length(i);
        x0=fminf(tx[i],x0);x1=fmaxf(tx[i],x1);z0=fminf(tz[i],z0);z1=fmaxf(tz[i],z1);
    }
    verges();
    map_x=.5f*(x0+x1);map_z=.5f*(z0+z1);map_scale=fminf(130/(x1-x0),72/(z1-z0));
}
static int track_laps(void){return course_m>=2000?4:course_m>=1100?5:6;}
