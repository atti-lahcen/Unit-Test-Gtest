cmake_minimum_required(VERSION 3.12)
project(Unit_Test_Gtest_C)

# Set both C and C++ standards
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Google Test
find_package(GTest REQUIRED)
find_package(Threads REQUIRED)

# Print debug information
message(STATUS "GTest include directories: ${GTEST_INCLUDE_DIRS}")
message(STATUS "GTest libraries: ${GTEST_LIBRARIES}")

# Include directories
include_directories(include)
include_directories(${GTEST_INCLUDE_DIRS})

# Find source files
file(GLOB SRC_FILES "src/*.c")
file(GLOB TEST_FILES "test/*.c")

message(STATUS "Source files: ${SRC_FILES}")
message(STATUS "Test files: ${TEST_FILES}")

# Create UART library from C files
add_library(uart_lib ${SRC_FILES})

# Create test executable - compile C files as C++ for Google Test compatibility
add_executable(run_tests ${TEST_FILES})

# Set C++ compiler for test files
set_source_files_properties(${TEST_FILES} PROPERTIES LANGUAGE CXX)

# Link libraries
target_link_libraries(run_tests uart_lib GTest::gtest GTest::gtest_main Threads::Threads)

# Enable testing
include(GoogleTest)
gtest_discover_tests(run_tests)

# Generate compile_commands.json for IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
