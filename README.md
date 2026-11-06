# MS5X

A fast, portable library for Measurement Specialties MS5xxx and MS8607 24-bit barometric pressure sensors.
No floating-point arithmetic, (expensive) division or `math.h` library functions were used in the making of this library.
The hardware interface is abstracted away so that platform-specific I2C, SPI or `stdio.h` file I/O for embedded Linux applications.

## Supported sensors

| Part Number       | Pmin    | Pmax       | Tmin | Tmax | Tres(°C) | Pres       | Interface | I2C addresses |
| ----------------- | ------- | ---------- | ---- | ---- | -------- | ---------- | --------- | ------------- |
| MS5525DSO-DB001DS |  -1 psi |      1 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-DB002GS |   0 psi |      2 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-DB002DS |  -2 psi |      2 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-SB005GS |   0 psi |      5 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-DB005DS |  -5 psi |      5 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-SB005DS |  -5 psi |      5 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-SB015GS |   0 psi |     15 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-DB015AS |   0 psi |     15 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-DB015DS | -15 psi |     15 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-DB030AS |   0 psi |     30 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-SB030GS |   0 psi |     30 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
| MS5525DSO-DB030DS | -30 psi |     30 psi | -40  | 125  | 0.01     | 0.0001 psi | I2C,SPI   | 0x76, 0x77    |
|                   |         |            |      |      |          |            |           |               |
| MS5607-02BA       | 10 mbar |  1200 mbar | -40  | 85   | 0.01     | 0.01 mbar  | I2C,SPI   | 0x76, 0x77    |
| MS5611-01BA       | 10 mbar |  1200 mbar | -40  | 85   | 0.01     | 0.01 mbar  | I2C,SPI   | 0x76, 0x77    |
| MS5637-02BA       | 10 mbar |  2000 mbar | -40  | 85   | 0.01     | 0.01 mbar  | I2C       | 0x76          |
| MS5637-30BA       |  0 mbar | 30000 mbar | -40  | 85   | 0.01     | 0.25 mbar  | I2C       | 0x76          |
| MS5803-01BA       | 10 mbar |  1300 mbar | -40  | 85   | 0.01     | 0.01 mbar  | I2C,SPI   | 0x76, 0x77    |
| MS5803-02BA       | 10 mbar |  2000 mbar | -40  | 85   | 0.01     | 0.01 mbar  | I2C,SPI   | 0x76, 0x77    |
| MS5803-05BA       |  0 mbar |  6000 mbar | -40  | 85   | 0.01     | 0.03 mbar  | I2C,SPI   | 0x76, 0x77    |
| MS5803-14BA       |  0 mbar | 14000 mbar | -40  | 85   | 0.01     | 0.1 mbar   | I2C,SPI   | 0x76, 0x77    |
| MS5803-30BA       |  0 mbar | 30000 mbar | -40  | 85   | 0.01     | 0.1 mbar   | I2C,SPI   | 0x76, 0x77    |
| MS5837-02BA       | 10 mbar |  2000 mbar | -40  | 85   | 0.01     | 0.01 mbar  | I2C       | 0x76          |
| MS5837-30BA       |  0 mbar | 30000 mbar | -40  | 85   | 0.01     | 0.25 mbar  | I2C       | 0x76          |
| MS5839-02BA       | 10 mbar |  2000 mbar | -40  | 85   | 0.01     | 0.01 mbar  | I2C       | 0x76          |
| MS5840-02BA       | 10 mbar |  2000 mbar | -40  | 85   | 0.01     | 0.01 mbar  | I2C       | 0x76          |
| MS8607-02BA       | 10 mbar |  2000 mbar | -40  | 85   | 0.01     | 0.01 mbar  | I2C       | 0x76          |
|                   |         |            |      |      |          |            |           |               |

### **Note**
- The value of pressure returned for MS5525DSO variants should be divided by 10000 to get the value of pressure in **psi**. 
- The value of pressure returned for other sensor variants should be divided by 100 to get the value of pressure in **mbar**

## Porting

- Define the SPI/I2C interface function for your platform.

```cpp
  int my_ms5x_write_then_read_func(void *iface, int addr, const uint8_t *out, size_t out_len, uint8_t *in, size_t in_len)
  {
    ...
  }
```

- This function writes `out_len` bytes from `out` to the sensor then
  reads `in_len` bytes into `in` from the sensor.
- An interface transaction may consist only of a write stage, or it may be a write followed by a read.
- Read operations are always preceded by a write stage.
- For SPI, a possible implementation is as follows:
    1. pull the CS pin low
    2. Write `out_len` bytes of `out`
    3. If `in` is valid and `in_len` is greater than 0, read `in_len` bytes into `in`
    4. pull the CS pin high

- For I2C, a possible implementaion is as follows:
    1. Generate a start condition with the RW bit set to W
    2. Write `out_len` bytes of `out`
    3. Generate a stop condition
    4. If `in` is valid and `in_len` is greater than 0
       1. Generate a start condition with the RW bit set to R
       2. Read `in_len` bytes into `in`
       3. Generate a stop condition

The delay function is optional as it is only required if `ms5x_read_temperature_calculated()`
or `ms5x_read_pressure_compensated()` will be called. Calling these two functions with the
delay function undefined will result in a runtime crash.

```cpp

  void my_ms5x_delay_func(unsigned long us)
  {
    ...
  }

```

## Usage

- The library uses `calloc()` to dynamically allocate memory for the device handle when `ms5x_init()` is called.
  If dynamic allocation is not desired, define `MS5X_NO_MALLOC` at the beginning of library header [ms5x.h](ms5x.h#L14)

```cpp

  ...

  #define MS5X_NO_MALLOC

  ...

```


1. Populate the device initialization structure and call `ms5x_init()` to initialize the device.

```cpp

  int my_ms5x_write_then_read_func(void *iface, int addr, const uint8_t *out, size_t out_len, uint8_t *in, size_t in_len);
  void my_ms5x_delay_func(unsigned long us);

  ms5x_init_conf_t cfg = {
    .iface = &ms5x,
    .addr = 0x76, // I2C address or SPI CS pin
    .io_func = my_ms5x_write_then_read_func,
    .delay_func = my_ms5x_delay_func,

    .variant = BARO_MS5611_01BA,
    .temp_osr = MS5X_OSR_4096,
    .pres_osr = MS5X_OSR_4096,
    .compensation = MS5X_COMP_SECOND_ORDER,
  };

  ms5x_t sensor = ms5x_init(&cfg, NULL);
```

2. Call `ms5x_read_temperature_calculated()` to get the temperature only or
   `ms5x_read_pressure_compensated()` to get both temperature and pressure synchronously.

```cpp
  
  ...

  int32_t pressure = 0;
  int32_t temperature = 0;

  ms5x_read_temperature_calculated(sensor, &temperature);

  // OR

  ms5x_read_pressure_compensated(sensor, &temperature, &pressure);

  ...

```

3. When performance is particularly important, asynchronous calls may be used to
  perform a pressure conversion, for example, as follows:

  - 1. Set the compensation mode and oversampling ratio if necessary using `ms5x_set_comp_mode()` and `ms5x_set_osr()` respectively.
  - 2. Initiate a temperature conversion by calling `ms5x_convert_temperature()` which should return immediately
     after sending the conversion command to the sensor.
  - 3. The expected conversion duration in microseconds can be obtained using `ms5x_get_conversion_time_us()`
     - Other tasks may be performed during this time while the ADC conversion is in progress.
  - 4. Once the time has elapsed, call `ms5x_read_temperature` to  read and calculate the value of temperature in °C * 100.
  - 5. If the value of pressure is desired, call `ms5x_convert_pressure()` to initiate a pressure conversion. The function should return immediately
     after sending the conversion command to the sensor.
  - 6. The expected conversion duration in microseconds can be obtained using `ms5x_get_conversion_time_us()`
     - Other tasks may be performed during this time while the ADC conversion is in progress.
  - 7. Once the time has elapsed, call `ms5x_read_pressure` and pass the value obtained in [4] to obtain the temperature-compensated value of pressure in 10 * mbar.

```cpp

  ...

  int ret = 0;
  int us_delay;

  ret = ms5x_convert_temperature(sensor);
  if(ret)
  {
    // Handle error
  }

  us_delay = ms5x_get_conversion_time_us(sensor);

  // ...
  // Pause this thread here and perform other activities for at least us_delay microseconds
  // ...

  ret = ms5x_read_temperature(sensor, temp);
  if(ret)
  {
    // Handle error
  }

  ret = ms5x_convert_pressure(sensor);
  if(ret)
  {
    // Handle error
  }

  us_delay = ms5x_get_conversion_time_us(sensor);

  // ...
  // Pause this thread here and perform other activities for at least us_delay microseconds
  // ...

  ret = ms5x_read_pressure(sensor, temp, pres);
  if(ret)
  {
    // Handle error
  }

```


## TODO

- [ ] MS8607 relative humidity support
- [ ] Examples