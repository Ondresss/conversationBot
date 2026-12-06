cmake_minimum_required(VERSION 3.16)

find_path(LGPIO_INCLUDE_DIR NAMES lgpio.h)
find_library(LGPIO_LIBRARY NAMES lgpio)

if(NOT LGPIO_INCLUDE_DIR OR NOT LGPIO_LIBRARY)
    message(FATAL_ERROR "Could not find lgpio library")
endif()

add_library(dev_config STATIC
    DevConfigLgpio.cpp
    DevConfigLgpio.h
)

target_include_directories(dev_config
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${LGPIO_INCLUDE_DIR}
)

target_link_libraries(dev_config
    PUBLIC
        ${LGPIO_LIBRARY}
)

target_compile_options(dev_config PRIVATE -Wall -Wextra -Wpedantic)