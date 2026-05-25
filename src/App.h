#pragma once            // Include guard — process this file only once

#include <string>       // Gives us std::string (text type in C++)


class App {

public:

    // Constructor: called automatically when you write: App app;
    // Sets up member variables to their initial state.
    App();

    // Destructor: called automatically when App goes out of scope
    // Cleans up memory and resources.
    ~App();

    // run() starts the main event loop.
    // Returns 0 on clean exit, non-zero on error.
    int run();

    // shutdown() can be called from anywhere to cleanly stop the app.
    // Sets m_running to false, which ends the event loop.
    void shutdown();

    // isRunning() lets other parts of the app check if we're still active.
    bool isRunning() const;

private:
   
    bool m_running;

    // The version string shown in the title bar and logs.
    std::string m_version;

    // A private helper called inside run() to process one frame.
    void tick();
};