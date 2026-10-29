#ifndef _MS5X_TEST_COMMON_H_
#define _MS5X_TEST_COMMON_H_

#include <stdint.h>

#include "ms5x.h"

typedef struct ms5x_mock
{
  ms5x_baro_t variant;       // Sensor model
  ms5x_osr_t  osr;           // Oversampling ratio.
  uint8_t     cmd;           // Command to execute
  uint8_t     addr;          // Expected device address
  uint8_t     test_address;  // Provided device address
  uint8_t     adc_result[3]; // ADC conversion result
  uint8_t     prom[16];      // Image of sensor's programmable read-only memory
  uint32_t    d1;            // Raw ADC reading of pressure
  uint32_t    d2;            // Raw ADC reading of temperature
  uint32_t    t;             // Calculated value of temperature
  uint32_t    p;             // Temperature-compensated value of pressure
} ms5x_mock_t;

// usage: test_ms5x_xxx <MS5607|MS5611|MS5637|MS5803|MS5837|MS5839> <sensor_addr> <test_addr>
// <oversampling_ratio:256|512|1024|2048|4096|8192>

/// @brief Initialize a mock sensor object based on provided arguments
int test_ms5x_setup_common(int argc, char const *argv[], ms5x_mock_t *ms5x);

/// @brief Dummy write function
int test_ms5x_write(void *iface, int addr, const uint8_t *out, size_t len);

/// @brief Dummy read function
int test_ms5x_read(void *iface, int addr, uint8_t *in, size_t len);

/// @brief Dummy microsecond delay
void test_ms5x_delay(unsigned long us);

#endif // _MS5X_TEST_COMMON_H_
