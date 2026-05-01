cmake_minimum_required(VERSION 3.31)

project(libdnsxx
    VERSION 0.0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)

add_compile_options(-Wall -Wextra -pedantic -Wparentheses)

set(SOURCES
    src/name.cpp
    src/question.cpp
    src/record.cpp
)

add_library(libdnsxx SHARED ${SOURCES})




enable_testing()
add_compile_options(-g -fsanitize=address -fprofile-instr-generate -fcoverage-mapping)
add_link_options(-fsanitize=address)
find_package(GTest)

add_executable(test_name test/test_name.cpp)
target_link_libraries(test_name GTest::gtest_main libdnsxx)

add_executable(test_question test/test_question.cpp)
target_link_libraries(test_question GTest::gtest_main libdnsxx)

add_executable(test_record test/test_record.cpp)
target_link_libraries(test_record GTest::gtest_main libdnsxx)

include(GoogleTest)
gtest_discover_tests(test_name)
gtest_discover_tests(test_question)
gtest_discover_tests(test_record)

option(FUZZING "fuzz testing" ON)

if(FUZZING)
    add_executable(fuzz_name test/fuzz_name.cpp)
    target_link_libraries(fuzz_name libdnsxx)
    target_compile_options(fuzz_name PRIVATE -g -O1 -fsanitize=fuzzer,address)
    target_link_options(fuzz_name PRIVATE -fsanitize=fuzzer,address)
    add_test(fuzz_name fuzz_name -max_total_time=60)
endif()
