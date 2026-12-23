cmake_minimum_required(VERSION 3.10)
project(Lab3)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)


add_executable(lab3_test
    main.cpp
    tstack.cpp
    tpostfix.cpp
    tests.cpp
    tstack.h
    tpostfix.h
)

target_link_libraries(lab3_test PRIVATE gtest)

target_include_directories(lab3_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

include(GoogleTest)
gtest_discover_tests(lab3_test)