#pragma once

#include <windows.h>

namespace AuraCat {
    class Application {
    private:
        HINSTANCE hInstance;
        HWND hwnd;
        bool isRunning;

        // Window procedure callback
        static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    public:
        Application();
        ~Application();

        int Run();
        bool InitializeWindow();
        void ProcessMessages();
        void Update();
        void Render();
        
        // Getters
        HWND GetHWND() const { return hwnd; }
    };
}