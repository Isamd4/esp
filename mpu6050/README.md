# MPU6050

A first test of the MPU6050 accelerometer/gyroscope on a plain ESP32. It
checks that the sensor answers on the I²C bus; it does not decode
acceleration or rotation yet.

| Setting | Value |
| --- | --- |
| Chip | ESP32 |
| I²C port | `I2C_NUM_0`, master, 400 kHz, internal pull-ups |
| Pins | SDA = GPIO 21, SCL = GPIO 22 |
| Sensor address | `0x68` |

## What it does

1. Configures I²C with the legacy `driver/i2c.h` API (`i2c_param_config`,
   `i2c_driver_install`).
2. Reads 1024 bytes from the sensor with `i2c_master_read_from_device`.
3. Prints them as hex with `ESP_LOG_BUFFER_HEX`, or logs `RED FLAG` if the
   driver could not be installed.

## Build & run

```bash
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

## Known issues

- No register is written or addressed first, so the MPU6050 stays in sleep
  mode and the bytes are whatever the device returns from its current
  register pointer.
- `app_main` runs once; there is no read loop yet.
