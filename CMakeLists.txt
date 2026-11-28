cmake_minimum_required(VERSION 3.28)

project(
  kevstation
  VERSION 0.0.1
  DESCRIPTION "psx emulation"
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# maybe: set(CMAKE_CXX_MODULE_STD ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(kevstation src/main.cpp src/mips.cpp)
target_compile_options(kevstation PRIVATE -Wall -Wextra -pedantic)
