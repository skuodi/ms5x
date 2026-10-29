#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "ms5x.h"

static ms5x_mock_t ms5x;

int main(int argc, char const *argv[])
{
  int    ret = 0;
  ms5x_t sensor = NULL;

  int32_t pressure = 0;
  int32_t temperature = 0;

#if(MS5X_NO_MALLOC)
  struct ms5x s_sensor;
  sensor = &s_sensor;
#endif

  if((ret = test_ms5x_setup_common(argc, argv, &ms5x)))
  {
    fprintf(stderr, "%s:%d test_ms5x_setup_common failed with error %d\n", __FILE__, __LINE__, ret);
    goto done;
  }

  ms5x_init_conf_t cfg = {
    .iface = &ms5x,
    .addr = ms5x.test_address,
    .write_func = test_ms5x_write,
    .read_func = test_ms5x_read,
    .delay_func = test_ms5x_delay,

    .variant = ms5x.variant,
    .temp_osr = ms5x.osr,
    .pres_osr = ms5x.osr,
    .compensation = MS5X_COMP_SECOND_ORDER,
  };

  sensor = ms5x_init(&cfg, sensor);

#if(MS5X_NO_MALLOC)
  if(sensor != &s_sensor)
#else
  if(!sensor)
#endif
  {
    fprintf(stderr, "%s:%d ms5x_init !failed\n", __FILE__, __LINE__);
    ret = -4;
    goto done;
  }

  if((ret = ms5x_reset(sensor)))
  {
    fprintf(stderr, "%s:%d ms5x_reset failed with error %d\n", __FILE__, __LINE__, ret);
    goto done;
  }

  if((ret = ms5x_verify_prom(sensor)))
  {
    fprintf(stderr, "%s:%d ms5x_verify_prom failed with error %d\n", __FILE__, __LINE__, ret);
    goto done;
  }

  if((ret = ms5x_read_temperature_calculated(sensor, &temperature)))
  {
    fprintf(stderr, "%s:%d ms5x_read_temperature_calculated failed with error %d\n", __FILE__,
            __LINE__, ret);
    goto done;
  }

  if(temperature != ms5x.t)
  {
    fprintf(stderr, "%s:%d temperature value mismatch. Expected %" PRId32 " got %" PRId32 "\n",
            __FILE__, __LINE__, ms5x.t, temperature);
    ret = -1;
    goto done;
  }

  if((ret = ms5x_read_pressure_compensated(sensor, &temperature, &pressure)))
  {
    fprintf(stderr, "%s:%d ms5x_read_pressure_compensated failed with error %d\n", __FILE__,
            __LINE__, ret);
    goto done;
  }

  if(pressure != ms5x.p)
  {
    fprintf(stderr, "%s:%d pressure value mismatch. Expected %" PRId32 " got %" PRId32 "\n",
            __FILE__, __LINE__, ms5x.p, pressure);
    ret = -1;
    goto done;
  }

  if(temperature != ms5x.t)
  {
    fprintf(stderr, "%s:%d temperature value mismatch. Expected %" PRId32 " got %" PRId32 "\n",
            __FILE__, __LINE__, ms5x.t, temperature);
    ret = -1;
    goto done;
  }

  // After ms5x_init is called, D2 contains the temperature reading at about 20°C
  uint32_t test_pres_raw = ms5x.d1;
  uint32_t test_temp_raw = ms5x.d2;
  int32_t  prev_pressure = -INT32_MAX;
  int32_t  prev_temperature = -INT32_MAX;

  // A steady increase in ADC reading should show a corresponding increase in the calculated result.
  // The ADC value test range used here should cover the full range of most sensors.
  printf("Checking the temperature response curve:\n%-8s: %-5s,\t%-8s: %-5s\n", "Praw", "Pconv",
         "Traw", "Tconv");

  for(int i = -2000000; i < 2000000; i += 20000)
  {
    // Inject an ADC value so it can be used for calculations
    ms5x.d1 = test_pres_raw + i;
    ms5x.d2 = test_temp_raw + i;

    if((ret = ms5x_read_pressure_compensated(sensor, &temperature, &pressure)))
    {
      fprintf(stderr, "%s:%d ms5x_read_temperature_calculated failed with error %d\n", __FILE__,
              __LINE__, ret);
      goto done;
    }
    // Print (ADC value: converted temperature in 0.01°C)
    printf("%-8" PRIu32 ": %-5" PRId32 ",\t%-8" PRIu32 ": %-5" PRId32 "\n", ms5x.d1, pressure,
           ms5x.d2, temperature);

    if(temperature < prev_temperature)
    {
      fprintf(stderr,
              "%s:%d temperature reading did not rise. Told=%" PRId32 ", Tnew = %" PRId32 "\n",
              __FILE__, __LINE__, prev_temperature, temperature);
      goto done;
    }

    if(pressure < prev_pressure)
    {
      fprintf(stderr, "%s:%d pressure reading did not rise. Told=%" PRId32 ", Tnew = %" PRId32 "\n",
              __FILE__, __LINE__, prev_pressure, pressure);
      goto done;
    }

    prev_temperature = temperature;
    prev_pressure = pressure;
  }

done:
  ms5x_deinit(sensor);
  return ret;
}
