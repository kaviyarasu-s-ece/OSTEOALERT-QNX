#include "rotary_encoder.h"
#include <string.h>
static const int8_t q[16]={0,-1,1,0,1,0,0,-1,-1,0,0,1,0,1,-1,0};
void oa_encoder_init(oa_encoder_t *e,int fd,int cpr){memset(e,0,sizeof(*e));e->fd=fd;e->counts_per_revolution=cpr>0?cpr:1;e->direction=1;}
int oa_encoder_update(oa_encoder_t *e,int a,int b){int cur=((!!a)<<1)|!!b;int i=((e->previous_ab&3)<<2)|cur;e->count+=q[i]*e->direction;e->previous_ab=cur;return e->count;}
float oa_encoder_angle_deg(const oa_encoder_t *e){return 360.0f*(float)e->count/(float)e->counts_per_revolution;}
