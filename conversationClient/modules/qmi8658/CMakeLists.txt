cmake_minimum_required(VERSION 3.16)

find_path(LGPIO_INCLUDE_DIR NAMES lgpio.h)
find_library(LGPIO_LIBRARY NAMES lgpio)

if(NOT LGPIO_INCLUDE_DIR OR NOT LGPIO_LIBRARY)
    message(FATAL_ERROR "Could not find lgpio library")
endif()

add_library(qmi8658 STATIC
    QMI8658.cpp
    QMI8658.h
)

target_include_directories(qmi8658
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${LGPIO_INCLUDE_DIR}
)

target_link_libraries(qmi8658
    PUBLIC
        ${LGPIO_LIBRARY}
)

target_compile_options(qmi8658 PRIVATE -Wall -Wextra -Wpedantic)