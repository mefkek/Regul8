#include <GLFW/glfw3.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <imgui.h>
#include <implot.h>

#include <asio.hpp>

#include <chrono>
#include <cmath>
#include <cstddef>
#include <deque>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace {

constexpr auto kSamplePeriod = std::chrono::milliseconds(50);
constexpr std::size_t kHistoryCapacity = 1200;
constexpr double kPlotWindowSeconds = 10.0;
constexpr double kSignalFrequencyHz = 0.25;
constexpr double kNoiseStandardDeviation = 0.15;
constexpr double kTwoPi = 6.28318530717958647692;

struct Sample {
    double time_seconds;
    double sine;
    double noise;
    double noisy_signal;
};

class SignalGenerator {
public:
    SignalGenerator()
        : timer_(io_), start_time_(std::chrono::steady_clock::now()) {
        start_logging();
        worker_ = std::thread([this] { io_.run(); });
    }

    SignalGenerator(const SignalGenerator&) = delete;
    SignalGenerator& operator=(const SignalGenerator&) = delete;

    ~SignalGenerator() {
        io_.stop();
        if (worker_.joinable()) {
            worker_.join();
        }
    }

    std::vector<Sample> samples() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return {samples_.begin(), samples_.end()};
    }

    std::string logging_status() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return logging_status_;
    }

private:
    void start_logging() {
        const auto ticks = std::chrono::system_clock::now().time_since_epoch().count();
        const auto path = "regul8_signal_" + std::to_string(ticks) + ".csv";

        {
            std::lock_guard<std::mutex> lock(mutex_);
            logging_status_ = "Opening " + path;
        }

        asio::post(io_, [this, path] {
            log_file_.open(path, std::ios::out | std::ios::trunc);
            if (!log_file_) {
                set_logging_status("Could not open " + path);
                schedule_sample();
                return;
            }

            log_file_ << "time_seconds,sine,noise,noisy_signal\n";
            if (!log_file_) {
                log_file_.close();
                set_logging_status("Could not write CSV header to " + path);
                schedule_sample();
                return;
            }

            set_logging_status("Logging to " + path);
            schedule_sample();
        });
    }

    void set_logging_status(std::string status) {
        std::lock_guard<std::mutex> lock(mutex_);
        logging_status_ = std::move(status);
    }

    void schedule_sample() {
        timer_.expires_after(kSamplePeriod);
        timer_.async_wait([this](const asio::error_code& error) {
            if (error == asio::error::operation_aborted) {
                return;
            }
            if (error) {
                set_logging_status("Sample timer failed: " + error.message());
                return;
            }

            append_sample();
            schedule_sample();
        });
    }

    void append_sample() {
        const auto now = std::chrono::steady_clock::now();
        const double time_seconds =
            std::chrono::duration<double>(now - start_time_).count();
        const double sine =
            std::sin(kTwoPi * kSignalFrequencyHz * time_seconds);
        const double noise = noise_distribution_(random_engine_);
        const Sample sample{time_seconds, sine, noise, sine + noise};

        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (samples_.size() == kHistoryCapacity) {
                samples_.pop_front();
            }
            samples_.push_back(sample);
        }

        if (log_file_.is_open()) {
            log_file_ << std::fixed << std::setprecision(6)
                      << sample.time_seconds << ','
                      << sample.sine << ','
                      << sample.noise << ','
                      << sample.noisy_signal << '\n';
            if (!log_file_) {
                log_file_.close();
                set_logging_status("Log write failed; logging stopped");
            }
        }
    }

    asio::io_context io_;
    asio::steady_timer timer_;
    const std::chrono::steady_clock::time_point start_time_;
    std::thread worker_;
    mutable std::mutex mutex_;
    std::deque<Sample> samples_;
    std::string logging_status_{"Not logging"};
    std::ofstream log_file_;
    std::mt19937 random_engine_{std::random_device{}()};
    std::normal_distribution<double> noise_distribution_{
        0.0, kNoiseStandardDeviation};
};

void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW error " << error << ": " << description << '\n';
}

void draw_signal_window(
    const std::vector<Sample>& samples,
    bool& show_sine,
    bool& show_noise,
    bool& show_noisy_signal) {
    ImGui::Begin("Signal monitor");
    ImGui::Text("Generated asynchronously with standalone Asio");
    ImGui::Checkbox("Sine", &show_sine);
    ImGui::SameLine();
    ImGui::Checkbox("Noise", &show_noise);
    ImGui::SameLine();
    ImGui::Checkbox("Noisy signal", &show_noisy_signal);

    std::vector<double> times;
    std::vector<double> sine;
    std::vector<double> noise;
    std::vector<double> noisy_signal;
    times.reserve(samples.size());
    sine.reserve(samples.size());
    noise.reserve(samples.size());
    noisy_signal.reserve(samples.size());
    for (const Sample& sample : samples) {
        times.push_back(sample.time_seconds);
        sine.push_back(sample.sine);
        noise.push_back(sample.noise);
        noisy_signal.push_back(sample.noisy_signal);
    }

    if (ImPlot::BeginPlot("Sine + noise", ImVec2(-1.0F, 360.0F))) {
        ImPlot::SetupAxes("Time (s)", "Amplitude");
        double x_min = 0.0;
        double x_max = kPlotWindowSeconds;
        if (!times.empty() && times.back() > kPlotWindowSeconds) {
            x_min = times.back() - kPlotWindowSeconds;
            x_max = times.back();
        }
        ImPlot::SetupAxisLimits(ImAxis_X1, x_min, x_max, ImGuiCond_Always);
        ImPlot::SetupAxisLimits(ImAxis_Y1, -1.6, 1.6, ImGuiCond_Always);
        if (!times.empty()) {
            const auto count = static_cast<int>(times.size());
            if (show_sine) {
                ImPlot::PlotLine("Sine", times.data(), sine.data(), count);
            }
            if (show_noise) {
                ImPlot::PlotLine("Noise", times.data(), noise.data(), count);
            }
            if (show_noisy_signal) {
                ImPlot::PlotLine(
                    "Sine + noise", times.data(), noisy_signal.data(), count);
            }
        }
        ImPlot::EndPlot();
    }
    ImGui::End();
}

void draw_control_window(
    SignalGenerator& generator,
    std::size_t sample_count,
    double latest_sample_time,
    bool& show_imgui_demo,
    bool& show_implot_demo) {
    ImGui::Begin("Regul8 desktop demo");
    ImGui::TextUnformatted("Synthetic telemetry preview");
    ImGui::Separator();
    ImGui::Checkbox("Dear ImGui demo", &show_imgui_demo);
    ImGui::Checkbox("ImPlot demo", &show_implot_demo);
    ImGui::Separator();

    const std::string status = generator.logging_status();
    ImGui::TextWrapped("CSV: %s", status.c_str());
    ImGui::Text("Samples in plot history: %zu / %zu",
                sample_count, kHistoryCapacity);
    ImGui::Text("Latest sample: %.2f s", latest_sample_time);
    ImGui::End();
}

int run_application() {
    glfwSetErrorCallback(glfw_error_callback);
    if (glfwInit() == GLFW_FALSE) {
        std::cerr << "Could not initialize GLFW\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#if defined(__APPLE__)
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(
        1280, 800, "Regul8 Desktop Demo", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "Could not create GLFW window\n";
        glfwTerminate();
        return 1;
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
        return 1;
    }
    if (!ImGui_ImplOpenGL3_Init(glsl_version)) {
        std::cerr << "Could not initialize ImGui OpenGL backend\n";
        ImGui_ImplGlfw_Shutdown();
        ImPlot::DestroyContext();
        ImGui::DestroyContext();
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    {
        SignalGenerator generator;
        bool show_imgui_demo = true;
        bool show_implot_demo = true;
        bool show_sine = true;
        bool show_noise = true;
        bool show_noisy_signal = true;

        while (glfwWindowShouldClose(window) == GLFW_FALSE) {
            glfwPollEvents();
            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();

            const auto samples = generator.samples();
            const double latest_sample_time =
                samples.empty() ? 0.0 : samples.back().time_seconds;
            draw_control_window(
                generator,
                samples.size(),
                latest_sample_time,
                show_imgui_demo,
                show_implot_demo);
            draw_signal_window(
                samples,
                show_sine,
                show_noise,
                show_noisy_signal);
            if (show_imgui_demo) {
                ImGui::ShowDemoWindow(&show_imgui_demo);
            }
            if (show_implot_demo) {
                ImPlot::ShowDemoWindow(&show_implot_demo);
            }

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
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImPlot::DestroyContext();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

} // namespace

int main() {
    return run_application();
}
