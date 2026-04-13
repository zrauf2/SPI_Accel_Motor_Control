//***************************************************************************************
//  MSP430 Blink the LED Demo - Software Toggle P1.0
//
//  Description; Toggle P1.0 by xor'ing P1.0 inside of a software loop.
//  ACLK = n/a, MCLK = SMCLK = default DCO
//
//                MSP430x5xx
//             -----------------
//         /|\|              XIN|-
//          | |                 |
//          --|RST          XOUT|-
//            |                 |
//            |             P1.0|-->LED
//
//  Texas Instruments, Inc
//  July 2013
//***************************************************************************************

#include <msp430.h>
#include <stdint.h>
#include <stdio.h>
#include <intrinsics.h>
#include <math.h>
#include "clockSystem.h"
#include "myRegisters.h"
#include "utils.h"
#include "adc.h"
#include "dac.h"
#include "UART.h"
#include "timerb0.h"
#include "SPI.h"
#include "LIS3DH.h"

void checkUARTRxBytes(void);
uint8_t getCurrentSW1Value(void);
uint8_t readSW2(void);
uint8_t getCurrentSW2Value(void);

void configACCEL(void);
void storeACCELvalue(int16_t *allX, int16_t *allY, int16_t *allZ, float *gX, float *gY, float *gZ);
void controlMotors(float *pitch, float *roll);

void mySerialWrite(uint8_t *msg);
uint8_t readSW1(void);
void spiRx(uint8_t reg, uint8_t *data);

void initWDT(void)
{
    WDTCTL_REG = WDT_PASSWORD | BIT5 | BIT3 | BIT2;
}

uint16_t delayInMsec = 24000;
uint8_t result;
volatile uint32_t msTick = 0;
volatile uint32_t motorsecTick = 0;
volatile uint8_t rxBytes[100];
volatile uint8_t rxIndex = 0;
volatile uint8_t startMotor = 0;
volatile uint16_t x = 0;
volatile uint8_t sinIdx = 0;
volatile uint8_t LPMEnabled = 0;
volatile uint8_t SW1counter = 0;
volatile uint8_t SW1Value = 0;
volatile uint8_t SW2counter = 0;
volatile uint8_t SW2Value = 0;
int16_t accelX, accelY, accelZ;
float gX, gY, gZ;
float pitch, roll;

uint16_t sinLookUpTable[50] =
{
    2050, 2306, 2559, 2804, 3037, 3254, 3453, 3629, 3780, 3904, 3999, 4063, 4095, 4095, 4063, 3999,
    3904, 3780, 3629, 3453, 3254, 3037, 2804, 2559, 2306, 2050, 1793, 1540, 1295, 1062, 845, 647,
    470, 319, 195, 100, 36, 4, 4, 36, 100, 195, 319, 470, 647, 845, 1062, 1295,
    1540, 1793,
};

void enterLPM0(void)
{
    LPM0;
}

void main(void)
{
    WDTCTL = WDTPW | WDTHOLD;
    PM5CTL0 &= ~LOCKLPM5;

    P4DIR_REG = P4DIR_REG & (~BIT1);
    P4REN_REG = P4REN_REG | BIT1;
    P4OUT_REG = P4OUT_REG | BIT1;

    P2DIR_REG = P2DIR_REG & (~BIT3);
    P2REN_REG = P2REN_REG | BIT3;
    P2OUT_REG = P2OUT_REG | BIT3;

    P1DIR_REG |= BIT0;
    P6DIR_REG |= BIT6;
    P3DIR_REG |= BIT0;
    P6DIR_REG |= BIT0;

    initClockSystem();
    initADC();
    initUART();
    initTimerB();
    initTimerB1(0, 0);
    initTimerB2();
    initDAC0();
    initSPI();
    configACCEL();
    myDelay(5);

    __enable_interrupt();

    uint8_t previousSW1 = 0;
    uint8_t readSPIvalue;
    uint8_t msg[] = "works";

    uint8_t myID = readID();
    printDec(myID);
    mySerialWrite(&msg[0]);

    while (1)
    {
        checkUARTRxBytes();
        readSW1();
        if (SW1counter & 1)
        {
            enterLPM0();
        }

        readSW2();
        if (SW2counter & 1)
        {
            TB1CTL_REG = (1 << 2);
            TB1CCR0_REG = 0;
        }

        storeACCELvalue(&accelX, &accelY, &accelZ, &gX, &gY, &gZ);
        computeROLLPITCH(&gX, &gY, &gZ, &pitch, &roll);
        printXYZPR(accelX, accelY, accelZ, pitch, roll);
        controlMotors(&pitch, &roll);
    }
}

uint8_t getCurrentSW1Value(void)
{
    uint8_t temp;
    temp = P4IN_REG;
    if ((temp & BIT1) == 0)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

uint8_t readSW1(void)
{
    uint8_t temp;
    temp = getCurrentSW1Value();

    if (temp != SW1Value)
    {
        temp = getCurrentSW1Value();

        if (temp != SW1Value)
        {
            SW1Value = temp;

            if (temp == 1)
            {
                return 2;
            }
            else
            {
                SW1counter++;
                return 1;
            }
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
}

uint8_t getCurrentSW2Value(void)
{
    uint8_t temp;
    temp = P2IN_REG;
    if ((temp & BIT3) == 0)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

uint8_t readSW2(void)
{
    uint8_t temp;
    temp = getCurrentSW2Value();

    if (temp != SW2Value)
    {
        temp = getCurrentSW2Value();

        if (temp != SW2Value)
        {
            SW2Value = temp;

            if (temp == 1)
            {
                return 2;
            }
            else
            {
                SW2counter++;
                return 1;
            }
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
}

void mySerialWrite(uint8_t *msg)
{
    while (*msg != 0)
    {
        while ((UCA1IFG_REG & BIT1) == 0)
        {
        }
        UCA1TXBUF_REG = *msg;
        msg++;
    }

    while ((UCA1IFG_REG & BIT1) == 0)
    {
    }
    UCA1TXBUF_REG = '\r';

    while ((UCA1IFG_REG & BIT1) == 0)
    {
    }
    UCA1TXBUF_REG = '\n';
}

#pragma vector = EUSCI_A1_VECTOR
__interrupt void x_ISR(void)
{
    P2OUT_REG |= BIT2;

    uint8_t temp = UCA1RXBUF_REG;
    if (rxIndex < 100)
    {
        rxBytes[rxIndex] = temp;
        rxIndex += 1;
    }

    P2OUT_REG &= (~BIT2);
}

#pragma vector = TIMER0_B0_VECTOR
__interrupt void TimerB0_ISR(void)
{
    LPM0_EXIT;
    msTick++;
    if (msTick == 500)
    {
        P1OUT_REG |= BIT0;
    }
    if (msTick == 1000)
    {
        msTick = 0;
        P1OUT_REG &= ~BIT0;
    }
}

#pragma vector = TIMER2_B0_VECTOR
__interrupt void TimerB2_ISR(void)
{
    SAC3DAT_REG = sinLookUpTable[sinIdx];
    sinIdx = sinIdx + 1;
    if (sinIdx >= 50)
    {
        sinIdx = 0;
    }
}

void checkUARTRxBytes(void)
{
    uint8_t numberOfBytes;
    uint8_t cmd[4];
    uint8_t i;

    uint16_t ADCread1;
    uint16_t ADCread2;
    uint16_t ADCread3;
    uint16_t ADCread4;

    char vINRead1[100];
    char vINRead2[100];
    char vINRead3[100];
    char vINRead4[100];

    float vIN;
    float VREF = 3.3;

    __disable_interrupt();
    numberOfBytes = rxIndex;
    __enable_interrupt();

    if (numberOfBytes >= 4)
    {
        __disable_interrupt();
        cmd[0] = rxBytes[0];
        cmd[1] = rxBytes[1];
        cmd[2] = rxBytes[2];
        cmd[3] = rxBytes[3];

        for (i = 0; i < (rxIndex - 1); i++)
        {
            rxBytes[i] = rxBytes[i + 1];
        }

        rxIndex = rxIndex - 1;
        __enable_interrupt();

        if (cmd[0] != '<' || cmd[3] != '>' || (cmd[1] != 'r' && cmd[1] != 'g' && cmd[1] != 'a' && cmd[1] != 'm' && cmd[1] != 'd'))
        {
            return;
        }

        if (cmd[0] == '<')
        {
            if (cmd[1] == 'r')
            {
                if (cmd[2] == '0')
                {
                    P1OUT_REG &= (~BIT0);
                }
                else if (cmd[2] == '1')
                {
                    P1OUT_REG |= BIT0;
                }
                else if (cmd[2] == 'r')
                {
                    WDTCTL_REG = 0x05A | BIT5 | BIT4 | BIT3;
                }
            }
            else if (cmd[1] == 'g')
            {
                if (cmd[2] == '0')
                {
                    P6OUT_REG &= (~BIT6);
                }
                else if (cmd[2] == '1')
                {
                    P6OUT_REG |= BIT6;
                }
            }
            else if (cmd[1] == 'a')
            {
                if (cmd[2] == '1')
                {
                    ADCCTL0_REG &= (~BIT1);
                    ADCMCTL0_REG = BIT0;
                    ADCCTL0_REG |= BIT1;

                    ADCread1 = getADCReading();
                    vIN = ((float)ADCread1 / 4096.0) * (VREF);

                    sprintf(vINRead1, "%.2f\r\n", vIN);
                    mySerialWrite((uint8_t *)&vINRead1[0]);
                }
                else if (cmd[2] == '2')
                {
                    ADCCTL0_REG &= (~BIT1);
                    ADCMCTL0_REG = BIT1;
                    ADCCTL0_REG |= BIT1;

                    ADCread2 = getADCReading();
                    vIN = ((float)ADCread2 / 4096) * (VREF);

                    sprintf(vINRead2, "%.2f\r\n", vIN);
                    mySerialWrite((uint8_t *)&vINRead2[0]);
                }
                else if (cmd[2] == '3')
                {
                    ADCCTL0_REG &= (~BIT1);
                    ADCMCTL0_REG = BIT0 | BIT1;
                    ADCCTL0_REG |= BIT1;

                    ADCread3 = getADCReading();
                    vIN = ((float)ADCread3 / 4096) * (VREF);

                    sprintf(vINRead3, "%.2f\r\n", vIN);
                    mySerialWrite((uint8_t *)&vINRead3[0]);
                }
                else if (cmd[2] == '4')
                {
                    ADCCTL0_REG &= (~BIT1);
                    ADCMCTL0_REG = BIT2;
                    ADCCTL0_REG |= BIT1;

                    ADCread4 = getADCReading();
                    vIN = ((float)ADCread4 / 4096) * (VREF);

                    sprintf(vINRead4, "%.2f\r\n", vIN);
                    mySerialWrite((uint8_t *)&vINRead4[0]);
                }
            }
            else if (cmd[1] == 'm')
            {
                if (cmd[2] == '0')
                {
                    TB1CCR1_REG = 0;
                }
                if (cmd[2] == '1')
                {
                    TB1CTL_REG = (1 << 2);
                    initTimerB1(430, 0);
                    startMotor = 1;
                }
                if (cmd[2] == '2')
                {
                    TB1CTL_REG = (1 << 2);
                    initTimerB1(730, 0);
                    startMotor = 1;
                }
            }
            else if (cmd[1] == 'd')
            {
                if (cmd[2] == '0')
                {
                    TB2CTL_REG = (1 << 2);
                    TB2CCTL0_REG = 0;
                    setDAC0(0);
                }
                if (cmd[2] == '1')
                {
                    TB2CTL_REG = (1 << 2);
                    TB2CCR0_REG = 500;
                    TB2EX0_REG = 7;
                    TB2CCTL0_REG = (1 << 4);
                    TB2CTL_REG = (2 << 8) | (3 << 6) | (1 << 4);
                }
                if (cmd[2] == '2')
                {
                    TB2CTL_REG = (1 << 2);
                    TB2CCR0_REG = 300;
                    TB2EX0_REG = 7;
                    TB2CCTL0_REG = (1 << 4);
                    TB2CTL_REG = (2 << 8) | (3 << 6) | (1 << 4);
                }
                if (cmd[2] == '3')
                {
                    TB2CTL_REG = (1 << 2);
                    TB2CCTL0_REG = 0;
                    setDAC0(4095);
                }
            }
        }
    }
}

void resetWDT(void)
{
    WDTCTL_REG = WDT_PASSWORD | BIT5 | BIT3 | BIT2;
}
