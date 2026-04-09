cmake_minimum_required(VERSION 3.15)
project(ParkingLotManagement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(parking_lot
    src/main.cpp
    src/parking_lot.cpp
)

target_include_directories(parking_lot PRIVATE include)
