#ifndef MENU_H
#define MENU_H

#include "types.h"
#include <GLFW/glfw3.h>

void Menu_Init(MenuSystem* menu, int windowWidth, int windowHeight);

void Menu_Render(const MenuSystem* menu);

void Menu_ProcessInput(MenuSystem* menu, GLFWwindow* window, double mouseX, double mouseY);

void Menu_HandleClick(MenuSystem* menu, double mouseX, double mouseY, GLFWwindow* window);

void Menu_DrawButton(const Button* button);

void Menu_Cleanup(void);

extern MenuSystem g_Menu;

#endif
