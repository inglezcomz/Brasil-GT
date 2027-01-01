// Brasil GT | Offline renderer for Dreamcast. No footage, fonts or GPU required.
// All positions are in metres. In car space +Z points towards the bonnet.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include "../src/reel.h"
struct BodyFace { uint32_t color; int16_t mm[4][3]; };
#include "../src/fleet.h"
using namespace std;
using U=uint32_t;
constexpr float pi=3.14159265f;
struct V {
    float x=0,y=0,z=0;
    V operator+(V q)const{return{x+q.x,y+q.y,z+q.z};}
    V operator-(V q)const{return{x-q.x,y-q.y,z-q.z};}
    V operator*(float k)const{return{x*k,y*k,z*k};}
    V operator*(V k)const{return{x*k.x,y*k.y,z*k.z};}
    V& operator+=(V a){return *this=*this+a;}
};
V rgb(U c){return V{float(c>>16&255),float(c>>8&255),float(c&255)};}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
V unit(V a){return a*(1/sqrtf(max(1e-12f,dot(a,a))));}
float sat(float a){return min(1.f,max(0.f,a));}
float sq(float a){return a*a;}
float frac(float a){return a-floorf(a);}
float smooth(float a){a=sat(a);return a*a*(3-2*a);}
float ramp(float a,float b,float x){return smooth((x-a)/(b-a));}
float bell(float x){return 1/(1+x*x);}
V mix(V a,V b,float k){return a+(b-a)*k;}
U hash32(U x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
float rnd(int a,int b=0){return (hash32(a*1327u+b*271u)>>8)*(1.f/16777216.f);}
float noise(float x,float y){
    int i=floorf(x),j=floorf(y);
    float u=smooth(x-i),v=smooth(y-j);
    return (rnd(i,j)*(1-u)+rnd(i+1,j)*u)*(1-v)+(rnd(i,j+1)*(1-u)+rnd(i+1,j+1)*u)*v;
}
const V white{255,255,255};
struct Buffer {
    int w,h;
    vector<V> data;
    vector<float> depth;
    Buffer(int w,int h):w(w),h(h),data(w*h),depth(w*h){}
    V& at(int x,int y){return data[y*w+x];}
    void pixel(int x,int y,V col,float alpha){
        if((unsigned)x<(unsigned)w && (unsigned)y<(unsigned)h)at(x,y)=mix(at(x,y),col,sat(alpha));
    }
    void oval(float x,float y,float a,float b,V color,float opacity=1);
    void line(float x,float y,float x2,float y2,float r,V color);
};
struct Camera {
    V pos,forward,right,up;
    float lens;
    Camera(V p,V target,float focal,float roll=0):pos(p),lens(focal){
        forward=unit(target-pos);
        V r=unit(cross({0,1,0},forward)),u=cross(forward,r);
        right=r*cosf(roll)+u*sinf(roll);up=cross(forward,right);
    }
    V ray(float u,float v) const{return forward+right*(u/lens)-up*(v/lens);}
    V project(V a,int w,int h) const{
        a=a-pos;float z=dot(a,forward);
        return {w*(.5f+lens*dot(a,right)/z),h*.5f-w*lens*dot(a,up)/z,1/z};
    }
};
// Camera-fixed macro lens. Analytic rounded die-cut lettering on grained trim.
float box(float x,float y,float w,float h,float r){
    x=abs(x)-w+r;y=abs(y)-h+r;
    return sqrtf(sq(max(x,0.f))+sq(max(y,0.f)))+min(0.f,max(x,y))-r;
}
float emblem(float x,float y){
    float g=box(x+2.11f,y,1.03f,1.12f,.48f);
    g=max(g,-box(x+1.73f,y,.85f,.62f,.24f));
    g=min(g,box(x+1.46f,y-.252f,.378f,.502f,.09f));
    float t=min(box(x+.90f,y+.885f,1.84f,.235f,.07f),box(x-.17f,y,.345f,1.105f,.04f));
    float s=min(box(x-2.06f,y+.47f,1.04f,.65f,.43f),box(x-2.10f,y-.47f,1.06f,.65f,.43f));
    s=max(s,-box(x-2.54f,y+.4f,.89f,.16f,.13f));
    s=max(s,-box(x-1.62f,y-.4f,.89f,.16f,.13f));
    s=min(s,box(x-2.08f,y, .94f,.245f,.17f));
    return min(min(g,t),s);
}
V macro(float u,float v,float t){
    float scale=10.9f-1.75f*smooth(t/2.92f);
    float x=u*scale+(.5f-t*.32f)-v*1.45f,y=(v-.008f)*scale+.085f*x;
    y*=1+.029f*x;
    float grain=noise(x*43,y*43)-.5f,sheen=bell((x+5.8f-t*4.2f+y*.7f)*.59f);
    float k=.75f+.36f*noise(x*.22f,y*.12f)+.19f*grain;
    V matte=mix(rgb(0x0b101b),rgb(0x54515b),.42f+sheen*.57f-.17f*y)*k;
    V color=matte;
    float edge=box(x+.015f,y+.44f,3.58f,1.95f,.19f);
    if(edge>0){
        color=matte*.58f;
        if(x>3.57f&&y<1.18f){
            color=mix(rgb(0x162535),rgb(0x788691),noise(x*2.4f,y*3));
            color+=rgb(0xf0b069)*(bell((y+.97f)*4)*noise(x*3,3.4f));
        }
        if(y>1.72f|| (x>3.58f&&y>1.25f)){
            float q=y+.078f*x;
            color=mix(rgb(0x3f0410),rgb(0xe72c3e),sat(.82f*sheen+.4f*(y-1.77f)));
            color+=rgb(0xfbc4ba)*(bell(13*(q-2.12f))*.6f+bell(34*(q-2.22f))*.87f+bell(6*(q-2.86f))*.32f);
            color=color*ramp(1.47f,2.18f,y);
        }
        color=color*(.2f+.8f*ramp(0,.36f,edge))+rgb(0xb3a6a4)*(.39f*bell((edge-.15f)*46)*ramp(3,-2,x));
    }else{
        color=color*(.23f+.77f*ramp(0,.19f,-edge))+rgb(0xa5b8cd)*(bell((edge+.15f)*29)*.4f*ramp(3,-2,x));
        color=color*(1-.78f*ramp(-1.24f,-1.54f,y));
        float d=emblem(x,y),shade=emblem(x-.032f,y-.043f);
        color=color*(.44f+.56f*ramp(0,.05f,shade));
        V enamel=mix(rgb(0x880006),rgb(0xff2523),.85f-.12f*y)+rgb(0xff9981)*(.45f*sheen+.09f*grain);
        enamel+=rgb(0xffb192)*(.36f*bell(d*74)*ramp(0,.018f,emblem(x-.01f,y-.014f)-d));
        color=mix(color,enamel,ramp(.015f,-.014f,d));
    }
    color+=rgb(0xffe9cf)*(.088f*sheen+.32f*bell((x+6-t*4.2f+y*.7f)*7));
    return color*ramp(.02f,.91f,t)*ramp(2.91f,2.13f,t);
}
void triangle(Buffer& buf,V a,V b,V c,V ca,V cb,V cc,bool mirror){
    int x0=max(0,int(min({a.x,b.x,c.x}))),y0=max(0,int(min({a.y,b.y,c.y})));
    int x1=min(buf.w-1,int(max({a.x,b.x,c.x}))),y1=min(buf.h-1,int(max({a.y,b.y,c.y})));
    V d=b-a,e=c-a;float det=d.x*e.y-d.y*e.x;
    if(abs(det)<.000001f)return;
    float inv=1/det;
    for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
        float l=x+.5f-a.x,k=y+.5f-a.y;
        float v=(l*e.y-k*e.x)*inv,w=(k*d.x-l*d.y)*inv,u=1-v-w;
        if(min({u,v,w})<-.00002f)continue;
        int idx=y*buf.w+x;
        float z=a.z*u+b.z*v+c.z*w;
        if(z<=buf.depth[idx])continue;
        buf.depth[idx]=z;
        V pix=ca*u+cb*v+cc*w;
        buf.data[idx]=mirror?mix(buf.data[idx],pix,.58f):pix;
    }
}
struct Shot {
    Buffer &img;Camera cam;
    int model;
    float t,travel;
    V body(float x,float y,float z)const{return {x,y,z+travel};}
    V lighting(V a,V n,U cn){
        V color=rgb(cn),eye=unit(cam.pos-a);
        if(dot(n,eye)<0)n=n*(-1);
        V r=n*(2*dot(n,eye))-eye;
        bool glass=(color.z>color.y+11 && color.y>color.x+11 && color.z<151);
        bool paint=model==2?(color.x>118 && color.y>80 && color.z<80 && color.y>color.x*.66f):
            model==4?(color.x>102 && color.z>105 && color.x>=color.y && color.y>=color.z):
            (color.x<color.y*.74f && color.y>88 && color.z>color.y);
        if(model==4&&paint)color=rgb(0x162672)*(.75f+color.z*.0011f);
        if(model==2&&paint)color=V{1,.81f,.5f}*color;
        if(paint)glass=false;
        V light=unit(V{.78f,1,.43f});
        float nd=dot(n,light);
        float glint=bell(47*(1-dot(r,light)));
        float fres=powf(1-sat(dot(n,eye)),3);
        float ref=sat(.53f+.55f*r.y);
        float line=bell(33*(r.y-.32f+.33f*a.x+.06f*sinf(a.z+t*5)));
        V reflection=mix(rgb(0x3a1c2e),rgb(0xa4daf9),ref);
        if(model==1){
            float strip=bell(6*(frac((a.z+1.65f*n.z)/5)-.5f));
            color=color*V{.27f,.39f,.55f}+color*V{1.13f,.76f,.33f}*(strip*(.57f+.4f*n.y));
            if(cn==0xfff8df && a.z>travel+.5f)color=rgb(0xffe7ac)*1.9f;
            reflection=mix(rgb(0x234463),rgb(0xffc178),strip);
            line*=strip;glint=0;
        }else color=color*(.74f+.36f*nd+.12f*n.y);
        if(glass)color=mix(color,reflection,.13f+.47f*ref*ref);
        if(paint||glass||color.x>135){
            color+=reflection*((glass?.5f:.13f)*ref*ref+.38f*fres+.43f*line);
            color+=rgb(0xffe5aa)*glint;
        }
        if(model==4&&cn==0xd21526)color+=rgb(0xe6210a)*.65f;
        return color*(.61f+.39f*ramp(.1f,.57f,a.y));
    }
    void panel(V a,V b,V c,V d,U col,bool mirror){
        V p[4]={a,b,c,d},pr[4],sh[4],n=unit(cross(b-a,c-a));
        if(dot(n,n)<.1f)n=unit(cross(b-d,c-d));
        for(int j=0;j<4;j++){
            V q=p[j];
            if(mirror)q.y=-q.y;
            if(dot(q-cam.pos,cam.forward)<.08f)return;
            pr[j]=cam.project(q,img.w,img.h);
            sh[j]=lighting(p[j],n,col&0xffffff);
        }
        triangle(img,pr[0],pr[1],pr[2],sh[0],sh[1],sh[2],mirror);
        triangle(img,pr[2],pr[1],pr[3],sh[2],sh[1],sh[3],mirror);
    }
    void car(bool mirror){
        for(int i=ranges[model];i<ranges[model+1];i++){
            auto &f=panels[i];V p[4];
            for(int j=0;j<4;j++)p[j]=body(f.mm[j][0]*.001f,f.mm[j][1]*.001f,f.mm[j][2]*.001f);
            panel(p[0],p[1],p[2],p[3],f.color,mirror);
        }
        auto &wheel=wheels[model];
        for(int side:{-1,1})for(int k:{1,2}){
            float x=side*wheel[0],r=wheel[3],z=wheel[k],e=wheel[4];
            for(int i=0;i<40;i++){
                float a=i*pi/20-travel/r,b=a+pi/20;
                auto p=[&](float angle,float size,float off){return body(x+side*off,r*(1+size*sinf(angle)),z+r*size*cosf(angle));};
                auto ring=[&](float r0,float e0,float r1,float e1,U c){
                    panel(p(a,r0,e0),p(b,r0,e0),p(a,r1,e1),p(b,r1,e1),c,mirror);
                };
                ring(1,-e,1,e,.5f+sinf(a)>.5f?0x25242b:0x15151c);
                ring(1,e,.93f,e+.009f,0x262633);ring(.93f,e+.009f,.62f,e+.009f,0x11131d);
                ring(.62f,e+.009f,.54f,e+.014f,0xd5dae1);
                ring(.54f,e+.014f,.38f,e+.012f,model==1?0xc0baa8:i%5<3?0x484955:0xbabbc9);
                ring(.38f,e+.012f,0,e+.036f,0xcad0d8);
            }
        }
    }
};

// Road, sea, and tunnel are intersected in world space by the camera rays.
float shadow(float x,float z){
    float d=box(x,z,.78f,1.82f,.36f);
    return .23f+.77f*ramp(-.11f,.27f,d);
}
V highway(V p,float t,float travel){
    float x=p.x,z=p.z,d=z-travel,ax=abs(x);
    float rough=noise(x*43,z*3)-.5f;
    float k=.36f+.56f*noise(z*.12f-x*.67f,11)+.1f*noise(x*11,z*.1f)+rough*.18f;
    V c=mix(rgb(0x383f50),rgb(0x858288),k);
    if(abs(x-1.76f)<.067f || (abs(x+1.72f)<.063f && frac(z*.125f)<.53f))
        c=rgb(x>0?0xffce56:0xfff6de);
    if(abs(x-1.96f)<.046f)c=rgb(0xf4bb45);
    if(x>2.19f)c=mix(rgb(0x52663c),rgb(0xb4b25f),noise(x*5,z*.2f));
    if(abs(x-2.18f)<.2f)c=rgb(frac(z/2)<.5f?0xd94223:0xf8edce);
    float bar=bell((frac((z+x*.79f+.25f)/16)-.5f)*18);
    c=c*(1-.55f*bar)*shadow(x,d)*(.55f+.45f*ramp(-.15f,.22f,box(x+.48f,d+.54f,.83f,1.9f,.29f)));
    return c+rgb(0xffab58)*(.36f*bell((z-t*3-12)*.48f));
}
V shore(V ray,V cam,float travel,float t){
    float y=ray.y,k=ray.z/ray.x;
    V sky=mix(rgb(0xffd2ba),rgb(0x6d81d5),ramp(0,.35f,y));
    if(y>-.015f){
        float ridge=.018f+.059f*noise(k*7,12)+.04f*noise(k*18,0);
        if(y<ridge && k>1.16f)return mix(rgb(0x514885),rgb(0xf4a896),ramp(1,3.7f,k));
        float cloud=noise(k*7,y*38)+.55f*noise(11*k,y*56);
        return sky+rgb(0xffdfbc)*(.35f*ramp(.77f,1.47f,cloud));
    }
    V p=cam+ray*(-cam.y/y);float x=p.x,z=p.z,d=z-travel;
    float surf=x-3.2f+.24f*sinf(z*.89f+t*3.1f)+.32f*sinf(z*.37f-t*2);
    float foam=noise(x*5,z*2)+.53f*noise(x*17,z*9)+.26f*noise(x*41,z*19);
    float wave=frac(surf*.24f+.4f+noise(z*.3f,x*.14f)*.3f+t*.24f);
    V sea=mix(rgb(0x344dae),rgb(0x49c3d2),.18f+.62f*wave+foam*.17f);
    sea=mix(sea,rgb(0xffede9),ramp(.64f,.94f,wave+.26f*(foam-.9f)));
    sea+=rgb(0xffd78e)*(.66f*bell((k-.75f)*9)*foam);
    V sand=mix(rgb(0xde816e),rgb(0xf8bfa1),sat(.13f*x+.5f+.17f*foam));
    sand+=rgb(0xfbb990)*(.19f*noise(x*7,z*.45f)+.15f*noise(x*32,z*4)-.12f);
    if(abs(abs(x)-.71f)<.081f && d<1.1f)sand=sand*.8f;
    V c=mix(sand,sea,ramp(-.05f,.27f,surf+.3f*foam));
    c=mix(c,rgb(0xfffaf2),ramp(.3f,.08f,abs(surf+.34f*foam))*.87f);
    c=c*(.75f+.25f*ramp(-.1f,.46f,box(x+.62f,d+.24f,.99f,2,.45f)))*shadow(x,d);
    return mix(c,rgb(0xffc4cd),.38f*ramp(28,159,x));
}
V tunnel(V ray,V cam,float travel){
    float side=ray.x>=0?(4.6f-cam.x)/ray.x:(-4.6f-cam.x)/ray.x;
    float top=ray.y>0?(4.85f-cam.y)/ray.y:-cam.y/ray.y;
    V p=cam+ray*min(side,top);
    float x=p.x,y=p.y,z=p.z,d=z-travel;
    float rib=frac(z*.2f),edge=abs(rib-.5f),a=abs(x);
    float lux=.21f+.79f*bell(5*edge);
    V amber=rgb(0xffad57),cool=rgb(0x244459);
    V c;
    if(top<side && ray.y<0){
        float spec=bell((a-2.8f)*2.5f)+.25f*bell((a-.24f)*3);
        float tex=noise(x*13,z*4);
        c=(rgb(0x142130)+amber*((.17f+.42f*spec)*lux)+cool*.19f)*(.67f+tex*.44f);
        if(abs(x-1.75f)<.078f||abs(x+1.91f)<.078f||a>4.18f)c=rgb(0xeec890)*(.38f+.61f*lux);
        if(a>4.24f)c=rgb(frac(z*.5f)<.5f?0x202337:0xe1872a)*lux;
        float beam=ramp(1.6f,2.2f,d)*ramp(10,2,d)*bell((a-.6f)*1.37f);
        c=c*shadow(x,d)+rgb(0xffcc7d)*(beam*1.28f);
    }else if(side<top){
        float tile=noise(z*2,y*3);
        c=(cool*.56f+amber*(lux*.59f*sat(y*.34f)))*(.78f+.25f*tile);
        if(frac(y*2.8f)<.033f||frac(1.5f*z)<.02f)c=c*.63f;
        if(y<.81f)c=rgb(0x142733)*(.3f+lux);
        if(abs(y-1.13f)<.147f||abs(y-1.47f)<.037f)c=rgb(0xfb5315)*lux;
        if(y>4.18f||edge>.482f)c=c*.28f;
        if(abs(y-3.87f)<.077f&&edge<.197f)c=rgb(0xffedac)*2;
        c+=amber*(bell((y-3.87f)*3)*bell(edge*5)*.8f);
        c+=rgb(0x5fc5ed)*(bell((y-.58f)*21)*bell((rib-.27f)*24));
        c+=amber*(bell(d*.6f-.8f)*.32f);
    }else{
        c=rgb(0x07131e)+amber*(lux*(.046f+.16f*a*.23f));
        if(edge>.469f||abs(a-2.25f)<.23f)c=c*.23f;
        c+=amber*(bell((a-2.25f)*3)*bell(edge*5)*.72f);
        if(abs(a-2.25f)<.11f&&edge<.232f)c=rgb(0xffe2a3)*2.4f;
        if(abs(a-1.15f)<.03f)c+=cool;
    }
    float fog=ramp(3,55,-z);
    c=mix(c,rgb(0x365973),.43f*fog);
    if(z< -66)c=mix(rgb(0x82a5bd),rgb(0x25354a),ramp(-66,-102,z));
    return c;
}
void driving(Buffer &b,int model,float t){
    bool seaside=model==4,bug=model==1;
    float tr=(bug?12.3f*(t-2.145f):(seaside?17.8f:23.f)*t);
    float a=t/2.75f;
    float drift=1.35f-2.6f*a+2.8f*powf(1-a,7)-3.38f*powf(a,6);
    Camera cam=bug?Camera({-2.86f,.68f,2.9f},{0,1.32f,-1.64f},.60f,-.106f):
        seaside?Camera({-3.46f-1.83f*a,1.90f-.18f*a,tr-3.17f-a*.48f},
            {0,.663f+.112f*a,tr+.12f-.45f*a},.815f-.01f*a,.196f+.08f*a):
        Camera({-1.65f-.78f*a,6.29f-.94f*a,tr+drift+.39f-.92f*a},
            {0,.59f,tr+drift},1.016f,.036f-.063f*a);
    for(int j=0;j<b.h;j++)for(int i=0;i<b.w;i++){
        V r=cam.ray((i+.5f)/b.w-.5f,(j+.5f-b.h*.5f)/b.w);
        b.at(i,j)=bug?tunnel(r,cam.pos,tr):seaside?shore(r,cam.pos,tr,t):highway(cam.pos+r*(-cam.pos.y/r.y),t,tr);
    }
    if(bug && tr>5.3f)return;
    Shot s{b,cam,model,t,tr};
    if(seaside||bug){
        vector<V> back=b.data;
        s.car(true);
        auto ref=b.data;
        for(int y=0;y<b.h;y++)for(int x=0;x<b.w;x++){
            int i=y*b.w+x;
            int r=int(5*noise(.05f*x,.5f*y))-2;
            V rcol=ref[y*b.w+clamp(x+r,0,b.w-1)];
            b.data[i]=mix(back[i],rcol,(bug?.34f:.72f)*ramp(1.07f,.56f,float(y)/b.h));
        }
        fill(b.depth.begin(),b.depth.end(),0);
    }
    s.car(false);
    if(bug&&tr<.9f){
        for(float x:{-.526f,.526f}){
            V p=cam.project(s.body(x,.67f,1.78f),b.w,b.h);
            float rad=b.w*.167f*p.z;
            float fade=ramp(.90f,-.16f,tr);
            for(int j=0;j<b.h;j++)for(int i=0;i<b.w;i++){
                float dx=abs(i-p.x)/rad,dy=abs(j-p.y)/rad;
                float flare=1.62f/(1+5*(dx*dx+dy*dy))+.071f*bell(dx*.095f)*bell(dy*9);
                b.at(i,j)+=rgb(0xffd68e)*(fade*flare);
            }
        }
    }
    if(seaside){
        for(int i=0;i<470;i++){
            float age=frac(t*2.2f+rnd(i,3)),k=rnd(i,4);
            V p=cam.project(s.body((i%2?1:-1)*(.72f+.35f*age*k),.11f+age*(1-age)*k*1.55f,-1.37f-age*(1.6f+k*4)),b.w,b.h);
            if(p.z<=0||p.z>.65f)continue;
            float r=b.w*.00255f*(.48f+age*2);
            b.oval(p.x,p.y,r,r*.43f,rgb(0xffebc3),.65f*(1-age));
        }
    }
}

void Buffer::oval(float x,float y,float a,float b,V c,float o){
    for(int j=max(0,int(y-b));j<=min(h-1,int(y+b+1));j++)
    for(int i=max(0,int(x-a));i<=min(w-1,int(x+a+1));i++)
        pixel(i,j,c,(1-sq((i-x)/a)-sq((j-y)/b))*a*o);
}
void Buffer::line(float x,float y,float x2,float y2,float r,V color){
    float dx=x2-x,dy=y2-y,inv=1/max(.0001f,dx*dx+dy*dy);
    for(int j=max(0,int(min(y,y2)-r-1));j<=min(h-1,int(max(y,y2)+r+1));j++)
    for(int i=max(0,int(min(x,x2)-r-1));i<=min(w-1,int(max(x,x2)+r+1));i++){
        float f=sat(((i-x)*dx+(j-y)*dy)*inv);
        pixel(i,j,color,r+.5f-sqrtf(sq(i-x-dx*f)+sq(j-y-dy*f)));
    }
}
// Offset each spectator's rise, elbows, clothing, hats and head independently.
// A single wave crosses the terraces. U reversal happens in the console.
void stand(Buffer &b,float t){
    const U kit[]={0xffc21a,0xffe349,0xffedc9,0x15604a,0x0a3776,0xfffbeb,0xffcf26,0x14976b,0x2c3849,0xffe2a3,0xe64127,0x26528c};
    const U people[]={0xd68153,0x9a5434,0xfeb57c,0x673920,0xffcf93};
    const U hats[]={0xf5bb28,0x007558,0x1646a2,0xfdf3dd,0xd22a24};
    float z=b.w*(.018f+.004f*t+.004f*powf(t*.5f,5));
    float span=t*.5f;
    fill(b.data.begin(),b.data.end(),rgb(0x211826));
    for(int j=-40;j<=27;j++){
        float s=z*(1.f+.011f*j);
        for(int i=-56;i<=56;i++){
            int id=(i+56)*327+j*3;
            auto rd=[&](int k){return rnd(id,k);};
            float x=b.w*(.5f+.095f-.19f*span)+(i+.5f*(j%2)+.14f*(rd(0)-.5f))*s;
            float y=b.h*.58f+j*s*.756f-(x-b.w*.5f)*.25f;
            if(x< -s*4||x>b.w+s*4||y< -s||y>b.h+5*s)continue;
            float phase=i+32-64*span-.17f*j+(rd(2)-.5f)*3;
            float amp=ramp(8.8f,1.1f,abs(phase))*(rd(13)>.055f);
            float up=max(amp,rd(17)<.082f?.6f+.38f*sinf(t*12+id):0.f);
            float bright=.74f+rd(3)*.35f+.19f*amp+.09f*sinf(i*.4f+j*.37f);
            V skin=rgb(people[int(rd(5)*5)])*bright;
            V shirt=rgb(kit[int(rd(7)*12)])*bright;
            V hair=rgb(0x21171c)*(.8f+rd(8));
            float lift=s*(.14f*rd(9)+1.04f*amp+.054f*sinf(t*10+id));
            float neck=y-s*.92f-lift;
            float lean=(rd(16)-.50f)*.25f*s+.066f*s*sinf(t*6+id);
            float cx=x+lean;
            b.line(x,y-.24f*s,x,y+.25f*s,s*.39f,rgb(0x141630));
            b.line(x,y-.30f*s,cx,neck+.24f*s,.39f*s,shirt*.51f);
            b.line(x+.04f*s,y-.39f*s,cx+.05f*s,neck+.18f*s,.34f*s,shirt);
            b.line(cx-.21f*s,neck+.08f*s,cx+.2f*s,neck+.08f*s,.20f*s,shirt);
            if(rd(10)>.6f)b.line(cx,neck+.15f*s,cx+.15f*s,neck+.15f*s,.069f*s,rgb(0xfbf4ee));
            float hx=cx+.035f*s*sinf(10*t+id);
            b.oval(hx,neck-.23f*s,s*.241f,s*.306f,hair);
            b.oval(hx+.03f*s,neck-.158f*s,s*.184f,s*.24f,skin);
            b.oval(hx+.095f*s,neck-.098f*s,.076f*s,.051f*s,hair);
            if(rd(11)>.58f){
                V hat=rgb(hats[int(rd(12)*5)]);
                b.oval(hx,neck-.415f*s,s*.255f,s*.157f,hat);
                b.line(hx-.21f*s,neck-.354f*s,hx+.285f*s,neck-.31f*s,s*.038f,hat*.82f);
            }
            for(int k:{-1,1}){
                float angle=.46f+up*2.19f+.22f*(rd(22+k)-.5f)+.08f*sinf(12*t+i+k*j);
                float x0=cx+k*.274f*s,y0=neck+.083f*s;
                float ex=x0+k*.44f*s*sinf(angle),ey=y0+.495f*s*cosf(angle);
                float x1=ex+k*.54f*s*sinf(angle+.42f);
                float y1=ey+.57f*s*cosf(angle+.42f);
                b.line(x0,y0,ex,ey,.103f*s,skin);
                b.line(x0,y0,(ex*2+x0)/3,(ey*2+y0)/3,.143f*s,shirt*.93f);
                b.line(ex,ey,x1,y1,.087f*s,skin);
                b.oval(x1,y1,.118f*s,.138f*s,skin*1.19f);
            }
            // Hand-held waving Brazilian flags
            if(rd(25)<.0056f && j> -19){
                float px=x+.51f*s,py=neck-2.27f*s;
                b.line(x+.22f*s,neck+.4f*s,px,py,.043f*s,rgb(0xffefd2));
                for(int q=0;q<=48;q++){
                    float u=q/48.f,p=px+u*2.37f*s;
                    float a=.15f*s*sinf(u*8+t*9+j)+py;
                    float f=(1-abs(u*2-1))*.61f*s;
                    b.line(p,a,p,a+1.44f*s,.041f*s,rgb(0x02985d));
                    if(u>.05f&&u<.95f)b.line(p,a+.72f*s-f,p,a+.72f*s+f,.032f*s,rgb(0xffcf23));
                    if(abs(u-.5f)<.145f){
                        float d=s*sqrtf(.114f-sq(2.32f*(u-.5f)));
                        b.line(p,a+.72f*s-d,p,a+.72f*s+d,.039f*s,rgb(0x103a85));
                        b.pixel(p,a+s*(.56f+.36f*u),white,1);
                    }
                }
            }
        }
        if(j%17==9 || j==-9){
            float y=b.h*.58f+j*s*.756f;
            for(int k=0;k<2;k++)b.line(0,y+b.w*.125f-s*(.88f+.06f*k),b.w,y-b.w*.125f-s*(.88f+.06f*k),s*(k?.052f:.1f),rgb(k?0xf7e2be:0x302434));
        }
    }
}
Buffer render(int f,int w,int samples){
    int h=w*9/16;
    Buffer frame(w,h);
    int model=f<PALIO_IN?0:f<CORSA_IN?2:f<WAVE_IN?4:f<TUNNEL_IN?-1:1;
    if(shot_frame(f)<0)return frame;
    int frame0=model==0?0:model==2?PALIO_IN:model==4?CORSA_IN:model==1?TUNNEL_IN:f>=MIRROR_IN?MIRROR_IN:WAVE_IN;
    if(model<=0)samples=1;
    for(int q=0;q<samples;q++){
        Buffer b(w,h);
        float t=(f-frame0+.49f*((q+.5f)/samples-.5f))/REEL_FPS;
        if(model==-1)stand(b,t);
        else if(model==0){
            for(int j=0;j<h;j++)for(int i=0;i<w;i++)
                b.at(i,j)=macro((i+.5f)/w-.5f,(j+.5f-h*.5f)/w,t);
        }else driving(b,model,t);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            V c=b.at(i,j);
            frame.at(f>=MIRROR_IN && f<HEART_IN?w-1-i:i,j)+=c*(1.f/samples);
        }
    }
    // Warm halation, optical grain, black levels and falloff.
    float t=(f-frame0)/24.f;
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
        float u=float(i)/w-.5f,v=float(j)/h-.5f;
        V c=frame.at(i,j);
        if(model==4)c=c*V{1.05f,.91f,1.09f}+rgb(0x270748)*(.56f+.29f*u);
        if(model==-1)c=c*V{1.06f,.96f,.87f}+rgb(0xffb870)*(.29f*bell(3*(u+.41f))*bell(2*(v+.52f)));
        float k=1-.43f*u*u-.52f*v*v;
        if(model==1)k*=ramp(0,.37f,t);
        if(model==2)k*=ramp(0,.14f,t);
        float grain=(rnd(i+f*31,j)-.5f)*.032f;
        frame.at(i,j)=(c+white*grain)*k;
    }
    return frame;
}
int byte(float x){return int(clamp(x+.5f,0.f,255.f));}
void ppm(Buffer& b,const char* name){
    FILE *f=fopen(name,"wb");
    fprintf(f,"P6\n%d %d\n255\n",b.w,b.h);
    for(auto c:b.data){fputc(::byte(c.x),f);fputc(::byte(c.y),f);fputc(::byte(c.z),f);}
    fclose(f);
}
#ifdef ONLY_FRAME
int main(int argc,char **argv){
    int n=atoi(argv[1]),w=atoi(argv[2]);
    auto b=render(n,w,4);ppm(b,argv[3]);
}
#endif

#ifndef ONLY_FRAME
// Four RGB565 pixels per index. A fresh codebook per frame avoids a shared
// palette changing colour across scenes. Fixed-size records permit frame skips.
struct Block {
    V colors[4];
    float axis[6];
    int dest;
};
struct Cluster {
    int a,b,key;
    float score;
    V sum[4];
    void measure(vector<Block>& v,int lo,int hi){
        a=lo;b=hi;score=-1;
        for(V& s:sum)s={};
        double means[6]={},dev[6]={};
        for(int i=a;i<b;i++){
            for(int k=0;k<4;k++)sum[k]+=v[i].colors[k];
            for(int k=0;k<6;k++){double x=v[i].axis[k];means[k]+=x;dev[k]+=x*x;}
        }
        for(int k=0;k<6;k++){
            double err=dev[k]-means[k]*means[k]/(b-a);
            if(err>score){score=err;key=k;}
        }
        if(b-a<2)score=-10;
    }
};
void pack(Buffer& b,uint8_t* dst){
    vector<Block> v(RW*RH/4);
    for(int y=0;y<RH;y+=2)for(int x=0;x<RW;x+=2){
        int n=(y/2)*(RW/2)+x/2;
        Block &bl=v[n];bl.dest=n;
        V av{};
        for(int i=0;i<4;i++){
            int l=2*(x+i%2),k=2*(y+i/2);
            V c=(b.at(l,k)+b.at(l+1,k)+b.at(l,k+1)+b.at(l+1,k+1))*.25f;
            av+=c;
            bl.colors[i]=c;
            bl.axis[i]=dot(c,{.33f,.5f,.17f});
        }
        bl.axis[4]=(av.x-av.y)*.32f;
        bl.axis[5]=(av.z-av.y)*.32f;
    }
    Cluster q[256];q[0].measure(v,0,v.size());
    for(int j=1;j<256;j++){
        int n=0;
        for(int r=1;r<j;r++)if(q[r].score>q[n].score)n=r;
        int a=q[n].a,b=q[n].b,axis=q[n].key;
        float mean=0;
        for(int i=a;i<b;i++)mean+=v[i].axis[axis];
        mean/=b-a;
        int mid=partition(v.begin()+a,v.begin()+b,[=](const Block& p){return p.axis[axis]<mean;})-v.begin();
        if(mid==a||mid==b)mid=(a+b)/2;
        q[j].measure(v,a,mid);q[n].measure(v,mid,b);
    }
    for(int j=0;j<256;j++){
        for(int k=0;k<4;k++){
            V c=q[j].sum[k]*(1.f/(q[j].b-q[j].a));
            int p=(::byte(c.x)>>3)<<11|( ::byte(c.y)>>2)<<5|(::byte(c.z)>>3);
            dst[8*j+2*k]=p;dst[8*j+2*k+1]=p>>8;
        }
        for(int i=q[j].a;i<q[j].b;i++)dst[CODE_BYTES+v[i].dest]=j;
    }
}
int main(int argc,char **argv){
    if(argc<2)return 2;
    bool master=argc>2;int w=master?atoi(argv[2]):2*RW;
    vector<uint8_t> reel(master?0:REEL_N*FRAME_BYTES);
    #pragma omp parallel for schedule(dynamic)
    for(int f=0;f<LOGO_IN;f++){
        int id=shot_frame(f);
        if(!master&&(id<0||(f>=MIRROR_IN&&f<HEART_IN)))continue;
        int samples=f>=445&&f<=467?10:master?6:4;
        auto b=render(f,w,samples);
        if(master){
            if(f>=MIRROR_IN&&f<HEART_IN){
                float k=ramp(301,324,f);
                float zoom=1+.62f*k,iris=1-ramp(311,324,f);
                auto src=b.data;
                for(int y=0;y<b.h;y++)for(int x=0;x<w;x++){
                    int tx=int((x-w*.5f)/zoom+w*.5f),ty=int((y-b.h*.5f)/zoom+b.h*.5f);
                    b.at(x,y)=abs(y-b.h*.5f)>iris*b.h*.5f?V{}:src[ty*w+tx]*iris;
                }
            }
            char name[512];snprintf(name,sizeof name,"%s/%04d.ppm",argv[1],f);
            ppm(b,name);
        }else pack(b,&reel[id*FRAME_BYTES]);
    }
    if(master)return 0;
    FILE *out=fopen(argv[1],"wb");
    if(!out||fwrite(reel.data(),1,reel.size(),out)!=reel.size())return 1;
    printf("%d frames, %zu bytes\n",REEL_N,reel.size());
    return fclose(out)!=0;
}
#endif
