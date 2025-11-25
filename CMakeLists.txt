cmake_minimum_required(VERSION 3.30)

project(TinyNet CXX)

set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# find_program(CLANG_TIDY_EXE NAMES clang-tidy)
# if(CLANG_TIDY_EXE)
#    message(STATUS "clang-tidy found: ${CLANG_TIDY_EXE}")
#    set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
# else()
#    message(WARNING "clang-tidy not found!")
# endif()

# Combine Warnings and Sanitizer flags
set(CXX_WARNING_FLAGS ${COMMOM_WARNING_FLAGS} ${SPECIFIC_WARNING_FLAGS})
set(CXX_ALL_FLAGS ${CXX_WARNING_FLAGS} ${CXX_SANITIZERS_FLAGS})

# Include function to create C++20 Modules
include(cmake/CreateModuleLib.cmake)

# Add sources
add_subdirectory(src)
