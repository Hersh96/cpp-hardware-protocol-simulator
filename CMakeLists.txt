cmake_minimum_required(VERSION 3.16)
project(HardwareProtocolSimulator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Collect all source files
set(SOURCES
    src/Protocol.cpp
    src/UART.cpp
    src/I2C.cpp
    src/SPI.cpp
    src/GPIO.cpp
    src/CAN.cpp
    src/DOI.cpp
    src/Device.cpp
    src/Bus.cpp
    main.cpp
)

add_executable(simulator ${SOURCES})
target_include_directories(simulator PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Enable warnings
target_compile_options(simulator PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)
