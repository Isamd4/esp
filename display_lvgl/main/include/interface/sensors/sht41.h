#ifndef SHT41_H_
#define SHT41_H_
#include "driver/gpio.h"
/******* SHT41 ******/
/**
 * Protocol I2C
 * PIN_SDA PIN 19
 * PIN_SCL PIN 20
 * ADDRESS     0x44
 */



#define SHT11_ADDRESS 0x44


void init_sht41();

#endif