#pragma once

#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
#endif

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

// ImGui core header — gives you ImGui::Button(), ImGui::Text() etc.
#include "imgui.h"

// ImGui backend headers — connect ImGui to GLFW and OpenGL
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// This include path works on all three platforms:
#if defined(__APPLE__)
    #include <OpenGL/gl3.h>    // Mac: OpenGL 3.x inside the framework
#else
    #include <GL/gl.h>         // Windows / Linux: standard OpenGL header
#endif

#include <string>

class Window {
public:
    // title    = text shown in the OS title bar
    // width    = initial window width in pixels
    // height   = initial window height in pixels
    Window(const std::string& title, int width = 1280, int height = 800);

    // Destructor cleans up ImGui → GLFW → OpenGL in correct order
    ~Window();

    // Creates the OS window and initialises ImGui.
    // Returns true on success, false if anything fails.
    // Keeping init() separate from the constructor means you
    // can handle failure gracefully instead of crashing.
    bool init();

    // Returns true when user clicks the red close button (Mac)
    // or the X button (Windows) — your main loop checks this
    bool shouldClose() const;

    // Call at the START of every frame — polls input, clears screen,
    // tells ImGui a new frame is beginning
    void beginFrame();

    // Call at the END of every frame — renders ImGui, swaps buffers
    // (shows the finished frame on screen)
    void endFrame();

    // Getters — other classes may need these
    int         getWidth()        const { return m_width;  }
    int         getHeight()       const { return m_height; }
    GLFWwindow* getNativeWindow() const { return m_window; }

private:
    std::string  m_title;
    int          m_width;
    int          m_height;
    GLFWwindow*  m_window;       // owned by GLFW, freed in destructor
    const char*  m_glslVersion;  

    // Sets all ImGui colors and style values to VenusMail's theme
    void applyTheme();

    // GLFW calls this function when an error occurs.
    // Must be static — GLFW is a C library, can't call member functions.
    static void glfwErrorCallback(int error, const char* description);
};