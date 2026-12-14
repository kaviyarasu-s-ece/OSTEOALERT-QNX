#include "sensor_acquisition.h"
#include "signal_processing.h"
#include "ai_inference.h"
#include <time.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
static void mock_read(oa_sample_t *s,uint64_t n){float t=(float)n/OA_SAMPLE_HZ;memset(s,0,sizeof(*s));
 s->thigh_ax_g=.05f*sinf(t);s->thigh_ay_g=.03f*cosf(t);s->thigh_az_g=1;
 s->shank_ax_g=.06f*sinf(t+.2f);s->shank_ay_g=.02f*cosf(t);s->shank_az_g=1;
 s->knee_angle_deg=25+15*sinf(2*t);s->valid=true;}
void *oa_sensor_thread(void *arg){oa_app_state_t *st=arg;oa_sample_t prev={0};struct timespec next;clock_gettime(CLOCK_MONOTONIC,&next);
 oa_log("INFO","Acquisition thread: %d Hz, %s",OA_SAMPLE_HZ,st->mock_mode?"mock":"hardware");
 if(!st->mock_mode){oa_log("ERROR","Hardware mode unavailable until BSP-specific I2C/GPIO adapters are implemented.");return NULL;}
 for(;;){pthread_mutex_lock(&st->mutex);bool run=st->running;uint64_t n=++st->sample_counter;pthread_mutex_unlock(&st->mutex);if(!run)break;
 oa_sample_t s;mock_read(&s,n);s.counter=n;s.timestamp_ns=oa_monotonic_ns();oa_features_t f;oa_extract_features(&s,prev.valid?&prev:NULL,1.0f/OA_SAMPLE_HZ,&f);
 oa_prediction_t pred;oa_ai_predict(&f,&pred);
 pthread_mutex_lock(&st->mutex);st->latest=s;st->features=f;pthread_mutex_unlock(&st->mutex);prev=s;
 next.tv_nsec+=(long)OA_PERIOD_NS;while(next.tv_nsec>=1000000000L){next.tv_sec++;next.tv_nsec-=1000000000L;}
 clock_nanosleep(CLOCK_MONOTONIC,TIMER_ABSTIME,&next,NULL);
 }return NULL;}
