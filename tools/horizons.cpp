// Horizon painter for the Dreamcast disc. Offline only. Coordinates wrap
// around the cylinder. Output is two 1024x256 RGB565 panels per circuit.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <cassert>
using namespace std;
using C=uint32_t;
const int W=2048,H=256;
const double pi=3.141592653589793;
static C canvas[H][W];
static unsigned seed;
int rnd(int n){seed=seed*1664525u+1013904223u;return (seed>>8)%n;}
C mix(C a,C b,double f){
    f=clamp(f,0.,1.); C c=0;
    for(int k=0;k<=16;k+=8)c|=(int)(((a>>k)&255)*(1-f)+((b>>k)&255)*f+.5)<<k;
    return c;
}
void pt(int x,int y,C c){if(unsigned(y)<H)canvas[y][x&(W-1)]=c;}
void box(int x,int y,int w,int h,C c){
    for(int j=max(0,y);j<min(H,y+h);j++)for(int i=x;i<x+w;i++)pt(i,j,c);
}
void line(int x,int y,int a,int b,C c,int r=1){
    double n=max(1,max(abs(a-x),abs(b-y)));
    for(int i=0;i<=n;i++)box(round(x+(a-x)*i/n),round(y+(b-y)*i/n),r,r,c);
}
void oval(int x,int y,int w,int h,C c){
    for(int i=-h;i<=h;i++){
        int a=int(w*sqrt(max(0.,1.-i*i/(h*h+.01))));
        box(x-a,y+i,2*a+1,1,c);
    }
}
struct Palette{C top,mid,low,cloud,far,ridge,land,sea;};
static const Palette palettes[]={
 {0x10366b,0x6599cb,0xffb979,0xffdbac,0xc58478,0x794e61,0x363755,0x588297}, // Guaíba
 {0x0b4e9d,0x39b9de,0xffecd0,0xfffcdb,0x7ab7b6,0x41799c,0x215470,0x1c91ad},
 {0x254f95,0x9ed8de,0xffe887,0xfff3ce,0xaaa987,0x5d9190,0x28535a,0x3a8c8e},
 {0x152b62,0xb373af,0xffb568,0xffbcac,0x927093,0x5c5687,0x283956,0x486288},
 {0x00589a,0x53bad5,0xffe5b2,0xfff0ce,0x88acb2,0x50879c,0x204662,0x218da3},
 {0x243f83,0x80bad2,0xffd38d,0xfff5cf,0x9ba7ac,0x4b787a,0x2c5147,0x498473},
 {0x13397d,0x4caacd,0xffdb88,0xfff3c7,0xb39c7e,0x797960,0x32534a,0x4f8471},
 {0x091734,0x352e72,0xff785c,0xee8899,0xa34f76,0x513f70,0x1a254a,0x444d87},
 {0x195594,0x68c5df,0xffe6a8,0xfff8d9,0x9fa4a1,0x567c72,0x315a4a,0x3b8075},
 {0x253881,0xf18565,0xffcf72,0xffc27c,0xd1815b,0xb05545,0x482f44,0x80655e},
 {0x24488c,0x9bcbd7,0xffda8a,0xffedbb,0xa1a495,0x52777e,0x2d535a,0x498588},
 {0x102759,0x5d76af,0xf19a87,0xf7bb9e,0x9e7186,0x6a5779,0x2b3759,0x565c87},
 {0x0b4b8a,0x36b7cb,0xffdea0,0xffecb9,0x8caba3,0x507f8c,0x284e62,0x217e8b},
 {0x0046a1,0x35bce4,0xe2fff3,0xffffe9,0x91dbd7,0x579eb6,0x166f87,0x00b9b1},
 {0x512d76,0xe5696b,0xffcc70,0xffbd7e,0xd88263,0x994567,0x45294d,0xa95263},
 {0x152675,0x7161b3,0xff9d87,0xffbba7,0xab7295,0x725887,0x2d345f,0x535697}
 ,{0x153f78,0x79c3ce,0xffd29d,0xffedcf,0x7a9ca1,0x406b78,0x1c4141,0x347e83}
};
Palette p;
int id,sun;
bool dusk;
const C cream=0xffebbe,light=0xffffef;
void sky(){
    dusk=id==7||id==11||id==3||id==14||id==15||id==0||id==9;
    sun=915+id*31%52;
    int sy=dusk?182:156,sr=dusk?26:20;
    for(int y=0;y<H;y++){
        C color=y<152?mix(p.top,p.mid,y/152.):mix(p.mid,p.low,(y-152)/88.);
        box(0,y,W,1,color);
        int gl=124;
        if(abs(y-sy)>gl)continue;
        for(int x=-gl;x<=gl;x++){
            double d=hypot(x,y-sy);
            if(d>gl)continue;
            double glow=pow(1-d/gl,3);
            pt(sun+x,y,d<=sr?mix(light,0xffce67,(y-sy+sr)/(2.65*sr)):mix(color,0xffdc90,glow*.88));
        }
    }
    if(id==7||id==15||id==3||id==11)
        for(int i=0;i<380;i++){int x=rnd(W),y=rnd(145);pt(x,y,mix(canvas[y][x],light,.13+.55*rnd(10)/10.));}
    // Backlit trade-wind clouds with softened bases and broken wisps.
    for(int n=0;n<57;n++){
        int x=rnd(W),y=64+rnd(154),w=19+rnd(121),h=4+rnd(18);
        if(abs(x-sun)<85&&y>sy-20)continue;
        if(y>188)h/=2;
        C base=mix(canvas[y][x],p.cloud,.38+rnd(30)*.01),rim=mix(p.cloud,light,dusk?.05:.5);
        for(int i=-w;i<=w;i++){
            double t=i*1./w;
            double m=.62+.22*sin(8*t+n)+.19*cos(15*t+n*5)+.08*sin(40*t+n)+.05*cos(81*t);
            int a=max(0,int(h*m*(1.-t*t)));
            for(int j=0;j<a;j++)pt(x+i,y-j,mix(base,rim,.7*pow((j+1.)/a,3)));
        }
        for(int i=0;i<6;i++)box(x-w+rnd(w*2),y+rnd(5),4+rnd(w/2),1,mix(base,rim,.6));
    }
    for(int n=0;n<3;n++)
    for(int x=0;x<W;x++){
        double a=2*pi*x/W,phase=id*3+n*5;
        double rough=sin(a*5+phase)+.45*cos(a*12-n)+.2*sin(a*32+phase)+.09*cos(a*75+phase);
        int amp=id==5?31:id==3||id==4?17:id==13||id==15||id==12?3:9;
        int top=int(219+n*10-amp*rough*(1-.23*n)+rnd(3));
        if(id==9&&n==1)top=175+int(8*rough)+(sin(a*9)>.35?29:0);
        C col=n==0?p.far:n==1?p.ridge:p.land;
        for(int y=top;y<250;y++)pt(x,y,mix(col,p.low,.29*(y-top)/max(1,250-top)));
        if(id==9&&n==1&&top<193){
            box(x,top,1,3,0xffab5d);
            box(x,top+3,1,rnd(29),mix(col,0x663444,rnd(7)*.08));
        }
    }
}
void shrub(int x,int y,int r,C c){
    for(int i=0;i<5;i++)oval(x+rnd(2*r)-r,y-rnd(r),r/2+1,r/2+1,i?c:mix(c,p.low,.4));
}
void palms(int x,int y,int h,C col){
    int b=x+h/6;
    line(x,y,b,y-h,col,2);line(x+1,y,b+1,y-h,p.ridge);
    for(int k=-1;k<2;k+=2)for(int j=0;j<4;j++){
        int w=h*(4+j)/16;
        for(int i=0;i<w;i++){
            float t=i*1.f/w;
            int v=y-h+(j-2)*i*.49+sin(pi*t)*(-h*.11);
            line(b+i*k,v,b+i*k-k,v+1+rnd(3),col);
        }
    }
}
void city(int start,int end,int high,int base=244){
    for(int layer=0;layer<2;layer++)for(int x=start;x<end;){
        int w=6+rnd(13),h=8+rnd(high)/(layer+1);
        if(x+w>=end)break;
        C shade=mix(p.land,p.ridge,layer?.13:.6);
        C front=mix(shade,p.low,(dusk?.04:.21)+rnd(41)*.01);
        int y=base-h;
        box(x,y,w,h,shade);box(x,y,w*2/3,h,front);
        box(x+2,y-2,w/2,2,shade);
        if(rnd(4)==1){box(x+3,y-7,1,7,shade);pt(x+3,y-7,0xff8856);}
        bool strip=rnd(3)==1;
        for(int j=y+3;j<base-2;j+=4){
            if(strip)box(x,j,w,1,shade);
            for(int i=x+1;i<x+w-2;i+=3){
                C c=dusk?mix(cream,0xff9933,rnd(4)*.2):mix(shade,0x86def1,rnd(4)*.11);
                if(!rnd(4))c=dusk?shade:cream;
                else if(dusk&&rnd(2))continue;
                box(i,j,2,1+rnd(2),c);
            }
        }
        x+=w+rnd(8);
    }
}
void bridge(int x,int y,int w,int h){
    C c=p.land;
    for(int j=-1;j<2;j+=2){
        int a=x+j*w/2;
        box(a-4,y-h,8,h+12,c);box(a-1,y-h+4,2,h-7,p.ridge);
        box(a-5,y-h-1,10,2,cream);
        for(int i=0;i<h-6;i+=7)line(a-3,y-h+3+i,a+3,y-h+8+i,p.ridge);
        for(int i=0;i<w/2;i++){
            int dh=6+(h-6)*pow(i*2./w,2);
            box(x+i*j,y-dh,1,2,c);
            if(i%7==0){box(x+i*j,y-dh,1,dh,c);pt(x+i*j,y-dh-1,cream);}
        }
        line(a,y-h,a+j*w/2,y-1,c,2);
    }
    box(x-w,y,w*2,4,c);box(x-w,y,w*2,1,cream);
    for(int i=x-w;i<x+w;i+=6)line(i,y+3,i+3,y+6,c);
}
void houses(int x,int end,int base,int size){
    C fac[]={0xe66243,0xffbb40,0x5eb9bf,0xffdbc0,0xe48968,0x8eb47b,0xf2b646};
    for(;x<end;){
        int w=size+rnd(6),h=w+4+rnd(w),y=base-h;
        C shade=fac[rnd(7)];if(dusk)shade=mix(shade,p.land,.25);
        box(x,y,w,h,shade);box(x,y,2,h,cream);box(x,y,w,2,cream);
        box(x,y-3,w,3,0x9d4538);
        for(int i=x+4;i<x+w-3;i+=6)for(int j=y+4;j<base-5;j+=9){
            box(i-1,j,5,7,cream);box(i,j,3,6,p.land);box(i-1,j+5,5,1,p.ridge);
        }
        box(x+w/2-2,base-7,5,7,p.land);
        x+=w;
    }
}
void vanes(int x,int y,int r){
    C c=mix(p.land,p.low,.25);
    box(x-1,y,3,2*r,c);
    for(int k=0;k<3;k++){
        float a=(k*2*pi/3)-.35;
        line(x,y,x+cos(a)*r,y+sin(a)*r,c,2);
    }
    oval(x,y,3,3,cream);
}
void coast(int x,int y,int s){
    for(int i=-s;i<=s;i++){
        int a=round(y+15.*i*i/(s*s)+rnd(3));
        box(x+i,a,1,255-a,mix(p.land,p.ridge,rnd(5)*.08));
    }
}
void landmarks(){
    // Cityscape strips deliberately leave gaps for the water, landmarks and sun.
    if(id!=5&&id!=9&&id!=6){
        city(110,441,37);city(610,780,45);city(1450,1790,51);
        city(820,917,dusk?32:41);city(1225,1400,49);
    }
    int x=1130;
    switch(id){
    case 0: // Usina do Gasômetro
        city(968,1090,42);
        box(x-49,213,89,32,0xeaa568);box(x-38,207,59,6,0xa65545);
        for(int i=0;i<10;i++){
            int u=x-45+i*8;box(u,222,5,20,0x6a4050);oval(u+2,222,2,3,0x6a4050);
            box(u,225,5,1,cream);
        }
        for(int i=0;i<94;i++){int w=4+i/22;box(x+19-w,144+i,w*2,1,0xb25739);box(x+19-w,144+i,3,1,0xffb464);}
        box(x+13,142,12,4,0x763c3e);box(x+14,142,11,1,cream);
        bridge(432,231,120,30);
        break;
    case 1: // Boardwalk, wheel and coaster
        for(int i=-141;i<143;i++){
            int y=213+16*cos(i*.054)+6*sin(i*.114);
            box(x+i,y,1,3,0xdb4129);
            if(i%7==0)line(x+i,y+3,x+i,243,p.land);
        }
        for(int a:{-1,1})line(x,191,x+28*a,244,cream,4);
        for(int i=0;i<24;i++){
            double a=i*pi/12,da=pi/12;
            int u=x+int(cos(a)*49),v=191+int(sin(a)*49);
            line(x,191,u,v,light);
            line(u,v,x+cos(a+da)*49,191+sin(a+da)*49,0xbd3745,2);
            if(i%2==0){box(u-4,v-2,8,7,i%4?0xf5472e:0xffb72b);box(u-3,v,6,2,p.land);}
        }
        oval(x,191,6,6,0xf9af2f);break;
    case 2: // Lago Igapó and curved dam, towers of Londrina
        city(977,1224,78);
        for(int i=0;i<228;i++){
            int y=229+int(7*sin(i*.014));box(991+i,y,1,3,cream);
            if(i%12==0)box(991+i,y,3,249-y,p.land);
        }
        for(int i=0;i<9;i++)palms(1015+i*19,242,16+rnd(22),p.land);
        break;
    case 3: // Hercílio Luz
        city(954,1038,40);bridge(1090,221,166,71);
        for(int i=0;i<22;i++)pt(1007+i*8,218,light);
        break;
    case 4: // Pedra da Gávea and the lagoon
        for(int i=-109;i<128;i++){
            int y=146+max(0,abs(i+10)-21)*2+rnd(3);
            if(i<-32)y+=i+32;
            box(x+i,y,1,245-y,mix(p.ridge,p.land,clamp((i+18)*.024+rnd(5)*.035,.12,.89)));
            if(y<196)box(x+i,y,1,3,0x94aba5);
        }
        city(938,1081,43);city(1178,1290,44);break;
    case 5: // Ibitipoca quartzite ledges, waterfall
        for(int j=-150;j<142;j++){
            int h=int(44+24*cos(j*.041)+9*cos(j*.09)+rnd(4));
            int l=x+j;h=min(h,8+(150-abs(j))*2);
            box(l,245-h,1,h,0x664d45);
            for(int k=1;k<5;k++)box(l,245-h*k/5,1,4+rnd(7),mix(0x974c34,0xecc587,.14*k+.04*rnd(4)));
            box(l,243-h,1,7,p.land);
            if(j>=0&&j<9)box(l,246-h,1,h,mix(0x6ecbce,light,rnd(5)*.22));
        }
        for(int j=0;j<22;j++)oval(x+5+rnd(26)-13,242+rnd(6),rnd(6)+1,4,cream);
        break;
    case 6: // Vale do Mogi, tiled roofs and farm silos
        for(int j=0;j<3;j++){
            int a=x-15+24*j;
            box(a,189,20,55,0xc4a483);box(a+3,189,10,55,0xfbe9c2);
            for(int i=0;i<12;i++)box(a+i,189-i,22-2*i,1,0xbd5737);
            for(int i=0;i<6;i++)box(a,190+i*9,20,1,0x9c8160);
        }
        houses(982,1110,240,12);
        vanes(1200,188,31);break;
    case 7: // São Paulo skyline + urban antenna masts
        city(928,1234,78);
        for(int l:{1010,1090,1155}){
            int y=116+rnd(26);
            for(int s:{-1,1})line(l+s*6,207,l,y,p.land,2);
            for(int k=y+8;k<182;k+=12)box(l-2,k,6,2,0xff5a49);
            box(l-5,176,12,4,cream);pt(l,y-1,light);
        }
        break;
    case 8: // Cerrado and railway
        for(int i=0;i<7;i++){
            int a=986+i*33;box(a,221,31,17,0x893d28);box(a,219,31,3,p.land);
            for(int j=0;j<4;j++)box(a+3+7*j,224,4,6,cream);
            box(a+3,238,24,3,p.land);
        }
        for(int i=0;i<9;i++){int a=970+rnd(233),y=170+rnd(42);
            box(a-2,y,5,242-y,p.land);shrub(a,y,16,i%2?0xf5ae22:0xb9406e);}
        break;
    case 9: // Chapada dos Guimarães, exposed red strata
        for(int j=-130;j<=130;j++){
            int y=146+int(6*sin(j*.054))+rnd(4)+max(0,abs(j-8)-58)/2;
            if(j>25&&j<34)y+=16; y=max(y,235-(130-abs(j))*3);
            box(x+j,y,1,249-y,mix(0xa63c36,0xe78343,rnd(33)*.01+(j<31?.43:0)));
            box(x+j,y,1,6,p.land);box(x+j,y+7,1,3,0xfca451);
            box(x+j,y+25,1,rnd(6)+2,0x8b3336);
        }
        break;
    case 10: // Goiânia parks and Art Déco station clock
        city(967,1224,64);
        box(x-75,217,150,25,0xe9a854);
        for(int j=0;j<17;j++)box(x-70+j*8,224,5,18,p.land);
        box(x-15,186,30,56,cream);box(x-12,180,24,62,0xf1ac56);
        box(x-8,210,16,32,0x873e37);oval(x,195,9,9,p.land);oval(x,195,7,7,light);
        line(x,195,x+3,193,p.land,2);line(x,195,x,189,p.land);
        break;
    case 11: // Eixo monumental, mirrored Congress domes
        for(int b:{x-23,x-2}){
            box(b,144,17,87,0xffdfb7);box(b+5,144,12,87,0x465074);
            for(int i=0;i<20;i++)box(b+5,147+i*4,12,1,0x7486a0);
        }
        for(int i=-30;i<=30;i++){
            int a=sqrt(900-i*i)*.60;
            box(x-65+i,223-a,1,a,cream);box(x+54+i,202,1,a,cream);
        }
        box(x-109,222,220,5,light);box(x-109,227,220,14,p.land);
        for(int i=-106;i<106;i+=8)box(x+i,227,2,14,cream);
        break;
    case 12: // Recife Antigo, riverfront, towers and bridges
        city(945,1041,51);houses(972,1220,236,19);
        for(int j:{-1,1}){
            int a=x+j*17;
            box(a-8,177,16,55,0xffecaf);box(a-3,181,6,13,p.land);
            for(int i=0;i<16;i++)box(a-i/2,161+i,1+i,1,0x207e74);
            box(a-9,194,18,2,0xda7d53);line(a,155,a,161,p.land);line(a-2,157,a+2,157,p.land);
        }
        for(int i=-16;i<=16;i++)box(x+i,182+abs(i),1,47-abs(i),0xffd683);
        oval(x,199,4,4,p.land);
        for(int n=0;n<8;n++){
            int a=920+27*n;box(a,228,27,15,0x8e4736);
            oval(a+13,242,11,10,p.sea);box(a,226,27,2,cream);
        }
        break;
    case 13: // Low reef and coconut groves, Maceió
        city(1033,1188,52);
        for(int i=0;i<17;i++)palms(1012+i*12,240,22+rnd(45),p.land);
        coast(1130,231,170);break;
    case 14: // Farol da Barra, Fort Santo Antônio
        city(930,1040,54);coast(x,226,105);
        box(x-54,211,105,20,0x823936);box(x-55,209,106,5,cream);
        for(int i=0;i<11;i++)box(x-47+i*9,218,5,7,p.land);
        for(int i=0;i<78;i++){
            int w=8+i/14;
            box(x-w,134+i,w*2,1,(i/16)%2?p.land:cream);
            box(x+w-4,134+i,4,1,(i/16)%2?0x302438:0xc2724c);
        }
        box(x-13,131,26,5,p.land);box(x-7,118,14,13,0xffeb96);
        for(int i=-7;i<=7;i+=6)box(x+i,118,2,14,p.land);
        for(int i=0;i<=8;i++)box(x-i,110+i,2*i+1,1,0xa32931);
        box(x,103,1,9,p.land);
        break;
    case 16: // Jardim Botânico: iron and glass, with araucárias.
        city(944,1073,42);
        for(int j=-1;j<=1;j++){
            int u=x+j*42,v=202+abs(j)*11,r=j==0?25:19;
            oval(u,v,r,r,cream);oval(u,v,r-2,r-2,0x68b0b4);
            for(int i=-r+3;i<r;i+=6)box(u+i,v-int(sqrt(r*r-i*i)),1,int(sqrt(r*r-i*i)),cream);
            box(u-r,v,2*r,245-v,0x629299);
            for(int i=u-r;i<u+r;i+=5)box(i,v,2,245-v,cream);
            box(u-r-2,v,2*r+4,3,cream);box(u-r,v+13,2*r,2,cream);box(u-1,v-r-6,2,6,p.land);
        }
        for(int l:{984,1021,1208,1238}){
            int y=148+rnd(47);box(l-1,y,3,245-y,p.land);
            for(int j=0;j<10;j++){
                int u=l+rnd(49)-24,v=y+rnd(12);
                line(l,y+29,u,v,p.land,2);oval(u,v,11,4,p.land);
            }
        }
        break;
    case 15: // Fortaleza, Ponte dos Ingleses, coastal towers
        city(965,1140,70);
        for(int j=0;j<23;j++)box(998+j*11,225,3,23,p.land);
        box(991,221,258,5,0x333051);
        for(int j:{1048,1192}){
            for(int i=-22;i<=22;i++)box(j+i,198+abs(i)/2,1,12-abs(i)/2,0xec6844);
            box(j-15,210,3,12,cream);box(j+15,210,3,12,cream);
        }
        for(int j=0;j<6;j++){box(1014+j*39,207,1,15,p.land);oval(1014+j*39,206,2,2,cream);}
        break;
    }
    for(int i=0;i<W;i+=2+rnd(7)){
        if(i>935&&i<1246&&id!=5&&id!=8&&id!=9)continue;
        shrub(i,244,4+rnd(7),mix(p.land,0x235854,rnd(5)*.09));
    }
    for(int i=0;i<W;i+=5)if(rnd(3)>0)box(i,243,2+rnd(4),1,dusk?0xffbb68:p.ridge);
    for(int y=244;y<H;y++){
        box(0,y,W,1,mix(p.sea,p.low,(255-y)*.023));
        for(int i=0;i<250;i++){
            int a=rnd(W);
            box(a,y,1+rnd(16),1,mix(p.sea,canvas[242-(y-244)*3][a],.6));
        }
        for(int i=0;i<7;i++)box(sun+rnd(70)-39,y,rnd(22),1,mix(p.sea,cream,.18+rnd(75)*.01));
    }
}
using Word=uint16_t;
void push(vector<Word>&v,C c){v.push_back(((c>>8)&0xf800)|((c>>5)&0x7e0)|((c>>3)&31));}
void encode(FILE *f){
    vector<Word> pic,packed,run;
    for(int side=0;side<2;side++)for(int y=0;y<H;y++)for(int x=0;x<1024;x++)push(pic,canvas[y][x+1024*side]);
    auto flush=[&](){if(!run.empty()){
        packed.push_back(run.size());packed.insert(packed.end(),run.begin(),run.end());run.clear();}};
    for(unsigned i=0;i<pic.size();){
        int count=1;
        while(count<32767&&i+count<pic.size()&&pic[i+count]==pic[i])count++;
        if(count>=3){flush();packed.push_back(0x8000|count);packed.push_back(pic[i]);i+=count;}
        else{run.push_back(pic[i++]);if(run.size()==32767)flush();}
    }
    flush();uint32_t n=packed.size();
    fwrite(&n,4,1,f);fwrite(packed.data(),2,n,f);
}
//ATLAS
// ARGB4444 roadside atlas. Trunks, lit branches and leaves are baked into
// localized sprites. Foreground motion still comes from 3D projection.
void clump(int x,int y,int r,C shade,C sunlit){
    oval(x,y,r,r*3/4,shade);
    for(int i=0;i<r*4;i++){
        int a=rnd(r*2)-r,b=rnd(r*2)-r;
        if(a*a+b*b*1.3>r*r)continue;
        double t=clamp(.48-(b+.45*a)*.4/r+rnd(57)*.01-.27,0.,1.);
        oval(x+a,y+b,1+rnd(5),1+rnd(4),mix(shade,sunlit,t));
    }
}
void plant(int tile){
    int x=(tile%4)*128,y=(tile/4)*128;
    int a=x+64,b=y+124;
    if(tile==0||tile==6){
        int c=a+(tile==0?12:-14),d=b-85;
        line(a-3,b-5,c,d,0x693929,6);line(a-3,b-6,c-1,d,0xe59852,3);
        for(int k=0;k<14;k++){
            float t=k/14.f*2*pi;
            int w=cos(t)*46;
            C col=k%3==0?0x50a742:k%3==1?0x15543f:0x267843;
            for(int j=0;j<36;j++){
                float u=j/36.f;
                int h=d-22*sin(u*pi)+u*(6+sin(t)*23);
                int l=c+u*w,v=sin(pi*u)*12;
                line(l,h,l+cos(t)*v/2,h+v,k%2?col:mix(col,0x96b73b,rnd(20)*.01));
                pt(l,h,0x89ad39);
            }
        }
        oval(c,d+3,4,5,0x824c27);
        clump(a,b-5,5,0x225033,0x82963c);
    }else if(tile==4){
        box(a-3,b-87,6,87,0x603932);box(a-3,b-87,2,87,0xbc7c4b);
        for(int k=0;k<21;k++){
            int l=a+rnd(91)-46,h=y+14+rnd(19);
            line(a,b-44,l,h+10,0x3e3428,2);line(l,h+10,l,h,0x284535,2);
            clump(l,h,10,0x143932,0x429057);
        }
    }else{
        C dark[]={0,0x0e4b3d,0x862234,0x95471e,0,0x1d583c,0,0x13523c};
        C lit[]={0,0x96c34a,0xff96ae,0xffdf39,0,0x76ad30,0,0xa0cd6e};
        if(tile!=7){
            line(a-4,b-9,a-1,b-65,0x50362d,9);line(a-5,b-5,a-2,b-66,0x8d5838,4);
            for(int j=-2;j<=2;j++)line(a-2,b-38+j*4,a-3+21*j,b-67,0x603826,5);
        }
        for(int j=0;j<27;j++){
            int dx=rnd(80)-40;
            int yy=tile==7?b-15-rnd(18):y+29+dx*dx/76+rnd(27);
            clump(a+dx,yy,10+rnd(10),dark[tile],lit[tile]);
            if(tile==5)for(int i=0;i<5;i++)oval(a+dx+rnd(17)-9,yy+rnd(20)-9,1,2,0xff9130);
        }
    }
}
void atlas(FILE *f){
    fill_n(&canvas[0][0],W*H,0);
    seed=448;for(int j=0;j<8;j++)plant(j);
    for(int y=0;y<256;y++)for(int x=0;x<512;x++){
        C c=canvas[y][x];
        Word out=!c||x%128<2||x%128>=126||y%128<2||y%128>=126?0:0xf000|((c>>12)&0xf00)|((c>>8)&0xf0)|((c>>4)&15);
        fwrite(&out,2,1,f);
    }
    vector<Word> pic;
    const C shirts[]={0xffbc16,0x19a95e,0xeff8ee,0xfa3930,0x195293,0xffc114,0xf3eee8,0x42d4cb,0xf05729};
    const C skin[]={0xffbd86,0xd58259,0x995034,0x763823};
    for(int k=0;k<2;k++){
        seed=77515;
        for(int y=0;y<64;y++)box(0,y,128,1,y%7?0x102335:0x496379);
        for(int j=0;j<8;j++)for(int i=0;i<23;i++){
            int x=3+i*5+(j%2)+(i>10?9:0),y=j*7+7+rnd(3);
            C a=shirts[rnd(9)],b=skin[rnd(4)];
            bool up=(i+j+k*2)%5<3;
            y-=up?2:0;
            box(x-2,y,4,6,a);box(x-2,y,1,5,mix(a,0xffffff,.4));
            if(up){line(x-1,y,x-3,y-3,b);line(x+1,y,x+3,y-3,b);}
            box(x-1,y-2,2,2,b);box(x-1,y-3,3,1,rnd(3)?0x3e241b:a);
        }
        for(int y=0;y<64;y++)for(int x=0;x<128;x++)push(pic,canvas[y][x]);
    }
    fwrite(pic.data(),2,pic.size(),f);
    // Fans in the front rows. A turn of the head and two arm positions.
    fill_n(&canvas[0][0],W*H,0);
    for(int j=0;j<8;j++)for(int k=0;k<2;k++){
        int x=j*32+16,y=64*k+9;
        C cloth=shirts[j],shade=mix(cloth,0x112639,.48),person=skin[(j*5+2)%4];
        C hair=j==2?0x7e3419:0x221b2c;
        // Arm silhouettes, always leaving a transparent border between poses.
        for(int s:{-1,1}){
            int u=x+s*10,h=k?y+4:y+30;
            line(x+s*6-2,y+15,u-2,h,shade,4);
            line(u-1,h,x+s*12-1,k?y-6:y+22,person,3);
            oval(x+12*s,k?y-5:y+22,2,2,person);
            line(x+s*3-2,y+13,u-2,k?y+9:y+21,cloth,5);
        }
        int b=k?-2:1;
        box(x-7,y+13+b,15,22,shade);box(x-6,y+12+b,12,20,cloth);
        box(x-5,y+14+b,2,13,mix(cloth,light,.5));box(x-3,y+7+b,6,7,person);
        oval(x,y+6+b,5,6,hair);oval(x,y+7+b,4,5,person);
        box(x-4,y+1+b,9,3,hair);box(x-2,y+6+b,1,1,hair);box(x+2,y+6+b,1,1,hair);
        box(x-1,y+9+b,3,1,k?light:hair);
        if(j%2){box(x-5,y+b,10,4,cloth);box(x-7,y+3+b,12,1,shade);}
        box(x-7,y+34+b,15,7,0x183555);
        for(int s:{-1,1}){
            box(x+s*5-3,y+37+b,6,13,0x243c5b);
            box(x+s*5-3,y+49+b,7,3,0xf7f2da);
        }
    }
    for(int y=0;y<128;y++)for(int x=0;x<256;x++){
        C c=canvas[y][x];
        Word out=!c?0:0xf000|((c>>12)&0xf00)|((c>>8)&0xf0)|((c>>4)&15);
        fwrite(&out,2,1,f);
    }
}
int main(int argc,char**argv){
    if(argc<2)return 1;
    FILE *f=fopen(argv[1],"wb");if(!f)return 1;
    for(id=0;id<17;id++){
        p=palettes[id];seed=1171+id*53;
        sky();landmarks();encode(f);
        if(argc==3){
            char file[256];snprintf(file,sizeof file,"%s/%02d.ppm",argv[2],id);
            FILE *o=fopen(file,"wb");assert(o);fprintf(o,"P6\n480 214\n255\n");
            for(int j=42;j<H;j++)for(int i=784;i<1264;i++)
                for(int k=16;k>=0;k-=8)fputc((canvas[j][i]>>k)&255,o);
            fclose(o);
        }
    }
    atlas(f);printf("17 panoramas, %ld bytes\n",ftell(f));return fclose(f);
}
