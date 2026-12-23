cmake_minimum_required(VERSION 3.24)
project(Regul8Desktop VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(REGUL8_COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../common")

include(FetchContent)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.93.1
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    implot
    GIT_REPOSITORY https://github.com/epezent/implot.git
    GIT_TAG v1.1
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG asio-1-40-0
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.5.1
    GIT_SHALLOW TRUE
)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(imgui implot asio glfw)

add_library(regul8_imgui STATIC
    "${imgui_SOURCE_DIR}/imgui.cpp"
    "${imgui_SOURCE_DIR}/imgui_draw.cpp"
    "${imgui_SOURCE_DIR}/imgui_tables.cpp"
    "${imgui_SOURCE_DIR}/imgui_widgets.cpp"
    "${imgui_SOURCE_DIR}/imgui_demo.cpp"
)
target_include_directories(regul8_imgui PUBLIC "${imgui_SOURCE_DIR}")

add_library(regul8_implot STATIC
    "${implot_SOURCE_DIR}/implot.cpp"
    "${implot_SOURCE_DIR}/implot_items.cpp"
    "${implot_SOURCE_DIR}/implot_demo.cpp"
)
target_include_directories(regul8_implot PUBLIC "${implot_SOURCE_DIR}")
target_link_libraries(regul8_implot PUBLIC regul8_imgui)

find_package(OpenGL REQUIRED)

add_library(regul8_imgui_backends STATIC
    "${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp"
)
target_include_directories(regul8_imgui_backends PUBLIC
    "${imgui_SOURCE_DIR}"
    "${imgui_SOURCE_DIR}/backends"
)
target_link_libraries(regul8_imgui_backends PUBLIC
    regul8_imgui
    glfw
    OpenGL::GL
)

add_library(regul8_asio INTERFACE)
target_include_directories(regul8_asio
    SYSTEM
    INTERFACE
    "${asio_SOURCE_DIR}/asio/include"
)
target_compile_definitions(regul8_asio INTERFACE ASIO_STANDALONE)

add_subdirectory(${REGUL8_COMMON_DIR} common)

if(WIN32)
    target_link_libraries(regul8_asio INTERFACE ws2_32 mswsock)
endif()

add_library(regul8_desktop_dependencies INTERFACE)
target_link_libraries(regul8_desktop_dependencies INTERFACE
    regul8_common
    regul8_implot
    regul8_imgui_backends
    regul8_asio
)

add_executable(regul8_desktop src/main.cpp src/app.cpp)
target_link_libraries(regul8_desktop PRIVATE regul8_desktop_dependencies)