#pragma once

#include <atomic>
#include <functional>
#include <imgui/imgui.h>
#if __has_include(<magic_enum/magic_enum_bitwise.hpp>)
#include <magic_enum/magic_enum_bitwise.hpp>
#endif
#include <magic_enum/magic_enum_flags.hpp>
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
        enum class Flags : std::uint64_t
        {
            None = 0,

            // Init flags
            Audio = 1 << 0,
            Gamepad = 1 << 1,

            // Window flags
            AlwaysOnTop = 1 << 2,
            Borderless = 1 << 3,
            Fullscreen = 1 << 4,
            InputFocus = 1 << 5,
            KeyboardGrabbed = 1 << 6,
            MouseCapture = 1 << 7,
            MouseFocus = 1 << 8,
            MouseGrabbed = 1 << 9,
            MouseRelativeMode = 1 << 10,
            NotFocusable = 1 << 11,
            Resizable = 1 << 12,

            // Other flags
            VSync = 1 << 13
        };

        MainWindow(
            const std::string &window_name,
            std::function<std::unique_ptr<GuiElement>()> main_element_factory,
            Flags flags = Flags::None,
            const ImVec2 &window_size = ImVec2(800, 600),
            const ImVec4 &clear_color = ImVec4(0.0f, 0.0f, 0.0f, 1.0f));
        MainWindow(const MainWindow &) = delete;
        MainWindow &operator=(const MainWindow &) = delete;
        MainWindow(MainWindow &&) = delete;
        MainWindow &operator=(MainWindow &&) = delete;
        ~MainWindow();

    private:
        void run();
        void initialize();
        bool poll_events();
        void cleanup();

        std::uint32_t get_init_flags() const;
        std::uint64_t get_window_flags() const;
        std::int32_t get_swap_interval() const;

        SDL_Window *m_window = nullptr;
        SDL_GLContext m_gl_context = nullptr;
        ImGuiIO *m_io = nullptr;
        std::thread m_thread;
        std::atomic<bool> m_done = false;

        std::string m_window_name;
        std::function<std::unique_ptr<GuiElement>()> m_main_element_factory;
        Flags m_flags;
        ImVec2 m_window_size;
        ImVec4 m_clear_color;
    };
}

template <>
struct magic_enum::customize::enum_range<sfg_imgui_vendor::MainWindow::Flags>
{
    static constexpr auto is_flags = true;
};