/* Place each grandstand along the actual road, with angled seats. */
static void row_face(int i,float x,float y,float a,float b,float out[3]){
    int j=(i+1)%TRACK;
    float x0=tx[i]+nx[i]*x,z0=tz[i]+nz[i]*x;
    out[0]=x0+a*(tx[j]+nx[j]*x-x0);out[1]=y+b;out[2]=z0+a*(tz[j]+nz[j]*x-z0);
}
static void terrace(int i,int side,float begin,float end,float lo,float hi,float left,float right,uint32_t color){
    float q[4][3];
    row_face(i,side*left,lo,begin,0,q[0]);row_face(i,side*left,lo,end,0,q[1]);
    row_face(i,side*right,hi,begin,0,q[2]);row_face(i,side*right,hi,end,0,q[3]);
    if(material==STANDS){
        float v=((i+ui_ticks/14)&1)*.5f;
        textured_quad(q[0],q[1],q[2],q[3],color,segment_length(i)*(end-begin)/17,v+.494f,v+.006f);
    }else quad(q[0],q[1],q[2],q[3],color);
}
static void tribune(int i,int side,float begin,float end){
    float l=10.1f*road_scale+.88f,r=l+6.4f;
    uint32_t trim=side<0?0xff02a99e:0xffec4936;
    front_rows(i,side,begin,end,l);
    material=CONCRETE;
    terrace(i,side,begin,end,0,1.65f,l,l,0xff364862);
    material=STANDS;terrace(i,side,begin,end,1.64f,6.6f,l,r,0xffffffff);
    material=METAL;
    terrace(i,side,begin,end,1.97f,2.07f,l-.89f,l-.89f,0xffd1deeb);
    terrace(i,side,begin,end,1.39f,1.69f,l-.04f,l-.04f,trim);
    terrace(i,side,begin,end,0,7.96f,r,r,0xff1e3648);
    terrace(i,side,begin,end,7.53f,8.0f,l-.32f,r+.3f,0xffabbace);
    terrace(i,side,begin,end,7.53f,8.13f,l-.32f,l-.32f,trim);
    terrace(i,side,begin,end,8.12f,8.29f,l-.32f,l-.32f,0xfffff4cd);
    int n=(int)ceilf((end-begin)*span_m[i]/10);
    for(int m=0;m<n;m++){
        float u=begin+(end-begin)*m/n;
        terrace(i,side,u,u+.18f/span_m[i],0,7.61f,l-.19f,l-.19f,0xffe5e8dd);
        if(!m){
            float x=side*(l-.65f);
            float p[4][3];
            row_face(i,x,0,u,0,p[0]);row_face(i,x+.1f,0,u,0,p[1]);
            row_face(i,x,9.98f,u,0,p[2]);row_face(i,x+.1f,9.98f,u,0,p[3]);
            quad(p[0],p[1],p[2],p[3],0xffecddce);
            float wave=.46f*sinf(ui_ticks*.22f+i);
            p[1][0]=p[0][0]+scene_s*2.6f+scene_c*wave;p[1][2]=p[0][2]+scene_c*2.6f-scene_s*wave;
            p[0][1]=8.55f;p[1][1]=8.34f+wave*.32f;
            memcpy(p[3],p[1],sizeof p[3]);p[3][1]+=1.45f;
            quad(p[0],p[1],p[2],p[3],(i+side+1)%3?0xfff6bc1b:0xff009b69);
        }
    }
}
static void plant(float x,float z,float height,int tile){
    plant_at(scene_x+x*scene_c+z*scene_s,scene_z-x*scene_s+z*scene_c,height,tile);
}
static void chevron(float x,int turn){
    material=METAL;
    float a[]={x-.08f,0,0},b[]={x+.08f,0,0},c[]={x-.08f,2,0},d[]={x+.08f,2,0};
    scenery_face(a,b,c,d,0xffd4dfde);
    float f[]={x-1.3f,1.35f,0},g[]={x+1.3f,1.35f,0},h[]={x-1.3f,3.6f,0},k[]={x+1.3f,3.6f,0};
    scenery_face(f,g,h,k,0xffffb91b);
    for(int j=0;j<2;j++){
        float l[]={x-turn*.92f,j?3.42f:1.53f,-.06f},r[]={x-turn*.05f,l[1],-.06f};
        float m[]={x+turn*.06f,2.48f,-.06f},n[]={x+turn*.92f,2.48f,-.06f};
        scenery_face(l,r,m,n,0xff17273c);
    }
}
static void post(float x){
    material=METAL;
    float a[]={x-.11f,0,0},b[]={x+.11f,0,0},c[]={x-.11f,8.6f,0},d[]={x+.11f,8.6f,0};
    scenery_face(a,b,c,d,0xff294760);
    float u=x>0?x-2:x+2;
    float e[]={u,8.44f,0},g[]={u,8.67f,0};
    c[1]=8.29f;scenery_face(c,e,d,g,0xffffd57c);
}
static void shore_house(float x,int n){
    material=CONCRETE;
    const uint32_t wall_paint[]={0xffffb253,0xff3ca48c,0xffdc6e4e,0xfff5dcab};
    uint32_t paint=wall_paint[n%4];float h=4+(n%3)*.7f;
    block(x-3,x+3,0,h,-3,3,paint);
    material=METAL;
    float a[]={x-3.6f,h,-3.55f},b[]={x+3.6f,h,-3.55f},c[]={x-3.6f,h,3.55f},d[]={x+3.6f,h,3.55f};
    float m[]={x,h+2,-3.55f},p[]={x,h+2,3.55f};
    scenery_face(a,c,m,p,0xffb4442e);scenery_face(b,d,m,p,0xffe67c42);
    scenery_face(a,b,m,m,0xffffeabb);scenery_face(c,d,p,p,0xfff7d98b);
    float u=x<0?x+3.05f:x-3.05f;
    material=GLASS;
    for(int j=-2;j<=2;j+=2){
        float e[]={u,j?1:0,j-.6f},f[]={u,e[1],j+.6f},g[]={u,h-.7f,j-.6f},k[]={u,h-.7f,j+.6f};
        scenery_face(e,f,g,k,0xff234360);
    }
}
static void scenery(int i){
    scene_origin(i);
    float at=centre_s[i];
    if(at>course_m/2)at-=course_m;
    float len=span_m[i],limit=fminf(84,course_m*.041f);
    int arena=at<limit&&at+len> -limit;
    for(int right=0;right<2;right++){
        int sign=right?1:-1,j=(i+1)%TRACK;
        if(arena&&(i==0||j==0||(clear_side[i][right]&&clear_side[j][right]))){
            tribune(i,sign,clamp((-limit-at)/len,0,1),clamp((limit-at)/len,0,1));continue;
        }
        if(!clear_side[i][right])continue;
        int n=(i*151+right*47+route*23)%337;
        static const uint8_t tile[]={4,1,1,0,0,1,5,1,3,1,2,1,0,6,0,6,4};
        float x=sign*(13.6f+(n%5));
        if(fabsf(heading_step[i])>.225f&&sign*heading_step[i]<0)chevron(sign*(road_scale*10.1f+.98f),-sign);
        if(route==9&&n%3==1){
            material=ROCK;
            block(x-2.3f,x+2.3f,0,5+n%6,-6,6,0xffa45432);
            block(x-1.8f,x+1.8f,5+n%6,6+n%6,-5,5,0xffe09953);
        }else if((route==6||route==12||route==14||route==1)&&n%5==2){
            shore_house(sign*17,n);
        }else if((route==7||route==11||route==15||route==10||route==2)&&n%3==0)post(x);
        else if((n%4)!=1){
            int variant=tile[route];if((route==8||route==10)&&n%3==0)variant=1;
            plant(x,0,6+n%6,variant);
            if(n%3!=1)plant(x+sign*4,6,5+(n%7),variant==0?6:variant);
        }
        if(n%3==0)plant(sign*12.4f,2,2.6f+n%3,7);
    }
    if(i==0){
        material=METAL;
        block(-10.5f,-10.1f,0,6,-.4f,.4f,0xffa9b0b6);
        block(10.1f,10.5f,0,6,-.4f,.4f,0xffa9b0b6);
        block(-10.5f,10.5f,5,6,-.5f,.5f,0xff183e60);
        block(-10.5f,10.5f,5,5.08f,-.53f,.53f,0xffffb522);
        for(int sign=-1;sign<=1;sign+=2){
            for(int j=0;j<10;j++){
                float x=sign*(2.4f+j*.48f),y=j%2?5.11f:5.55f;
                float a[]={x,y,-.531f},b[]={x+sign*.48f,y,-.531f};
                float c[]={x,y+.44f,-.531f},d[]={x+sign*.48f,y+.44f,-.531f};
                scenery_face(a,b,c,d,0xfffcf2d5);
            }
        }
        for(int j=-2;j<=2;j++){
            float x=j*.82f;
            block(x-.25f,x+.25f,5.24f,5.79f,-.55f,.55f,0xff132437);
            block(x-.16f,x+.16f,5.34f,5.69f,-.57f,.57f,started?(light_state()==GREEN?0xff52ffab:j+2<lit_columns()?FIRE:0xff472e39):0xffff564e);
        }
        for(int j=0;j<10;j++)for(int k=0;k<2;k++){
            float x=(-8+j*1.6f)*road_scale,z=k*.7f;
            float a[]={x,.015f,z},b[]={x+1.6f*road_scale,.015f,z},c[]={x,.015f,z+.7f},d[]={x+1.6f*road_scale,.015f,z+.7f};
            scenery_face(a,b,c,d,(j+k)%2?0xff222222:0xffeeeeee);
        }
    }
}
