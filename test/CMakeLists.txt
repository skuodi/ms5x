cmake_minimum_required(VERSION 3.25.0)
project(ms5x_test LANGUAGES C)

add_executable(test_ms5x)
target_sources(test_ms5x PRIVATE test_ms5x.c common.c)

target_link_libraries(test_ms5x ms5x)

add_test(NAME test_invalid_device_address_will_be_unreachable
         COMMAND test_ms5x MS5607-02BA03 0x76 0x77 4096)
set_property(TEST test_invalid_device_address_will_be_unreachable PROPERTY WILL_FAIL TRUE)

add_test(NAME test_invalid_osr_will_fail_initalization
         COMMAND test_ms5x MS5803-02BA 0x76 0x76 8192)

set_property(TEST test_invalid_osr_will_fail_initalization PROPERTY WILL_FAIL TRUE)

add_test(NAME test_ms5607_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5607-02BA03 0x76 0x76 4096)

add_test(NAME test_ms5611_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5611-01BA03 0x77 0x77 4096)

add_test(NAME test_ms5637_02ba03_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5637-02BA03 0x76 0x76 8192)

add_test(NAME test_ms5637_30ba_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5637-30BA 0x76 0x76 8192)

add_test(NAME test_ms5803_01ba_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5803-01BA 0x77 0x77 4096)

add_test(NAME test_ms5803_02ba_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5803-02BA 0x77 0x77 4096)

add_test(NAME test_ms5803_05ba_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5803-05BA 0x77 0x77 4096)

add_test(NAME test_ms5803_14ba_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5803-14BA 0x77 0x77 4096)

add_test(NAME test_ms5803_30ba_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5803-30BA 0x77 0x77 4096)

add_test(NAME test_ms5837_02ba21_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5837-02BA21 0x76 0x76 8192)

add_test(NAME test_ms5839_02ba36_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5839-02BA36 0x76 0x76 8192)

add_test(NAME test_ms5840_02ba36_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5840-02BA36 0x76 0x76 8192)

add_test(NAME test_ms8607_02ba01_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS8607-02BA01 0x76 0x76 8192)

add_test(NAME test_ms5525dso_sb005gs_pressure_and_temperature_conversion_is_correct
         COMMAND test_ms5x MS5525DSO-SB005GS 0x76 0x76 4096)
