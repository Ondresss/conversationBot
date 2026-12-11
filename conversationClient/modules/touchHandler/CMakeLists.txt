cmake_minimum_required(VERSION 3.16)

find_path(LGPIO_INCLUDE_DIR NAMES lgpio.h)
find_library(LGPIO_LIBRARY NAMES lgpio)

if(NOT LGPIO_INCLUDE_DIR OR NOT LGPIO_LIBRARY)
    message(FATAL_ERROR "Could not find lgpio library")
endif()

add_library(touchHandler STATIC
    TouchHandler.cpp
    TouchHandler.h
)

target_include_directories(touchHandler
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${LGPIO_INCLUDE_DIR}
)

target_link_libraries(touchHandler
    PUBLIC
        ${LGPIO_LIBRARY}
        i2cBus
)

target_compile_options(touchHandler PRIVATE -Wall -Wextra -Wpedantic)