#include <iostream>
#include "input.h"
#include "grid.h"

int checkLevelSwitch(GLFWwindow* window)
{
   if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	 glfwSetWindowShouldClose(window, 1);

   if(glfwGetKey(window,GLFW_KEY_1)==GLFW_PRESS) return 0;
   if(glfwGetKey(window,GLFW_KEY_2)==GLFW_PRESS) return 1;
   if(glfwGetKey(window,GLFW_KEY_3)==GLFW_PRESS) return 2;

   return -1;
}

void processInput(GLFWwindow* window, Grid& grid, Player& player, bool& win) {
  static double lastMoveTime = 0.0;
    double currentTime = glfwGetTime();
    
    // Only allow movement every 150ms
    if (currentTime - lastMoveTime < 0.15) return;

    int dx = 0, dy = 0;
    
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) dy = 1;
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) dy = -1;
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) dx = -1;
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) dx = 1;
    
    if(dx != 0 || dy != 0) {
        std::cout << "Movement detected: dx=" << dx << ", dy=" << dy << std::endl;
        std::cout << "Player pos before: (" << player.x << "," << player.y << ")" << std::endl;
    }
    
    if(dx == 0 && dy == 0) return;
    lastMoveTime = currentTime;

    int nx = player.x + dx;
    int ny = player.y + dy;
    
    std::cout << "Attempting move to: (" << nx << "," << ny << ")" << std::endl;
    
    // Check bounds
    if (nx < 0 || nx >= grid.width || ny < 0 || ny >= grid.height) {
        std::cout << "Move out of bounds!" << std::endl;
        return;
    }
    
    Tile& target = grid.tiles[ny * grid.width + nx];
    std::cout << "Target tile type: " << target.type << std::endl;
    
    if(target.type == TILE_BOX || target.type == TILE_BOX_ON_GOAL) {
        std::cout << "Trying to push box..." << std::endl;
        if(tryPushBox(grid, nx, ny, dx, dy)) {
            player.x = nx;
            player.y = ny;
            std::cout << "Box pushed, player moved" << std::endl;
        }
    }
    else if(isValidMove(grid, nx, ny)) {
        player.x = nx;
        player.y = ny;
        std::cout << "Player moved to: (" << player.x << "," << player.y << ")" << std::endl;
    }
    
    grid.playerX = player.x;
    grid.playerY = player.y;
    
    if(grid.boxesRemaining == 0)
        win = true;
}
