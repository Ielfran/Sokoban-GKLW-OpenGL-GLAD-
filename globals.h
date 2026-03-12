#ifndef GLOBALS_H
#define GLOBALS_H

#include "types.h"
#include "shader.h"
#include "level.h"
#include <vector>

extern Grid grid;
extern Player player;
extern OpenGLBuffers meshBuffers;
extern bool gameWon;
extern int currentLevel;
extern ShaderProgram shader;
extern std::vector<LevelData> LEVELS;
extern int LEVEL_COUNT;

#endif
