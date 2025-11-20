cmake_minimum_required(VERSION 3.14)
project(laba05)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(main 
    main.cpp
    src/functions.cpp
)
target_include_directories(main PUBLIC include)

add_subdirectory(googletest)

add_executable(tests 
    tests/tests.cpp
    src/functions.cpp
)
target_include_directories(tests PUBLIC include)
target_link_libraries(tests gtest gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)