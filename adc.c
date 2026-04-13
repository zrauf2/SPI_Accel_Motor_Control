#include <msp430.h>
#include <stdint.h>
#include "myRegisters.h"
#include "adc.h"

void initADC(void)
{
    ADCCTL0_REG = BIT8 | BIT4;

    ADCCTL1_REG = BIT9 | BIT7 | BIT5 | BIT4;

    ADCCTL2_REG = BIT8 | BIT5;

    ADCMCTL0_REG = BIT1;

    ADCCTL0_REG |= BIT1;
}

uint16_t getADCReading(void)
{
    ADCCTL0_REG |= BIT0;

    while ((ADCCTL1_REG & BIT0) == BIT0)
    {
    }

    return ADCMEM0_REG;
}
