# Create the executable
add_executable(loan_calculator 
    main.cpp 
    Loan.cpp
)

# Install the executable (optional)
install(TARGETS loan_calculator DESTINATION bin)
