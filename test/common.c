#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)

#include <windows.h>
#define usleep(t) Sleep(t / 1000)

#else

#include <signal.h>
#include <unistd.h>

#endif

#include "common.h"
#include "ms5x.h"

// The following test data is from component datasheets.
// MS5525DSO-SB005GS
#define TEST_DATA_MS5525DSO_SB005GS                                                                \
  {                                                                                                \
    .c0 = 0, .c1 = 36402, .c2 = 39473, .c3 = 40393, .c4 = 29523, .c5 = 29854, .c6 = 21917,         \
    .c7 = 0, .d1 = 5240585, .d2 = 3869265, .p = 24996, .t = 2501,                                  \
  }

// MS5607-02BA03
#define TEST_DATA_MS5607_02BA                                                                      \
  {                                                                                                \
    .c0 = 0, .c1 = 46372, .c2 = 43981, .c3 = 29059, .c4 = 27842, .c5 = 31553, .c6 = 28165,         \
    .c7 = 0, .d1 = 6465444, .d2 = 8077636, .p = 110002, .t = 2000,                                 \
  }

// MS5611-01BA03
#define TEST_DATA_MS5611_01BA                                                                      \
  {                                                                                                \
    .c0 = 0, .c1 = 40127, .c2 = 36924, .c3 = 23317, .c4 = 23282, .c5 = 33464, .c6 = 28312,         \
    .c7 = 0x4500, .d1 = 9085466, .d2 = 8569150, .p = 100009, .t = 2007,                            \
  }

// MS5637-02BA03
#define TEST_DATA_MS5637_02BA                                                                      \
  {                                                                                                \
    .c0 = 0x45, .c1 = 46372, .c2 = 43981, .c3 = 29059, .c4 = 27842, .c5 = 31553, .c6 = 28165,      \
    .c7 = 0, .d1 = 6465444, .d2 = 8077636, .p = 110002, .t = 2000,                                 \
  }

// MS5637-30BA
#define TEST_DATA_MS5637_30BA                                                                      \
  {                                                                                                \
    .c0 = 0x45, .c1 = 34982, .c2 = 36352, .c3 = 20328, .c4 = 22354, .c5 = 26646, .c6 = 26146,      \
    .c7 = 0, .d1 = 4958179, .d2 = 6815414, .p = 39998 * 10, .t = 1981,                             \
  }

// MS5803-01BA
#define TEST_DATA_MS5803_01BA                                                                      \
  {                                                                                                \
    .c0 = 0, .c1 = 40127, .c2 = 36924, .c3 = 23317, .c4 = 23282, .c5 = 33464, .c6 = 28312,         \
    .c7 = 0x4500, .d1 = 9085466, .d2 = 8569150, .p = 100009, .t = 2007,                            \
  }

// MS5803-02BA
#define TEST_DATA_MS5803_02BA                                                                      \
  {                                                                                                \
    .c0 = 0, .c1 = 46372, .c2 = 43981, .c3 = 29059, .c4 = 27842, .c5 = 31553, .c6 = 28165,         \
    .c7 = 0x4500, .d1 = 6465444, .d2 = 8077636, .p = 110002, .t = 2000,                            \
  }

// MS5803-05BA
#define TEST_DATA_MS5803_05BA                                                                      \
  {                                                                                                \
    .c0 = 0, .c1 = 32428, .c2 = 28100, .c3 = 44250, .c4 = 20003, .c5 = 32747, .c6 = 28266,         \
    .c7 = 0x4500, .d1 = 5251266, .d2 = 8383686, .p = 100002, .t = 2001,                            \
  }

// MS5803-14BA
#define TEST_DATA_MS5803_14BA                                                                      \
  {                                                                                                \
    .c0 = 0, .c1 = 46546, .c2 = 42845, .c3 = 29751, .c4 = 29457, .c5 = 32745, .c6 = 29059,         \
    .c7 = 0x4500, .d1 = 4311550, .d2 = 8387300, .p = 10005 * 10, .t = 2015,                        \
  }

// MS5803-30BA
#define TEST_DATA_MS5803_30BA                                                                      \
  {                                                                                                \
    .c0 = 0, .c1 = 29112, .c2 = 26814, .c3 = 19125, .c4 = 17865, .c5 = 32057, .c6 = 31305,         \
    .c7 = 0x4500, .d1 = 4944364, .d2 = 8198974, .p = 59998 * 10, .t = 1971,                        \
  }

// MS5837-02BA21 with factory settings c0[0..4] = 0
#define TEST_DATA_MS5837_02BA                                                                      \
  {                                                                                                \
    .c0 = ((0b0010101) << 5), .c1 = 46372, .c2 = 43981, .c3 = 29059, .c4 = 27842, .c5 = 31553,     \
    .c6 = 28165, .c7 = 0, .d1 = 6465444, .d2 = 8077636, .p = 110002, .t = 2000,                    \
  }

// MS5837-30BA with factory settings c0[0..4] = 0
#define TEST_DATA_MS5837_30BA                                                                      \
  {                                                                                                \
    .c0 = ((0b0000000) << 5), .c1 = 34982, .c2 = 36352, .c3 = 20328, .c4 = 22354, .c5 = 26646,     \
    .c6 = 26146, .c7 = 0, .d1 = 4958179, .d2 = 6815414, .p = 39998 * 10, .t = 1981,                \
  }

// MS5839-02BA36 with factory settings c0[0..4] = 0
#define TEST_DATA_MS5839_02BA                                                                      \
  {                                                                                                \
    .c0 = ((0b0100100) << 5), .c1 = 46372, .c2 = 43981, .c3 = 29059, .c4 = 27842, .c5 = 31553,     \
    .c6 = 28165, .c7 = 0, .d1 = 6465444, .d2 = 8077636, .p = 110002, .t = 2000,                    \
  }

// MS5840-02BA36 with factory settings c0[0..4] = 0
#define TEST_DATA_MS5840_02BA                                                                      \
  {                                                                                                \
    .c0 = ((0b0100100) << 5), .c1 = 46372, .c2 = 43981, .c3 = 29059, .c4 = 27842, .c5 = 31553,     \
    .c6 = 28165, .c7 = 0, .d1 = 6465444, .d2 = 8077636, .p = 110002, .t = 2000,                    \
  }

// MS5840-02BA36 with factory settings c0[0..4] = 0
#define TEST_DATA_MS8607_02BA                                                                      \
  {                                                                                                \
    .c0 = 0, .c1 = 46372, .c2 = 43981, .c3 = 29059, .c4 = 27842, .c5 = 31553, .c6 = 28165,         \
    .c7 = 0x4500, .d1 = 6465444, .d2 = 8077636, .p = 110002, .t = 2000,                            \
  }

typedef struct test_data_t
{
  uint16_t c0; // First PROM word
  uint16_t c1;
  uint16_t c2;
  uint16_t c3;
  uint16_t c4;
  uint16_t c5;
  uint16_t c6;
  uint16_t c7; // Last PROM word

  uint32_t d1; // Raw ADC reading of pressure
  uint32_t d2; // Raw ADC reading of temperature
  uint32_t t;  // Calculated value of temperature
  uint32_t p;  // Temperature-compensated value of pressure
} test_data_t;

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


int test_ms5x_write_then_read(void *iface, int addr, const uint8_t *out, size_t out_len,
                              uint8_t *in, size_t in_len)
{
  ms5x_mock_t *ms5x = (ms5x_mock_t *)iface;
  if(addr != ms5x->addr)
    return MS5X_ERR_NOT_FOUND;

  if(out && out_len)
  {
    ms5x->cmd = *out;

    if(ms5x->cmd == MS5X_CMD_RESET)
      memset(&ms5x->adc_result, 0, 3);
    else if((ms5x->cmd & 0xF0) == MS5X_CMD_CONVERT_D1)
    {
      ms5x->adc_result[0] = ms5x->d1 >> 16;
      ms5x->adc_result[1] = ms5x->d1 >> 8;
      ms5x->adc_result[2] = ms5x->d1 >> 0;
    }
    else if((ms5x->cmd & 0xF0) == MS5X_CMD_CONVERT_D2)
    {
      ms5x->adc_result[0] = ms5x->d2 >> 16;
      ms5x->adc_result[1] = ms5x->d2 >> 8;
      ms5x->adc_result[2] = ms5x->d2 >> 0;
    }
  }

  if(in && in_len)
  {
    switch(ms5x->cmd & 0xF0)
    {
    case MS5X_CMD_ADC_READ:
      in_len = in_len < 3 ? in_len : 3;
      memcpy(in, &ms5x->adc_result, in_len);
      break;
    case MS5X_CMD_PROM_READ:
      in_len = in_len < sizeof(ms5x->prom) ? in_len : sizeof(ms5x->prom);
      memcpy(in, &ms5x->prom[ms5x->cmd & 0x0F], in_len);
      break;
    default: in_len = 0; break;
    }
  }

  return MS5X_OK;
}

inline void test_ms5x_delay(unsigned long us)
{
  (void)usleep(us);
}

int test_ms5x_setup_common(int argc, char const *argv[], ms5x_mock_t *ms5x)
{
  test_data_t test_data;
  uint8_t     crc;

  if(argc < 5)
    return MS5X_ERR_INVALID_ARG;

  char const *variant = argv[1];
  char const *sensor_address = argv[2];
  char const *test_address = argv[3];
  char const *oversampling = argv[4];

  if(!strcmp(variant, "MS5525DSO-SB005GS"))
  {
    test_data = (test_data_t)TEST_DATA_MS5525DSO_SB005GS;
    ms5x->variant = BARO_MS5525DSO_SB005GS;
  }
  else if(!strcmp(variant, "MS5607-02BA03"))
  {
    test_data = (test_data_t)TEST_DATA_MS5607_02BA;
    ms5x->variant = BARO_MS5607_02BA;
  }
  else if(!strcmp(variant, "MS5611-01BA03"))
  {
    test_data = (test_data_t)TEST_DATA_MS5611_01BA;
    ms5x->variant = BARO_MS5611_01BA;
  }
  else if(!strcmp(variant, "MS5637-02BA03"))
  {
    test_data = (test_data_t)TEST_DATA_MS5637_02BA;
    ms5x->variant = BARO_MS5637_02BA;
  }
  else if(!strcmp(variant, "MS5637-30BA"))
  {
    test_data = (test_data_t)TEST_DATA_MS5637_30BA;
    ms5x->variant = BARO_MS5637_30BA;
  }
  else if(!strcmp(variant, "MS5803-01BA"))
  {
    test_data = (test_data_t)TEST_DATA_MS5803_01BA;
    ms5x->variant = BARO_MS5803_01BA;
  }
  else if(!strcmp(variant, "MS5803-02BA"))
  {
    test_data = (test_data_t)TEST_DATA_MS5803_02BA;
    ms5x->variant = BARO_MS5803_02BA;
  }
  else if(!strcmp(variant, "MS5803-05BA"))
  {
    test_data = (test_data_t)TEST_DATA_MS5803_05BA;
    ms5x->variant = BARO_MS5803_05BA;
  }
  else if(!strcmp(variant, "MS5803-14BA"))
  {
    test_data = (test_data_t)TEST_DATA_MS5803_14BA;
    ms5x->variant = BARO_MS5803_14BA;
  }
  else if(!strcmp(variant, "MS5803-30BA"))
  {
    test_data = (test_data_t)TEST_DATA_MS5803_30BA;
    ms5x->variant = BARO_MS5803_30BA;
  }
  else if(!strcmp(variant, "MS5837-02BA21"))
  {
    test_data = (test_data_t)TEST_DATA_MS5837_02BA;
    ms5x->variant = BARO_MS5837_02BA;
  }
  else if(!strcmp(variant, "MS5837-30BA"))
  {
    test_data = (test_data_t)TEST_DATA_MS5837_30BA;
    ms5x->variant = BARO_MS5837_30BA;
  }
  else if(!strcmp(variant, "MS5839-02BA36"))
  {
    test_data = (test_data_t)TEST_DATA_MS5839_02BA;
    ms5x->variant = BARO_MS5839_02BA;
  }
  else if(!strcmp(variant, "MS5840-02BA36"))
  {
    test_data = (test_data_t)TEST_DATA_MS5840_02BA;
    ms5x->variant = BARO_MS5840_02BA;
  }
  else if(!strcmp(variant, "MS8607-02BA01"))
  {
    test_data = (test_data_t)TEST_DATA_MS8607_02BA;
    ms5x->variant = BARO_MS8607_02BA;
  }
  else
    return MS5X_ERR_INVALID_ARG;

  ms5x->addr = (strtol(sensor_address, NULL, 0) & 0xFF);
  ms5x->test_address = (strtol(test_address, NULL, 0) & 0xFF);

  switch(strtol(oversampling, NULL, 0))
  {
  case 256: ms5x->osr = MS5X_OSR_256; break;
  case 512: ms5x->osr = MS5X_OSR_512; break;
  case 1024: ms5x->osr = MS5X_OSR_1024; break;
  case 2048: ms5x->osr = MS5X_OSR_2048; break;
  case 4096: ms5x->osr = MS5X_OSR_4096; break;
  case 8192: ms5x->osr = MS5X_OSR_8192; break;
  default: return MS5X_ERR_INVALID_ARG; break;
  }

  ms5x->prom[0] = (test_data.c0 >> 8);
  ms5x->prom[1] = (test_data.c0 & 0xFF);
  ms5x->prom[2] = (test_data.c1 >> 8);
  ms5x->prom[3] = (test_data.c1 & 0xFF);
  ms5x->prom[4] = (test_data.c2 >> 8);
  ms5x->prom[5] = (test_data.c2 & 0xFF);
  ms5x->prom[6] = (test_data.c3 >> 8);
  ms5x->prom[7] = (test_data.c3 & 0xFF);
  ms5x->prom[8] = (test_data.c4 >> 8);
  ms5x->prom[9] = (test_data.c4 & 0xFF);
  ms5x->prom[10] = (test_data.c5 >> 8);
  ms5x->prom[11] = (test_data.c5 & 0xFF);
  ms5x->prom[12] = (test_data.c6 >> 8);
  ms5x->prom[13] = (test_data.c6 & 0xFF);
  ms5x->prom[14] = (test_data.c7 >> 8);
  ms5x->prom[15] = (test_data.c7 & 0xFF);

  ms5x->d1 = test_data.d1;
  ms5x->d2 = test_data.d2;
  ms5x->p = test_data.p;
  ms5x->t = test_data.t;

  crc = _crc4((const uint16_t *)(&test_data));

  if(ms5x->variant < BARO_MS5637_02BA)
    ms5x->prom[15] = (ms5x->prom[15] & 0xF0) | (crc << 0);
  else
    ms5x->prom[0] = (ms5x->prom[0] & 0x0F) | (crc << 4);

  return 0;
}
