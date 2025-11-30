cmake_minimum_required(VERSION 3.10)
project(LoanCalculator VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add the source directory
add_subdirectory(src)

# Enable testing
enable_testing()
add_subdirectory(test)
