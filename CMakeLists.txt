cmake_minimum_required(VERSION 3.16)
project(teknap C)

# Set C standard to C17 with GNU extensions
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_FLAGS_INIT "${CMAKE_C_FLAGS_INIT} -fPIC")

# Compiler flags for modern Clang/LLVM and GCC
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpedantic -Wstrict-prototypes -Wwrite-strings")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wmissing-declarations -Wmissing-prototypes")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wconversion -Wshadow -Wunused-parameter")

# Optional: stricter warnings
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Weverything -Wno-padded -Wno-disabled-macro-expansion")
endif()

# Debug symbols by default
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -DDEBUG")
set(CMAKE_C_FLAGS_RELEASE "-O2 -DNDEBUG")

# Default to Release build
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Project version
set(TEKNAP_VERSION "1.3g_3")
set(TEKNAP_VERSION_MAJOR 1)
set(TEKNAP_VERSION_MINOR 3)
set(TEKNAP_VERSION_PATCH 3)

# Options
option(ENABLE_THREADS "Enable pthread support" OFF)
option(ENABLE_CURSES "Enable curses/ncurses support" ON)
option(ENABLE_GTK "Enable GTK support" OFF)
option(ENABLE_MP3 "Enable MP3 player support" ON)
option(ENABLE_CDROM "Enable CD-ROM support" OFF)

# Platform detection
if(APPLE)
    add_compile_definitions(MACOS)
elseif(WIN32)
    add_compile_definitions(WINNT)
endif()

# Check for required packages
find_package(PkgConfig QUIET)

# Check for system functions used in compat.c
# NOTE: We don't check for memmove, scandir, etc. because they exist on most
# systems but may have incompatible signatures. Let the legacy code in compat.c
# handle its own compatibility implementations.
include(CheckFunctionExists)
check_function_exists(setsid HAVE_SETSID)
check_function_exists(tparm HAVE_TPARM)

if(HAVE_SETSID)
    add_compile_definitions(HAVE_SETSID)
endif()
if(HAVE_TPARM)
    add_compile_definitions(HAVE_TPARM)
endif()

# Curses support
if(ENABLE_CURSES)
    find_package(Curses)
    if(CURSES_FOUND)
        add_compile_definitions(USING_CURSES)
        include_directories(${CURSES_INCLUDE_DIRS})
        list(APPEND TEKNAP_LIBRARIES ${CURSES_LIBRARIES})
        message(STATUS "Curses support: enabled (${CURSES_LIBRARIES})")
    else()
        message(STATUS "Curses support: disabled (not found)")
    endif()
else()
    message(STATUS "Curses support: disabled (user option)")
endif()

# Threads support
if(ENABLE_THREADS)
    find_package(Threads REQUIRED)
    list(APPEND TEKNAP_LIBRARIES Threads::Threads)
    add_compile_definitions(WANT_THREAD)
    message(STATUS "Threading support: enabled")
else()
    message(STATUS "Threading support: disabled (user option)")
endif()

# GTK support
if(ENABLE_GTK AND PkgConfig_FOUND)
    pkg_check_modules(GTK gtk+-3.0)
    if(GTK_FOUND)
        add_compile_definitions(GTK)
        include_directories(${GTK_INCLUDE_DIRS})
        list(APPEND TEKNAP_LIBRARIES ${GTK_LIBRARIES})
        message(STATUS "GTK support: enabled")
    else()
        message(STATUS "GTK support: disabled (not found)")
    endif()
else()
    message(STATUS "GTK support: disabled (user option or pkg-config not found)")
endif()

# Source files
file(GLOB TEKNAP_SOURCES
    "source/*.c"
)

# CD-ROM support
if(ENABLE_CDROM)
    add_compile_definitions(WANT_CD)
    message(STATUS "CD-ROM support: enabled")
else()
    list(REMOVE_ITEM TEKNAP_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/source/cdrom.c")
    message(STATUS "CD-ROM support: disabled (user option)")
endif()

# Exclude certain files if needed (they might be duplicates or platform-specific)
# expr.c is #included by alias.c, not compiled separately
# expr2.c is #included by alias.c via expr.c, not compiled separately
# scottpm.c requires dw.h (Dynamic Windows) which is not available
list(REMOVE_ITEM TEKNAP_SOURCES 
    "${CMAKE_CURRENT_SOURCE_DIR}/source/expr.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/source/expr2.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/source/scottpm.c"
)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}
)

# Generate defs.h from defs.h.in template
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/include/defs.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/defs.h"
    @ONLY
)

# Main executable
add_executable(teknap ${TEKNAP_SOURCES})

# Link libraries
# Always link math library for pow() and other math functions
list(APPEND TEKNAP_LIBRARIES m)
# Link crypt library for password hashing (optional, might be in libc)
find_library(CRYPT_LIBRARY crypt)
if(CRYPT_LIBRARY)
    list(APPEND TEKNAP_LIBRARIES ${CRYPT_LIBRARY})
endif()
target_link_libraries(teknap PRIVATE ${TEKNAP_LIBRARIES})

# Installation
install(TARGETS teknap DESTINATION bin)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/doc/teknap.1")
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/doc/teknap.1" DESTINATION share/man/man1)
endif()

# Build information
message(STATUS "TekNap ${TEKNAP_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C Compiler: ${CMAKE_C_COMPILER}")
message(STATUS "C Standard: ${CMAKE_C_STANDARD}")
message(STATUS "Threads: ${ENABLE_THREADS}")
message(STATUS "Curses: ${ENABLE_CURSES}")
message(STATUS "GTK: ${ENABLE_GTK}")
message(STATUS "MP3 Support: ${ENABLE_MP3}")
