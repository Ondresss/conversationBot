cmake_minimum_required(VERSION 3.16)

find_path(LGPIO_INCLUDE_DIR NAMES lgpio.h)
find_library(LGPIO_LIBRARY NAMES lgpio)

if(NOT LGPIO_INCLUDE_DIR OR NOT LGPIO_LIBRARY)
    message(FATAL_ERROR "Could not find lgpio library")
endif()

add_library(ak09918 STATIC
    AK09918.cpp
    AK09918.h
)

target_include_directories(ak09918
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${LGPIO_INCLUDE_DIR}
)

target_link_libraries(ak09918
    PUBLIC
        ${LGPIO_LIBRARY}
)

target_compile_options(ak09918 PRIVATE -Wall -Wextra -Wpedantic)