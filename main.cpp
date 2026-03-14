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

constexpr int WIDTH  = 800;
constexpr int HEIGHT = 800;

// Non-static so InitGame can reset it explicitly
static int oldPlayerX = -99;
static int oldPlayerY = -99;

// Single place that loads a level and resets all derived state
void LoadAndSetupLevel(int index) {
    if (index < 0 || index >= LEVEL_COUNT) return;
    currentLevel = index;
    loadLevel(LEVELS[index], grid, player);
    setupMesh(meshBuffers, grid);   // safe: cleans up old buffers first
    gameWon = false;
    oldPlayerX = player.x;         // sync tracker — no spurious updateMesh on frame 1
    oldPlayerY = player.y;
    printf("Level %d loaded. Boxes: %d  Player: (%d,%d)\n",
           index + 1, grid.boxesRemaining, player.x, player.y);
}

// Function prototypes
static void InitGame(void);
static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

int main() {
    GLFWwindow* window = window_create(WIDTH, HEIGHT, "Sokoban");
    if (!window) {
        std::cerr << "The window cannot be created\n";
        glfwTerminate();
        return -1;
    }

    printf("Window created successfully\n");

    glfwSetMouseButtonCallback(window, MouseButtonCallback);
    glfwSetKeyCallback(window, KeyCallback);

    if (!Text_Init("assets/arial.ttf")) {
        fprintf(stderr, "Warning: Text rendering not available\n");
    } else {
        printf("Text rendering initialized\n");
    }

    shader = shader_create("shaders/shader.vert", "shaders/shader.frag");
    printf("Shader created, ID: %u\n", shader.id);

    if (!loadAllLevels("assets/levels")) {
        fprintf(stderr, "Failed to load levels from assets/levels/\n");
        glfwTerminate();
        return -1;
    }
    printf("Levels loaded: %d\n", LEVEL_COUNT);

    // IMPORTANT: Menu uses virtual 800x800 to match VIRTUAL_WIDTH/HEIGHT in graphics.cpp
    Menu_Init(&g_Menu, 800, 800);
    g_Menu.currentState = MENU_STATE_MAIN;
    printf("Menu initialized\n");

    // Prime the 2D projection with the initial window size
    {
        int fw, fh;
        glfwGetFramebufferSize(window, &fw, &fh);
        Graphics_Init2D(fw, fh);
    }

    InitGame();
    printf("Game initialized\n");

    int frameCount = 0;
    while (!glfwWindowShouldClose(window)) {
        frameCount++;

        // Always get the CURRENT framebuffer size so resize / maximize works
        int fbWidth, fbHeight;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);

        // Mouse position (screen coords, top-left origin from GLFW)
        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);

        if (g_Menu.currentState != MENU_STATE_PLAYING) {
            // Refresh 2D projection for current framebuffer size every frame
            Graphics_Init2D(fbWidth, fbHeight);
            Menu_ProcessInput(&g_Menu, window, mouseX, mouseY);
        } else {
            static int oldPlayerX = -1;
            static int oldPlayerY = -1;

            processInput(window, grid, player, gameWon);

            if (oldPlayerX != player.x || oldPlayerY != player.y) {
                printf("Player moved from (%d,%d) to (%d,%d) - updating mesh\n",
                       oldPlayerX, oldPlayerY, player.x, player.y);
                updateMesh(meshBuffers, grid);
                oldPlayerX = player.x;
                oldPlayerY = player.y;
            }

            int levelSwitch = checkLevelSwitch(window, LEVEL_COUNT);
            if (levelSwitch >= 0 && levelSwitch < LEVEL_COUNT) {
                printf("Switching to level %d\n", levelSwitch + 1);
                currentLevel = levelSwitch;
                loadLevel(LEVELS[currentLevel], grid, player);
                updateMesh(meshBuffers, grid);
                gameWon = false;
                oldPlayerX = player.x;
                oldPlayerY = player.y;
            }

            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                printf("ESC pressed - returning to menu\n");
                g_Menu.currentState = MENU_STATE_MAIN;
            }
        }

        // ---- Clear ----
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        if (g_Menu.currentState == MENU_STATE_PLAYING) {
            // Game: shader renders into the NDC viewport set by Graphics_Init2D
            Graphics_Init2D(fbWidth, fbHeight);
            shader_use(shader);
            renderMesh(meshBuffers);

            // HUD overlay (same virtual coordinate space)
            char levelText[128];
            sprintf(levelText, "Level: %d  Boxes: %d  Player: (%d,%d)",
                    currentLevel + 1, grid.boxesRemaining, player.x, player.y);
            Text_Render(levelText, 10, 770, 0.4f, (float[]){1.0f, 1.0f, 1.0f});

            if (gameWon) {
                Text_Render("LEVEL COMPLETE!", 300, 400, 1.0f, (float[]){0.0f, 1.0f, 0.0f});
            }
        } else {
            // Menu: 2D projection already set above
            Menu_Render(&g_Menu);
        }

        GLenum err = glGetError();
        if (err != GL_NO_ERROR && frameCount % 60 == 0) {
            printf("OpenGL error: 0x%x\n", err);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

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
        grid.width         = 0;
        grid.height        = 0;
        grid.tiles         = NULL;
        grid.playerX       = -1;
        grid.playerY       = -1;
        grid.boxesRemaining = 0;
        gameWon            = false;
        currentLevel       = 0;
    }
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
        } else if (g_Menu.currentState != MENU_STATE_MAIN) {
            printf("ESC pressed: Returning to main menu from state %d\n", g_Menu.currentState);
            g_Menu.currentState = MENU_STATE_MAIN;
        }
    }
}
