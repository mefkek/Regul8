#include <GLFW/glfw3.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <imgui.h>
#include <implot.h>

#include <iostream>

#include "app.hpp"

using namespace rgl8;

inline static GLFWwindow* window = nullptr;
inline static bool initialized = false;
inline static bool error = false;

static void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << '\n';
}

App::Frame::Frame(App& app) : app{app} {}
App::Frame::~Frame() { app.EndFrame(); }

App::FrameIterator::FrameIterator(App& app) : app{app} {}
bool App::FrameIterator::operator!=(FrameSentinel) const {
    return app.BeginFrame() != 0;
}
App::Frame App::FrameIterator::operator*() const { return Frame{app}; }
App::FrameIterator& App::FrameIterator::operator++() { return *this; }

App::AppLoop::AppLoop(App& app) : app{app} {}
App::FrameIterator App::AppLoop::begin() const { return FrameIterator{app}; }
App::FrameSentinel App::AppLoop::end() const { return FrameSentinel{}; }

App::App(const char* name, int width, int height) {
    glfwSetErrorCallback(glfw_error_callback);
    if (glfwInit() == GLFW_FALSE) {
        std::cerr << "Could not initialize GLFW\n";
        error = true;
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#if defined(__APPLE__)
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    window = glfwCreateWindow(
        width, height,
        name,
        nullptr, nullptr
    );
    if (window == nullptr) {
        std::cerr << "Could not create GLFW window\n";
        glfwTerminate();
        error = true;
        return;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImPlot::CreateContext();
    ImGui::StyleColorsDark();

    constexpr const char* glsl_version = "#version 150";

    if (!ImGui_ImplGlfw_InitForOpenGL(window, true)) {
        std::cerr << "Could not initialize ImGui GLFW backend\n";
        ImPlot::DestroyContext();
        ImGui::DestroyContext();
        glfwDestroyWindow(window);
        glfwTerminate();
        error = true;
        return;
    }
    if (!ImGui_ImplOpenGL3_Init(glsl_version)) {
        std::cerr << "Could not initialize ImGui OpenGL backend\n";
        ImGui_ImplGlfw_Shutdown();
        ImPlot::DestroyContext();
        ImGui::DestroyContext();
        glfwDestroyWindow(window);
        glfwTerminate();
        error = true;
        return;
    }

    initialized = true;
}

bool App::BeginFrame() {
    if (
        glfwWindowShouldClose(window) == GLFW_TRUE ||
        !initialized ||
        error
    ) { return false; }

    glfwPollEvents();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    return true;
}

void App::EndFrame() {
    ImGui::Render();
    int display_width = 0;
    int display_height = 0;
    glfwGetFramebufferSize(window, &display_width, &display_height);
    glViewport(0, 0, display_width, display_height);
    glClearColor(0.10F, 0.10F, 0.12F, 1.0F);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
}

App::AppLoop App::Loop() { return AppLoop{*this}; }

App::~App() {
    if (!initialized) { return; }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImPlot::DestroyContext();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
}