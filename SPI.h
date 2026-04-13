#ifndef SPI_H_
#define SPI_H_

#include <stdint.h>

void initSPI(void);
void spiRx(uint8_t address, uint8_t *rxData);
void spiTx(uint8_t address, uint8_t txData);
void spiWrite(uint8_t SPImsg);

#endif
