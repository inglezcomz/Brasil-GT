/* Port of KartCore 1.1.0 drive(), inglezcomz/kart-engine/engine/kart.js.
   Drift deliberately disabled. Units: normalized half-road widths, seconds. */
typedef struct {float x,side,turn,yaw;} KartDrive;
static float kc_shoulder(float x){float r=clamp((fabsf(x)-.94f)/.18f,0,1);return r*r*(3-2*r);}
static void kc_drive(KartDrive *s,float dir,int brake,float speed,float pace,float bend,float grip,float dt){
    float dirt=kc_shoulder(s->x),ratio=fminf(1.28f,speed/(52*pace));
    s->turn+=(dir-s->turn)*(1-expf(-dt*13));
    float force=s->turn*grip*(1-.16f*dirt)*(brake?1.9f:1.1f+.34f*pace)*fminf(1,ratio*2.2f)-bend*.395f*ratio*ratio;
    s->side+=(force-s->side)*(1-expf(-dt*(10.5f-4.5f*dirt)));
    s->x+=s->side*dt;
    if(fabsf(s->x)>1.19f){s->x=copysignf(1.19f,s->x);s->side=0;}
    s->yaw+=(.54f*s->turn+.15f*s->side-s->yaw)*(1-expf(-dt*9));
}
