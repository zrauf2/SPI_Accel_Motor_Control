/*
 * SPI.c
 *
 *  Created on: Nov 24, 2025
 *      Author: jharv
 */

#include <stdint.h>
#include "SPI.h"
#include "myRegisters.h"

void initSPI(void)
{
    UCB1CTLW0_REG = BIT0;
    UCB1CTLW0_REG = BIT0 | BIT14 | BIT13 | BIT11 | BIT8 | BIT7;

    UCB1BRW_REG = 24;

    P4DIR_REG |= BIT4;
    P4OUT_REG |= BIT4;

    P4SEL0_REG |= BIT5 | BIT6 | BIT7;
    P4SEL1_REG &= ~(BIT5 | BIT6 | BIT7);

    UCB1CTLW0_REG &= ~BIT0;
}

void spiRx(uint8_t address, uint8_t *rxData)
{
    uint8_t temp;
    P4OUT_REG &= ~BIT4;

    temp = BIT7 | BIT6 | (address & 0x3F);
    UCB1TXBUF_REG = temp;

    while (UCB1STATW_REG & BIT0)
    {
    }

    UCB1TXBUF_REG = 0;
    while (UCB1STATW_REG & BIT0)
    {
    }

    P4OUT_REG |= BIT4;

    *rxData = (uint8_t)UCB1RXBUF_REG;
}

void spiTx(uint8_t address, uint8_t txData)
{
    uint8_t temp;
    P4OUT_REG &= ~BIT4;

    temp = BIT6 | (address & 0x3F);
    UCB1TXBUF_REG = temp;

    while (UCB1STATW_REG & BIT0)
    {
    }

    UCB1TXBUF_REG = txData;
    while (UCB1STATW_REG & BIT0)
    {
    }

    P4OUT_REG |= BIT4;
}

void spiWrite(uint8_t SPImsg)
{
    P4OUT_REG &= ~BIT4;
    UCB1TXBUF_REG = SPImsg;

    while (UCB1STATW_REG & BIT0)
    {
    }

    P4OUT_REG |= BIT4;
}
