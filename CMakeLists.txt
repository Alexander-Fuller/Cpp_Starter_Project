cmake_minimum_required(VERSION 3.28)
project(CppStarterProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# INTERFACE library to hold compiler/linker flags
add_library(ProjectOptions INTERFACE)
target_compile_options(ProjectOptions INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wconversion;-Werror;-Wextra;-Wpedantic;-Wshadow;-fno-omit-frame-pointer>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>
)

# Add option for Address and UndefinedBehavior Sanitizers
option(ENABLE_ASAN_UBSAN "Enable Address & UndefinedBehavior Sanitizers" OFF)
if(ENABLE_ASAN_UBSAN AND NOT MSVC)
    message(STATUS "Address and UndefinedBehavior Sanitizers enabled")
    target_compile_options(ProjectOptions INTERFACE -fsanitize=address,undefined)
    target_link_options(ProjectOptions INTERFACE -fsanitize=address,undefined)
endif()

# Add option for ThreadSanitizer
option(ENABLE_TSAN "Enable Thread Sanitizer" OFF)
if(ENABLE_TSAN)
    if(MSVC)
        message(WARNING "TSan is not supported on MSVC. Skipping.")
    elseif(ENABLE_ASAN_UBSAN)
        message(FATAL_ERROR "ENABLE_TSAN and ENABLE_ASAN_UBSAN are mutually exclusive.")
    else()
        message(STATUS "ThreadSanitizer enabled")
        target_compile_options(ProjectOptions INTERFACE -fsanitize=thread)
        target_link_options(ProjectOptions INTERFACE -fsanitize=thread)
    endif()
endif()

# Add option for code coverage
option(ENABLE_COVERAGE "Enable Code Coverage" OFF)
if(ENABLE_COVERAGE AND NOT MSVC)
    message(STATUS "Code coverage enabled")
    target_compile_options(ProjectOptions INTERFACE --coverage)
    target_link_options(ProjectOptions INTERFACE --coverage)
endif()

# gcov counters are non-atomic by default, causing TSan false positives on
# __gcov0.* globals. `-fprofile-update=atomic` fixes this, but degrades performance
if(ENABLE_COVERAGE AND ENABLE_TSAN)
    message(STATUS "Coverage + TSan: profiling with atomic operations")
    target_compile_options(ProjectOptions INTERFACE -fprofile-update=atomic)
endif()

# Enable testing
include(CTest)

# Download GoogleTest automatically
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0
)
FetchContent_MakeAvailable(googletest)

add_subdirectory(src)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
