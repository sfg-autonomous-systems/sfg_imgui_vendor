#include "sfg_imgui_vendor/main_window.hpp"

#include <backends/imgui_impl_sdl2.h>
#include <backends/imgui_impl_opengl3.h>
#include <stdexcept>

namespace sfg_imgui_vendor
{
    MainWindow::MainWindow(const std::string &window_name, std::unique_ptr<GuiElement> main_element, const ImVec2 &window_size, const ImVec4 &clear_color)
        : m_window_name(window_name),
          m_window(nullptr),
          m_gl_context(nullptr),
          m_io(nullptr),
          m_done(false),
          m_main_element(std::move(main_element)),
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

        while (!m_done)
        {
            m_done = poll_events();

            if (SDL_GetWindowFlags(m_window) & SDL_WINDOW_MINIMIZED)
            {
                SDL_Delay(10);
                continue;
            }

            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplSDL2_NewFrame();
            ImGui::NewFrame();

            m_main_element->render();

            ImGui::Render();
            glViewport(0, 0, (int)m_io->DisplaySize.x, (int)m_io->DisplaySize.y);
            glClearColor(m_clear_color.x * m_clear_color.w, m_clear_color.y * m_clear_color.w, m_clear_color.z * m_clear_color.w, m_clear_color.w);
            glClear(GL_COLOR_BUFFER_BIT);
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
            SDL_GL_SwapWindow(m_window);
        }
        cleanup();
    }

    void MainWindow::initialize()
    {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);

        // Create window with graphics context.
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
        SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

        float main_scale = ImGui_ImplSDL2_GetContentScaleForDisplay(0);
        SDL_WindowFlags window_flags = (SDL_WindowFlags)(SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
        m_window = SDL_CreateWindow(m_window_name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, (int)(m_window_size.x * main_scale), (int)(m_window_size.y * main_scale), window_flags);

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

        if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
        {
            throw std::runtime_error("Failed to initialize GLAD");
        }
        SDL_GL_SetSwapInterval(1);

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
        ImGui_ImplSDL2_InitForOpenGL(m_window, m_gl_context);
        ImGui_ImplOpenGL3_Init("#version 130");
    }

    bool MainWindow::poll_events()
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL2_ProcessEvent(&event);

            if (event.type == SDL_QUIT)
            {
                return true;
            }

            if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE && event.window.windowID == SDL_GetWindowID(m_window))
            {
                return true;
            }
        }
        return false;
    }

    void MainWindow::cleanup()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL2_Shutdown();
        ImGui::DestroyContext();

        SDL_GL_DeleteContext(m_gl_context);
        SDL_DestroyWindow(m_window);
        SDL_Quit();
    }
}
