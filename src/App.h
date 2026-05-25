#pragma once
#include <memory>
#include <string>
#include "Window.h"

class App {

public:

    App();
    ~App();

    int  run();

    void shutdown();

    bool isRunning() const;

private:

    bool        m_running;
    std::string m_version;

    
    std::unique_ptr<Window> m_window;

    // All ImGui draw calls live here — called every frame
    void renderUI();
};