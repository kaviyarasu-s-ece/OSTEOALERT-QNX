#include "osteoalert.h"
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
int64_t oa_monotonic_ns(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (int64_t)t.tv_sec*1000000000LL+t.tv_nsec;}
void oa_log(const char *level,const char *fmt,...){va_list a;fprintf(stderr,"[%s] ",level);va_start(a,fmt);vfprintf(stderr,fmt,a);va_end(a);fputc('\n',stderr);}
