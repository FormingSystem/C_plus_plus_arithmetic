cmake_minimum_required(VERSION 3.24)
project(algo_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CheckCXXSourceCompiles)
# Recheck when a practice directory is reused with different compiler flags.
unset(ALGO_HAS_CXX20_STL CACHE)
check_cxx_source_compiles([[
    #include <algorithm>
    #include <bit>
    int main() {
        static_assert(std::popcount(7u) == 3);
        int a[] = {2, 1};
        std::ranges::sort(a);
    }
]] ALGO_HAS_CXX20_STL)
if(NOT ALGO_HAS_CXX20_STL)
    message(FATAL_ERROR "C++20 required. Check support for std::popcount and std::ranges::sort.")
endif()

add_executable(algo main.cpp)

option(ALGO_GTEST "Build GoogleTest cases in addition to the executable sample" ON)
message(STATUS "C++${CMAKE_CXX_STANDARD} compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "Build tool: ${CMAKE_MAKE_PROGRAM}")
include(CTest)
if(BUILD_TESTING)
    add_test(NAME Algo.Stdio COMMAND "${CMAKE_COMMAND}"
        "-DPROGRAM=$<TARGET_FILE:algo>" -P "${CMAKE_CURRENT_SOURCE_DIR}/check_stdio.cmake")
endif()

if(BUILD_TESTING AND ALGO_GTEST)
    include(FetchContent)
    set(BUILD_GMOCK OFF CACHE BOOL "Build GoogleMock")
    set(INSTALL_GTEST OFF CACHE BOOL "Install GoogleTest")
    FetchContent_Declare(
        googletest
        URL https://codeload.github.com/google/googletest/tar.gz/refs/tags/v1.17.0
        URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(algo_tests tests.cpp main.cpp)
    target_compile_definitions(algo_tests PRIVATE ALGO_TEST)
    target_link_libraries(algo_tests PRIVATE GTest::gtest_main)

    # Some 64-bit MinGW/MSVCRT builds declare _Exit but fail to link it.
    # Only on those builds, resolve the GoogleTest reference via CRT _exit.
    if(MINGW AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(CMAKE_REQUIRED_QUIET ON)
        check_cxx_source_compiles("#include <cstdlib>
            int main() { std::_Exit(0); }" HAVE_STD_EXIT)
        if(NOT HAVE_STD_EXIT)
            target_link_options(algo_tests PRIVATE "LINKER:--wrap=_Exit,--defsym=__wrap__Exit=_exit")
        endif()
    endif()

    include(GoogleTest)
    gtest_discover_tests(algo_tests)

    add_dependencies(algo_tests algo)
endif()
