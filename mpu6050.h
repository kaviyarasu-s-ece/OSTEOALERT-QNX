#ifndef OA_MPU6050_H
#define OA_MPU6050_H
#include "osteoalert.h"
typedef struct { int fd; uint8_t address; float accel_scale_g,gyro_scale_dps; bool initialized; } oa_mpu6050_t;
int oa_mpu6050_init(oa_mpu6050_t *imu,int fd,uint8_t address);
int oa_mpu6050_read(oa_mpu6050_t *imu,float *ax,float *ay,float *az,float *gx,float *gy,float *gz);
#endif
