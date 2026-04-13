#include <msp430.h>
#include <stdint.h>

void myDelay(uint16_t delayInMsec)
{
    while(delayInMsec > 0)
    {
        delayInMsec -= 1;
        __delay_cycles(24000);
    }
}
