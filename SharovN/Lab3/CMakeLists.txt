cmake_minimum_required(VERSION 3.24)
project(Lab3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(postfix src/tpostfix.cpp)
target_include_directories(postfix PUBLIC include)

add_executable(lab3 src/main.cpp)
target_link_libraries(lab3 PRIVATE postfix)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(lab3_tests test/test_tstack.cpp test/test_tpostfix.cpp)
    target_link_libraries(lab3_tests PRIVATE postfix GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(lab3_tests)
endif()
