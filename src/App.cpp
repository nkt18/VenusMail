#include "App.h"       // Include our own header (always first)
#include <iostream>    // For std::cout
#include <thread>      // For std::this_thread::sleep_for
#include <chrono>      // For std::chrono::milliseconds

// Constructor
App::App() : m_running(false), m_version("0.1.0") {
    std::cout << "[App] Constructed. Version: " << m_version << std::endl;
}


// Destructor
App::~App() {
    std::cout << "[App] Destroyed. Cleanup done." << std::endl;
}


// run()
int App::run() {
    std::cout << "[App] Starting main loop..." << std::endl;

    m_running = true;

    // For now: run 3 ticks then exit automatically
    // (so the program doesn't loop forever during testing)
    // In Day 2, this becomes: while (m_running) { tick(); }
    int tickCount = 0;
    while (m_running && tickCount < 3) {
        tick();
        tickCount++;

        // Sleep 500ms between ticks so output is readable
        // std::chrono::milliseconds(500) = half a second
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    m_running = false;
    std::cout << "[App] Main loop ended." << std::endl;
    return 0; // 0 = success
}

// shutdown()
void App::shutdown() {
    std::cout << "[App] Shutdown requested." << std::endl;
    m_running = false;
}


// isRunning()
bool App::isRunning() const {
    return m_running;
}


// tick()
void App::tick() {
    // Static variable: keeps its value between calls.
    // This counts how many times tick() has been called.
    static int frame = 0;
    frame++;
    std::cout << "[App] Tick #" << frame
              << " — (Window + rendering coming in Day 2)" << std::endl;
}