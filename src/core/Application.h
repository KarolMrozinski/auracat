#pragma once

#include <windows.h>
#include <vulkan/vulkan.hpp>

namespace AuraCat {
    class Application {
    private:
        HINSTANCE hInstance;
        HWND hwnd;
        bool isRunning;
        
        // Vulkan objects
        VkInstance instance;
        VkPhysicalDevice physicalDevice;
        VkDevice device;
        VkSurfaceKHR surface;
        
        // Window procedure callback
        static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    public:
        Application();
        ~Application();

        int Run();
        bool InitializeWindow();
        bool InitializeVulkan();
        void ProcessMessages();
        void Update();
        void Render();
        
        // Getters
        HWND GetHWND() const { return hwnd; }
    };
}