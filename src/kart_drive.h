/* Arcade single-track handling. x is measured in half road widths.
   yaw is the heading error relative to the tangent, in radians.
   Holding a neutral stick never adds steering in the direction of a bend. */
typedef struct {float x,side,turn,yaw;} KartDrive;
static float kc_shoulder(float x){float r=clamp((fabsf(x)-.94f)/.18f,0,1);return r*r*(3-2*r);}
static float steering_rate(float speed,float grip,int brake){
    return (1.86f-.004f*fminf(speed,75.f)+(brake?.21f:0))*grip*fminf(1.f,speed/19.f);
}
static void kc_drive(KartDrive *s,float dir,int brake,float speed,float half,float bend,float grip,float dt){
    float dirt=kc_shoulder(s->x);
    float scrub=clamp((speed-44)*.013f,0,.27f)*fabsf(s->turn);
    float response=brake?17.f:15.5f-scrub*8;
    s->turn+=(dir-s->turn)*(dt*response)/(1+.5f*dt*response);
    float wheel=s->turn*steering_rate(speed,grip,brake)*(1-.14f*dirt-scrub*.37f);
    /* The road turns away underneath the car. Damping keeps digital
       steering manageable. Lateral travel comes from the residual angle. */
    float damping=3.15f-.47f*dirt;
    s->yaw=clamp(s->yaw+(wheel-bend-damping*s->yaw)*dt,-.56f,.56f);
    s->side=speed*sinf(s->yaw)/half;
    s->x+=s->side*dt;
    if(fabsf(s->x)>1.19f){s->x=copysignf(1.19f,s->x);s->side=0;}
}
