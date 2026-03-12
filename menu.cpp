#include <glad/glad.h>
#include <stdio.h>
#include <string.h>
#include <vector>

#include "menu.h"
#include "text.h"
#include "graphics.h"
#include "game.h"
#include "mesh.h"
#include "globals.h"

extern Grid grid;
extern Player player;
extern OpenGLBuffers meshBuffers;
extern bool gameWon;
extern int currentLevel;
extern std::vector<LevelData> LEVELS;
extern int LEVEL_COUNT;

MenuSystem g_Menu;

static void Menu_StartGame(void);
static void Menu_OpenLevelSelect(void);
static void Menu_OpenSettings(void);
static void Menu_OpenHelp(void);
static void Menu_ExitGame(void);
static void Menu_SelectLevel(void);
static void Menu_BackToMain(void);

void Menu_Init(MenuSystem* menu)
{
    menu->currentState = MENU_STATE_MAIN;
    menu->previousState = MENU_STATE_MAIN;
    menu->selectedLevel = 0;
    menu->showMenu = 1;
    
    // Initialize Main Menu buttons
    // Play button
    menu->mainMenuButtons[0] = (Button){
        .x = 300, .y = 500, .w = 200, .h = 60,
        .label = "PLAY",
        .hovered = 0,
        .normalColor = {0.2f, 0.2f, 0.2f},
        .hoverColor = {0.2f, 0.6f, 0.2f},
        .textNormalColor = {0.8f, 0.8f, 0.8f},
        .textHoverColor = {1.0f, 1.0f, 1.0f},
        .onClick = Menu_StartGame
    };
    
    // Level Select button
    menu->mainMenuButtons[1] = (Button){
        .x = 300, .y = 400, .w = 200, .h = 60,
        .label = "LEVEL SELECT",
        .hovered = 0,
        .normalColor = {0.2f, 0.2f, 0.2f},
        .hoverColor = {0.2f, 0.4f, 0.8f},
        .textNormalColor = {0.8f, 0.8f, 0.8f},
        .textHoverColor = {1.0f, 1.0f, 1.0f},
        .onClick = Menu_OpenLevelSelect
    };
    
    // Help button
    menu->mainMenuButtons[2] = (Button){
        .x = 300, .y = 300, .w = 200, .h = 60,
        .label = "HELP",
        .hovered = 0,
        .normalColor = {0.2f, 0.2f, 0.2f},
        .hoverColor = {0.8f, 0.8f, 0.2f},
        .textNormalColor = {0.8f, 0.8f, 0.8f},
        .textHoverColor = {1.0f, 1.0f, 1.0f},
        .onClick = Menu_OpenHelp
    };
    
    // Exit button
    menu->mainMenuButtons[3] = (Button){
        .x = 300, .y = 200, .w = 200, .h = 60,
        .label = "EXIT",
        .hovered = 0,
        .normalColor = {0.2f, 0.2f, 0.2f},
        .hoverColor = {0.8f, 0.2f, 0.2f},
        .textNormalColor = {0.8f, 0.8f, 0.8f},
        .textHoverColor = {1.0f, 1.0f, 1.0f},
        .onClick = Menu_ExitGame
    };
    
    // Initialize Level Select buttons
    char levelLabel[20];
    for (int i = 0; i < 10; i++) {
        sprintf(levelLabel, "LEVEL %d", i + 1);
        int row = i / 4;
        int col = i % 4;
        
        menu->levelSelectButtons[i] = (Button){
            .x = 150.0f + col * 140.0f,  // Add .0f
			.y = 500.0f - row * 80.0f,   // Add .0f
			.w = 120.0f, .h = 60.0f,
            .label = strdup(levelLabel),  // Note: Need to free later
            .hovered = 0,
            .normalColor = {0.2f, 0.2f, 0.2f},
            .hoverColor = {0.2f, 0.6f, 0.2f},
            .textNormalColor = {0.8f, 0.8f, 0.8f},
            .textHoverColor = {1.0f, 1.0f, 1.0f},
            .onClick = Menu_SelectLevel
        };
        menu->levelSelectButtons[i].onClick = Menu_SelectLevel;
    }
    
    // Settings buttons
    menu->settingsButtons[0] = (Button){
        .x = 300, .y = 500, .w = 200, .h = 60,
        .label = "SOUND: ON",
        .hovered = 0,
        .normalColor = {0.2f, 0.2f, 0.2f},
        .hoverColor = {0.2f, 0.4f, 0.8f},
        .textNormalColor = {0.8f, 0.8f, 0.8f},
        .textHoverColor = {1.0f, 1.0f, 1.0f},
        .onClick = NULL  // Will implement later
    };
    
    menu->settingsButtons[1] = (Button){
        .x = 300, .y = 400, .w = 200, .h = 60,
        .label = "DIFFICULTY: NORMAL",
        .hovered = 0,
        .normalColor = {0.2f, 0.2f, 0.2f},
        .hoverColor = {0.2f, 0.4f, 0.8f},
        .textNormalColor = {0.8f, 0.8f, 0.8f},
        .textHoverColor = {1.0f, 1.0f, 1.0f},
        .onClick = NULL
    };
    
    menu->settingsButtons[2] = (Button){
        .x = 300, .y = 300, .w = 200, .h = 60,
        .label = "BACK",
        .hovered = 0,
        .normalColor = {0.2f, 0.2f, 0.2f},
        .hoverColor = {0.8f, 0.2f, 0.2f},
        .textNormalColor = {0.8f, 0.8f, 0.8f},
        .textHoverColor = {1.0f, 1.0f, 1.0f},
        .onClick = Menu_BackToMain
    };  
}

void Menu_Render(const MenuSystem* menu)
{
//      printf("Rendering menu, sxtate: %d\n", menu->currentState);  // DEBUG
      switch (menu->currentState) {
        case MENU_STATE_MAIN:
            // Draw title
            Text_Render("SOKOBAN", 300, 650, 1.5f, (float[]){1.0f, 1.0f, 0.0f});
            
            // Draw buttons
            for (int i = 0; i < 4; i++) {
                Menu_DrawButton(&menu->mainMenuButtons[i]);
            }
            
            // Draw version
            Text_Render("v1.0", 20, 20, 0.4f, (float[]){0.5f, 0.5f, 0.5f});
            break;
            
        case MENU_STATE_LEVEL_SELECT:
            // Draw title
            Text_Render("SELECT LEVEL", 280, 650, 1.2f, (float[]){1.0f, 1.0f, 0.0f});
            
            // Draw level buttons
            for (int i = 0; i < 10; i++) {
                Menu_DrawButton(&menu->levelSelectButtons[i]);
            }
            
            // Draw back instruction
            Text_Render("Click top-right to go back", 520, 750, 0.4f, (float[]){0.8f, 0.8f, 0.8f});
            break;
            
        case MENU_STATE_SETTINGS:
            // Draw title
            Text_Render("SETTINGS", 320, 650, 1.2f, (float[]){1.0f, 1.0f, 0.0f});
            
            // Draw settings buttons
            for (int i = 0; i < 3; i++) {
                Menu_DrawButton(&menu->settingsButtons[i]);
            }
            break;
            
        case MENU_STATE_HELP:
            // Draw title
            Text_Render("HOW TO PLAY", 280, 650, 1.2f, (float[]){1.0f, 1.0f, 0.0f});
            
            // Draw help text
            Text_Render("WASD - Move player", 280, 550, 0.6f, (float[]){1.0f, 1.0f, 1.0f});
            Text_Render("Push boxes onto green goals", 250, 450, 0.6f, (float[]){1.0f, 1.0f, 1.0f});
            Text_Render("1-9 - Switch levels", 280, 350, 0.6f, (float[]){1.0f, 1.0f, 1.0f});
            Text_Render("ESC - Return to menu", 280, 250, 0.6f, (float[]){1.0f, 1.0f, 1.0f});
            
            // Draw back instruction
            Text_Render("Click anywhere to go back", 280, 150, 0.5f, (float[]){0.8f, 0.8f, 0.8f});
            break;
            
        default:
            break;
    }

}

static void Menu_StartGame(void) {
    printf("Starting game from level 1\n");
    g_Menu.currentState = MENU_STATE_PLAYING;
    g_Menu.selectedLevel = 0;  // Start at level 1
    
    // Load level 1
    if (LEVEL_COUNT > 0) {
        loadLevel(LEVELS[0], grid, player);
        setupMesh(meshBuffers, grid);
        gameWon = false;
        currentLevel = 0;
    }
}

// static void Menu_StartGame(void) {
//     printf("Starting game from level 1\n");
//     g_Menu.currentState = MENU_STATE_PLAYING;
//     g_Menu.selectedLevel = 0;  // Start at level 1
//     // Load level 1 here (will be handled in main)
// }

static void Menu_OpenLevelSelect(void) {
    printf("Opening level select\n");
    g_Menu.previousState = g_Menu.currentState;
    g_Menu.currentState = MENU_STATE_LEVEL_SELECT;
}

static void Menu_OpenSettings(void) {
    printf("Opening settings\n");
    g_Menu.previousState = g_Menu.currentState;
    g_Menu.currentState = MENU_STATE_SETTINGS;
}

static void Menu_OpenHelp(void) {
    printf("Opening help\n");
    g_Menu.previousState = g_Menu.currentState;
    g_Menu.currentState = MENU_STATE_HELP;
}

static void Menu_ExitGame(void) {
    printf("Exiting game\n");
    exit(0);
}

static void Menu_SelectLevel(void) {
    // Find which level button was clicked
    for (int i = 0; i < 10; i++) {
        if (g_Menu.levelSelectButtons[i].hovered) {
            g_Menu.selectedLevel = i;
            printf("Selected level %d\n", i + 1);
            g_Menu.currentState = MENU_STATE_PLAYING;
            break;
        }
    }
}

static void Menu_BackToMain(void) {
    printf("Returning to main menu\n");
    g_Menu.currentState = MENU_STATE_MAIN;
}


void Menu_ProcessInput(MenuSystem* menu, GLFWwindow* window, double mouseX, double mouseY)
{
    // Flip Y coordinate
    int height;
    glfwGetWindowSize(window, NULL, &height);
    mouseY = height - mouseY;
    
    // Update button hover states based on current menu state
    switch (menu->currentState) {
        case MENU_STATE_MAIN:
            for (int i = 0; i < 4; i++) {
                Button* btn = &menu->mainMenuButtons[i];
                btn->hovered = (mouseX >= btn->x && mouseX <= btn->x + btn->w &&
                               mouseY >= btn->y && mouseY <= btn->y + btn->h);
            }
            break;
            
        case MENU_STATE_LEVEL_SELECT:
            for (int i = 0; i < 10; i++) {
                Button* btn = &menu->levelSelectButtons[i];
                btn->hovered = (mouseX >= btn->x && mouseX <= btn->x + btn->w &&
                               mouseY >= btn->y && mouseY <= btn->y + btn->h);
            }
            break;
            
        case MENU_STATE_SETTINGS:
            for (int i = 0; i < 3; i++) {
                Button* btn = &menu->settingsButtons[i];
                btn->hovered = (mouseX >= btn->x && mouseX <= btn->x + btn->w &&
                               mouseY >= btn->y && mouseY <= btn->y + btn->h);
            }
            break;
            
        default:
            break;
    }
}


void Menu_HandleClick(MenuSystem* menu, double mouseX, double mouseY, GLFWwindow* window)
{
    // Flip Y coordinate
    int height;
    glfwGetWindowSize(window, NULL, &height);
    mouseY = height - mouseY;
    
    switch (menu->currentState) {
        case MENU_STATE_MAIN:
            for (int i = 0; i < 4; i++) {
                if (menu->mainMenuButtons[i].hovered && menu->mainMenuButtons[i].onClick) {
                    menu->mainMenuButtons[i].onClick();
                }
            }
            break;
            
        case MENU_STATE_LEVEL_SELECT:
            for (int i = 0; i < 10; i++) {
                if (menu->levelSelectButtons[i].hovered) {
                    menu->selectedLevel = i;
                    menu->currentState = MENU_STATE_PLAYING;
                    // Load the selected level
                    if (i < LEVEL_COUNT) {
                        loadLevel(LEVELS[i], grid, player);
                        setupMesh(meshBuffers, grid);
                        gameWon = false;
                        currentLevel = i;
                    }
                }
            }
            // Also check for top-right corner to go back
            if (mouseX > 700 && mouseY > 700) {
                menu->currentState = MENU_STATE_MAIN;
            }
            break;
            
        case MENU_STATE_SETTINGS:
            for (int i = 0; i < 3; i++) {
                if (menu->settingsButtons[i].hovered) {
                    if (i == 2) {  // Back button
                        menu->currentState = MENU_STATE_MAIN;
                    }
                }
            }
            break;
            
        case MENU_STATE_HELP:
            // Click anywhere to go back
            menu->currentState = MENU_STATE_MAIN;
            break;
            
        default:
            break;
    }
}


// void Menu_HandleClick(MenuSytem* menu, double mouseX, double mouseY, GLFWwindow* menu)
// {
//     // Flip Y coordinate
//     int height;
//     glfwGetWindowSize(window, NULL, &height);
//     mouseY = height - mouseY;
    
//     switch (menu->currentState) {
//         case MENU_STATE_MAIN:
//             for (int i = 0; i < 4; i++) {
//                 if (menu->mainMenuButtons[i].hovered && menu->mainMenuButtons[i].onClick) {
//                     menu->mainMenuButtons[i].onClick();
//                 }
//             }
//             break;
            
//         case MENU_STATE_LEVEL_SELECT:
//             for (int i = 0; i < 10; i++) {
//                 if (menu->levelSelectButtons[i].hovered) {
//                     menu->selectedLevel = i;
//                     menu->currentState = MENU_STATE_PLAYING;
//                 }
//             }
//             // Also check for ESC to go back
//             if (mouseX > 700 && mouseY > 700) {
//                 menu->currentState = MENU_STATE_MAIN;
//             }
//             break;
            
//         case MENU_STATE_SETTINGS:
//             for (int i = 0; i < 3; i++) {
//                 if (menu->settingsButtons[i].hovered) {
//                     if (i == 2) {  // Back button
//                         menu->currentState = MENU_STATE_MAIN;
//                     }
//                 }
//             }
//             break;
            
//         case MENU_STATE_HELP:
//             // Click anywhere to go back
//             menu->currentState = MENU_STATE_MAIN;
//             break;
            
//         default:
//             break;
//     }
  
// }



void Menu_DrawButton(const Button* button) {
    // Draw background
    if (button->hovered) {
        glColor3fv(button->hoverColor);
    } else {
        glColor3fv(button->normalColor);
    }
    
    glBegin(GL_QUADS);
    glVertex2f(button->x, button->y);
    glVertex2f(button->x + button->w, button->y);
    glVertex2f(button->x + button->w, button->y + button->h);
    glVertex2f(button->x, button->y + button->h);
    glEnd();
    
    // Draw border
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(button->x, button->y);
    glVertex2f(button->x + button->w, button->y);
    glVertex2f(button->x + button->w, button->y + button->h);
    glVertex2f(button->x, button->y + button->h);
    glEnd();
    
    // Draw text
    float tx = button->x + button->w/2 - (strlen(button->label) * 6);
    float ty = button->y + button->h/2 - 10;
    if (button->hovered) {
	  Text_Render(button->label, tx, ty, 0.5f, (const float*)button->textHoverColor);
	} else {
	  Text_Render(button->label, tx, ty, 0.5f, (const float*)button->textNormalColor);
	}
}


void Menu_Cleanup(void)
{
      // Free dynamically allocated button labels
    for (int i = 0; i < 10; i++) {
        if (g_Menu.levelSelectButtons[i].label) {
            free((void*)g_Menu.levelSelectButtons[i].label);
        }
    }

}
