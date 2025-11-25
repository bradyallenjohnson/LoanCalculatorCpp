cmake_minimum_required(VERSION 3.10)
project(LoanCalculator)

set(CMAKE_CXX_STANDARD 17)

# =============================
# Build main application
# =============================
add_executable(LoanCalculator
    src/main.cpp
    src/loan.cpp
    src/utils.cpp
)

# =============================
# GoogleTest Setup
# =============================
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/heads/main.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

# =============================
# Build Unit Tests
# =============================
add_executable(UnitTests
    tests/test_loan.cpp
    src/loan.cpp
    src/utils.cpp
)

target_link_libraries(UnitTests gtest gtest_main)

add_test(NAME LoanTests COMMAND UnitTests)
