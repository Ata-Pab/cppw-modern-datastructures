cmake_minimum_required(VERSION 3.14)
project(cppw-modern-datastructures LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(modern_cpp_ds INTERFACE)
target_include_directories(modern_cpp_ds INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# --- Tests (GoogleTest) ---
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
FetchContent_MakeAvailable(googletest)

add_library(mcds INTERFACE)
target_include_directories(mcds INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(test_ring_buffer tests/test_ring_buffer.cpp)
target_link_libraries(test_ring_buffer PRIVATE mcds GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_ring_buffer)

# --- Benchmarks (Google Benchmark) ---