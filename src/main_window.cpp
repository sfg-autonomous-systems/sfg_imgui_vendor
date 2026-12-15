#include "sfg_imgui_vendor/main_window.hpp"

#include <backends/imgui_impl_opengl3.h>
#include <backends/imgui_impl_sdl3.h>
#include <stdexcept>

namespace sfg_imgui_vendor
{
    MainWindow::MainWindow(
        const std::string &window_name,
        std::function<std::unique_ptr<GuiElement>()> main_element_factory,
        Flags flags,
        const ImVec2 &window_size,
        const ImVec4 &clear_color)
        : m_window_name(window_name),
          m_main_element_factory(std::move(main_element_factory)),
          m_flags(flags),
          m_window_size(window_size),
          m_clear_color(clear_color)
    {
        m_thread = std::thread(&MainWindow::run, this);
    }

    MainWindow::~MainWindow()
    {
        m_done = true;

        if (m_thread.joinable())
        {
            m_thread.join();
        }
    }

    void MainWindow::run()
    {
        initialize();

        auto main_element = m_main_element_factory();

        while (!m_done)
        {
            if (poll_events())
            {
                m_done = true;
                continue;
            }

            if (SDL_GetWindowFlags(m_window) & SDL_WINDOW_MINIMIZED)
            {
                SDL_Delay(10);
                continue;
            }

            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplSDL3_NewFrame();
            ImGui::NewFrame();
            main_element->render();
            ImGui::Render();
            glViewport(0, 0, (int)m_io->DisplaySize.x, (int)m_io->DisplaySize.y);
            glClearColor(m_clear_color.x * m_clear_color.w, m_clear_color.y * m_clear_color.w, m_clear_color.z * m_clear_color.w, m_clear_color.w);
            glClear(GL_COLOR_BUFFER_BIT);
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
            SDL_GL_SwapWindow(m_window);
        }
        main_element.reset();
        cleanup();
    }

    void MainWindow::initialize()
    {
        if (!SDL_Init(SDL_INIT_VIDEO | get_init_flags()))
        {
            throw std::runtime_error("Could not initialize SDL: " + std::string(SDL_GetError()));
        }

        SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

        // Create window with graphics context.
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
        SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

        auto display_index = SDL_GetPrimaryDisplay();

        if (display_index == 0)
        {
            throw std::runtime_error("Failed to get primary display: " + std::string(SDL_GetError()));
        }

        auto main_scale = SDL_GetDisplayContentScale(display_index);

        if (main_scale <= 0.0f)
        {
            throw std::runtime_error("Failed to get display content scale: " + std::string(SDL_GetError()));
        }

        m_window = SDL_CreateWindow(m_window_name.c_str(), static_cast<std::int32_t>(m_window_size.x * main_scale), static_cast<std::int32_t>(m_window_size.y * main_scale), get_window_flags());

        if (m_window == nullptr)
        {
            throw std::runtime_error("Could not create SDL window: " + std::string(SDL_GetError()));
        }

        m_gl_context = SDL_GL_CreateContext(m_window);

        if (m_gl_context == nullptr)
        {
            throw std::runtime_error("Could not create OpenGL context: " + std::string(SDL_GetError()));
        }

        SDL_GL_MakeCurrent(m_window, m_gl_context);
        SDL_GL_SetSwapInterval(get_swap_interval());

        // Setup Dear ImGui context.
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        m_io = &ImGui::GetIO();

        // Setup Dear ImGui style.
        ImGui::StyleColorsDark();

        // Setup scaling.
        ImGuiStyle &style = ImGui::GetStyle();
        style.ScaleAllSizes(main_scale);
        style.FontScaleDpi = main_scale;

        // Setup platform/renderer backends.
        ImGui_ImplSDL3_InitForOpenGL(m_window, m_gl_context);
        ImGui_ImplOpenGL3_Init("#version 330 core");

        // Do not create persistent imgui.ini files.
        m_io->IniFilename = nullptr;
    }

    bool MainWindow::poll_events()
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL3_ProcessEvent(&event);

            if (event.type == SDL_EVENT_QUIT)
            {
                return true;
            }

            if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(m_window))
            {
                return true;
            }
        }
        return false;
    }

    void MainWindow::cleanup()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();

        SDL_GL_DestroyContext(m_gl_context);
        SDL_DestroyWindow(m_window);
        SDL_Quit();
    }

    std::uint32_t MainWindow::get_init_flags() const
    {
        using namespace magic_enum::bitwise_operators;
        std::uint32_t flags = SDL_INIT_VIDEO;

        if ((m_flags & Flags::Audio) == Flags::Audio)
        {
            flags |= SDL_INIT_AUDIO;
        }

        if ((m_flags & Flags::Gamepad) == Flags::Gamepad)
        {
            flags |= SDL_INIT_GAMEPAD;
        }
        return flags;
    }

    std::uint64_t MainWindow::get_window_flags() const
    {
        using namespace magic_enum::bitwise_operators;
        std::uint64_t flags = SDL_WINDOW_OPENGL | SDL_WINDOW_HIGH_PIXEL_DENSITY;

        if ((m_flags & Flags::AlwaysOnTop) == Flags::AlwaysOnTop)
        {
            flags |= SDL_WINDOW_ALWAYS_ON_TOP;
        }

        if ((m_flags & Flags::Borderless) == Flags::Borderless)
        {
            flags |= SDL_WINDOW_BORDERLESS;
        }

        if ((m_flags & Flags::Fullscreen) == Flags::Fullscreen)
        {
            flags |= SDL_WINDOW_FULLSCREEN;
        }

        if ((m_flags & Flags::InputFocus) == Flags::InputFocus)
        {
            flags |= SDL_WINDOW_INPUT_FOCUS;
        }

        if ((m_flags & Flags::KeyboardGrabbed) == Flags::KeyboardGrabbed)
        {
            flags |= SDL_WINDOW_KEYBOARD_GRABBED;
        }

        if ((m_flags & Flags::MouseCapture) == Flags::MouseCapture)
        {
            flags |= SDL_WINDOW_MOUSE_CAPTURE;
        }

        if ((m_flags & Flags::MouseFocus) == Flags::MouseFocus)
        {
            flags |= SDL_WINDOW_MOUSE_FOCUS;
        }

        if ((m_flags & Flags::MouseGrabbed) == Flags::MouseGrabbed)
        {
            flags |= SDL_WINDOW_MOUSE_GRABBED;
        }

        if ((m_flags & Flags::MouseRelativeMode) == Flags::MouseRelativeMode)
        {
            flags |= SDL_WINDOW_MOUSE_RELATIVE_MODE;
        }

        if ((m_flags & Flags::NotFocusable) == Flags::NotFocusable)
        {
            flags |= SDL_WINDOW_NOT_FOCUSABLE;
        }

        if ((m_flags & Flags::Resizable) == Flags::Resizable)
        {
            flags |= SDL_WINDOW_RESIZABLE;
        }
        return flags;
    }

    std::int32_t MainWindow::get_swap_interval() const
    {
        using namespace magic_enum::bitwise_operators;
        return (m_flags & Flags::VSync) == Flags::VSync ? 1 : 0;
    }
}
