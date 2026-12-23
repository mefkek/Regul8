cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

option(REGUL8_NO_BUILD_FIRMWARE "Disable firmware build" OFF)
option(REGUL8_NO_BUILD_DESKTOP "Disable desktop app build" OFF)
option(REGUL8_NO_BUILD_DOCS "Disable documentation build" OFF)

if(NOT REGUL8_NO_BUILD_FIRMWARE)

    # Setup compiler settings
    set(CMAKE_C_STANDARD 11)
    set(CMAKE_C_STANDARD_REQUIRED ON)
    set(CMAKE_C_EXTENSIONS ON)


    # Define the build type
    if(NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE "Debug")
    endif()

    # Set the project name
    set(CMAKE_PROJECT_NAME Regul8)

    # Enable compile command to ease indexing with e.g. clangd
    set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

    # Core project settings
    project(${CMAKE_PROJECT_NAME})
    message("Build type: " ${CMAKE_BUILD_TYPE})

    # Enable CMake support for ASM and C languages
    enable_language(C ASM)

    # Create an executable object type
    add_executable(${CMAKE_PROJECT_NAME})

    # Add STM32CubeMX generated sources
    add_subdirectory(cmake/stm32cubemx)

    # USER: ADD COMMON LIBRARY
    add_subdirectory(common/)

    # Link directories setup
    target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
        # Add user defined library search paths
    )

    # Add sources to executable
    target_sources(${CMAKE_PROJECT_NAME} PRIVATE
        # Add user sources here
    )

    # Add include paths
    target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
        # Add user defined include paths
    )

    # Add project symbols (macros)
    target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
        # Add user defined symbols
    )

    # Remove wrong libob.a library dependency when using cpp files
    list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

    # Add linked libraries
    target_link_libraries(${CMAKE_PROJECT_NAME}
        stm32cubemx

        # Add user defined libraries
        regul8_common
    )   
endif()

# USER: ADD DESKTOP BUILD
include(cmake/desktop.cmake)
# USER: ADD DOCS
include(cmake/docs.cmake)
