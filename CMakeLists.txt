cmake_minimum_required(VERSION 3.10)
project(NoC_4x4)

set(CMAKE_CXX_STANDARD 17)

set(SYSTEMC_HOME /usr/local/systemc)
include_directories(${SYSTEMC_HOME}/include)
link_directories(${SYSTEMC_HOME}/lib)

add_executable(NoC_4x4 main.cpp)
target_link_libraries(NoC_4x4 systemc)