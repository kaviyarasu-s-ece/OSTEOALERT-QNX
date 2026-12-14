#ifndef OSTEOALERT_H
#define OSTEOALERT_H
#include <stdint.h>
#include <stdbool.h>
#include <pthread.h>
#define OA_SAMPLE_HZ 50
#define OA_PERIOD_NS (1000000000LL / OA_SAMPLE_HZ)
#define OA_HTTP_DEFAULT_PORT 8080
#define OA_HTTP_REQUEST_MAX 2048

typedef struct {
 uint64_t counter; int64_t timestamp_ns;
 float thigh_ax_g,thigh_ay_g,thigh_az_g,thigh_gx_dps,thigh_gy_dps,thigh_gz_dps;
 float shank_ax_g,shank_ay_g,shank_az_g,shank_gx_dps,shank_gy_dps,shank_gz_dps;
 int32_t encoder_count; float knee_angle_deg; bool valid;
} oa_sample_t;
typedef struct { float rom_deg,angular_velocity_dps,accel_rms_g,symmetry_index; bool valid; } oa_features_t;
typedef struct { pthread_mutex_t mutex; oa_sample_t latest; oa_features_t features; uint64_t sample_counter; bool running,mock_mode; } oa_app_state_t;
typedef enum { OA_MODEL_NOT_CONFIGURED=0, OA_RISK_LOW, OA_RISK_MEDIUM, OA_RISK_HIGH } oa_risk_status_t;
typedef struct { oa_risk_status_t status; float score; bool valid; char message[96]; } oa_prediction_t;
int64_t oa_monotonic_ns(void);
void oa_log(const char *level,const char *fmt,...);
oa_app_state_t *oa_get_state(void);
#endif
