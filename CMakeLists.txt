cmake_minimum_required(VERSION 3.14)
project(DesignProject2270 CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# --- the data structure, shared by the app and the tests ---
add_library(lifttree code/LiftTree.cpp)
target_include_directories(lifttree PUBLIC code)

# --- the application ---
add_executable(run_app app/main.cpp)
target_link_libraries(run_app PRIVATE lifttree)

# --- GoogleTest, downloaded at configure time ---
include(FetchContent)
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        release-1.12.1
)
FetchContent_MakeAvailable(googletest)

enable_testing()
file(GLOB TEST_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/tests/test*.cpp)
add_executable(run_tests ${TEST_SOURCES})
target_link_libraries(run_tests PRIVATE lifttree gtest_main)
add_test(NAME all_tests COMMAND run_tests)
