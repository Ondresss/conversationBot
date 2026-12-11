cmake_minimum_required(VERSION 3.16)

find_path(LGPIO_INCLUDE_DIR NAMES lgpio.h)
find_library(LGPIO_LIBRARY NAMES lgpio)

if(NOT LGPIO_INCLUDE_DIR OR NOT LGPIO_LIBRARY)
    message(FATAL_ERROR "Could not find lgpio library")
endif()

add_library(ina219 STATIC
    Ina219.cpp
    Ina219.h
)

target_include_directories(ina219
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${LGPIO_INCLUDE_DIR}
)

target_link_libraries(ina219
    PUBLIC
        ${LGPIO_LIBRARY}
)

target_compile_options(ina219 PRIVATE -Wall -Wextra -Wpedantic)