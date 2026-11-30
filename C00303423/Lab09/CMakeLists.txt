cmake_minimum_required(VERSION 3.14)
project(lab08_inventory LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_library(inventory        STATIC src/inventory.cpp        src/inventory.hpp)
add_library(inventory_faulty STATIC src/faulty_inventory.cpp src/inventory.hpp)
target_include_directories(inventory        PUBLIC src)
target_include_directories(inventory_faulty PUBLIC src)

add_executable(lab09_tests        test/lab09_tests.cpp)
add_executable(lab09_tests_faulty test/lab09_tests.cpp)
target_link_libraries(lab09_tests        PRIVATE inventory        GTest::gtest_main)
target_link_libraries(lab09_tests_faulty PRIVATE inventory_faulty GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab09_tests)
gtest_discover_tests(lab09_tests_faulty)
