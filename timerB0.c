/*
 * timerb0.c
 *
 *  Created on: Oct 27, 2025
 *      Author: jharv
 */

#include <stdint.h>
#include "timerb0.h"
#include "myRegisters.h"

void initTimerB(void)
{
    TB0CTL_REG = (1 << 2);
    TB0EX0_REG = 7;
    TB0CCTL0_REG = (1 << 4);
    TB0CCR0_REG = 375;
    TB0CTL_REG = (2 << 8) | (3 << 6) | (1 << 4);
}

void initTimerB1(uint16_t dutyCycleR, uint16_t dutyCycleL)
{
    TB1CTL_REG = (1 << 2);
    TB1EX0_REG = 7;
    TB1CCTL0_REG = 0;
    TB1CCTL1_REG = (7 << 5);
    TB1CCTL2_REG = (7 << 5);

    TB1CCR0_REG = 7500;
    TB1CCR1_REG = dutyCycleR;
    TB1CCR2_REG = dutyCycleL;

    TB1CTL_REG = (2 << 8) | (3 << 6) | (1 << 4);

    P2DIR_REG |= BIT1 | BIT0;
    P2SEL0_REG |= BIT1 | BIT0;
    P2SEL1_REG &= ~(BIT1 | BIT0);
}

void initTimerB2(void)
{
    TB2CTL_REG = (1 << 2);
    TB2EX0_REG = 7;
    TB2CCTL0_REG = (1 << 4);
    TB2CCR0_REG = 500;
    TB2CTL_REG = (2 << 8) | (3 << 6) | (1 << 4);
}
