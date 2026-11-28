#include "Application.h"
#include <windows.h>
#include <iostream>

namespace AuraCat {
    
LRESULT CALLBACK Application::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        
        case WM_SIZE:
            // Handle window resizing
            return 0;
            
        case WM_PAINT:
            // Handle painting
            ValidateRect(hwnd, NULL);
            return 0;
    }
    
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

Application::Application() : hInstance(GetModuleHandle(NULL)), hwnd(nullptr), isRunning(false) {
}

Application::~Application() = default;

bool Application::InitializeWindow() {
    WNDCLASSEXW wcex{};
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = NULL;
    wcex.lpszClassName = L"AuraCatEngineClass";
    wcex.hIconSm = LoadIcon(hInstance, IDI_APPLICATION);

    if (!RegisterClassExW(&wcex)) {
        std::cerr << "Failed to register window class" << std::endl;
        return false;
    }

    // Create the window
    hwnd = CreateWindowExW(
        0,
        L"AuraCatEngineClass",
        L"AuraCat Engine",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        1280, 720,
        NULL,
        NULL,
        hInstance,
        nullptr
    );

    if (!hwnd) {
        std::cerr << "Failed to create window" << std::endl;
        return false;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    return true;
}

int Application::Run() {
    // Initialize the application
    if (!InitializeWindow()) {
        std::cerr << "Failed to initialize window" << std::endl;
        return -1;
    }
    
    isRunning = true;
    
    // Main message loop
    MSG msg;
    while (isRunning) {
        // Process messages
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                isRunning = false;
                break;
            }
            
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        
        // Update game logic
        Update();
        
        // Render frame
        Render();
    }
    
    return 0;
}

void Application::ProcessMessages() {
    MSG msg;
    while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            isRunning = false;
            break;
        }
        
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

void Application::Update() {
    // Update game logic here
}

void Application::Render() {
    // Render frame here
}
} // namespace AuraCat