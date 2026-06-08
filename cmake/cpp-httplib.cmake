# =============================================================================
# cpp-httplib CMake configuration
#
# This file configures the cpp-httplib header-only library for the project.
# cpp-httplib is a C++11 single-file header-only cross-platform HTTP/HTTPS
# library providing both client and server functionality.
#
# Download directory: ${CMAKE_CURRENT_SOURCE_DIR}/download/cpp-httplib
# Install directory:  ${CMAKE_CURRENT_SOURCE_DIR}/download/cpp-httplib/cpp-httplib-install
#
# - If cpp-httplib-install/include/httplib.h already exists,
#   skip download (reuse cache).
# - Otherwise, download the full repository archive from GitHub and install.
#
# Note: cpp-httplib is header-only. No compilation or linking of the library
#       itself is needed. However, pthread is required at link time.
# - SSL support is disabled by default (HTTP only).
#
# License: MIT License (this cmake file)
# Note: cpp-httplib library itself is licensed under MIT License.
# =============================================================================

include_guard(GLOBAL)

message(STATUS "===============================================================")
message(STATUS "cpp-httplib configuration:")

# Path to download/install directories
set(CPP_HTTPLIB_DOWNLOAD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/download/cpp-httplib)
set(CPP_HTTPLIB_INSTALL_DIR ${CPP_HTTPLIB_DOWNLOAD_DIR}/cpp-httplib-install)
set(CPP_HTTPLIB_VERSION "0.35.0")
set(CPP_HTTPLIB_ARCHIVE_URL "https://github.com/yhirose/cpp-httplib/archive/refs/tags/v${CPP_HTTPLIB_VERSION}.tar.gz")

message(STATUS "CPP_HTTPLIB_INSTALL_DIR = ${CPP_HTTPLIB_INSTALL_DIR}")

# =============================================================================
# cpp-httplib: Download and Install (cached in download/ directory)
# =============================================================================
if(EXISTS ${CPP_HTTPLIB_INSTALL_DIR}/include/httplib.h)
    message(STATUS "cpp-httplib already installed: ${CPP_HTTPLIB_INSTALL_DIR}/include/httplib.h")
else()
    # Create directories
    file(MAKE_DIRECTORY ${CPP_HTTPLIB_DOWNLOAD_DIR})
    file(MAKE_DIRECTORY ${CPP_HTTPLIB_INSTALL_DIR}/include)

    # Check if archive is already cached in download/
    set(CPP_HTTPLIB_ARCHIVE ${CPP_HTTPLIB_DOWNLOAD_DIR}/v${CPP_HTTPLIB_VERSION}.tar.gz)

    if(EXISTS ${CPP_HTTPLIB_ARCHIVE})
        message(STATUS "cpp-httplib archive already cached: ${CPP_HTTPLIB_ARCHIVE}")
    else()
        message(STATUS "Downloading cpp-httplib ${CPP_HTTPLIB_VERSION} from GitHub ...")
        file(DOWNLOAD
            ${CPP_HTTPLIB_ARCHIVE_URL}
            ${CPP_HTTPLIB_ARCHIVE}
            SHOW_PROGRESS
            TIMEOUT 120
            INACTIVITY_TIMEOUT 30
            STATUS DOWNLOAD_STATUS
        )
        list(GET DOWNLOAD_STATUS 0 DOWNLOAD_RESULT)
        if(NOT DOWNLOAD_RESULT EQUAL 0)
            list(GET DOWNLOAD_STATUS 1 DOWNLOAD_ERROR)
            file(REMOVE ${CPP_HTTPLIB_ARCHIVE})
            message(FATAL_ERROR
                "cpp-httplib download failed: ${DOWNLOAD_ERROR}\n"
                "You can manually download and place the file:\n"
                "  curl -L -o download/cpp-httplib/v${CPP_HTTPLIB_VERSION}.tar.gz ${CPP_HTTPLIB_ARCHIVE_URL}\n"
                "Then re-run cmake."
            )
        endif()
    endif()

    # Extract archive
    message(STATUS "Extracting cpp-httplib ${CPP_HTTPLIB_VERSION} ...")
    execute_process(
        COMMAND ${CMAKE_COMMAND} -E tar xzf ${CPP_HTTPLIB_ARCHIVE}
        WORKING_DIRECTORY ${CPP_HTTPLIB_DOWNLOAD_DIR}
        RESULT_VARIABLE EXTRACT_RESULT
    )
    if(NOT EXTRACT_RESULT EQUAL 0)
        message(FATAL_ERROR "cpp-httplib extraction failed")
    endif()

    # Copy httplib.h to install directory
    # GitHub archive extracts to cpp-httplib-<version>/
    set(CPP_HTTPLIB_EXTRACTED_DIR ${CPP_HTTPLIB_DOWNLOAD_DIR}/cpp-httplib-${CPP_HTTPLIB_VERSION})
    file(COPY ${CPP_HTTPLIB_EXTRACTED_DIR}/httplib.h
        DESTINATION ${CPP_HTTPLIB_INSTALL_DIR}/include
    )

    # Verify installation
    if(NOT EXISTS ${CPP_HTTPLIB_INSTALL_DIR}/include/httplib.h)
        message(FATAL_ERROR "cpp-httplib installation failed")
    endif()

    message(STATUS "cpp-httplib ${CPP_HTTPLIB_VERSION} installed successfully")
endif()

# =============================================================================
# cpp-httplib Library Configuration
# =============================================================================
# Header-only: just add include directory
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CPP_HTTPLIB_INSTALL_DIR}/include
)

# cpp-httplib requires pthread
find_package(Threads REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads)

message(STATUS "cpp-httplib headers added to ${PROJECT_NAME}")
message(STATUS "Threads::Threads linked to ${PROJECT_NAME}")
message(STATUS "===============================================================")
