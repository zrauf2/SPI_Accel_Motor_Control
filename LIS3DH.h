#ifndef LIS3DH_H_
#define LIS3DH_H_

#include <stdint.h>

#define PI 3.14159265f

void configACCEL(void);

void storeACCELvalue(int16_t *allX, int16_t *allY, int16_t *allZ,
                     float *gX, float *gY, float *gZ);

void computeROLLPITCH(float *gX, float *gY, float *gZ,
                      float *pitch, float *roll);

void controlMotors(float *pitch, float *roll);

#endif
