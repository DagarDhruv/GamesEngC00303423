cmake_minimum_required(VERSION 3.14)
project(SpaceInvadersGTest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Build with gcov statement/branch coverage instrumentation" OFF)
option(BUILD_GAME "Build the playable Raylib game (needs internet the first time)" ON)

# Use an installed GoogleTest if there is one, otherwise download it.
find_package(GTest QUIET)
if(NOT GTest_FOUND)
  include(FetchContent)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # needed on Windows/MSVC
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
endif()

add_library(invaders_logic
  src/Rect.cpp
  src/Player.cpp
  src/Bullet.cpp
  src/InvaderFormation.cpp
  src/Game.cpp
)
target_include_directories(invaders_logic PUBLIC include)
if(MSVC)
  target_compile_options(invaders_logic PRIVATE /W4)
else()
  target_compile_options(invaders_logic PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(ENABLE_COVERAGE AND NOT MSVC)
  target_compile_options(invaders_logic PUBLIC --coverage -O0 -g)
  target_link_options(invaders_logic PUBLIC --coverage)
endif()

enable_testing()
add_executable(invaders_tests
  tests/test_rect.cpp
  tests/test_player.cpp
  tests/test_bullet.cpp
  tests/test_formation.cpp
  tests/test_game_actions.cpp
  tests/test_collisions_scoring.cpp
  tests/test_game_state_fsm.cpp
  tests/test_prime_paths.cpp
  tests/test_regression.cpp
)
target_link_libraries(invaders_tests PRIVATE invaders_logic GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(invaders_tests)

if(BUILD_GAME)
  find_package(raylib 5.0 QUIET)
  if(NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
      raylib
      URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.zip
      DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(raylib)
  endif()
  add_executable(space_invaders game/main.cpp)
  target_link_libraries(space_invaders PRIVATE invaders_logic raylib)
endif()
