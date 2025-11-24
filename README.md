# Legacy Loan Calculator
This repository contains a simple and refactored version of the Legacy loan Calculator. The original Qt-based files from the upstream repository have been saved into the 'QT-Legacy' folder and a simple command-line interface (CLI) has been created for easier usage.

## What Has Been Changed?
1. **Separate Branch**: 'dev' branch has been created to maintain the refactored version separately from the original code.
2. **Folder Structure**: 'src' folder has been created to maintain the new codebase. 'test' folder has been created for unit tests. 
3. **Removed Qt Dependencies**: The Qt-based GUI components have been moved to the 'QT-Legacy' folder, and the new codebase does not depend on Qt.
4. **Command-Line Interface**: A simple CLI has been implemented to allow users to interact.
5. **Future Plans**: Will be adding 'Doxyfile'(manual not generated with command 'doxygen -g') for documentation generation using Doxygen. And 'CMakeLists.txt' for building the project using CMake.
