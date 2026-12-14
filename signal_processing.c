#include "signal_processing.h"
#include <math.h>
#include <string.h>
void oa_extract_features(const oa_sample_t *s,const oa_sample_t *p,float dt,oa_features_t *o){
 memset(o,0,sizeof(*o));if(!s||!s->valid)return;o->rom_deg=s->knee_angle_deg;
 if(p&&p->valid&&dt>0)o->angular_velocity_dps=(s->knee_angle_deg-p->knee_angle_deg)/dt;
 o->accel_rms_g=sqrtf((s->thigh_ax_g*s->thigh_ax_g+s->thigh_ay_g*s->thigh_ay_g+s->thigh_az_g*s->thigh_az_g)/3.0f);
 o->symmetry_index=0.0f; /* Define and validate this feature before use. */ o->valid=true;
}
