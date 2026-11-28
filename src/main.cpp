#include "core/Application.h"
#include <iostream>

// Entry point for Windows application (wWinMain)
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
    // Set process DPI awareness to handle high-DPI displays
    // This ensures proper scaling of the window on different monitors
    
    try {
        AuraCat::Application app;
        
        // Run the application
        int result = app.Run();
        
        return result;
    }
    catch (const std::exception& e) {
        std::cerr << "Exception occurred: " << e.what() << std::endl;
        return -1;
    }
}