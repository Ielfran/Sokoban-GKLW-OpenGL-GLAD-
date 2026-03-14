#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
#include "window.h"

static void framebuffer_cb(GLFWwindow* window, int w, int h)
{
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, w, 0, h, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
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
