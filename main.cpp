#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "window.h"
#include "input.h"
#include "shader.h"
#include "mesh.h"
#include "grid.h"
#include "game.h"

constexpr int width = 800;
constexpr int height = 800;

int main()
{
  GLFWwindow* window = window_create(width, height, "Sokoban");

  if (!window) {
	std::cerr << "The window cannot be created\n";
	glfwTerminate();
	return -1;
  }
  
  ShaderProgram shader = shader_create("shaders/shader.vert","shaders/shader.frag");

  if (!loadAllLevels("assets/levels")) {
    fprintf(stderr, "Failed to load levels from assets/levels/\n");
    glfwTerminate();
    return -1;
  }
  
  Grid grid;
  Player player;
  player.x = -1;
  player.y = -1;
  
  OpenGLBuffers meshBuffers = {0};
  bool gameWon = false;
  int currentLevel = 0;
  if (currentLevel < LEVEL_COUNT) {
        loadLevel(LEVELS[currentLevel], grid, player);  // Fixed: LEVELS is now vector
        if (player.x == -1 || player.y == -1) {
            std::cerr << "ERROR: Player not found in level! Check level data format.\n";
            glfwTerminate();
            return -1;
        }
        
        std::cout << "Player loaded at: (" << player.x << "," << player.y << ")" << std::endl;
        
        setupMesh(meshBuffers, grid);
    } else {
        std::cerr << "No levels to load\n";
        glfwTerminate();
        return -1;
    }
  while (!glfwWindowShouldClose(window)) {
	int levelSwitch = checkLevelSwitch(window, LEVEL_COUNT);

    if (levelSwitch >= 0 && levelSwitch < LEVEL_COUNT) {
	  currentLevel = levelSwitch;
      loadLevel(LEVELS[currentLevel], grid, player);  // Fixed: LEVELS is now vector
      updateMesh(meshBuffers, grid);
      gameWon = false;
      printf("\n=== Switched to level %d ===\n\n", currentLevel + 1);
        }
	if (!gameWon) {
	  processInput(window, grid, player, gameWon);
	  updateMesh(meshBuffers, grid);
	  if (gameWon) {
		printf("\n LEVEL COMPLETE! 🎉\n");
        printf("Press 1,2,3 to switch levels\n\n");
      }
	}
	
	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	shader_use(shader);
	renderMesh(meshBuffers);

	glfwSwapBuffers(window);
	glfwPollEvents();
  }
  cleanupMesh(meshBuffers);
  shader_destroy(&shader);
  glfwTerminate();
  return 0;
}
