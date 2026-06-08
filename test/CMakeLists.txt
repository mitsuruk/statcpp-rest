# =============================================================================
# statcpp-rest - Google Test Configuration
#
# Supports standalone build: can be built directly via cmake -B build -S test
# Also works when included via add_subdirectory
#
# Phase 4.4: csv_reader + json_helpers + desc/test/corr/ci/effect routes tests
# =============================================================================

# Standalone build support (when invoked as -S test, e.g. in CI)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    cmake_minimum_required(VERSION 3.20)
    project(statcpp_rest_test LANGUAGES CXX)
    enable_testing()
    set(STANDALONE_TEST ON)
endif()

# Source root directory (parent directory when building standalone)
if(STANDALONE_TEST)
    set(REPO_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
else()
    set(REPO_ROOT ${PROJECT_SOURCE_DIR})
endif()

# Test target name
set(TEST_TARGET_NAME statcpp_rest_test)

# Test source files
set(TEST_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/test_csv_reader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test_json_helpers.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test_desc_routes.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test_test_routes.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test_corr_routes.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test_ci_routes.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test_effect_routes.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test_reg_routes.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test_anova_routes.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test_multiple_routes.cpp
)

# Create test executable
add_executable(${TEST_TARGET_NAME} ${TEST_SOURCES})

# Use C++17
target_compile_features(${TEST_TARGET_NAME} PRIVATE cxx_std_17)

# Include directories
target_include_directories(${TEST_TARGET_NAME} PRIVATE ${REPO_ROOT}/src/include)

# Include paths for dependency headers (standalone build)
if(STANDALONE_TEST)
    # statcpp (required by csv_reader.hpp)
    # In CI, STATCPP_INCLUDE_DIR is passed externally
    if(DEFINED STATCPP_INCLUDE_DIR)
        target_include_directories(${TEST_TARGET_NAME} PRIVATE ${STATCPP_INCLUDE_DIR})
    elseif(EXISTS ${REPO_ROOT}/download/statcpp/statcpp-install/include)
        target_include_directories(${TEST_TARGET_NAME} PRIVATE
            ${REPO_ROOT}/download/statcpp/statcpp-install/include)
    else()
        message(FATAL_ERROR "statcpp headers not found. Set -DSTATCPP_INCLUDE_DIR=<path>")
    endif()

    # nlohmann/json (required by json_helpers.hpp)
    if(EXISTS ${REPO_ROOT}/download/nlohmann-json/nlohmann-json-install/include)
        target_include_directories(${TEST_TARGET_NAME} PRIVATE
            ${REPO_ROOT}/download/nlohmann-json/nlohmann-json-install/include)
    endif()

    # cpp-httplib (required by routes/*.hpp)
    if(EXISTS ${REPO_ROOT}/download/cpp-httplib/cpp-httplib-install/include)
        target_include_directories(${TEST_TARGET_NAME} PRIVATE
            ${REPO_ROOT}/download/cpp-httplib/cpp-httplib-install/include)
    endif()
endif()

# Link Google Test
find_package(GTest REQUIRED)
target_link_libraries(${TEST_TARGET_NAME}
    PRIVATE
    GTest::gtest
    GTest::gtest_main
)

# Register with CTest
include(GoogleTest)
gtest_discover_tests(${TEST_TARGET_NAME})

# Compile options
target_compile_options(${TEST_TARGET_NAME} PRIVATE
    -Wall
    -finput-charset=UTF-8
    -fexec-charset=UTF-8
)

# Output directory
set_target_properties(${TEST_TARGET_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
