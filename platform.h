#ifndef OA_PLATFORM_H
#define OA_PLATFORM_H
#include "osteoalert.h"
int oa_platform_i2c_open(const char *path);
int oa_platform_i2c_write_reg(int fd,uint8_t addr,uint8_t reg,uint8_t value);
int oa_platform_i2c_read_regs(int fd,uint8_t addr,uint8_t reg,uint8_t *buf,unsigned len);
int oa_platform_gpio_encoder_open(const char *path);
int oa_platform_gpio_encoder_read(int fd,int *a,int *b);
#endif
