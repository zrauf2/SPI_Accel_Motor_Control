/*
 * LIS3DH.c
 *
 *  Created on: Dec 1, 2025
 *      Author: jharv
 */

#include <math.h>
#include "myRegisters.h"
#include "LIS3DH.h"

void initTimerB1(uint16_t dutyCycleR, uint16_t dutyCycleL);

void configACCEL(void)
{
    spiTx(0x20, 0x47);
    spiTx(0x23, 0x88);
}

void storeACCELvalue(int16_t *allX, int16_t *allY, int16_t *allZ, float *gX, float *gY, float *gZ)
{
    uint8_t xL, xH;
    spiRx(0x28, &xL);
    spiRx(0x29, &xH);
    *allX = ((int16_t)((xH << 8) | xL)) >> 4;

    uint8_t yL, yH;
    spiRx(0x2A, &yL);
    spiRx(0x2B, &yH);
    *allY = ((int16_t)((yH << 8) | yL)) >> 4;

    uint8_t zL, zH;
    spiRx(0x2C, &zL);
    spiRx(0x2D, &zH);
    *allZ = ((int16_t)((zH << 8) | zL)) >> 4;

    *gX = (float)(*allX) * 0.001f;
    *gY = (float)(*allY) * 0.001f;
    *gZ = (float)(*allZ) * 0.001f;
}

void computeROLLPITCH(float *gX, float *gY, float *gZ, float *pitch, float *roll)
{
    *roll = atanf((*gY) / (*gZ)) * (180.0f / PI);
    *pitch = atanf(-(*gX) / (sqrtf((*gY) * (*gY) + (*gZ) * (*gZ)))) * (180.0f / PI);
}

void controlMotors(float *pitch, float *roll)
{
    if (*roll < 5 || *roll > -5)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(0, 0);
    }

    if (*pitch < 5 || *pitch > -5)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(0, 0);
    }

    if (*roll > 5)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(600, 500);
    }
    if (*roll > 15)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(660, 440);
    }
    if (*roll > 35)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(730, 310);
    }
    if (*roll > 45)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(790, 250);
    }
    if (*roll > 65)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(830, 210);
    }

    if (*roll < -5)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(500, 600);
    }
    if (*roll < -15)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(440, 660);
    }
    if (*roll < -35)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(310, 730);
    }
    if (*roll < -45)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(250, 790);
    }
    if (*roll < -65)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(210, 830);
    }

    if (*pitch < -5)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(500, 730);
    }
    if (*pitch < -30)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(520, 770);
    }
    if (*pitch < -60)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(540, 830);
    }

    if (*pitch > 5)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(440, 600);
    }
    if (*pitch > 30)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(330, 620);
    }
    if (*pitch > 60)
    {
        TB1CTL_REG = (1 << 2);
        initTimerB1(250, 640);
    }
}
