add_library(regul8_common STATIC    # Each subproject get's it's own compy
    src/demo.c
)

target_include_directories(regul8_common
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)