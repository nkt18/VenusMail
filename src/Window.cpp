#include "Window.h"
#include <iostream>

// Constructor

Window::Window(const std::string& title, int width, int height)
    : m_title(title)
    , m_width(width)
    , m_height(height)
    , m_window(nullptr)
#ifdef __APPLE__
    , m_glslVersion("#version 150")
#else
    , m_glslVersion("#version 330")
#endif
{
    std::cout << "[Window] Config set: "
              << title << " " << width << "x" << height
              << " GLSL=" << m_glslVersion << std::endl;
}

// Destructor

Window::~Window() {
    std::cout << "[Window] Shutting down..." << std::endl;

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }

    glfwTerminate();

    std::cout << "[Window] Done." << std::endl;
}

// Static error callback

void Window::glfwErrorCallback(int error, const char* description) {
    std::cerr << "[GLFW] Error " << error << ": " << description << std::endl;
}


// init() — Creates window and initialises all graphics

bool Window::init() {
    std::cout << "[Window] Initialising..." << std::endl;

    //1. GLFW error handler 
    glfwSetErrorCallback(glfwErrorCallback);

    //2. Initialise GLFW 
    if (!glfwInit()) {
        std::cerr << "[Window] glfwInit() failed." << std::endl;
        return false;
    }

    // 3. OpenGL context hints 

#ifdef __APPLE__
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_TRUE);

    std::cout << "[Window] macOS: OpenGL 3.2 Core + Forward Compat" << std::endl;

#else
    // Windows / Linux: request OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    std::cout << "[Window] OpenGL 3.3 Core Profile" << std::endl;
#endif

    //  4. Create the OS window 
    
    m_window = glfwCreateWindow(m_width, m_height,
                                m_title.c_str(),
                                nullptr, nullptr);
    if (!m_window) {
        std::cerr << "[Window] glfwCreateWindow() failed." << std::endl;
        glfwTerminate();
        return false;
    }
    std::cout << "[Window] OS window created: " << m_title << std::endl;

    // 5. Make OpenGL context current
    glfwMakeContextCurrent(m_window);

    // Enable vsync — locks framerate to monitor refresh (60fps).
    // 1 = on, 0 = uncapped (wastes battery on laptops)
    glfwSwapInterval(1);

    // 6. Create ImGui context 
    
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    
    ImGuiIO& io = ImGui::GetIO();

    // Enable keyboard navigation (Tab, arrow keys between widgets)
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // 7. Initialise ImGui backends 
    
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init(m_glslVersion); // "#version 150" on Mac
    std::cout << "[Window] ImGui backends initialised ("
              << m_glslVersion << ")" << std::endl;

    // 8. Load a slightly larger font 
    io.Fonts->AddFontDefault();
    io.FontGlobalScale = 1.2f; // scale default font up slightly

    // 9. Apply VenusMail dark purple theme 
    applyTheme();

    std::cout << "[Window] Ready." << std::endl;
    return true;
}

// applyTheme()

void Window::applyTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* C         = style.Colors;

    // ── Geometry: rounding + spacing ─────────────────────────
    style.WindowRounding    = 10.0f;
    style.ChildRounding     =  8.0f;
    style.FrameRounding     =  6.0f;
    style.PopupRounding     =  8.0f;
    style.ScrollbarRounding =  6.0f;
    style.GrabRounding      =  6.0f;
    style.TabRounding       =  6.0f;
    style.WindowPadding     = ImVec2(16.0f, 16.0f);
    style.FramePadding      = ImVec2(10.0f,  6.0f);
    style.ItemSpacing       = ImVec2(10.0f,  8.0f);
    style.ItemInnerSpacing  = ImVec2( 8.0f,  6.0f);
    style.ScrollbarSize     = 10.0f;
    style.GrabMinSize       =  8.0f;
    style.WindowBorderSize  =  1.0f;
    style.FrameBorderSize   =  0.0f;
    style.TabBorderSize     =  0.0f;

    // Backgrounds 
    C[ImGuiCol_WindowBg]          = ImVec4(0.051f, 0.051f, 0.071f, 1.00f); // #0d0d12
    C[ImGuiCol_ChildBg]           = ImVec4(0.086f, 0.086f, 0.122f, 1.00f); // #16161f
    C[ImGuiCol_PopupBg]           = ImVec4(0.118f, 0.118f, 0.165f, 1.00f); // #1e1e2a
    C[ImGuiCol_FrameBg]           = ImVec4(0.118f, 0.118f, 0.165f, 1.00f);
    C[ImGuiCol_FrameBgHovered]    = ImVec4(0.145f, 0.145f, 0.204f, 1.00f);
    C[ImGuiCol_FrameBgActive]     = ImVec4(0.486f, 0.416f, 0.969f, 0.40f);

    // Title bar 
    C[ImGuiCol_TitleBg]           = ImVec4(0.086f, 0.086f, 0.122f, 1.00f);
    C[ImGuiCol_TitleBgActive]     = ImVec4(0.486f, 0.416f, 0.969f, 0.80f);
    C[ImGuiCol_TitleBgCollapsed]  = ImVec4(0.051f, 0.051f, 0.071f, 0.75f);
    C[ImGuiCol_MenuBarBg]         = ImVec4(0.086f, 0.086f, 0.122f, 1.00f);

    // Text 
    C[ImGuiCol_Text]              = ImVec4(0.941f, 0.937f, 0.996f, 1.00f); // #f0effe
    C[ImGuiCol_TextDisabled]      = ImVec4(0.361f, 0.353f, 0.471f, 1.00f); // #5c5878
    C[ImGuiCol_TextSelectedBg]    = ImVec4(0.486f, 0.416f, 0.969f, 0.35f);

    // Borders + separators 
    C[ImGuiCol_Border]            = ImVec4(0.486f, 0.416f, 0.969f, 0.12f);
    C[ImGuiCol_BorderShadow]      = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);
    C[ImGuiCol_Separator]         = ImVec4(0.486f, 0.416f, 0.969f, 0.20f);
    C[ImGuiCol_SeparatorHovered]  = ImVec4(0.486f, 0.416f, 0.969f, 0.50f);
    C[ImGuiCol_SeparatorActive]   = ImVec4(0.486f, 0.416f, 0.969f, 1.00f);

    // Scrollbar 
    C[ImGuiCol_ScrollbarBg]           = ImVec4(0.051f, 0.051f, 0.071f, 0.60f);
    C[ImGuiCol_ScrollbarGrab]         = ImVec4(0.486f, 0.416f, 0.969f, 0.40f);
    C[ImGuiCol_ScrollbarGrabHovered]  = ImVec4(0.486f, 0.416f, 0.969f, 0.70f);
    C[ImGuiCol_ScrollbarGrabActive]   = ImVec4(0.486f, 0.416f, 0.969f, 1.00f);

    // Buttons 
    C[ImGuiCol_Button]            = ImVec4(0.486f, 0.416f, 0.969f, 0.25f);
    C[ImGuiCol_ButtonHovered]     = ImVec4(0.486f, 0.416f, 0.969f, 0.70f);
    C[ImGuiCol_ButtonActive]      = ImVec4(0.486f, 0.416f, 0.969f, 1.00f);

    // Checkmark + sliders 
    C[ImGuiCol_CheckMark]         = ImVec4(0.486f, 0.416f, 0.969f, 1.00f);
    C[ImGuiCol_SliderGrab]        = ImVec4(0.486f, 0.416f, 0.969f, 0.80f);
    C[ImGuiCol_SliderGrabActive]  = ImVec4(0.486f, 0.416f, 0.969f, 1.00f);

    // Headers (collapsibles, table headers, selectables) 
    C[ImGuiCol_Header]            = ImVec4(0.486f, 0.416f, 0.969f, 0.25f);
    C[ImGuiCol_HeaderHovered]     = ImVec4(0.486f, 0.416f, 0.969f, 0.50f);
    C[ImGuiCol_HeaderActive]      = ImVec4(0.486f, 0.416f, 0.969f, 0.80f);

    // Tabs 
    C[ImGuiCol_Tab]               = ImVec4(0.086f, 0.086f, 0.122f, 1.00f);
    C[ImGuiCol_TabHovered]        = ImVec4(0.486f, 0.416f, 0.969f, 0.50f);
    C[ImGuiCol_TabActive]         = ImVec4(0.486f, 0.416f, 0.969f, 0.80f);
    C[ImGuiCol_TabUnfocused]      = ImVec4(0.086f, 0.086f, 0.122f, 1.00f);
    C[ImGuiCol_TabUnfocusedActive]= ImVec4(0.486f, 0.416f, 0.969f, 0.40f);

    // Resize grips 
    C[ImGuiCol_ResizeGrip]        = ImVec4(0.486f, 0.416f, 0.969f, 0.15f);
    C[ImGuiCol_ResizeGripHovered] = ImVec4(0.486f, 0.416f, 0.969f, 0.50f);
    C[ImGuiCol_ResizeGripActive]  = ImVec4(0.486f, 0.416f, 0.969f, 0.90f);

    // Navigation highlight 
    C[ImGuiCol_NavHighlight]            = ImVec4(0.486f, 0.416f, 0.969f, 1.00f);
    C[ImGuiCol_NavWindowingHighlight]   = ImVec4(1.000f, 1.000f, 1.000f, 0.70f);
    C[ImGuiCol_NavWindowingDimBg]       = ImVec4(0.800f, 0.800f, 0.800f, 0.20f);
    C[ImGuiCol_ModalWindowDimBg]        = ImVec4(0.051f, 0.051f, 0.071f, 0.70f);

    // Tables 
    C[ImGuiCol_TableHeaderBg]     = ImVec4(0.118f, 0.118f, 0.165f, 1.00f);
    C[ImGuiCol_TableBorderStrong] = ImVec4(0.486f, 0.416f, 0.969f, 0.20f);
    C[ImGuiCol_TableBorderLight]  = ImVec4(0.486f, 0.416f, 0.969f, 0.10f);
    C[ImGuiCol_TableRowBg]        = ImVec4(0.000f, 0.000f, 0.000f, 0.00f);
    C[ImGuiCol_TableRowBgAlt]     = ImVec4(1.000f, 1.000f, 1.000f, 0.03f);

    // Plots 
    C[ImGuiCol_PlotLines]             = ImVec4(0.486f, 0.416f, 0.969f, 1.00f);
    C[ImGuiCol_PlotLinesHovered]      = ImVec4(0.655f, 0.545f, 0.980f, 1.00f);
    C[ImGuiCol_PlotHistogram]         = ImVec4(0.486f, 0.416f, 0.969f, 1.00f);
    C[ImGuiCol_PlotHistogramHovered]  = ImVec4(0.655f, 0.545f, 0.980f, 1.00f);

    C[ImGuiCol_DragDropTarget]        = ImVec4(0.486f, 0.416f, 0.969f, 0.90f);

    std::cout << "[Window] VenusMail theme applied." << std::endl;
}


// shouldClose()

bool Window::shouldClose() const {
    return glfwWindowShouldClose(m_window);
}


void Window::beginFrame() {
    glfwPollEvents();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // VenusMail background: #0d0d12 = (13, 13, 18) / 255
    glClearColor(0.051f, 0.051f, 0.071f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}


void Window::endFrame() {
    ImGui::Render();

    int displayW, displayH;
    glfwGetFramebufferSize(m_window, &displayW, &displayH);
    glViewport(0, 0, displayW, displayH);

    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(m_window);
}