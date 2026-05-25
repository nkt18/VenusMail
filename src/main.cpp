#include <iostream>  // Gives us std::cout for printing text
#include "App.h"     // Our App class — defined in App.h

int main() {

    // Print to terminal so you know the app started
    std::cout << "╔══════════════════════════╗" << std::endl;
    std::cout << "║   VenusMail v0.1.0       ║" << std::endl;
    std::cout << "╚══════════════════════════╝" << std::endl;

    // This calls the App constructor (App::App() in App.cpp)
    App app;

    // app.run() starts the main event loop.
    int exitCode = app.run();

    std::cout << "[VenusMail] Exited cleanly." << std::endl;

    // Return the exit code back to the operating system
    return exitCode;
}