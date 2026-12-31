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
    band(0,0,640,158,0,.0010f,0xff23568b,0xff8fcbd8);
    band(0,158,640,77,0,.0010f,0xff8fcbd8,0xffffc27b);
    float sun=320+435*angle_wrap(.47f-view);
    if(sun>-40&&sun<680){
        for(int j=-16;j<16;j++){
            float w=sqrtf(1024-(2*j+1)*(2*j+1));
            band(sun-w,170+2*j,2*w,2,0,.0012f,0xffffe29d,0xffffefba);
        }
    }
    for(int i=0;i<19;i++){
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
            v(x,fminf(234,y),(.0014f+.0001f*layer),ridge[layer],0);
            v(x,236,(.0014f+.0001f*layer),valley[layer],i==start+33);
        }
    }
    band(0,235,640,420,0,.0010f,0xff779252,0xffcfc66b);
    material=GRASS;paper_rect(0,235,640,420,.0011f,0xffabb75a);
}
static void cockpit(int rank){
    char s[64];
    band(16,16,160,43,-10,.83f,NIGHT,0xff213653);
    band(16,16,6,43,-10,.85f,GOLD,FIRE);
    snprintf(s,sizeof s,"%02d",rank);lettering(29,23,4,s,GOLD);
    lettering(85,24,1,"POSICAO",MILK);
    snprintf(s,sizeof s,"%d/8",lap<8?lap+1:8);lettering(85,38,2,s,MILK);
    lettering(125,43,1,"VOLTA",MILK);
    band(464,16,161,44,-10,.83f,NIGHT,0xff213653);
    snprintf(s,sizeof s,"%02d:%02d.%02d",race_ticks/3600,(race_ticks/60)%60,race_ticks%60*100/60);
    lettering(480,22,2,s,MILK);
    if(best_ticks){
        snprintf(s,sizeof s,"MELHOR %02d:%02d.%02d",best_ticks/3600,best_ticks/60%60,best_ticks%60*100/60);
        lettering(477,44,1,s,GOLD);
    }else lettering(477,44,1,"SERRA DOURADA",GOLD);
    band(471,389,158,75,-19,.83f,NIGHT,0xff1d3652);
    for(int i=0;i<20;i++)
        band(475+i*7,395,5,9,-3,.88f,i<velocity*18/top_speed[selected]?(i<15?GOLD:FIRE):0xff465674,NIGHT);
    snprintf(s,sizeof s,"%03d",(int)(velocity*3.6f));lettering(478,414,5,s,MILK);
    lettering(572,434,1,"KM/H",GOLD);
    band(15,417,144,47,-10,.83f,NIGHT,0xff203753);
    lettering(24,427,1,"NITRO",MILK);
    for(int i=0;i<3;i++)band(66+i*26,425,22,10,-4,.88f,i<nitro?0xff67ffef:0xff485677,NIGHT);
    lettering(21,446,1,"TANQUE",MILK);
    band(62,446,77,6,-2,.86f,0xff45536a,0xff45536a);
    band(62,446,.77f*fuel,6,-2,.88f,fuel<20?FIRE:GOLD,fuel<20?FIRE:GOLD);
    if(last_ticks&&race_ticks-split_start<150&&!finished){
        band(219,20,205,31,-8,.83f,NIGHT,NIGHT);
        snprintf(s,sizeof s,"VOLTA %02d:%02d.%02d",last_ticks/3600,last_ticks/60%60,last_ticks%60*100/60);
        lettering(232,28,2,s,last_ticks==best_ticks?GOLD:MILK);
    }
}
static void showroom(void){
    band(25,25,352,69,-18,.81f,NIGHT,0xff203651);
    band(383,25,13,69,-18,.81f,GOLD,FIRE);
    band(402,25,7,69,-18,.81f,FIRE,FIRE);
    lettering(38,37,6,"BRASIL",MILK);lettering(286,37,6,"GT",GOLD);
    lettering(37,84,1,"SERRA DOURADA   /   GRANDE PREMIO   /   08 VOLTAS",MILK);
    band(28,381,597,79,-18,.82f,NIGHT,0xff203651);
    band(28,381,597,3,-1,.84f,GOLD,FIRE);
    const char *series[]={"1987   1.8","1959   1200","1996   1.0","2000   1.0","1994   1.0","1995   1.3"};
    lettering(38,393,3,names[selected],MILK);
    lettering(39,419,1,series[selected],GOLD);
    for(int i=0;i<6;i++)band(35+i*27,432,22,i==selected?14:7,-3,.87f,palette[i],palette[i]);
    const float stats[]={top_speed[selected]/60,acceleration[selected]/12,grip[selected]};
    const char *labels[]={"VELOCIDADE","ARRANCADA","ADERENCIA"};
    for(int i=0;i<3;i++){
        lettering(229,400+i*17,1,labels[i],MILK);
        band(298,400+i*17,92,8,-3,.85f,0xff425672,0xff425672);
        band(298,400+i*17,92*stats[i],8,-3,.87f,GOLD,FIRE);
    }
    lettering(418,404,2,menu?"START CORRER":"START GARAGEM",GOLD);
    lettering(417,428,1,"D PAD TROCA O CARRO",MILK);
    lettering(417,442,1,"ANALOGICO GIRA  L ELEVA",MILK);
}
