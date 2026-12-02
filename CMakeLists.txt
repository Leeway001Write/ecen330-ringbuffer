cmake_minimum_required(VERSION 3.10)

project(RingBufferTests C)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Enable testing
enable_testing()

# Define Unity path - allow override via environment variable
if(DEFINED ENV{UNITY_ROOT})
    set(UNITY_ROOT $ENV{UNITY_ROOT})
else()
    set(UNITY_ROOT ${CMAKE_SOURCE_DIR}/../Unity)
endif()

# Add compile definitions for TEST mode and Unity configuration
add_definitions(-DTEST)
add_definitions(-DUNITY_INCLUDE_CONFIG_H)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/tests
    ${UNITY_ROOT}/src
)

# Source files for the ring buffer implementation
set(RINGBUFFER_SOURCES
    ${CMAKE_SOURCE_DIR}/ringbuffer.c
)

# Unity framework source
set(UNITY_SOURCES
    ${UNITY_ROOT}/src/unity.c
)

# Test source files
set(TEST_SOURCES
    ${CMAKE_SOURCE_DIR}/tests/tests_main.c
    ${CMAKE_SOURCE_DIR}/tests/test_ringbuffer.c
)

# Create test executable
add_executable(test_runner
    ${RINGBUFFER_SOURCES}
    ${UNITY_SOURCES}
    ${TEST_SOURCES}
)

# Add test to CTest
add_test(NAME RingBufferTests COMMAND test_runner)

# Custom target to run tests
add_custom_target(run_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS test_runner
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

# Print build information
message(STATUS "Unity Framework: ${UNITY_ROOT}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
