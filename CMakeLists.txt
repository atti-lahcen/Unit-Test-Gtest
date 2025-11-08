# Update CMakeLists.txt for C project
cat > CMakeLists.txt << 'EOF'
cmake_minimum_required(VERSION 3.12)
project(Unit_Test_Gtest_C)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9fdab60b07f63baff99d6c1.zip
)

FetchContent_MakeAvailable(googletest)

# Include directories
include_directories(include)

# Find all source files
file(GLOB SRC_FILES "src/*.c")
file(GLOB TEST_FILES "test/*.c")

# Print found files for debugging
message("Found source files: ${SRC_FILES}")
message("Found test files: ${TEST_FILES}")

# Create library from source files
if(SRC_FILES)
    add_library(uart_lib ${SRC_FILES})
endif()

# Create test executable
if(TEST_FILES)
    add_executable(run_tests ${TEST_FILES})
    if(SRC_FILES)
        target_link_libraries(run_tests uart_lib gtest gtest_main pthread)
    else()
        target_link_libraries(run_tests gtest gtest_main pthread)
    endif()
    
    # Enable testing
    include(GoogleTest)
    gtest_discover_tests(run_tests)
endif()
EOF