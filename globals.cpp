#include "globals.h"
#include "types.h"
#include "level.h"
#include "shader.h"
#include <vector>

// Define all global variables here
Grid grid;
Player player;
OpenGLBuffers meshBuffers = {0};
bool gameWon = false;
int currentLevel = 0;
ShaderProgram shader;

// Note: LEVELS and LEVEL_COUNT are already defined in level.cpp
// so we don't redefine them here
