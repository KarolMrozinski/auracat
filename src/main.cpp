#include "core/Application.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow)
{
    // Initialize the application
    AuraCat::Application app;
    
    // Run the application loop
    return app.Run();
}