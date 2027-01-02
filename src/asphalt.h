/* A continuous ribbon built at track load. Every edge vertex is shared
   between neighbours. Interpolate texture distance through the near plane
   and complete a whole number of repeats at the finish stripe. */
enum { EDGES=8 };
static const float edge_x[EDGES]={-10.1f,-9,-8,-7.81f,7.81f,8,9,10.1f};
static float ribbon[TRACK][EDGES][3], ribbon_v[TRACK+1],centre_s[TRACK+1];
static void build_surface(void){
    centre_s[0]=0;
    for(int i=0;i<TRACK;i++){
        centre_s[i+1]=centre_s[i]+segment_length(i);
        for(int j=0;j<EDGES;j++){
            float w=edge_x[j]*road_scale,*q=ribbon[i][j];
            q[0]=tx[i]+nx[i]*w;q[1]=0;q[2]=tz[i]+nz[i]*w;
        }
    }
    float length=centre_s[TRACK], tiles=floorf(length/3.6f+.5f);
    for(int i=0;i<TRACK;i++)ribbon_v[i]=centre_s[i]*tiles/length;
    ribbon_v[TRACK]=tiles;
}
/* A long sector may straddle the camera even if its start is well behind
   the near plane. Only reject a sector when BOTH endpoints are outside
   the same plane, with space for shoulders and barriers. */
static int visible_sector(int i,float far){
    int j=(i+1)%TRACK;
    float x=tx[i]-cam_x,z=tz[i]-cam_z,u=tx[j]-cam_x,w=tz[j]-cam_z;
    float a=x*sin_dir+z*cos_dir,b=u*sin_dir+w*cos_dir;
    if((a< -12 && b< -12)||(a>far && b>far))return 0;
    float c=x*cos_dir-z*sin_dir,d=u*cos_dir-w*sin_dir;
    return !((c>a*.81f+16 && d>b*.81f+16)||(c< -a*.81f-16 && d< -b*.81f-16));
}
static void pavement(int i,int k,uint32_t col){
    int j=(i+1)%TRACK;
    float a=floorf(ribbon_v[i]);
    material=ROAD;
    textured_quad(ribbon[i][k],ribbon[i][k+1],ribbon[j][k],ribbon[j][k+1],col,
                  (edge_x[k+1]-edge_x[k])*road_scale/3.6f,ribbon_v[i]-a,ribbon_v[i+1]-a);
}
/* Fixed-length paint. Keep it a few mm above the surface to avoid depth
   ties. Interpolate along the centre so a dash can span a sector edge. */
static void dashes(int i){
    int j=(i+1)%TRACK;
    float begin=centre_s[i],end=centre_s[i+1];
    float step=centre_s[TRACK]/floorf(centre_s[TRACK]/21+.5f);
    for(float s=floorf(begin/step)*step;s<end;s+=step){
        if(s+step*.36f<=begin)continue;
        float p[4][3];
        for(int k=0;k<2;k++){
            float f=clamp((s+step*.36f*k-begin)/(end-begin),0,1);
            float x=tx[i]+(tx[j]-tx[i])*f,z=tz[i]+(tz[j]-tz[i])*f;
            float w=.088f*road_scale;
            float lx=w*(nx[i]+(nx[j]-nx[i])*f),lz=w*(nz[i]+(nz[j]-nz[i])*f);
            for(int n=0;n<2;n++){
                p[k*2+n][0]=x+(n?lx:-lx);p[k*2+n][1]=.005f;
                p[k*2+n][2]=z+(n?lz:-lz);
            }
        }
        quad(p[0],p[1],p[2],p[3],0xffeee6ca);
    }
}
static void track_surface(void){
    static const uint32_t base[]={0xff626572,0xff696b73,0xff6b6264,0xff44465c};
    uint32_t asphalt=base[environment_zone()];
    for(int i=0;i<TRACK;i++){
        if(!visible_sector(i,555.f))continue;
        pavement(i,3,asphalt);
        if(!visible_sector(i,345.f))continue;
        if(visible_sector(i,175))for(int s=0;s<2;s++){
            int j=(i+1)%TRACK,e=s?7:0;
            float w=s?14.4f:-14.4f;
            float a[]={tx[i]+nx[i]*w,-.025f,tz[i]+nz[i]*w};
            float b[]={tx[j]+nx[j]*w,-.025f,tz[j]+nz[j]*w};
            material=GRASS;
            textured_quad(ribbon[i][e],a,ribbon[j][e],b,land_tone[route],1,0,span_m[i]/6);
        }
        uint32_t kerb=(i&1)?0xffeeeada:0xffe84636;
        for(int n=0;n<2;n++){
            pavement(i,n?6:0,0xff73777a);
            pavement(i,n?5:1,kerb);
            pavement(i,n?4:2,0xfffff7dc);
        }
        if(visible_sector(i,235.f))dashes(i);
        wall(i,-10.1f);wall(i,10.1f);
    }
}
