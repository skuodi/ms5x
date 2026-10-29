cmake_minimum_required(VERSION 3.25.0)

if(NOT ESP_PLATFORM)

  if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_LIST_DIR)
    project(ms5x
            LANGUAGES C
            HOMEPAGE_URL https://github.com/skuodi/ms5x)
  endif()

  if(NOT (CMAKE_C_COMPILER_ID STREQUAL "MSVC"))
    enable_language(CXX ASM)
  else()
    enable_language(CXX)
  endif()

endif()

if(ESP_PLATFORM)

  idf_component_register(SRCS
                         ms5x.c
                         INCLUDE_DIRS
                         ${CMAKE_CURRENT_LIST_DIR})

else()

  add_library(ms5x STATIC)
  target_sources(ms5x PRIVATE ms5x.c)
  target_include_directories(ms5x PUBLIC ${CMAKE_CURRENT_LIST_DIR})

  if(ENABLE_TESTING)
    include(CTest)
    add_subdirectory("test")
  endif()

endif()
