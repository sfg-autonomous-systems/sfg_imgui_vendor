#pragma once

// We need to include glad before anything else that includes OpenGL headers to avoid compilation/runtime errors.
#include <glad/glad.h>

#include <atomic>
#include <functional>
#include <imgui/imgui.h>
#include <mutex>
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include <thread>

#include "sfg_imgui_vendor/gui_element.hpp"

namespace sfg_imgui_vendor
{
    class MainWindow
    {
    public:
        MainWindow(
            const std::string &window_name,
            std::function<std::unique_ptr<GuiElement>()> main_element_factory,
            const ImVec2 &window_size = ImVec2(800, 800),
            const ImVec4 &clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f));
        ~MainWindow();
        MainWindow(const MainWindow &) = delete;
        MainWindow &operator=(const MainWindow &) = delete;
        MainWindow(MainWindow &&) = delete;
        MainWindow &operator=(MainWindow &&) = delete;

    private:
        void run();
        void initialize();
        bool poll_events();
        void cleanup();

        std::string m_window_name;
        SDL_Window *m_window;
        SDL_GLContext m_gl_context;
        ImGuiIO *m_io;
        std::thread m_thread;
        std::atomic<bool> m_done;

        std::function<std::unique_ptr<GuiElement>()> m_main_element_factory;
        ImVec2 m_window_size;
        ImVec4 m_clear_color;
    };
}