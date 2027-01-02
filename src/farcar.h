/* Beyond the second grid row a car occupies only a few dozen pixels.
   The player and close rivals use the original detailed bodywork. */
static void farcar(int model,float reach){
    float end=reach-.12f,top=model==1?1.49f:1.37f;
    float back=model>=8?.76f:model==1?.62f:1.28f;
    float face_z=model>=8?1.17f:1.43f;
    uint32_t c=palette[model];
    float p[4][4][3];
    for(int j=0;j<4;j++)for(int i=0;i<4;i++){
        float half=j==3?.61f:.8f;
        p[j][i][0]=i&1?half:-half;
        p[j][i][1]=j==0?.14f:j==1?.82f:j==2?.86f:top;
        p[j][i][2]=i<2?(j==3?-back:j==2?-face_z:-end):(j==3?.54f:j==2?1.12f:end);
    }
    for(int row=0;row<3;row++){
        uint32_t color=row==2?0xff20324a:c;
        int edge[]={0,1,3,2,0};
        for(int j=0;j<4;j++){
            int a=edge[j],b=edge[j+1];
            face(p[row][a],p[row][b],p[row+1][a],p[row+1][b],color);
        }
    }
    face(p[3][0],p[3][1],p[3][2],p[3][3],c);
    for(int s=-1;s<=1;s+=2){
        float u=.44f*s,v=.795f*s,z=-end-.021f;
        float a[]={u,.52f,z},b[]={v,.52f,z},d[]={u,.78f,z},e[]={v,.78f,z};
        face(a,b,d,e,0xffed1823);
        for(int w=1;w<=2;w++){
            float t=wheels[model][w],x=.817f*s;
            float e0[]={x,0,t-.28f},e1[]={x,0,t+.28f},e2[]={x,.53f,t-.28f},e3[]={x,.53f,t+.28f};
            face(e0,e1,e2,e3,0xff212232);
        }
    }
    float z=-end-.03f;
    float l[]={-.77f,.16f,z},r[]={.77f,.16f,z},a[]={-.77f,.35f,z},b[]={.77f,.35f,z};
    face(l,r,a,b,0xff141e31);
    float f[]={-.24f,.38f,z},g[]={.24f,.38f,z},h[]={-.24f,.54f,z},i[]={.24f,.54f,z};
    face(f,g,h,i,0xffe8e7d9);
}
