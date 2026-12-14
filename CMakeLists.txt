cmake_minimum_required(VERSION 3.20)
project(lab05_smart_pointers LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

option(USE_ASAN "Enable AddressSanitizer" OFF)
if(USE_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

add_library(lab05_core STATIC
    Point.cpp
    Tree.cpp
    Selection.cpp
    My_criterion.cpp
    All_criterion.cpp
)
target_include_directories(lab05_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(lab05_app main.cpp)
target_link_libraries(lab05_app PRIVATE lab05_core)

# Цель: тесты Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(lab05_tests test_tree.cpp)
target_link_libraries(lab05_tests PRIVATE lab05_core GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(lab05_tests)