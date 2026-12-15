#ifndef SENSORS_MASTER_H
#define SENSORS_MASTER_H

#define SDA_IO GPIO_NUM_11
#define SCL_IO GPIO_NUM_12
#define MASTER_I2C_PORT 0

void init_sensors_master();
#endif