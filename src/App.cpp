#include "App.h"
#include <iostream>
#include "imgui.h"

App::App()
    : m_running(false)
    , m_version("0.1.0")
{
    std::cout << "[App] VenusMail v" << m_version << std::endl;
}

App::~App() {
    std::cout << "[App] Goodbye." << std::endl;
}

int App::run() {
    // Create the Window object (does not open it yet)
    m_window = std::make_unique<Window>("VenusMail", 1280, 800);

    // init() actually opens the OS window
    if (!m_window->init()) {
        std::cerr << "[App] Window init failed. Exiting." << std::endl;
        return -1;
    }

    m_running = true;
    std::cout << "[App] Main loop started." << std::endl;

    //  Main loop 
    
    while (m_running && !m_window->shouldClose()) {
        m_window->beginFrame();  // poll input, start ImGui frame
        renderUI();              // draw all panels and widgets
        m_window->endFrame();    // render ImGui, show on screen
    }

    std::cout << "[App] Main loop ended." << std::endl;
    return 0;
}

void App::shutdown() { m_running = false; }
bool App::isRunning() const { return m_running; }

// renderUI()

void App::renderUI() {
    ImGuiIO& io = ImGui::GetIO();

    // Make this ImGui window fill the entire application window
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(io.DisplaySize);

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar   |
        ImGuiWindowFlags_NoResize     |
        ImGuiWindowFlags_NoMove       |
        ImGuiWindowFlags_NoScrollbar  |
        ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("##main", nullptr, flags);

    // ── Centered logo ─────────────────────────────────────────
    float centerX = io.DisplaySize.x * 0.5f;
    ImGui::Spacing();
    ImGui::Spacing();

    const char* logo = "VenusMail";
    float textW = ImGui::CalcTextSize(logo).x;
    ImGui::SetCursorPosX(centerX - textW * 0.5f);
    ImGui::TextColored(ImVec4(0.486f, 0.416f, 0.969f, 1.0f), "%s", logo);

    const char* version = "v0.1.0  —  Day 2";
    float verW = ImGui::CalcTextSize(version).x;
    ImGui::SetCursorPosX(centerX - verW * 0.5f);
    ImGui::TextColored(ImVec4(0.361f, 0.353f, 0.471f, 1.0f), "%s", version);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ── Stats ─────────────────────────────────────────────────
    ImGui::Text("Display : %.0f x %.0f px", io.DisplaySize.x, io.DisplaySize.y);
    ImGui::Text("FPS     : %.1f", io.Framerate);

#ifdef __APPLE__
    ImGui::Text("Platform: macOS  (OpenGL 3.2 + GLSL 150)");
#elif defined(_WIN32)
    ImGui::Text("Platform: Windows (OpenGL 3.3 + GLSL 330)");
#else
    ImGui::Text("Platform: Linux  (OpenGL 3.3 + GLSL 330)");
#endif

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ── Status ────────────────────────────────────────────────
    ImGui::TextColored(ImVec4(0.204f, 0.827f, 0.600f, 1.0f),
        "Window, ImGui and dark theme — working!");
    ImGui::TextColored(ImVec4(0.627f, 0.608f, 0.722f, 1.0f),
        "Day 3: 3-panel inbox layout coming next.");

    ImGui::Spacing();
    ImGui::Spacing();

    // ── Button — proves interactivity works ───────────────────
    float btnW = 200.0f;
    ImGui::SetCursorPosX(centerX - btnW * 0.5f);
    if (ImGui::Button("Continue to Day 3  ->", ImVec2(btnW, 38.0f))) {
        std::cout << "[UI] Button clicked!" << std::endl;
    }

    ImGui::End();
}