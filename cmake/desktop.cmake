if (NOT REGUL8_NO_DESKTOP)
    include(ExternalProject)
    
    ExternalProject_Add(regul8-desktop
        SOURCE_DIR
            ${CMAKE_SOURCE_DIR}/desktop
        BINARY_DIR
            ${CMAKE_BINARY_DIR}/desktop-build
        CMAKE_GENERATOR
            ${CMAKE_GENERATOR}
        CMAKE_ARGS
            -DCMAKE_TOOLCHAIN_FILE:FILEPATH=    # reset toolchain
        BUILD_ALWAYS
            TRUE
        INSTALL_COMMAND
            ""
    )
endif()