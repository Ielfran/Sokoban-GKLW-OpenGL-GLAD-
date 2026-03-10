#pragma once
#include <GLFW/glfw3.h>
#include "types.h"

void processInput(GLFWwindow* window,Grid& grid,Player& player,bool& win);

int checkLevelSwitch(GLFWwindow* window, int maxLevels);
