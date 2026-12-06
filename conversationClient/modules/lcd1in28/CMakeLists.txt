cmake_minimum_required(VERSION 3.16)

find_path(LGPIO_INCLUDE_DIR NAMES lgpio.h)
find_library(LGPIO_LIBRARY NAMES lgpio)

if(NOT LGPIO_INCLUDE_DIR OR NOT LGPIO_LIBRARY)
    message(FATAL_ERROR "Could not find lgpio library")
endif()

add_library(lcd1in28 STATIC
    Lcd1in28.cpp
    Lcd1in28.h
)

target_include_directories(lcd1in28
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${LGPIO_INCLUDE_DIR}
)

target_link_libraries(lcd1in28
    PUBLIC
        ${LGPIO_LIBRARY}
)

target_compile_options(lcd1in28 PRIVATE -Wall -Wextra -Wpedantic)