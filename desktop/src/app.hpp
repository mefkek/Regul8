/**
 * @file app.cpp
 * @brief GLFW and ImGUI and ImPlot application wrapper
 */
#pragma once

/** @brief Main desktop application namespace */
namespace rgl8 {

/**
 * @brief Owns the application window and the ImGui/ImPlot contexts.
 *
 * Iterate over Loop() to run the application:
 * @code
 * rgl8::App app("My App", 1280, 720);
 * for (auto frame : app.Loop()) {
 *     ImGui::ShowDemoWindow();
 * }
 * @endcode
 *
 * @note Create at most one instance at a time: the window state is shared.
 */
class App {
public:

    /**
     * @brief Scope guard for a single frame.
     *
     * The frame is rendered and presented when this object is destroyed.
     */
    class Frame {
    public:
        Frame(const Frame&) = delete;
        Frame& operator=(const Frame&) = delete;

        /** @brief Ends the frame. */
        ~Frame();
    private:
        friend class App;
        explicit Frame(App& app);
        App& app;
    };

    /** @brief End marker of the main loop. */
    struct FrameSentinel {};

     /** @brief Drives the main loop, beginning one frame per iteration. */
    class FrameIterator {
    public:
        /**
         * @brief Construct a new Frame Iterator object
         * 
         * @param app Application whose frames are driven.
         */
        explicit FrameIterator(App& app);

        /**
         * @brief Begins the next frame, if the application should continue.
         * @return `true` if a frame was begun, `false` to leave the loop.
         */
        bool operator!=(FrameSentinel) const;

        /** @return Guard that ends the current frame on destruction. */
        Frame operator*() const;

        /** @brief Nop: frame advances in operator!=() */
        FrameIterator& operator++();
    private:
        App& app;
    };

    /** @brief Range returned by Loop(), for use in a range-based `for`. */
    class AppLoop {
    public:
        /** @param app Application to run. */
        explicit AppLoop(App& app);

        /** @return Iterator that drives the loop. */
        FrameIterator begin() const;

        /** @return End marker. */
        FrameSentinel end() const;
    private:
        App& app;
    };

    /**
     * @brief Creates the window and initializes GLFW, ImGui and ImPlot.
     *
     * Errors are printed to `std::cerr` and no exception is thrown.
     * After a failure, Loop() runs zero iterations.
     *
     * @param name   Window title.
     * @param width  Window width in screen coordinates.
     * @param height Window height in screen coordinates.
     */
    App(const char *name, int width, int height);

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    App(App&&) = delete;
    App& operator=(App&&) = delete;

    /** @return The main loop range. */
    [[nodiscard]] AppLoop Loop();

    /** @brief Shuts down ImGui and ImPlot and destroys the window. */
    ~App();

private:
    /**
     * @brief Polls events and starts a new ImGui frame.
     * @return `true` if a frame was started, `false` to quit.
     */
    bool BeginFrame();

    /** @brief Renders the ImGui draw data and swaps buffers. */
    void EndFrame();
};

}   // napespace rgl8