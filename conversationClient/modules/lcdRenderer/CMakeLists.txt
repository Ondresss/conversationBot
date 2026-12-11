cmake_minimum_required(VERSION 3.16)

find_path(LGPIO_INCLUDE_DIR NAMES lgpio.h)
find_library(LGPIO_LIBRARY NAMES lgpio)

if(NOT LGPIO_INCLUDE_DIR OR NOT LGPIO_LIBRARY)
    message(FATAL_ERROR "Could not find lgpio library")
endif()


set(FONT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Fonts")      
file(GLOB FONT_C_SOURCES "${FONT_DIR}/*.c")
file(GLOB FONT_H_SOURCES "${FONT_DIR}/*.h")


add_library(lcdRenderer STATIC
    LcdRenderer.cpp
    LcdRenderer.h
    ${FONT_C_SOURCES}
    ${FONT_H_SOURCES}
)

target_include_directories(lcdRenderer
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${LGPIO_INCLUDE_DIR}
)

target_link_libraries(lcdRenderer
    PUBLIC
        ${LGPIO_LIBRARY}
)

target_compile_options(lcdRenderer PRIVATE -Wall -Wextra -Wpedantic)