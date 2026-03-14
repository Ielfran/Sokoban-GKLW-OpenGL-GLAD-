#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cstdio>

#include "window.h"
#include "input.h"
#include "shader.h"
#include "mesh.h"
#include "grid.h"
#include "game.h"
#include "menu.h"
#include "text.h"
#include "graphics.h"
#include "globals.h"

constexpr int width = 800;
constexpr int height = 800;

// Function prototypes
static void InitGame(void);
static void UpdateGame(void);
static void RenderGame(void);
static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

int main() {
    GLFWwindow* window = window_create(width, height, "Sokoban");
    if (!window) {
        std::cerr << "The window cannot be created\n";
        glfwTerminate();
        return -1;
    }

    printf("Window created successfully\n");
    
    // Set callbacks
    glfwSetMouseButtonCallback(window, MouseButtonCallback);
    glfwSetKeyCallback(window, KeyCallback);

    printf("Callbacks set\n");

    // Initialize text rendering
    if (!Text_Init("assets/arial.ttf")) {
        fprintf(stderr, "Warning: Text rendering not available\n");
    } else {
        printf("Text rendering initialized\n");
    }

    // Initialize shader
    shader = shader_create("shaders/shader.vert", "shaders/shader.frag");
    printf("Shader created, ID: %u\n", shader.id);

    // Load levels
    if (!loadAllLevels("assets/levels")) {
        fprintf(stderr, "Failed to load levels from assets/levels/\n");
        glfwTerminate();
        return -1;
    }
    printf("Levels loaded: %d\n", LEVEL_COUNT);

    // Initialize menu system
    Menu_Init(&g_Menu, 800, 600);
    g_Menu.currentState = MENU_STATE_MAIN;
    printf("Menu initialized, state: %d\n", g_Menu.currentState);
    
    // Initialize 2D graphics for menu
    Graphics_Init2D(width, height);
    printf("2D graphics initialized\n");

    // Initialize game
    InitGame();
    printf("Game initialized\n");

    // Main loop
    int frameCount = 0;
    while (!glfwWindowShouldClose(window)) {
//        frameCount++;
	    int actualWidth, actualHeight;
	    glfwGetWindowSize(window, &actualWidth, &actualHeight);
		
        // Get mouse position for menu
        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);
        
        // Process menu input if menu is active
        if (g_Menu.currentState != MENU_STATE_PLAYING) {
            Menu_ProcessInput(&g_Menu, window, mouseX, mouseY);
        } else {
            // Store old player position to detect movement
            static int oldPlayerX = -1;
            static int oldPlayerY = -1;
            
            // Process game input
            processInput(window, grid, player, gameWon);
            
            // Check if player moved
            if (oldPlayerX != player.x || oldPlayerY != player.y) {
                printf("Player moved from (%d,%d) to (%d,%d) - updating mesh\n", 
                       oldPlayerX, oldPlayerY, player.x, player.y);
                updateMesh(meshBuffers, grid);
                oldPlayerX = player.x;
                oldPlayerY = player.y;
            }
            
            // Check for level switching
            int levelSwitch = checkLevelSwitch(window, LEVEL_COUNT);
            if (levelSwitch >= 0 && levelSwitch < LEVEL_COUNT) {
                printf("Switching to level %d\n", levelSwitch + 1);
                currentLevel = levelSwitch;
                loadLevel(LEVELS[currentLevel], grid, player);
                updateMesh(meshBuffers, grid);
                gameWon = false;  // Reset win flag
                oldPlayerX = player.x;
                oldPlayerY = player.y;
                printf("Level loaded. Boxes to place: %d\n", grid.boxesRemaining);
            }
            
            // Check for ESC to return to menu
            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                printf("ESC pressed - returning to menu\n");
                g_Menu.currentState = MENU_STATE_MAIN;
            }
        }

        // Clear screen
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw a test rectangle to verify rendering works
        // glColor3f(1.0f, 0.0f, 0.0f);
        // glBegin(GL_QUADS);
        // glVertex2f(50, 50);
        // glVertex2f(100, 50);
        // glVertex2f(100, 100);
        // glVertex2f(50, 100);
        // glEnd();

        if (g_Menu.currentState == MENU_STATE_PLAYING) {
            // Render game
            shader_use(shader);
            renderMesh(meshBuffers);
            
            // Render game HUD
            Graphics_Init2D(width, height);
            char levelText[100];
            sprintf(levelText, "Level: %d  Boxes: %d  Player: (%d,%d)", 
                    currentLevel + 1, grid.boxesRemaining, player.x, player.y);
//            Text_Render(levelText, 10, height - 30, 0.4f, (float[]){1.0f, 1.0f, 1.0f});
            Text_Render(levelText, 10, 570, 0.4f, (float[]){1.0f, 1.0f, 1.0f});
            
            if (gameWon) {
                Text_Render("LEVEL COMPLETE!", width/2 - 100, height/2, 1.0f, (float[]){0.0f, 1.0f, 0.0f});
            }
        } else {
            // Render menu
            Graphics_Init2D(actualWidth, actualHeight);
            Menu_Render(&g_Menu);
        }

        // Check for OpenGL errors
        GLenum err = glGetError();
        if (err != GL_NO_ERROR && frameCount % 60 == 0) {
            printf("OpenGL error: 0x%x\n", err);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    cleanupMesh(meshBuffers);
    shader_destroy(&shader);
    Text_Cleanup();
    Menu_Cleanup();
    glfwTerminate();
    return 0;
}

static void InitGame(void) {
    player.x = -1;
    player.y = -1;
    
    if (LEVEL_COUNT > 0) {
        // Just initialize grid to empty
        grid.width = 0;
        grid.height = 0;
        grid.tiles = NULL;
        grid.playerX = -1;
        grid.playerY = -1;
        grid.boxesRemaining = 0;
        
        gameWon = false;
        currentLevel = 0;
    }
}

static void UpdateGame(void) {
    if (!gameWon) {
        updateMesh(meshBuffers, grid);
    }
}

static void RenderGame(void) {
    shader_use(shader);
    renderMesh(meshBuffers);
}

static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        printf("Mouse clicked at (%.1f, %.1f)\n", x, y);
        Menu_HandleClick(&g_Menu, x, y, window);
    }
}

static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        if (g_Menu.currentState == MENU_STATE_PLAYING) {
            printf("ESC pressed: Returning to main menu\n");
            g_Menu.currentState = MENU_STATE_MAIN;
        } else if (g_Menu.currentState == MENU_STATE_MAIN) {
            printf("ESC pressed on main menu\n");
            // Could add exit confirmation here
        } else {
            printf("ESC pressed: Returning to main menu from state %d\n", g_Menu.currentState);
            g_Menu.currentState = MENU_STATE_MAIN;
        }
    }
}
