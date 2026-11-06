#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "ms5x.h"

#define MS5X_VALID(h)     (h && h->write_func && h->read_func && h->delay_func && h->prom.crc_valid)
#define MS5X_CFG_VALID(c) (c && c->write_func && c->read_func && (c->variant < BARO_UNKNOWN))

#define TWOPOW(x) ((x == 0 ? 1 : (uint64_t)2 << (x - 1)))

#define MULBYTWOPOW(v, p) ((int64_t)(v) << p)
#define DIVBYTWOPOW(v, p) ((int64_t)(v) >> p)

// clang-format off

// Sensors use the same compensation algorithm with different exponents
// q[1]-q[7] are first-order compensation exponents for each sensor. q[0] is the pressure scale factor
#define MS5525DSO_DB001DS_F1_EXP_INIT(q) do{q[0]=01;q[1]=15;q[2]=17;q[3]=7;q[4]=5;q[5]=7;q[6]=21;q[7]=15;}while(0)
#define MS5525DSO_DB002GS_F1_EXP_INIT(q) do{q[0]=01;q[1]=14;q[2]=16;q[3]=8;q[4]=6;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5525DSO_DB002DS_F1_EXP_INIT(q) do{q[0]=01;q[1]=16;q[2]=18;q[3]=6;q[4]=4;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5525DSO_SB005GS_F1_EXP_INIT(q) do{q[0]=01;q[1]=16;q[2]=17;q[3]=6;q[4]=5;q[5]=7;q[6]=21;q[7]=15;}while(0)
#define MS5525DSO_DB005DS_F1_EXP_INIT(q) do{q[0]=01;q[1]=17;q[2]=19;q[3]=5;q[4]=3;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5525DSO_SB005DS_F1_EXP_INIT(q) do{q[0]=01;q[1]=17;q[2]=19;q[3]=5;q[4]=3;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5525DSO_SB015GS_F1_EXP_INIT(q) do{q[0]=01;q[1]=16;q[2]=17;q[3]=6;q[4]=5;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5525DSO_DB015AS_F1_EXP_INIT(q) do{q[0]=01;q[1]=16;q[2]=17;q[3]=6;q[4]=5;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5525DSO_DB015DS_F1_EXP_INIT(q) do{q[0]=01;q[1]=17;q[2]=19;q[3]=5;q[4]=3;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5525DSO_DB030AS_F1_EXP_INIT(q) do{q[0]=01;q[1]=17;q[2]=18;q[3]=5;q[4]=4;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5525DSO_SB030GS_F1_EXP_INIT(q) do{q[0]=01;q[1]=17;q[2]=18;q[3]=5;q[4]=4;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5525DSO_DB030DS_F1_EXP_INIT(q) do{q[0]=01;q[1]=18;q[2]=21;q[3]=4;q[4]=1;q[5]=7;q[6]=22;q[7]=15;}while(0)
#define MS5607_02BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=16;q[2]=17;q[3]=7;q[4]=6;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS5611_01BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=15;q[2]=16;q[3]=8;q[4]=7;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS5637_02BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=16;q[2]=17;q[3]=7;q[4]=6;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS5637_30BA_F1_EXP_INIT(q)       do{q[0]=10;q[1]=15;q[2]=16;q[3]=8;q[4]=7;q[5]=8;q[6]=23;q[7]=13;}while(0)
#define MS5803_01BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=15;q[2]=16;q[3]=8;q[4]=7;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS5803_02BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=16;q[2]=17;q[3]=7;q[4]=6;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS5803_05BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=17;q[2]=18;q[3]=7;q[4]=5;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS5803_14BA_F1_EXP_INIT(q)       do{q[0]=10;q[1]=15;q[2]=16;q[3]=8;q[4]=7;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS5803_30BA_F1_EXP_INIT(q)       do{q[0]=10;q[1]=15;q[2]=16;q[3]=8;q[4]=7;q[5]=8;q[6]=23;q[7]=13;}while(0)
#define MS5837_02BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=16;q[2]=17;q[3]=7;q[4]=6;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS5837_30BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=15;q[2]=16;q[3]=8;q[4]=7;q[5]=8;q[6]=23;q[7]=13;}while(0)
#define MS5839_02BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=16;q[2]=17;q[3]=7;q[4]=6;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS5840_02BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=16;q[2]=17;q[3]=7;q[4]=6;q[5]=8;q[6]=23;q[7]=15;}while(0)
#define MS8607_02BA_F1_EXP_INIT(q)       do{q[0]=01;q[1]=16;q[2]=17;q[3]=7;q[4]=6;q[5]=8;q[6]=23;q[7]=15;}while(0)

// This is the table of second-order compensation exponents for each sensor
#define MS5607_02BA_F2_EXP_INIT(r)       do{r[0]=0;r[1]=0;r[2]=0;r[3]=37;r[4]=61;r[5]=4;r[6]= 2;r[7]=0;r[8]= 0;r[9]=15;r[10]=0;r[11]= 9;r[12]=1;r[13]= 1;r[14]=31;r[15]=15;}while(0)
#define MS5611_01BA_F2_EXP_INIT(r)       do{r[0]=0;r[1]=0;r[2]=0;r[3]=37;r[4]= 5;r[5]=1;r[6]= 5;r[7]=1;r[8]= 1;r[9]= 7;r[10]=0;r[11]=11;r[12]=1;r[13]= 1;r[14]=31;r[15]=15;}while(0)
#define MS5637_02BA_F2_EXP_INIT(r)       do{r[0]=0;r[1]=0;r[2]=5;r[3]=38;r[4]=61;r[5]=4;r[6]=29;r[7]=0;r[8]= 0;r[9]=17;r[10]=4;r[11]=29;r[12]=4;r[13]= 3;r[14]=33;r[15]=15;}while(0)
#define MS5637_30BA_F2_EXP_INIT(r)       do{r[0]=1;r[1]=4;r[2]=2;r[3]=37;r[4]= 3;r[5]=1;r[6]= 5;r[7]=3;r[8]= 0;r[9]= 7;r[10]=0;r[11]= 4;r[12]=0;r[13]= 3;r[14]=33;r[15]=13;}while(0)
#define MS5803_01BA_F2_EXP_INIT(r)       do{r[0]=3;r[1]=0;r[2]=1;r[3]=31;r[4]= 3;r[5]=0;r[6]= 7;r[7]=3;r[8]= 0;r[9]= 0;r[10]=0;r[11]= 2;r[12]=0;r[13]= 0;r[14]= 0;r[15]=15;}while(0)
#define MS5803_02BA_F2_EXP_INIT(r)       do{r[0]=0;r[1]=0;r[2]=0;r[3]= 0;r[4]= 3;r[5]=3;r[6]= 7;r[7]=3;r[8]= 0;r[9]= 0;r[10]=0;r[11]= 3;r[12]=0;r[13]= 3;r[14]=33;r[15]=15;}while(0)
#define MS5803_05BA_F2_EXP_INIT(r)       do{r[0]=0;r[1]=0;r[2]=0;r[3]= 0;r[4]=18;r[5]=7;r[6]= 5;r[7]=8;r[8]=23;r[9]=15;r[10]=0;r[11]= 0;r[12]=0;r[13]= 0;r[14]= 0;r[15]=15;}while(0)
#define MS5803_14BA_F2_EXP_INIT(r)       do{r[0]=1;r[1]=4;r[2]=7;r[3]=37;r[4]= 3;r[5]=1;r[6]= 5;r[7]=3;r[8]= 0;r[9]= 7;r[10]=0;r[11]= 4;r[12]=0;r[13]= 3;r[14]=33;r[15]=15;}while(0)
#define MS5803_30BA_F2_EXP_INIT(r)       do{r[0]=1;r[1]=4;r[2]=7;r[3]=37;r[4]= 3;r[5]=1;r[6]= 5;r[7]=3;r[8]= 0;r[9]= 7;r[10]=0;r[11]= 4;r[12]=0;r[13]= 3;r[14]=33;r[15]=13;}while(0)
#define MS5837_02BA_F2_EXP_INIT(r)       do{r[0]=0;r[1]=0;r[2]=0;r[3]= 0;r[4]=31;r[5]=3;r[6]=63;r[7]=5;r[8]= 0;r[9]= 0;r[10]=0;r[11]= 0;r[12]=0;r[13]=11;r[14]=35;r[15]=15;}while(0)
#define MS5837_30BA_F2_EXP_INIT(r)       do{r[0]=1;r[1]=4;r[2]=2;r[3]=37;r[4]= 3;r[5]=1;r[6]= 5;r[7]=3;r[8]= 0;r[9]= 7;r[10]=0;r[11]= 4;r[12]=0;r[13]= 3;r[14]=33;r[15]=13;}while(0)
#define MS8607_02BA_F2_EXP_INIT(r)       do{r[0]=0;r[1]=0;r[2]=5;r[3]=38;r[4]=61;r[5]=4;r[6]=29;r[7]=4;r[8]= 0;r[9]=17;r[10]=0;r[11]= 9;r[12]=0;r[13]= 3;r[14]=33;r[15]=15;}while(0)

// clang-format on


static uint16_t osr_delay_us[] = {MS5X_OSR_256_DELAY_US,  MS5X_OSR_512_DELAY_US,
                                  MS5X_OSR_1024_DELAY_US, MS5X_OSR_2048_DELAY_US,
                                  MS5X_OSR_4096_DELAY_US, MS5X_OSR_8192_DELAY_US};

#if(!MS5X_NO_MALLOC)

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

/// @brief  Calculate 4-bit CRC over the provided buffer.
/// @return 4-bit CRC value
static uint8_t _crc4(const uint16_t prom[8])
{
  uint16_t crc = 0;

  for(int cnt = 0; cnt < 16; cnt++) // operation is performed on bytes
  {                                 // choose LSB or MSB
    if(cnt % 2)
      crc ^= ((prom[cnt >> 1]) & 0x00FF);
    else
      crc ^= (prom[cnt >> 1] >> 8);

    for(uint8_t n_bit = 8; n_bit > 0; n_bit--)
    {
      if(crc & (0x8000))
        crc = (crc << 1) ^ 0x3000;
      else
        crc = (crc << 1);
    }
  }
  return crc >>= 12; // final 4-bit reminder is CRC code
}

/// @brief Read raw ADC value.
static int _ms5x_read_conversion_result(ms5x_t sensor, uint32_t *result)
{
  sensor->buf[0] = MS5X_CMD_ADC_READ;

  if(sensor->write_func(sensor->iface, sensor->addr, &sensor->buf[0], 1) != 1)
    return MS5X_FAIL;
  if(sensor->read_func(sensor->iface, sensor->addr, &sensor->buf[0], 3) != 3)
    return MS5X_FAIL;

  *result = ((uint32_t)sensor->buf[0] << 16) | ((uint32_t)sensor->buf[1] << 8) |
            ((uint32_t)sensor->buf[2] << 0);

  return MS5X_OK;
}

/// @brief First-order compensation algorithm
static void _ms5x_comp_first_order(ms5x_t s, int32_t *temp, int32_t *pres, int64_t *offset,
                                   int64_t *sensitivity, int64_t *dt)
{
  *dt = s->temp_raw - MULBYTWOPOW(s->prom.c[5], s->q[5]);
  *temp = 2000 + DIVBYTWOPOW(*dt * s->prom.c[6], s->q[6]);

  if(pres)
  {
    *offset = MULBYTWOPOW(s->prom.c[2], s->q[2]) + DIVBYTWOPOW((*dt * s->prom.c[4]), s->q[4]);
    *sensitivity = MULBYTWOPOW(s->prom.c[1], s->q[1]) + DIVBYTWOPOW((*dt * s->prom.c[3]), s->q[3]);
    *pres = DIVBYTWOPOW((DIVBYTWOPOW(s->pres_raw * *sensitivity, 21) - *offset), s->q[7]);
  }
}

static void _ms5x_comp(ms5x_t s, int32_t *temp, int32_t *pres)
{
  int64_t offset = 0, sensitivity = 0, dt = 0;
  _ms5x_comp_first_order(s, temp, pres, &offset, &sensitivity, &dt);

  // First-order compensation is done.
  if(!s->compensation)
    return;

  if(*temp >= 2000)
  {
    if(pres)
      offset -= DIVBYTWOPOW(s->r[0] * (*temp - 2000) * (*temp - 2000), s->r[1]);

    *temp -= DIVBYTWOPOW(s->r[2] * dt * dt, s->r[3]);
  }
  else // if(*temp < 2000)
  {
    if(pres)
    {
      offset -= DIVBYTWOPOW(s->r[4] * (*temp - 2000) * (*temp - 2000), s->r[5]);
      sensitivity -=
        DIVBYTWOPOW(DIVBYTWOPOW(s->r[6] * (*temp - 2000) * (*temp - 2000), s->r[7]), s->r[8]);

      if(*temp < -1500)
      {
        offset -= DIVBYTWOPOW(s->r[9] * (*temp - 2000) * (*temp - 2000), s->r[10]);
        sensitivity -= DIVBYTWOPOW(s->r[11] * (*temp - 2000) * (*temp - 2000), s->r[12]);
      }
    }

    *temp -= DIVBYTWOPOW(s->r[13] * dt * dt, s->r[14]);
  }

  if(pres)
    *pres = DIVBYTWOPOW((DIVBYTWOPOW(s->pres_raw * sensitivity, 21)) - offset, s->r[15]) * s->q[0];
}

static void _ms5525dso_comp(ms5x_t sensor, int32_t *temp, int32_t *pres)
{
  int64_t offset = 0, sensitivity = 0, dt = 0;
  _ms5x_comp_first_order(sensor, temp, pres, &offset, &sensitivity, &dt);
  // MS5525DSO only supports first-order compensation
}

static void _ms5803_01ba_comp(ms5x_t s, int32_t *temp, int32_t *pres)
{
  int64_t offset = 0, sensitivity = 0, dt = 0;
  _ms5x_comp_first_order(s, temp, pres, &offset, &sensitivity, &dt);

  // First-order compensation is done.
  if(!s->compensation)
    return;

  if(*temp >= 2000)
  {
    if(*temp >= 4500)
      sensitivity += DIVBYTWOPOW((*temp - 4500) * (*temp - 4500), 3);
  }
  else // if(*temp < 2000)
  {
    if(pres)
    {
      offset -= DIVBYTWOPOW(s->r[4] * (*temp - 2000) * (*temp - 2000), s->r[5]);
      sensitivity -=
        DIVBYTWOPOW(DIVBYTWOPOW(s->r[6] * (*temp - 2000) * (*temp - 2000), s->r[7]), s->r[8]);

      if(*temp < -1500)
      {
        offset -= DIVBYTWOPOW(s->r[9] * (*temp - 2000) * (*temp - 2000), s->r[10]);
        sensitivity -= DIVBYTWOPOW(s->r[11] * (*temp - 2000) * (*temp - 2000), s->r[12]);
      }
    }

    *temp -= DIVBYTWOPOW(s->r[13] * dt * dt, s->r[14]);
  }

  if(pres)
    *pres = DIVBYTWOPOW((DIVBYTWOPOW(s->pres_raw * sensitivity, 21)) - offset, s->r[15]) * s->q[0];
}

static void _ms5839x40_comp(ms5x_t sensor, int32_t *temp, int32_t *pres)
{
  int64_t offset = 0, sensitivity = 0, dt = 0;

  _ms5x_comp_first_order(sensor, temp, pres, &offset, &sensitivity, &dt);

  // First-order compensation is done.
  if(!sensor->compensation)
    return;

  if(*temp < 2000)
  {
    if(pres)
    {
      if(*temp <= 1000)
      {
        offset -= DIVBYTWOPOW(35 * (*temp - 2000) * (*temp - 2000), 3);
        sensitivity -= DIVBYTWOPOW(63 * (*temp - 2000) * (*temp - 2000), 5);
        *temp -= DIVBYTWOPOW((14 * dt * dt), 35);
      }
      else
      {
        offset -= DIVBYTWOPOW(30 * (*temp - 2000) * (*temp - 2000), 8);
        *temp -= DIVBYTWOPOW((12 * dt * dt), 35);
      }
    }
  }

  if(pres)
    *pres =
      DIVBYTWOPOW((DIVBYTWOPOW((sensor->pres_raw * sensitivity), 21)) - offset, 15) * sensor->q[0];
}

ms5x_t ms5x_init(ms5x_init_conf_t *cfg, ms5x_t sensor)
{
#if(!MS5X_NO_MALLOC)
  sensor = NULL;
#endif

  if(!MS5X_CFG_VALID(cfg))
    return NULL;

  if(cfg->variant != BARO_MS8607_02BA && cfg->variant < BARO_MS5637)
    if(cfg->temp_osr > MS5X_OSR_4096 || cfg->pres_osr > MS5X_OSR_4096)
      return NULL;

  if(!sensor && !(sensor = (ms5x_t)calloc(1, sizeof(struct ms5x))))
    return NULL;

  sensor->iface = cfg->iface;
  sensor->addr = cfg->addr;
  sensor->write_func = cfg->write_func;
  sensor->read_func = cfg->read_func;
  sensor->delay_func = cfg->delay_func;
  sensor->variant = cfg->variant;
  sensor->temp_osr = cfg->temp_osr;
  sensor->pres_osr = cfg->pres_osr;
  sensor->compensation = cfg->compensation;

  switch(sensor->variant)
  {
  case BARO_MS5525DSO_DB001DS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_DB001DS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_DB002GS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_DB002GS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_DB002DS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_DB002DS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_SB005GS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_SB005GS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_DB005DS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_DB005DS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_SB005DS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_SB005DS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_SB015GS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_SB015GS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_DB015AS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_DB015AS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_DB015DS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_DB015DS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_DB030AS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_DB030AS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_SB030GS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_SB030GS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5525DSO_DB030DS:
    sensor->calc_values = _ms5525dso_comp;
    MS5525DSO_DB030DS_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5607_02BA:
    sensor->calc_values = _ms5x_comp;
    MS5607_02BA_F1_EXP_INIT(sensor->q);
    MS5607_02BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5611_01BA:
    sensor->calc_values = _ms5x_comp;
    MS5611_01BA_F1_EXP_INIT(sensor->q);
    MS5611_01BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5637_02BA:
    sensor->calc_values = _ms5x_comp;
    MS5637_02BA_F1_EXP_INIT(sensor->q);
    MS5637_02BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5637_30BA:
    sensor->calc_values = _ms5x_comp;
    MS5637_30BA_F1_EXP_INIT(sensor->q);
    MS5637_30BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5803_01BA:
    sensor->calc_values = _ms5803_01ba_comp;
    MS5803_01BA_F1_EXP_INIT(sensor->q);
    MS5803_01BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5803_02BA:
    sensor->calc_values = _ms5x_comp;
    MS5803_02BA_F1_EXP_INIT(sensor->q);
    MS5803_02BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5803_05BA:
    sensor->calc_values = _ms5x_comp;
    MS5803_05BA_F1_EXP_INIT(sensor->q);
    MS5803_05BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5803_14BA:
    sensor->calc_values = _ms5x_comp;
    MS5803_14BA_F1_EXP_INIT(sensor->q);
    MS5803_14BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5803_30BA:
    sensor->calc_values = _ms5x_comp;
    MS5803_30BA_F1_EXP_INIT(sensor->q);
    MS5803_30BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5837_02BA:
    sensor->calc_values = _ms5x_comp;
    MS5837_02BA_F1_EXP_INIT(sensor->q);
    MS5837_02BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5837_30BA:
    sensor->calc_values = _ms5x_comp;
    MS5837_30BA_F1_EXP_INIT(sensor->q);
    MS5837_30BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_MS5839_02BA:
    sensor->calc_values = _ms5839x40_comp;
    MS5839_02BA_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS5840_02BA:
    sensor->calc_values = _ms5839x40_comp;
    MS5840_02BA_F1_EXP_INIT(sensor->q);
    break;
  case BARO_MS8607_02BA:
    sensor->calc_values = _ms5x_comp;
    MS8607_02BA_F1_EXP_INIT(sensor->q);
    MS8607_02BA_F2_EXP_INIT(sensor->r);
    break;
  case BARO_UNKNOWN: break; // We should never get here because of the MS5X_CFG_VALID check.
  }

  return sensor;
}

int ms5x_deinit(ms5x_t sensor)
{
  if(!sensor)
    return MS5X_ERR_INVALID_ARG;
  memset(sensor, 0, sizeof(struct ms5x));

#if(!MS5X_NO_MALLOC)
  free(sensor);
#endif

  return MS5X_OK;
}

int ms5x_reset(ms5x_t sensor)
{
  sensor->buf[0] = MS5X_CMD_RESET;

  if(sensor->write_func(sensor->iface, sensor->addr, &sensor->buf[0], 1) != 1)
    return MS5X_FAIL;

  if(sensor->delay_func)
    sensor->delay_func(MS5X_RESET_DELAY_US);

  return MS5X_OK;
}

int ms5x_verify_prom(ms5x_t sensor)
{
  int i = (sensor->variant < BARO_MS5637) ? 8 : 7;

  for(sensor->buf[0] = MS5X_CMD_PROM_READ + ((i - 1) << 1); i; --i, sensor->buf[0] -= 2)
  {
    if(sensor->write_func(sensor->iface, sensor->addr, &sensor->buf[0], 1) != 1)
      return MS5X_FAIL;
    if(sensor->read_func(sensor->iface, sensor->addr, &sensor->buf[1], 2) != 2)
      return MS5X_FAIL;
    sensor->prom.c[i - 1] = (sensor->buf[1] << 8) | (sensor->buf[2] << 0);
  }

  // Extract CRC and clear CRC nibble.
  if(sensor->variant < BARO_MS5637)
  {
    sensor->prom.crc_valid = sensor->prom.c[7] & 0x000F;
    sensor->prom.c[7] &= 0xFFF0;
  }
  else
  {
    sensor->prom.crc_valid = (sensor->prom.c[0] >> 12);
    sensor->prom.c[0] &= 0x0FFF;
    sensor->prom.c[7] = 0;
  }

  // Compare calculated and received CRC.
  if(_crc4(sensor->prom.c) != sensor->prom.crc_valid)
  {
    sensor->prom.crc_valid = false;
    return MS5X_ERR_INVALID_CRC;
  }
  sensor->prom.crc_valid = true;
  return MS5X_OK;
}

inline int ms5x_set_comp_mode(ms5x_t sensor, ms5x_comp_t comp)
{
  sensor->compensation = comp;
  return MS5X_OK;
}

int ms5x_set_osr(ms5x_t sensor, ms5x_osr_t temp_osr, ms5x_osr_t pres_osr)
{
  if(sensor->variant != BARO_MS8607_02BA && sensor->variant < BARO_MS5637)
    if(temp_osr > MS5X_OSR_4096 || pres_osr > MS5X_OSR_4096)
      return MS5X_ERR_INVALID_ARG;

  sensor->temp_osr = temp_osr;
  sensor->pres_osr = pres_osr;

  return MS5X_OK;
}

int ms5x_convert_temperature(ms5x_t sensor)
{
  sensor->buf[0] = MS5X_CMD_CONVERT_D2 | sensor->temp_osr;

  if(sensor->write_func(sensor->iface, sensor->addr, &sensor->buf[0], 1) != 1)
    return MS5X_FAIL;

  sensor->conv_delay_us = osr_delay_us[sensor->temp_osr >> 1];

  return MS5X_OK;
}

int ms5x_convert_pressure(ms5x_t sensor)
{
  sensor->buf[0] = MS5X_CMD_CONVERT_D1 | sensor->pres_osr;

  if(sensor->write_func(sensor->iface, sensor->addr, &sensor->buf[0], 1) != 1)
    return MS5X_FAIL;
  sensor->conv_delay_us = osr_delay_us[sensor->pres_osr >> 1];

  return MS5X_OK;
}

int ms5x_get_conversion_time_us(ms5x_t sensor)
{
  return sensor->conv_delay_us;
}

int ms5x_read_temperature(ms5x_t sensor, int32_t *temp)
{
  int ret = 0;
  if((ret = _ms5x_read_conversion_result(sensor, &sensor->temp_raw)))
    return ret;
  sensor->calc_values(sensor, temp, NULL);
  return MS5X_OK;
}

int ms5x_read_pressure(ms5x_t sensor, int32_t *temp, int32_t *pres)
{
  int ret = 0;
  if((ret = _ms5x_read_conversion_result(sensor, &sensor->pres_raw)))
    return ret;
  sensor->calc_values(sensor, temp, pres);
  return MS5X_OK;
}

int ms5x_read_temperature_calculated(ms5x_t sensor, int32_t *temp)
{
  int ret = 0;
  if(!MS5X_VALID(sensor))
    return MS5X_ERR_INVALID_ARG;

  if((ret = ms5x_convert_temperature(sensor)))
    return ret;

  // delay_func must have been defined, otherwise reading the conversion
  // value before the conversion time has elapsed will return a wrong value
  // so we let a crash occur instead of silently returning wrong values
  sensor->delay_func(ms5x_get_conversion_time_us(sensor));

  return ms5x_read_temperature(sensor, temp);
}

int ms5x_read_pressure_compensated(ms5x_t sensor, int32_t *temp, int32_t *pres)
{
  int ret = 0;
  if(!MS5X_VALID(sensor))
    return MS5X_ERR_INVALID_ARG;

  if((ret = ms5x_convert_temperature(sensor)))
    return ret;

  // delay_func must have been defined, otherwise reading the conversion
  // value before the conversion time has elapsed will return a wrong value
  // so we let a crash occur instead of silently returning wrong values
  sensor->delay_func(ms5x_get_conversion_time_us(sensor));

  if((ret = ms5x_read_temperature(sensor, temp)))
    return ret;

  if((ret = ms5x_convert_pressure(sensor)))
    return ret;

  // delay_func must have been defined, otherwise reading the conversion
  // value before the conversion time has elapsed will return a wrong value
  // so we let a crash occur instead of silently returning wrong values
  sensor->delay_func(ms5x_get_conversion_time_us(sensor));

  return ms5x_read_pressure(sensor, temp, pres);
}
