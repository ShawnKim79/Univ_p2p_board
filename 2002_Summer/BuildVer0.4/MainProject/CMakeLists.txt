# CMakeLists.txt for MainProject

# 1. Set minimum CMake version and project name
cmake_minimum_required(VERSION 3.10)
project(MainProject LANGUAGES CXX)

# 2. Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 3. Gather all source and header files
file(GLOB_RECURSE SOURCES "*.cpp")
file(GLOB_RECURSE HEADERS "*.h")

# 4. Define the executable and link source files
add_executable(MainProject ${SOURCES} ${HEADERS})

# 5. Platform-specific settings for Windows/MFC
if(WIN32)
    # Tell CMake to use the Visual Studio MFC setting
    set(CMAKE_MFC_FLAG 2) # Use MFC in a Shared DLL

    # Find and link MFC and other necessary Windows libraries
    find_package(MFC REQUIRED)
    target_link_libraries(MainProject PRIVATE ${MFC_LIBRARIES} ws2_32.lib)

    # Add definitions needed for MFC
    target_compile_definitions(MainProject PRIVATE _WINDOWS _AFXDLL _UNICODE UNICODE)

    # Add the 'res' directory for resources
    target_include_directories(MainProject PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/res)
else()
    # Placeholder for Linux/macOS build settings
    message(STATUS "Non-Windows platform detected. MFC-specific code will not be configured.")
endif()
