#pragma once
#include <string>
#include <vector>

struct LevelData
{
    const char** data;
    int width;
    int height;
};

extern std::vector<LevelData> LEVELS;  // Changed from array to vector
extern int LEVEL_COUNT;

int loadLevelFromFile(const char* filename, LevelData* levelData);
void freeLevelData(LevelData* levelData);
int loadAllLevels(const char* folderPath);
void cleanupLevels(void);
