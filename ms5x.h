#ifndef _MS5X_H_
#define _MS5X_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if defined(__cplusplus)
extern "C"
{
#endif

  // Uncomment the following line to use statically allocated device handles
  // #define MS5X_NO_MALLOC

#if defined(MS5X_NO_MALLOC)
#undef MS5X_NO_MALLOC
#define MS5X_NO_MALLOC 1
#else
#define MS5X_NO_MALLOC 0
#endif

// REGISTER DEFINITIONS
#define MS5X_CMD_ADC_READ   0x00 // Read ADC conversion result
#define MS5X_CMD_RESET      0x1E // Soft reset
#define MS5X_CMD_CONVERT_D1 0x40 // Convert pressure
#define MS5X_CMD_CONVERT_D2 0x50 // Convert temperature
#define MS5X_CMD_PROM_READ  0xA0 // Read PROM data.

#define MS5X_RESET_DELAY_US 30000 // Post-reset delay

  /// @brief  Supported MS5X sensor variants
  typedef enum
  {
    BARO_MS5525DSO_DB001DS, // MS5525DSO-DB001DS
    BARO_MS5525DSO_DB002GS, // MS5525DSO-DB002GS
    BARO_MS5525DSO_DB002DS, // MS5525DSO-DB002DS
    BARO_MS5525DSO_SB005GS, // MS5525DSO-SB005GS
    BARO_MS5525DSO_DB005DS, // MS5525DSO-DB005DS
    BARO_MS5525DSO_SB005DS, // MS5525DSO-SB005DS
    BARO_MS5525DSO_SB015GS, // MS5525DSO-SB015GS
    BARO_MS5525DSO_DB015AS, // MS5525DSO-DB015AS
    BARO_MS5525DSO_DB015DS, // MS5525DSO-DB015DS
    BARO_MS5525DSO_DB030AS, // MS5525DSO-DB030AS
    BARO_MS5525DSO_SB030GS, // MS5525DSO-SB030GS
    BARO_MS5525DSO_DB030DS, // MS5525DSO-DB030DS
    BARO_MS5607_02BA,       // MS5607-02BA
    BARO_MS5611_01BA,       // MS5611-01BA
    BARO_MS5803_01BA,       // MS5803-01BA
    BARO_MS5803_02BA,       // MS5803-02BA
    BARO_MS5803_05BA,       // MS5803-05BA
    BARO_MS5803_14BA,       // MS5803-14BA
    BARO_MS5803_30BA,       // MS5803-30BA
    BARO_MS8607_02BA,       // MS8607-02BA
    BARO_MS5637_02BA,       // MS5637-02BA
    BARO_MS5637_30BA,       // MS5637-30BA
    BARO_MS5837_02BA,       // MS5837-02BA
    BARO_MS5837_30BA,       // MS5837-30BA
    BARO_MS5839_02BA,       // MS5839-02BA
    BARO_MS5840_02BA,       // MS5840-02BA
    BARO_UNKNOWN,

    BARO_MS5607 = BARO_MS5607_02BA,
    BARO_MS5611 = BARO_MS5611_01BA,
    BARO_MS5637 = BARO_MS5637_02BA
  } ms5x_baro_t;

  /// @brief  Return codes
  typedef enum
  {
    MS5X_OK = 0,
    MS5X_FAIL = -1,
    MS5X_ERR_INVALID_ARG = -2,
    MS5X_ERR_INVALID_CRC = -3,
    MS5X_ERR_NOT_FOUND = -4,
  } ms5x_err_t;

  /// @brief  Oversampling ratio
  typedef enum
  {
    MS5X_OSR_256 = 0x00,
    MS5X_OSR_512 = 0x02,
    MS5X_OSR_1024 = 0x04,
    MS5X_OSR_2048 = 0x06,
    MS5X_OSR_4096 = 0x08,
    MS5X_OSR_8192 = 0x0A,
  } ms5x_osr_t;

  /// @brief Expected ADC conversion time for a given oversampling ratio.
  typedef enum
  {
    MS5X_OSR_256_DELAY_US = 700,
    MS5X_OSR_512_DELAY_US = 1600,
    MS5X_OSR_1024_DELAY_US = 2400,
    MS5X_OSR_2048_DELAY_US = 4700,
    MS5X_OSR_4096_DELAY_US = 9200,
    MS5X_OSR_8192_DELAY_US = 16600,
  } ms5x_osr_delay_t;

  /// @brief  Post-ADC compensation mode
  typedef enum
  {
    MS5X_COMP_FIRST_ORDER,
    MS5X_COMP_SECOND_ORDER,
  } ms5x_comp_t;

  typedef struct ms5x *ms5x_t;

  /// @brief            Writes data to the SPI/I2C interface.
  ///
  /// @param  iface     Platform-specific SPI/I2C interface handle
  /// @param  addr      I2C address or SPI CS pin number.
  /// @param  out       Buffer of data to be written to sensor.
  /// @param  len       Number of bytes to write to sensor.
  ///
  /// @return           On success, number of bytes written.
  /// @return           On fail, \e ms5x_err_t error code.
  ///
  typedef int (*ms5x_write_func_t)(void *iface, int addr, const uint8_t *out, size_t len);

  /// @brief            Reads data from the SPI/I2C interface.
  ///
  /// @param  iface     Platform-specific SPI/I2C interface handle
  /// @param  addr      I2C address or SPI CS pin number.
  /// @param  in        Buffer to hold data read from sensor.
  /// @param  len       Number of bytes to read from sensor.
  ///
  /// @return           On success, number of bytes read.
  /// @return           On fail, \e ms5x_err_t error code.
  ///
  typedef int (*ms5x_read_func_t)(void *iface, int addr, uint8_t *in, size_t len);

  /// @brief            Microsecond delay function.
  typedef void (*ms5x_delay_func_t)(unsigned long us);

  /// @brief            Sensor value calculation function.
  typedef void (*ms5x_comp_func_t)(ms5x_t sensor, int32_t *temp, int32_t *pres);

  /// @brief Configuration used to initialize device handle
  typedef struct
  {
    void             *iface;        // Platform-specific SPI/I2C interface handle.
    int               addr;         // I2C address or SPI CS pin number.
    ms5x_write_func_t write_func;   // SPI/I2C interface write function.
    ms5x_read_func_t  read_func;    // SPI/I2C interface read function.
    ms5x_delay_func_t delay_func;   // Microsecond delay function.
    ms5x_baro_t       variant;      // Sensor model.
    ms5x_osr_t        temp_osr;     // Temperature oversampling ratio.
    ms5x_osr_t        pres_osr;     // Pressure oversampling ratio.
    ms5x_comp_t       compensation; // Whether to use first or second order compensation.
  } ms5x_init_conf_t;

#if(MS5X_NO_MALLOC)

  struct ms5x
  {
    void             *iface;         // Platform-specific SPI/I2C interface handle.
    int               addr;          // I2C address or SPI CS pin number.
    ms5x_write_func_t write_func;    // SPI/I2C interface write function.
    ms5x_read_func_t  read_func;     // SPI/I2C interface read function.
    ms5x_delay_func_t delay_func;    // Microsecond delay function.
    ms5x_baro_t       variant;       // Sensor model.
    ms5x_osr_t        temp_osr;      // Temperature oversampling ratio.
    ms5x_osr_t        pres_osr;      // Pressure oversampling ratio.
    ms5x_comp_t       compensation;  // Whether to use first or second order compensation.
    ms5x_comp_func_t  calc_values;   // Temperature function.
    int               conv_delay_us; // Expected ADC conversion time in microseconds
    uint32_t          temp_raw;      // Last raw ADC value of temperature.
    uint32_t          pres_raw;      // Last raw ADC value of pressure.

    uint8_t buf[3]; // Buffer for internal use

    uint8_t q[8]; // First-order compensation exponents

    uint8_t r[16]; // Second-order compensation exponents

    struct prom
    {
      uint8_t  crc_valid;
      uint16_t c[8];
    } prom;
  };

#endif

  /// @brief            Initialize device handle.
  ///
  /// @param[in] cfg    Device initialization configuration.
  /// @param[in] sensor Provide statically allocated ms5x_t if MS5X_NO_MALLOC is defined
  ///                   If MS5X_NO_MALLOC=0, this argument is ignored.
  ///
  /// @return           Valid handle on success.
  /// @return           NULL on fail.
  ms5x_t ms5x_init(ms5x_init_conf_t *cfg, ms5x_t sensor);

  /// @brief  Deallocate resources.
  int ms5x_deinit(ms5x_t sensor);

  /// @brief  Perform a soft reset.
  ///         Can be used to test whether a valid sensor is on the bus.
  ///
  /// @return On success, 0.
  /// @return On fail, \e ms5x_err_t.
  ///
  int ms5x_reset(ms5x_t sensor);

  /// @brief  Read device PROM and verify CRC.
  ///         Can be used to test whether a valid sensor is on the bus.
  ///
  /// @return On success, 0.
  /// @return On fail, \e ms5x_err_t.
  ///
  int ms5x_verify_prom(ms5x_t sensor);

  /// @brief  Set compensation mode for future conversions
  ///
  /// @return On success, 0.
  /// @return On fail, MS5X_ERR_INVALID_ARG.
  ///
  int ms5x_set_comp_mode(ms5x_t sensor, ms5x_comp_t comp);

  /// @brief  Set oversampling ratio for future conversions
  ///
  /// @return On success, 0
  /// @return On fail, MS5X_ERR_INVALID_ARG
  ///
  int ms5x_set_osr(ms5x_t sensor, ms5x_osr_t temp_osr, ms5x_osr_t pres_osr);

  /// @brief  Initiate a temperature conversion.
  int ms5x_convert_temperature(ms5x_t sensor);

  /// @brief  Initiate a pressure conversion.
  int ms5x_convert_pressure(ms5x_t sensor);

  /// @brief  Get expected duration for the last initiated ADC conversion.
  ///         After calling ms5x_convert_pressure() or
  ///         ms5x_convert_temperature() call ms5x_get_conversion_time_us()
  ///         to get the expected ADC conversion time in microseconds.
  ///
  /// @return Delay in microseconds
  ///
  int ms5x_get_conversion_time_us(ms5x_t sensor);

  /// @brief      Read ADC conversion result and calculate temperature.
  ///             Should be called after ms5x_convert_temperature().
  ///
  /// @param[out] temp
  ///
  /// @return
  int ms5x_read_temperature(ms5x_t sensor, int32_t *temp);

  /// @brief      Read ADC conversion result and calculate the
  ///             temperature-compensated value of pressure.
  ///             Should be called after ms5x_convert_pressure().
  ///
  /// @param[out] pres For MS5525, divide by 10000 to get pressure in psi
  ///                  For other sensors, divide by 100 to get pressure in mbar.
  ///
  /// @return
  int ms5x_read_pressure(ms5x_t sensor, int32_t *temp, int32_t *pres);

  /// @brief      Read temperature.
  ///             Initiates temperature conversion, reads the raw result
  ///             and calculates the temperature using PROM constants.
  /// @note       The microsecond delay function must have been provided to \fn ms5x_init
  ///             during initialization.
  ///
  /// @param[out] temp Divide by 100 to get °C temperature.
  ///
  /// @return
  int ms5x_read_temperature_calculated(ms5x_t sensor, int32_t *temp);

  /// @brief      Read temperature and pressure.
  ///             Initiates temperature conversion, reads the raw result,
  ///             initiates pressure conversion, reads the raw result and uses
  ///             the raw results and PROM constants to calculate the temperature and
  ///             temperature-compensated value pressure value.
  /// @note       The microsecond delay function must have been provided to \fn ms5x_init
  ///             during initialization.
  ///
  /// @param[out] temp  Calculated temperature.
  /// @param[out] pres  Temperature compensated pressure.
  ///
  /// @return     On success, 0
  /// @return     On fail, \e ms5x_err_t
  int ms5x_read_pressure_compensated(ms5x_t sensor, int32_t *temp, int32_t *pres);

#if defined(__cplusplus)
}
#endif

#endif // _MS5X_H_
