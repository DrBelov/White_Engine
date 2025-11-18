cmake_minimum_required(VERSION 3.10)
project(wayland-test-collection)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build options
option(BUILD_LEGACY "Build legacy executables" ON)
option(BUILD_APPLICATIONS "Build main applications" ON)
option(BUILD_UNIFIED "Build unified test application" ON)
option(ENABLE_IPC "Enable IPC functionality in applications" ON)

# Set source directories
include_directories(${CMAKE_SOURCE_DIR})

# Find required packages
include(FindPkgConfig)

if(false)
else()
    # Find standard wayland-client and wayland-protocols
    pkg_check_modules(WLCLIENT REQUIRED wayland-client)
    pkg_check_modules(WAYLAND_PROTOCOLS REQUIRED wayland-protocols)
    pkg_get_variable(WAYLAND_PROTOCOLS_DATADIR wayland-protocols pkgdatadir)

    include_directories(${WLCLIENT_INCLUDE_DIRS})

    # Generate XDG shell protocol files
    find_program(WAYLAND_SCANNER wayland-scanner)
    if(NOT WAYLAND_SCANNER)
        message(FATAL_ERROR "wayland-scanner not found")
    endif()

    set(XDG_SHELL_PROTOCOL "${WAYLAND_PROTOCOLS_DATADIR}/stable/xdg-shell/xdg-shell.xml")
    set(XDG_OUTPUT_DIR "${CMAKE_BINARY_DIR}/generated/xdg")
    file(MAKE_DIRECTORY ${XDG_OUTPUT_DIR})

    # Generate protocol files during configuration time
    message(STATUS "Generating XDG shell protocol files...")

    execute_process(
        COMMAND ${WAYLAND_SCANNER} client-header ${XDG_SHELL_PROTOCOL} ${XDG_OUTPUT_DIR}/xdg-shell-client-protocol.h
        RESULT_VARIABLE XDG_HEADER_RESULT
    )

    execute_process(
        COMMAND ${WAYLAND_SCANNER} private-code ${XDG_SHELL_PROTOCOL} ${XDG_OUTPUT_DIR}/xdg-shell-protocol.c
        RESULT_VARIABLE XDG_SOURCE_RESULT
    )

    if(NOT XDG_HEADER_RESULT EQUAL 0)
        message(FATAL_ERROR "Failed to generate XDG shell client protocol header")
    endif()

    if(NOT XDG_SOURCE_RESULT EQUAL 0)
        message(FATAL_ERROR "Failed to generate XDG shell protocol source")
    endif()

    message(STATUS "XDG shell protocol files generated successfully")

    # XDG protocol generated sources and headers
    set(XDG_PROTOCOL_SOURCES
        ${XDG_OUTPUT_DIR}/xdg-shell-protocol.c
    )
    set(XDG_PROTOCOL_HEADERS
        ${XDG_OUTPUT_DIR}/xdg-shell-client-protocol.h
    )

    # Make generated headers available to all targets
    include_directories(${XDG_OUTPUT_DIR})

    # Export variables for subdirectories
    set(XDG_PROTOCOL_SOURCES ${XDG_PROTOCOL_SOURCES} CACHE INTERNAL "XDG protocol sources")
    set(XDG_PROTOCOL_HEADERS ${XDG_PROTOCOL_HEADERS} CACHE INTERNAL "XDG protocol headers")
endif()

# Include subdirectories
add_subdirectory(common)
add_subdirectory(third_party)
add_subdirectory(renderer)

if(BUILD_LEGACY)
    add_subdirectory(legacy)
endif()

if(BUILD_APPLICATIONS OR BUILD_UNIFIED)
    add_subdirectory(app)
    add_subdirectory(main)
endif()
