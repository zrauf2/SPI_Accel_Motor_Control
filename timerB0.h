//***************************************************************************************
// timerB0.h – Header for TimerB0 configuration (1 ms interrupt)
// ECEN 220 – MSP430FR2355
//***************************************************************************************
#ifndef TIMERB0_H
#define TIMERB0_H

#include <stdint.h>

extern volatile uint16_t g_msecTick;
extern volatile uint8_t g_halfSecondFlag;

void initTimerB0(void);

#endif // TIMERB0_H
