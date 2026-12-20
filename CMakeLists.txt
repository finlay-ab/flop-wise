cmake_minimum_required(VERSION 3.20)
project(flopwise LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiled once, shared by both the app and the tests
add_library(flopwise_core 
            src/info_set.cpp
            src/kuhn_cfr.cpp
)
target_include_directories(flopwise_core PUBLIC src)

# Main solver executable
add_executable(flopwise src/main.cpp)
target_link_libraries(flopwise PRIVATE flopwise_core)

# Fetch GoogleTest on first configure
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.18.0
)
# Prevents overriding the parent project's runtime settings on Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
# Skip GoogleMock until you actually need mocking
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Tests (registered individually with CTest)
enable_testing()

add_executable(test_kuhn 
               tests/test_info_set.cpp
               tests/test_kuhn.cpp
)
target_link_libraries(test_kuhn PRIVATE flopwise_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_kuhn)

# Strict warnings on your targets only (leaves googletest untouched)
foreach(target flopwise_core flopwise test_kuhn)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wshadow -Wpedantic)
    endif()
endforeach()