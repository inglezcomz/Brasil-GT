/* The opening and the scenery never coexist in main memory. Attract mode
   switches tracks without seeking the CD. Only one panorama is in VRAM. */
static pvr_ptr_t panels_tex[2],foliage_tex,fan_tex;
static pvr_poly_hdr_t panels_hdr[2],foliage_hdr,fan_hdr;
static uint16_t *packet[LAYOUTS];
static uint32_t packet_size[LAYOUTS];
static int resident=-1;
static float pitch_offset;
static const uint32_t land_tone[LAYOUTS]={
 0xff819649,0xffc6bc63,0xff91ac46,0xff716d60,0xffb7b471,0xff779a4c,0xff93913d,0xff4a5664,
 0xffaaac50,0xffc07542,0xff8aab47,0xff88624d,0xff8fa74b,0xfff6d789,0xffba8750,0xffb78b75,0xff6b994c
};
static const uint32_t water_tone[LAYOUTS]={
 0xff57829b,0xff147e9d,0xff35888b,0xff515c8a,0xff208ca2,0xff40766d,0xff497b6f,0xff443d79,
 0xff317d7c,0xff966254,0xff3e7980,0xff585888,0xff257888,0xff08b1b3,0xffa35269,0xff59598b,0xff328184
};
static void load_landscape(void){
    static int loaded;
    if(loaded)return;
    loaded=1;
    FILE *fp=fopen("/cd/sky.dat","rb");
    if(!fp)return;
    pvr_poly_cxt_t ctx;
    for(int j=0;j<2;j++){
        panels_tex[j]=pvr_mem_malloc(1024*256*2);
        if(!panels_tex[j])goto done;
        pvr_poly_cxt_txr(&ctx,PVR_LIST_OP_POLY,PVR_TXRFMT_RGB565|PVR_TXRFMT_NONTWIDDLED,
                         1024,256,panels_tex[j],PVR_FILTER_BILINEAR);
        ctx.gen.culling=PVR_CULLING_NONE;ctx.txr.env=PVR_TXRENV_MODULATE;
        pvr_poly_compile(&panels_hdr[j],&ctx);
    }
    for(int i=0;i<LAYOUTS;i++){
        uint32_t n;
        if(fread(&n,4,1,fp)!=1||n>250000||!n)goto done;
        packet[i]=malloc(2*n);
        if(!packet[i]||fread(packet[i],2,n,fp)!=n)goto done;
        packet_size[i]=n;
    }
    {
        uint16_t *buf=malloc(262144);
        if(!buf)goto done;
        if(fread(buf,1,262144,fp)==262144 && (foliage_tex=pvr_mem_malloc(262144))){
            pvr_txr_load(buf,foliage_tex,262144);
            pvr_poly_cxt_txr(&ctx,PVR_LIST_TR_POLY,PVR_TXRFMT_ARGB4444|PVR_TXRFMT_NONTWIDDLED,
                             512,256,foliage_tex,PVR_FILTER_BILINEAR);
            ctx.gen.culling=PVR_CULLING_NONE;ctx.txr.env=PVR_TXRENV_MODULATE;
            pvr_poly_compile(&foliage_hdr,&ctx);
        }
        if(fread(buf,1,32768,fp)==32768 && (pencil_textures[STANDS]=pvr_mem_malloc(32768))){
            pvr_txr_load(buf,pencil_textures[STANDS],32768);
            pvr_poly_cxt_txr(&ctx,PVR_LIST_OP_POLY,PVR_TXRFMT_RGB565|PVR_TXRFMT_NONTWIDDLED,
                             128,128,pencil_textures[STANDS],PVR_FILTER_BILINEAR);
            ctx.gen.culling=PVR_CULLING_NONE;ctx.txr.env=PVR_TXRENV_MODULATE;
            pvr_poly_compile(&pencil_headers[STANDS],&ctx);
        }
        if(fread(buf,1,65536,fp)==65536 && (fan_tex=pvr_mem_malloc(65536))){
            pvr_txr_load(buf,fan_tex,65536);
            pvr_poly_cxt_txr(&ctx,PVR_LIST_TR_POLY,PVR_TXRFMT_ARGB4444|PVR_TXRFMT_NONTWIDDLED,
                             256,128,fan_tex,PVR_FILTER_BILINEAR);
            ctx.gen.culling=PVR_CULLING_NONE;ctx.txr.env=PVR_TXRENV_MODULATE;
            pvr_poly_compile(&fan_hdr,&ctx);
        }
        free(buf);
    }
done:
    fclose(fp);
}
static void select_panorama(void){
    if(resident==route||!packet_size[route])return;
    const uint16_t *src=packet[route],*end=src+packet_size[route];
    uint16_t *buf=malloc(1024*1024);
    if(!buf)return;
    unsigned j=0;
    while(src<end){
        int tag=*src++,n=tag&32767;
        if(!n||j+n>524288 || src==end)break;
        if(tag&32768){
            uint16_t val=*src++;
            for(int k=0;k<n;k++)buf[j++]=val;
        }else{
            if(end-src<n)break;
            memcpy(buf+j,src,n*2);j+=n;src+=n;
        }
    }
    if(j==524288 && src==end){
        for(int k=0;k<2;k++)pvr_txr_load(buf+262144*k,panels_tex[k],524288);
        resident=route;
    }
    free(buf);
}
static void skyline(float view,float horizon,float zoom){
    float mid=1024.f+angle_wrap(view-headings[0])*(1024.f/PI);
    float x=320-mid*zoom;
    if(resident==route){
        for(int k=-1;k<3;k++){
            float left=x+1024*k*zoom,right=left+1024*zoom;
            if(right<=0||left>=640)continue;
            float l=fmaxf(0,left),r=fminf(640,right);
            float u=.0005f+(l-left)*.999f/(1024*zoom),w=.0005f+(r-left)*.999f/(1024*zoom);
            float top=horizon-256*zoom;
            pvr_prim(&panels_hdr[(k+2)%2],sizeof(header));active_header=-2;
            tv(l,top,.00125f,u,.002f,0xffffffff,0);tv(r,top,.00125f,w,.002f,0xffffffff,0);
            tv(l,horizon,.00125f,u,.998f,0xffffffff,0);tv(r,horizon,.00125f,w,.998f,0xffffffff,1);
        }
        use_flat();
    }else band(0,0,640,horizon,0,.0012f,0xff0a659e,0xfffaf1ba);
}
static void panorama(float view){
    float y=235+pitch_offset;
    skyline(view,y,1.26f);
    band(0,y-.5f,640,430,0,.0010f,land_tone[route],0xff37483e);
}
typedef struct {float x,y,size,z;int tile;unsigned tint;} Plant;
static Plant fans[208];
static int fan_count;
static void front_rows(int i,int side,float begin,float end,float offset){
    if(!fan_tex)return;
    float span=span_m[i]*(end-begin);
    int n=(int)ceilf(span/.88f),j=(i+1)%TRACK;
    for(int row=0;row<2;row++)for(int k=0;k<n&&fan_count<208;k++){
        float t=begin+(end-begin)*(k+.25f+row*.5f)/n;
        float along=side*(offset-.57f+row*1.26f);
        float dx=tx[i]+(tx[j]-tx[i])*t+along*(nx[i]+(nx[j]-nx[i])*t)-cam_x;
        float dz=tz[i]+(tz[j]-tz[i])*t+along*(nz[i]+(nz[j]-nz[i])*t)-cam_z;
        float depth=dx*sin_dir+dz*cos_dir;
        if(depth<3||depth>37)continue;
        float f=405/depth;
        float x=320+(dx*cos_dir-dz*sin_dir)*f,y=235+pitch_offset+(camera_height-1.60f-row*.96f)*f;
        if(x< -40||x>680)continue;
        int role=(k*29+i*13+row*11+3*(k/5))%8;
        int cheer=((ui_ticks/8+k+i*n+row*2)%23)<8;
        fans[fan_count++]=(Plant){x-.53f*f,y-2.0f*f,2.12f*f,1/depth,role+8*cheer,0xffffffff};
    }
}
static void draw_fans(void){
    if(!fan_count||!fan_tex)return;
    pvr_prim(&fan_hdr,sizeof(header));
    for(int j=0;j<fan_count;j++){
        Plant *p=fans+j;
        float u=.125f*(p->tile%8),w=.5f*(p->tile/8),x=p->x,y=p->y,a=p->size;
        tv(x,y,p->z,u,w,p->tint,0);tv(x+a*.5f,y,p->z,u+.125f,w,p->tint,0);
        tv(x,y+a,p->z,u,w+.5f,p->tint,0);tv(x+a*.5f,y+a,p->z,u+.125f,w+.5f,p->tint,1);
    }
}
static Plant plants[112];
static int plant_count;
static void plant_at(float x,float z,float height,int tile){
    float dx=x-cam_x,dz=z-cam_z,depth=dx*sin_dir+dz*cos_dir;
    if(depth<2.4f||depth>276||plant_count>=112)return;
    float f=405.f/depth;
    float sx=320+(dx*cos_dir-dz*sin_dir)*f,sy=235+pitch_offset+camera_height*f,w=height*f;
    if(sx< -w*.5f||sx>640+w*.5f||sy-w>480)return;
    uint32_t tint=(route==7||route==15||route==3||route==11)?0xff9796c2:
                  (route==14||route==9||route==0)?0xffffb483:0xffffffff;
    plants[plant_count++]=(Plant){sx-.5f*w,sy-.98f*w,w,1/depth,tile,tint};
}
/* Queue foliage in the same translucent list as the ghost. The depth
   buffer clips it behind cars, gates, railings and the opaque UI. */
static void draw_plants(void){
    draw_fans();
    if(!plant_count||!foliage_tex)return;
    pvr_prim(&foliage_hdr,sizeof(header));
    for(int j=0;j<plant_count;j++){
        Plant *p=plants+j;
        float u=.25f*(p->tile%4),w=.5f*(p->tile/4),x=p->x,y=p->y,a=p->size;
        tv(x,y,p->z,u,w,p->tint,0);tv(x+a,y,p->z,u+.25f,w,p->tint,0);
        tv(x,y+a,p->z,u,w+.5f,p->tint,0);tv(x+a,y+a,p->z,u+.25f,w+.5f,p->tint,1);
    }
}
