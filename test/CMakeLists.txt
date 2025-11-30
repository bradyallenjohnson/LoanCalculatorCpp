find_package(GTest REQUIRED)

# Create test executable
add_executable(unit_test 
    unit_test.cpp
    ../src/Loan.cpp
)

# Include directories so test can find Loan.h
target_include_directories(unit_test PRIVATE 
    ${GTEST_INCLUDE_DIRS}
    ../src
)

# Link against Google Test
target_link_libraries(unit_test 
    GTest::GTest 
    GTest::Main
)

# Add test to CTest
add_test(NAME LoanCalculatorTest COMMAND unit_test)
