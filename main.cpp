#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "window.h"
#include "input.h"
#include "shader.h"
#include "mesh.h"

int main()
{
  GLFWwindow* window = window_create(width, height, "Sokoban");

  ShaderProgram shader = shader_create("shaders/shader.vert","shaders/shader.frag");
  
  if (!window) {
	std::cerr << "The window cannot be created\n";
	glfwTerminate();
	return -1;
  }

  while (!glfwWindowShouldClose(window)) {
	processInput(window);
	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);


	glfwSwapBuffers(window);
	glfwPollEvents();
  }
  
  return 0;
}
