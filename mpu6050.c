#include "mpu6050.h"
#include "platform.h"
#include <errno.h>
#define PWR 0x6B
#define ACCEL_OUT 0x3B
static int16_t s16(const uint8_t *p){return (int16_t)(((uint16_t)p[0]<<8)|p[1]);}
int oa_mpu6050_init(oa_mpu6050_t *m,int fd,uint8_t a){
 if(!m||fd<0)return EINVAL;m->fd=fd;m->address=a;m->accel_scale_g=16384.0f;m->gyro_scale_dps=131.0f;
 if(oa_platform_i2c_write_reg(fd,a,PWR,0)!=0)return errno;
 if(oa_platform_i2c_write_reg(fd,a,0x1A,0x03)!=0)return errno;
 if(oa_platform_i2c_write_reg(fd,a,0x1B,0)!=0)return errno;
 if(oa_platform_i2c_write_reg(fd,a,0x1C,0)!=0)return errno;
 m->initialized=true;return 0;
}
int oa_mpu6050_read(oa_mpu6050_t *m,float *ax,float *ay,float *az,float *gx,float *gy,float *gz){
 uint8_t b[14];if(!m||!m->initialized)return EINVAL;
 if(oa_platform_i2c_read_regs(m->fd,m->address,ACCEL_OUT,b,14)!=0)return errno;
 *ax=s16(b)/m->accel_scale_g;*ay=s16(b+2)/m->accel_scale_g;*az=s16(b+4)/m->accel_scale_g;
 *gx=s16(b+8)/m->gyro_scale_dps;*gy=s16(b+10)/m->gyro_scale_dps;*gz=s16(b+12)/m->gyro_scale_dps;return 0;
}
