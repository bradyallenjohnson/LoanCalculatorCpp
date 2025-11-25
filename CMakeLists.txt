cmake_minimum_required(VERSION 3.10)

project(LoanCalculator)

set(CMAKE_CXX_STANDARD 17)

# Build main executable
add_executable(loan_app
    main.cpp
)

# -------------------------------
# GoogleTest setup
# -------------------------------
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/heads/main.zip
)

FetchContent_MakeAvailable(googletest)

# -------------------------------
# Build Tests
# -------------------------------
enable_testing()

add_executable(loan_tests
    tests/test.cpp
)

target_link_libraries(loan_tests
    gtest
    gtest_main
)

add_test(NAME loan_tests COMMAND loan_tests)
