#ifndef OA_SIGNAL_PROCESSING_H
#define OA_SIGNAL_PROCESSING_H
#include "osteoalert.h"
void oa_extract_features(const oa_sample_t *s,const oa_sample_t *prev,float dt,oa_features_t *out);
#endif
