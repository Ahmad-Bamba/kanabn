cmake_minimum_required(VERSION 3.30)

# Check the user's running CMake version and apply the matching UUID
# The user can always provide a UUID via the command line if they are running
# a version of CMake unsupported by the build system
if (NOT CMAKE_EXPERIMENTAL_CXX_IMPORT_STD)
    if (CMAKE_VERSION VERSION_GREATER_EQUAL "4.3.0")
        set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "451f2fe2-a8a2-47c3-bc32-94786d8fc91b")
    elseif (CMAKE_VERSION VERSION_GREATER_EQUAL "4.0.3" AND CMAKE_VERSION VERSION_LESS "4.3.0")
        set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")
    elseif(CMAKE_VERSION VERSION_GREATER_EQUAL "4.0.0" AND CMAKE_VERSION VERSION_LESS "4.0.3")
        set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "a9e1cf81-9932-4810-974b-6eccaf14e457")
    elseif(CMAKE_VERSION VERSION_GREATER_EQUAL "3.30" AND CMAKE_VERSION VERSION_LESS "4.0.0")
        set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "0e5b6991-d74f-4b3d-a41c-cf096e0b2508")
    else()
        message(WARNING "Unsupported CMake version for C++23's `import std`.")
    endif()
endif()

project(kanabn LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Enable "all" (many) warnings
if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    add_compile_options("/W4")
else()
    add_compile_options("-Wall" "-Wextra")
    if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        if (CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL "23.0")
            add_compile_options("-Wlifetime-safety" "-Wlifetime-safety-suggestions")
        else()
            add_compile_options(-Wexperimental-lifetime-safety -Wexperimental-lifetime-safety-suggestions)
        endif()
    endif()
endif()

# What should the optimization level be?
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        add_compile_options("/Od")
    else()
        add_compile_options("-O0")
    endif()
elseif(CMAKE_BUILD_TYPE STREQUAL "MinSizeRel")
    if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        add_compile_options("/O1")
    else()
        add_compile_options("-Os")
    endif()
else()
    if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        add_compile_options("/O2")
    else()
        add_compile_options("-O2")
    endif()
endif()

# Should debug symbols be present?
if (CMAKE_BUILD_TYPE STREQUAL "Debug" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        add_compile_options("/Z7")
    else()
        add_compile_options("-g")
    endif()
else()
    if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        add_compile_options("-g0")
    endif()
endif()

add_subdirectory(extern/ftxui)

add_subdirectory(src)
add_subdirectory(app)

# Should we build unit tests?
if (kanabn_ENABLE_TESTING)
    add_subdirectory(test)
endif()
