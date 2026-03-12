#include "level.h"
#include "grid.h"
#include "game.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>


bool loadLevelFromFile(const std::string& filename, LevelData& levelData)
{
  return loadLevelFromFile(filename.c_str(), &levelData) != 0;
}
