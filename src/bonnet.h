/* The hood view reuses the selected car's actual sheet metal. Place the
   lens just behind the windshield, pitch gently under braking, and draw
   the nearby panels in the depth interval between world and HUD. */
static uint32_t bonnet_light(uint32_t rgb,float amount){
    int r=(rgb>>16)&255,g=(rgb>>8)&255,b=rgb&255;
    r+=(int)((255-r)*amount*.77f);
    g+=(int)((255-g)*amount*.94f);
    b+=(int)((255-b)*amount);
    return 0xff000000u|(r<<16)|(g<<8)|b;
}
static float bonnet_eye(void){
    static const float eye[CARS]={1.39f,1.39f,1.35f,1.34f,1.36f,1.34f,1.41f,1.40f,1.47f,1.42f};
    return eye[selected];
}
static void bonnet(void){
    float lean=kd.turn*clamp(velocity*.26f,0,12);
    float pitch=(braking?4:turbo_left>0?-2:0)+.75f*sinf(race_ticks*.31f)*velocity/60.f;
    /* Shared pencil grain and a soft sky highlight over the actual folds. */
    float sun=.5f+.5f*sinf(cam_heading+1.4f);
    int paint=CAR0+selected;
    use_material(paint);
    for(int i=ranges[selected];i<ranges[selected+1];i++){
        const BodyFace *f=&panels[i];
        float x[4],y[4],z[4];
        int visible=0,valid=1;
        for(int j=0;j<4;j++){
            const int16_t *p=f->mm[j];
            if(p[2]<510||p[1]>1090){valid=0;break;}
            float inv=1.f/(p[2]*.001f-.18f);
            x[j]=320-lean+405.f*p[0]*.001f*inv;
            y[j]=235+pitch+405.f*(camera_height-p[1]*.001f)*inv;
            z[j]=.807f+.0035f*inv;
            if(y[j]<480)visible=1;
        }
        if(valid&&visible)for(int j=0;j<4;j++){
            const int16_t *p=f->mm[j];
            float sheen=clamp((p[2]-920)*.001f,0,1)*(.09f+.13f*sun);
            uint32_t c=bonnet_light(f->color,sheen);
            if(pencil_textures[paint])tv(x[j],y[j],z[j],p[0]*.004f,p[2]*.004f,c,j==3);
            else v(x[j],y[j],z[j],c,j==3);
        }
    }
    use_flat();
}
