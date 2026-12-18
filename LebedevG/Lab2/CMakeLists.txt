cmake_minimum_required(VERSION 3.10)
project(Lab2)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

set(INCLUDES_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../includes/Lab2)

add_executable(lab2_test
    main.cpp
    utmatrix.cpp
    tests.cpp
    ${INCLUDES_DIR}/utmatrix.h
)

target_link_libraries(lab2_test PRIVATE gtest)

target_include_directories(lab2_test PRIVATE
    ${INCLUDES_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
)

include(GoogleTest)
gtest_discover_tests(lab2_test)