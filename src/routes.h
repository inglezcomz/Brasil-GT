/* Closed, uniform cubic B-splines. Points are measured in metres. The
   original Serra Dourada keeps its analytical shape and parametrisation. */
enum { CUPS=4, STAGES=4, ROUTES=CUPS*STAGES };
static const char *const cups[CUPS]={"SERRAS","LITORAL","INTERIOR","METROPOLE"};
static const char *const tracks[ROUTES]={
    "SERRA DOURADA","VALE DO PINHAO","PEDRA ALTA","GRACIOSA",
    "PRAIA BRAVA","ILHA DO MEL","COSTA AZUL","FAROL DA BARRA",
    "TERRA ROXA","RUA DO CAFE","VALE DO IPE","ROTA DO SOL",
    "LINHA VERDE","VIA EXPRESSA","MARGINAL","ANEL PAULISTA"
};
static const int16_t knots[ROUTES-1][12][2]={
    {{198,0},{198,129},{88,183},{-39,85},{-171,166},{-242,96},{-199,8},{-170,-108},{-88,-139},{-10,-117},{159,-140},{198,-90}},
    {{175,0},{192,144},{53,183},{-30,60},{-170,98},{-228,31},{-139,-66},{-166,-158},{15,-201},{87,-156},{63,-54},{157,-80}},
    {{215,0},{211,140},{80,195},{24,77},{-124,179},{-201,103},{-258,-60},{-120,-127},{-33,-56},{24,-148},{180,-195},{213,-103}},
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
static int route, gold_ticks;
static float course_m, map_x, map_z, map_scale;
static void init_track(void){
    if(route==0){
        for(int i=0;i<TRACK;i++){
            float t=2*PI*i/TRACK;
            tx[i]=175*cosf(t)+29*cosf(2*t);
            tz[i]=105*sinf(t)-14*sinf(2*t)+8*sinf(3*t);
        }
    }else{
        enum { N=192 };
        static float line[N+1][2],dist[N+1];
        const int16_t (*p)[2]=knots[route-1];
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
    map_x=.5f*(x0+x1);map_z=.5f*(z0+z1);map_scale=fminf(130/(x1-x0),72/(z1-z0));
    /* Standing start, no boost. Rounded to one tenth of a second. */
    gold_ticks=6*(int)ceilf(10*(.87f+course_m/(52.f+.55f*(route/4))));
}
