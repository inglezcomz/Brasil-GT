/* Serra Dourada. Opaque layers, far to near. */
#define NIGHT 0xff102439u
#define MILK 0xfffff2d2u
#define GOLD 0xffffc443u
#define FIRE 0xffff623bu
static void band(float x,float y,float w,float h,float slant,float z,uint32_t a,uint32_t b){
    use_flat();
    v(x,y,z,a,0);v(x+w,y,z,a,0);
    v(x+slant,y+h,z,b,0);v(x+w+slant,y+h,z,b,1);
}
static void panorama(float view){
    int zone=environment_zone();
    const uint32_t sky[]={0xff23568b,0xff0379bd,0xff576eac,0xff17183d};
    const uint32_t middle[]={0xff8fcbd8,0xff76d6f0,0xfff8b474,0xff7c5a98};
    const uint32_t horizon[]={0xffffc27b,0xfff4ffe6,0xffffde99,0xffff8966};
    const uint32_t soil[]={0xffabb75a,0xffeace97,0xffb1784e,0xff525266};
    band(0,0,640,158,0,.0010f,sky[zone],middle[zone]);
    band(0,158,640,77,0,.0010f,middle[zone],horizon[zone]);
    float sun=320+435*angle_wrap(.47f+.44f*(route%4)-view);
    if(sun>-40&&sun<680){
        for(int j=-16;j<16;j++){
            float w=sqrtf(1024-(2*j+1)*(2*j+1));
            band(sun-w,170+2*j,2*w,2,0,.0012f,0xffffe29d,0xffffefba);
        }
    }
    for(int i=0;i<(zone==3?0:19);i++){
        float x=320+435*angle_wrap(i*2*PI/19-view);
        if(x<-170||x>700)continue;
        float y=64+(i*71)%103;
        band(x,y,48+(i*37)%94,3,-8,.0013f,0xfffff3da,0xffffceab);
        band(x+27,y-5,32+i,5,-10,.0013f,0xfffffcde,0xffffebcd);
        band(x-25,y+6,49,1,-4,.0013f,0xfffbe0c5,0xfffbe0c5);
    }
    for(int layer=0;layer<3;layer++){
        const uint32_t ridge[]={0xff9984a0,0xff51658a,0xff21475a};
        const uint32_t valley[]={0xffffbf91,0xffbc9193,0xff53766f};
        float step=2*PI/128,phase=view/step;
        int start=(int)floorf(phase)-16;
        for(int i=start;i<=start+33;i++){
            unsigned k=(i+128+13*layer)%128;
            float x=320+(i-phase)*435*step;
            float y=178+layer*20+14*sinf(k*step*6)+6*sinf(k*step*13)+(int)((k*73)%11);
            if(zone==1)y=223+layer*5+sinf(k*.32f)*4;
            if(zone==2)y=197+layer*13+11*sinf(k*step*4);
            if(zone==3)y=169+layer*19+((k*263)%29);
            v(x,fminf(234,y),(.0014f+.0001f*layer),ridge[layer],0);
            v(x,236,(.0014f+.0001f*layer),valley[layer],i==start+33);
        }
    }
    band(0,235,640,420,0,.0010f,0xff779252,0xffcfc66b);
    material=GRASS;paper_rect(0,235,640,420,.0011f,soil[zone]);
}
static void center_label(int y,int scale,const char *str,uint32_t col){
    lettering(320-(int)width_chars(str)*3*scale,y,scale,str,col);
}
static void map_stroke(int x,int y,float zoom,float width,float depth,uint32_t color){
    for(int i=0;i<TRACK;i++){
        int j=(i+1)%TRACK;
        float a=x+(tx[i]-map_x)*map_scale*zoom,b=y-(tz[i]-map_z)*map_scale*zoom;
        float c=x+(tx[j]-map_x)*map_scale*zoom,d=y-(tz[j]-map_z)*map_scale*zoom;
        float u=nx[i]*width,w=-nz[i]*width,p=nx[j]*width,q=-nz[j]*width;
        v(a-u,b-w,depth,color,0);v(a+u,b+w,depth,color,0);
        v(c-p,d-q,depth,color,0);v(c+p,d+q,depth,color,1);
    }
}
static void route_map(int x,int y,float zoom){
    use_flat();
    if(started)map_stroke(x,y,zoom,3.25f,.897f,0xff17212e);
    map_stroke(x,y,zoom,started?1.95f:2.1f,.90f,MILK);
    float sx=x+(tx[0]-map_x)*map_scale*zoom,sy=y-(tz[0]-map_z)*map_scale*zoom;
    if(started)band(sx-3,sy-3,6,6,0,.912f,0xffed8046,0xffed8046);
    else rect(sx-5,sy-5,10,10,FIRE);
}
