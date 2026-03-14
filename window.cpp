#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
#include "window.h"

// NOTE: We do NOT reset the viewport here anymore.
// Graphics_Init2D() owns the viewport and handles letterboxing.
// Resetting it here would break the virtual-coordinate system.
static void framebuffer_cb(GLFWwindow* window, int w, int h)
{
    // Intentionally empty — Graphics_Init2D handles viewport on each frame.
    (void)window; (void)w; (void)h;
}

GLFWwindow* window_create(int w, int h, const char* title)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* win = glfwCreateWindow(w, h, title, NULL, NULL);

    if (!win) {
        std::cerr << "Failed to create GLFW window";
        glfwTerminate();
    }

    glfwMakeContextCurrent(win);
    glfwSetInputMode(win, GLFW_STICKY_KEYS, GLFW_TRUE);
    glfwSetFramebufferSizeCallback(win, framebuffer_cb);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initilize GLAD\n";
    }

    return win;
}
