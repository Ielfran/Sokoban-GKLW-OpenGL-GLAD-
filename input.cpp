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
    
    return -1;
}

void processInput(GLFWwindow* window, Grid& grid, Player& player, bool& win) {
    static bool wPressed = false, sPressed = false, aPressed = false, dPressed = false;
    static double lastMoveTime = 0.0;
    double currentTime = glfwGetTime();
    
    // Increase delay to prevent double moves
    if (currentTime - lastMoveTime < 0.2) return;  // Increased from 0.15 to 0.2
    
    int dx = 0, dy = 0;
    bool keyJustPressed = false;
    
    // Check each key with press/release tracking
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        if (!wPressed) {
            dy = 1;
            keyJustPressed = true;
            wPressed = true;
            printf("W pressed - moving up\n");
        }
    } else {
        wPressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        if (!sPressed) {
            dy = -1;
            keyJustPressed = true;
            sPressed = true;
            printf("S pressed - moving down\n");
        }
    } else {
        sPressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        if (!aPressed) {
            dx = -1;
            keyJustPressed = true;
            aPressed = true;
            printf("A pressed - moving left\n");
        }
    } else {
        aPressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        if (!dPressed) {
            dx = 1;
            keyJustPressed = true;
            dPressed = true;
            printf("D pressed - moving right\n");
        }
    } else {
        dPressed = false;
    }
    
    if (!keyJustPressed) return;
    
    lastMoveTime = currentTime;
    
    int nx = player.x + dx;
    int ny = player.y + dy;
    
    printf("Attempting move to: (%d,%d)\n", nx, ny);
    
    // Check bounds
    if (nx < 0 || nx >= grid.width || ny < 0 || ny >= grid.height) {
        printf("Move out of bounds!\n");
        return;
    }
    
    Tile& target = grid.tiles[ny * grid.width + nx];
    
    // Print tile type as string
    const char* typeStr;
    switch(target.type) {
        case TILE_EMPTY: typeStr = "EMPTY"; break;
        case TILE_WALL: typeStr = "WALL"; break;
        case TILE_SPECIAL: typeStr = "SPECIAL"; break;
        case TILE_GOAL: typeStr = "GOAL"; break;
        case TILE_BOX: typeStr = "BOX"; break;
        case TILE_BOX_ON_GOAL: typeStr = "BOX_ON_GOAL"; break;
        default: typeStr = "UNKNOWN";
    }
    
    printf("Target tile type: %d (%s) at (%d,%d)\n", target.type, typeStr, nx, ny);
    
    if (target.type == TILE_BOX || target.type == TILE_BOX_ON_GOAL) {
        printf("Trying to push box...\n");
        if (tryPushBox(grid, nx, ny, dx, dy)) {
            player.x = nx;
            player.y = ny;
            printf("Box pushed, player moved to (%d,%d)\n", player.x, player.y);
        } else {
            printf("Failed to push box\n");
        }
    } else if (isValidMove(grid, nx, ny)) {
        player.x = nx;
        player.y = ny;
        printf("Player moved to: (%d,%d)\n", player.x, player.y);
    } else {
        printf("Cannot move: tile is not walkable\n");
    }
    
    grid.playerX = player.x;
    grid.playerY = player.y;
    
    // Only trigger win once when boxesRemaining reaches 0
    if (grid.boxesRemaining == 0 && !win) {
        win = true;
        printf("🎉 LEVEL COMPLETE! 🎉\n");
    }
}
