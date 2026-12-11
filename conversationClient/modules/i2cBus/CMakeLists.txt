cmake_minimum_required(VERSION 3.16)

find_path(LGPIO_INCLUDE_DIR NAMES lgpio.h)
find_library(LGPIO_LIBRARY NAMES lgpio)

if(NOT LGPIO_INCLUDE_DIR OR NOT LGPIO_LIBRARY)
    message(FATAL_ERROR "Could not find lgpio library")
endif()

add_library(i2cBus STATIC
    I2CBus.cpp
    I2CBus.h
)

target_include_directories(i2cBus
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${LGPIO_INCLUDE_DIR}
)

target_link_libraries(i2cBus
    PUBLIC
        ${LGPIO_LIBRARY}
)

target_compile_options(i2cBus PRIVATE -Wall -Wextra -Wpedantic)