#ifndef OA_ROTARY_ENCODER_H
#define OA_ROTARY_ENCODER_H
#include <stdint.h>
typedef struct { int fd,previous_ab; int32_t count; int counts_per_revolution,direction; } oa_encoder_t;
void oa_encoder_init(oa_encoder_t *e,int fd,int counts_per_rev);
int oa_encoder_update(oa_encoder_t *e,int a,int b);
float oa_encoder_angle_deg(const oa_encoder_t *e);
#endif
