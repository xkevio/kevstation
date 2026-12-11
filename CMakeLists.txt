cmake_minimum_required(VERSION 3.30)

# Experimental `import std;` CMake support.
if(CMAKE_VERSION VERSION_GREATER_EQUAL "4.4.0")
  set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")

elseif(CMAKE_VERSION VERSION_GREATER_EQUAL "4.3.0")
  set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "451f2fe2-a8a2-47c3-bc32-94786d8fc91b")

elseif(CMAKE_VERSION VERSION_GREATER_EQUAL "4.0.3")
  set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")

elseif(CMAKE_VERSION VERSION_GREATER_EQUAL "4.0.0")
  # 4.0.0 - 4.0.2 use a different UUID from the surrounding series
  set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "a9e1cf81-9932-4810-974b-6eccaf14e457")

elseif(CMAKE_VERSION VERSION_GREATER_EQUAL "3.31.8")
  set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")

elseif(CMAKE_VERSION VERSION_GREATER_EQUAL "3.30.0")
  set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "0e5b6991-d74f-4b3d-a41c-cf096e0b2508")

else()
  message(
    WARNING
      "CMake ${CMAKE_VERSION} does not support experimental 'import std;'. "
      "Upgrade to CMake >= 3.30.")
endif()

project(
  kevstation
  VERSION 0.0.1
  DESCRIPTION "psx emulation"
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CXX_MODULE_STD ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(kevstation)
target_sources(
  kevstation
  PRIVATE src/main.cpp
  PRIVATE FILE_SET CXX_MODULES FILES src/mips/mips.cppm src/bus/bus.cppm src/gpu/gpu.cppm src/util.cppm)

target_compile_options(kevstation PRIVATE -Wall -Wextra -pedantic)
