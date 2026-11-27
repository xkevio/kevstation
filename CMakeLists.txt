cmake_minimum_required(VERSION 3.24)

project(kevstation
  VERSION 0.0.1
  DESCRIPTION "psx emulation"
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(kevstation src/main.cpp src/mips.cpp)
target_compile_options(kevstation PRIVATE -Wall -Wextra -pedantic)
