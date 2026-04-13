#ifndef ADC_H_
#define ADC_H_

#include <msp430.h>
#include <stdint.h>
#include "myRegisters.h"

void initADC(void);
uint16_t getADCReading(void);

#endif
