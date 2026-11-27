#include "core/Application.h"
#include <iostream>

int main() {
    AuraCat::Application app;
    
    if (!app.initialize()) {
        std::cerr << "Failed to initialize application" << std::endl;
        return -1;
    }
    
    std::cout << "AuraCat Engine initialized successfully!" << std::endl;
    
    // Run the application
    app.run();
    
    return 0;
}