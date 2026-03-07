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
    int dx = 0, dy = 0;
    
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) dy = 1;
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) dy = -1;
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) dx = -1;
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) dx = 1;
    
    if(dx == 0 && dy == 0) return;
    
    int nx = player.x + dx;
    int ny = player.y + dy;
    
    // ✅ Add bounds check
    if (nx < 0 || nx >= grid.width || ny < 0 || ny >= grid.height) {
        return;  // Out of bounds, ignore movement
    }
    
    Tile& target = grid.tiles[ny * grid.width + nx];
    
    if(target.type == TILE_BOX || target.type == TILE_BOX_ON_GOAL) {
        if(tryPushBox(grid, nx, ny, dx, dy)) {
            player.x = nx;
            player.y = ny;
        }
    }
    else if(isValidMove(grid, nx, ny)) {
        player.x = nx;
        player.y = ny;
    }
    
    grid.playerX = player.x;
    grid.playerY = player.y;
    
    if(grid.boxesRemaining == 0)
        win = true;
}
