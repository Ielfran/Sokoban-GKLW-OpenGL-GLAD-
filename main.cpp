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

// File-scope — reset explicitly by LoadAndSetupLevel
static int oldPlayerX = -99;
static int oldPlayerY = -99;

void LoadAndSetupLevel(int index) {
    if (index < 0 || index >= LEVEL_COUNT) return;
    currentLevel = index;
    loadLevel(LEVELS[index], grid, player);  // frees old tiles internally now
    setupMesh(meshBuffers, grid);            // frees old GPU buffers internally
    gameWon    = false;
    oldPlayerX = player.x;   // sync so frame 1 sees no movement
    oldPlayerY = player.y;
    printf("Level %d loaded. Boxes: %d  Player: (%d,%d)\n",
           index + 1, grid.boxesRemaining, player.x, player.y);
}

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

    glfwSetMouseButtonCallback(window, MouseButtonCallback);
    glfwSetKeyCallback(window, KeyCallback);

    if (!Text_Init("assets/arial.ttf"))
        fprintf(stderr, "Warning: Text rendering not available\n");

    shader = shader_create("shaders/shader.vert", "shaders/shader.frag");
    printf("Shader created, ID: %u\n", shader.id);

    if (!loadAllLevels("assets/levels")) {
        fprintf(stderr, "Failed to load levels\n");
        glfwTerminate();
        return -1;
    }
    printf("Levels loaded: %d\n", LEVEL_COUNT);

    // Virtual size must match VIRTUAL_WIDTH/HEIGHT in graphics.cpp (800x800)
    Menu_Init(&g_Menu, 800, 800);
    g_Menu.currentState = MENU_STATE_MAIN;

    {
        int fw, fh;
        glfwGetFramebufferSize(window, &fw, &fh);
        Graphics_Init2D(fw, fh);
    }

    InitGame();

    int frameCount = 0;
    while (!glfwWindowShouldClose(window)) {
        frameCount++;

        int fbWidth, fbHeight;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);

        // Always refresh the projection for the current framebuffer size
        Graphics_Init2D(fbWidth, fbHeight);

        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);

        if (g_Menu.currentState != MENU_STATE_PLAYING) {
            Menu_ProcessInput(&g_Menu, window, mouseX, mouseY);
        } else {
            // Uses file-scope oldPlayerX/Y — NO inner statics here
            processInput(window, grid, player, gameWon);

            if (oldPlayerX != player.x || oldPlayerY != player.y) {
                updateMesh(meshBuffers, grid);
                oldPlayerX = player.x;
                oldPlayerY = player.y;
            }

            int levelSwitch = checkLevelSwitch(window, LEVEL_COUNT);
            if (levelSwitch >= 0 && levelSwitch < LEVEL_COUNT) {
                LoadAndSetupLevel(levelSwitch);
            }

            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                g_Menu.currentState = MENU_STATE_MAIN;
            }
        }

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        if (g_Menu.currentState == MENU_STATE_PLAYING) {
            shader_use(shader);
            renderMesh(meshBuffers);

            char levelText[128];
            sprintf(levelText, "Level: %d  Boxes: %d  Player: (%d,%d)",
                    currentLevel + 1, grid.boxesRemaining, player.x, player.y);
            Text_Render(levelText, 10, 770, 0.4f, (float[]){1.0f, 1.0f, 1.0f});

            if (gameWon)
                Text_Render("LEVEL COMPLETE!", 300, 400, 1.0f, (float[]){0.0f, 1.0f, 0.0f});
        } else {
            Menu_Render(&g_Menu);
        }

        GLenum err = glGetError();
        if (err != GL_NO_ERROR && frameCount % 60 == 0)
            printf("OpenGL error: 0x%x\n", err);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    cleanupMesh(meshBuffers);
    shader_destroy(&shader);
    Text_Cleanup();
    Menu_Cleanup();
    if (grid.tiles) { free(grid.tiles); grid.tiles = NULL; }
    glfwTerminate();
    return 0;
}

static void InitGame(void) {
    player.x = player.y = -1;
    grid.width  = 0;
    grid.height = 0;
    grid.tiles  = NULL;   // NULL so loadLevel's free() check is safe on first call
    grid.playerX = grid.playerY = -1;
    grid.boxesRemaining = 0;
    gameWon      = false;
    currentLevel = 0;
    oldPlayerX   = -99;
    oldPlayerY   = -99;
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
        if (g_Menu.currentState != MENU_STATE_MAIN)
            g_Menu.currentState = MENU_STATE_MAIN;
    }
}
