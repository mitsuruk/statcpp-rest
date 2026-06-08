# =============================================================================
# nlohmann-json CMake configuration
#
# This file configures the nlohmann/json header-only library for the project.
# nlohmann/json is a modern C++ JSON library providing intuitive syntax,
# STL-like access, serialization/deserialization, and more.
#
# Download directory: ${CMAKE_CURRENT_SOURCE_DIR}/download/nlohmann-json
# Install directory:  ${CMAKE_CURRENT_SOURCE_DIR}/download/nlohmann-json/nlohmann-json-install
#
# - If nlohmann-json-install/include/nlohmann/json.hpp already exists,
#   skip download (reuse cache).
# - Otherwise, download the full repository archive from GitHub and install.
#
# Note: nlohmann/json is header-only. No compilation or linking is needed.
#
# License: MIT License (this cmake file)
# Note: nlohmann/json library itself is licensed under MIT License.
# =============================================================================

include_guard(GLOBAL)

message(STATUS "===============================================================")
message(STATUS "nlohmann-json configuration:")

# Path to download/install directories
set(NLOHMANN_JSON_DOWNLOAD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/download/nlohmann-json)
set(NLOHMANN_JSON_INSTALL_DIR ${NLOHMANN_JSON_DOWNLOAD_DIR}/nlohmann-json-install)
set(NLOHMANN_JSON_VERSION "3.12.0")
set(NLOHMANN_JSON_ARCHIVE_URL "https://github.com/nlohmann/json/archive/refs/tags/v${NLOHMANN_JSON_VERSION}.tar.gz")

message(STATUS "NLOHMANN_JSON_INSTALL_DIR = ${NLOHMANN_JSON_INSTALL_DIR}")

# =============================================================================
# nlohmann-json: Download and Install (cached in download/ directory)
# =============================================================================
if(EXISTS ${NLOHMANN_JSON_INSTALL_DIR}/include/nlohmann/json.hpp)
    message(STATUS "nlohmann-json already installed: ${NLOHMANN_JSON_INSTALL_DIR}/include/nlohmann/json.hpp")
else()
    # Create directories
    file(MAKE_DIRECTORY ${NLOHMANN_JSON_DOWNLOAD_DIR})
    file(MAKE_DIRECTORY ${NLOHMANN_JSON_INSTALL_DIR}/include/nlohmann)

    # Check if archive is already cached in download/
    set(NLOHMANN_JSON_ARCHIVE ${NLOHMANN_JSON_DOWNLOAD_DIR}/v${NLOHMANN_JSON_VERSION}.tar.gz)

    if(EXISTS ${NLOHMANN_JSON_ARCHIVE})
        message(STATUS "nlohmann-json archive already cached: ${NLOHMANN_JSON_ARCHIVE}")
    else()
        message(STATUS "Downloading nlohmann-json ${NLOHMANN_JSON_VERSION} from GitHub ...")
        file(DOWNLOAD
            ${NLOHMANN_JSON_ARCHIVE_URL}
            ${NLOHMANN_JSON_ARCHIVE}
            SHOW_PROGRESS
            TIMEOUT 120
            INACTIVITY_TIMEOUT 30
            STATUS DOWNLOAD_STATUS
        )
        list(GET DOWNLOAD_STATUS 0 DOWNLOAD_RESULT)
        if(NOT DOWNLOAD_RESULT EQUAL 0)
            list(GET DOWNLOAD_STATUS 1 DOWNLOAD_ERROR)
            file(REMOVE ${NLOHMANN_JSON_ARCHIVE})
            message(FATAL_ERROR
                "nlohmann-json download failed: ${DOWNLOAD_ERROR}\n"
                "You can manually download and place the file:\n"
                "  curl -L -o download/nlohmann-json/v${NLOHMANN_JSON_VERSION}.tar.gz ${NLOHMANN_JSON_ARCHIVE_URL}\n"
                "Then re-run cmake."
            )
        endif()
    endif()

    # Extract archive
    message(STATUS "Extracting nlohmann-json ${NLOHMANN_JSON_VERSION} ...")
    execute_process(
        COMMAND ${CMAKE_COMMAND} -E tar xzf ${NLOHMANN_JSON_ARCHIVE}
        WORKING_DIRECTORY ${NLOHMANN_JSON_DOWNLOAD_DIR}
        RESULT_VARIABLE EXTRACT_RESULT
    )
    if(NOT EXTRACT_RESULT EQUAL 0)
        message(FATAL_ERROR "nlohmann-json extraction failed")
    endif()

    # Copy headers to install directory
    # GitHub archive extracts to json-<version>/
    # The single-include header is at single_include/nlohmann/json.hpp
    set(NLOHMANN_JSON_EXTRACTED_DIR ${NLOHMANN_JSON_DOWNLOAD_DIR}/json-${NLOHMANN_JSON_VERSION})
    file(COPY ${NLOHMANN_JSON_EXTRACTED_DIR}/single_include/nlohmann/json.hpp
        DESTINATION ${NLOHMANN_JSON_INSTALL_DIR}/include/nlohmann
    )

    # Verify installation
    if(NOT EXISTS ${NLOHMANN_JSON_INSTALL_DIR}/include/nlohmann/json.hpp)
        message(FATAL_ERROR "nlohmann-json installation failed")
    endif()

    message(STATUS "nlohmann-json ${NLOHMANN_JSON_VERSION} installed successfully")
endif()

# =============================================================================
# nlohmann-json Library Configuration
# =============================================================================
# Header-only: just add include directory, no linking needed
target_include_directories(${PROJECT_NAME} PRIVATE
    ${NLOHMANN_JSON_INSTALL_DIR}/include
)

message(STATUS "nlohmann-json headers added to ${PROJECT_NAME}")
message(STATUS "===============================================================")
