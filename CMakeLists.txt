cmake_minimum_required(VERSION 3.10)

# El benchmark CEC2017 es C; la plantilla y los algoritmos, C++
project(harmony_search C CXX)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-O3)

set(BENCH "${CMAKE_SOURCE_DIR}/benchmark/code")
if(NOT EXISTS "${BENCH}/cec17.c")
    message(FATAL_ERROR "Falta el benchmark. Ejecuta antes: bash setup.sh")
endif()

include_directories("common" "inc" "${BENCH}")
add_library(cec17 STATIC "${BENCH}/cec17.c" "${BENCH}/cec17_test_func.c")

file(GLOB CPP_SOURCES "src/*.cpp")
add_executable(main "main.cpp" ${CPP_SOURCES})
target_link_libraries(main cec17 m)
