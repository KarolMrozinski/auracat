#ifndef WINDOW_CONTEXT_H
#define WINDOW_CONTEXT_H

#include <GLFW/glfw3.h>

struct WindowContext 
{
    GLFWwindow* window;
    int width;
    int height;
    
    bool shouldClose() const { return glfwWindowShouldClose(window); }
    void pollEvents() const { glfwPollEvents(); }
};

WindowContext createWindowContext(const char* title, int width, int height);
void destroyWindowContext(WindowContext& context);

#endif // WINDOW_CONTEXT_H