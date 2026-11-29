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

add_executable(kevstation)
target_sources(
  kevstation
  PRIVATE src/main.cpp
  PRIVATE FILE_SET CXX_MODULES FILES src/mips/mips.cppm)

target_compile_options(kevstation PRIVATE -Wall -Wextra -pedantic)
