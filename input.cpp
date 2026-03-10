#include <iostream>
#include "input.h"
#include "grid.h"

int checkLevelSwitch(GLFWwindow* window, int maxLevels)
{
   if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	 glfwSetWindowShouldClose(window, 1);

   for (int i = 0; i < maxLevels && i < 9; i++) {
       if (glfwGetKey(window, GLFW_KEY_1 + i) == GLFW_PRESS) {
           return i;
       }
   }
   
   // if(glfwGetKey(window,GLFW_KEY_1)==GLFW_PRESS) return 0;
   // if(glfwGetKey(window,GLFW_KEY_2)==GLFW_PRESS) return 1;
   // if(glfwGetKey(window,GLFW_KEY_3)==GLFW_PRESS) return 2;
   // if(glfwGetKey(window,GLFW_KEY_4)==GLFW_PRESS) return 3;
   // if(glfwGetKey(window,GLFW_KEY_5)==GLFW_PRESS) return 4;

   return -1;
}

void processInput(GLFWwindow* window, Grid& grid, Player& player, bool& win) {


   static bool wPressed = false, sPressed = false, aPressed = false, dPressed = false;
    static double lastMoveTime = 0.0;
    double currentTime = glfwGetTime();
    
    // Only allow movement every 150ms
    if (currentTime - lastMoveTime < 0.15) return;
    
    int dx = 0, dy = 0;
    bool keyJustPressed = false;
    
    // Check each key with press/release tracking
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        if (!wPressed) {
            dy = 1;
            keyJustPressed = true;
            wPressed = true;
        }
    } else {
        wPressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        if (!sPressed) {
            dy = -1;
            keyJustPressed = true;
            sPressed = true;
        }
    } else {
        sPressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        if (!aPressed) {
            dx = -1;
            keyJustPressed = true;
            aPressed = true;
        }
    } else {
        aPressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        if (!dPressed) {
            dx = 1;
            keyJustPressed = true;
            dPressed = true;
        }
    } else {
        dPressed = false;
    }
	if (!keyJustPressed) return;
    //if(dx == 0 && dy == 0) return;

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
