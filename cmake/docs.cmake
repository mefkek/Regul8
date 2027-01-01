if(NOT REGUL8_NO_BUILD_DOCS)
    if(NOT PROJECT_NAME)
        project(Regul8 NONE)
    endif()

    find_package(Doxygen)

    if(Doxygen_FOUND)
        set(DOXYGEN_PROJECT_NAME "Regul8")
        set(DOXYGEN_PROJECT_BRIEF "NUCLEO-F756ZG DC motor speed regulator")
        set(DOXYGEN_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/docs/")
        set(DOXYGEN_GENERATE_HTML YES)
        set(DOXYGEN_GENERATE_LATEX NO)
        set(DOXYGEN_MARKDOWN_SUPPORT YES)
        set(DOXYGEN_RECURSIVE YES)
        set(DOXYGEN_WARN_IF_UNDOCUMENTED NO)
        set(DOXYGEN_EXTRACT_ALL YES)
        set(DOXYGEN_USE_MDFILE_AS_MAINPAGE "${CMAKE_SOURCE_DIR}/README.md")
        set(DOXYGEN_QUIET YES)

        doxygen_add_docs(docs
            "${CMAKE_SOURCE_DIR}/README.md"
            "${CMAKE_SOURCE_DIR}/docs"
            "${CMAKE_SOURCE_DIR}/desktop"
            "${CMAKE_SOURCE_DIR}/common"
            "${CMAKE_SOURCE_DIR}/Core/Inc/Regul8/"
            "${CMAKE_SOURCE_DIR}/Core/Src/Regul8/"
            ALL
            COMMENT "Building Regul8 documentation"
        )
    else()
        message(STATUS "Doxygen was not found; the docs target will not be available")
    endif()
endif()
