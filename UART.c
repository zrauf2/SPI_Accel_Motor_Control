/*
 * UART.c
 *
 *  Created on: Sep 29, 2025
 *      Author: jharv
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "UART.h"
#include "myRegisters.h"

void initUART(void)
{
    UCA1CTLW0_REG = (BIT0) | (BIT7);

    UCA1BRW_REG = 78;
    UCA1MCTLW_REG = (0x00 << 8) | (2 << 4) | (1 << 0);

    P4SEL1_REG &= ~(BIT2 | BIT3);
    P4SEL0_REG |= BIT2 | BIT3;

    UCA1CTLW0_REG = UCA1CTLW0_REG & ~(BIT0);

    UCA1IE_REG = BIT0;
}

void printXYZPR(int16_t x, int16_t y, int16_t z, float pitch, float roll)
{
    char msg[150];

    sprintf(msg, "X = %d, Y = %d, Z = %d, Pitch = %.2f, Roll = %.2f\r\n",
            x, y, z, pitch, roll);

    uartTxString(msg);
}

void printDec(uint8_t val)
{
    char buffer[4];
    int i = 0;

    if (val == 0)
    {
        uartTx('0');
        return;
    }

    while (val > 0)
    {
        buffer[i++] = '0' + (val % 10);
        val /= 10;
    }

    while (i--)
    {
        uartTx(buffer[i]);
    }

    uartTx('\r');
    uartTx('\n');
}

uint8_t readID(void)
{
    uint8_t id;
    spiRx(0x0F, &id);
    return id;
}

void uartTx(char c)
{
    while (!(UCA1IFG & UCTXIFG));
    UCA1TXBUF = c;
}

void uartTxString(char *str)
{
    while (*str)
    {
        while (!(UCA1IFG & UCTXIFG));
        UCA1TXBUF = *str;
        str++;
    }
}
