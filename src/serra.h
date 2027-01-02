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
#include "landscape.h"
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
