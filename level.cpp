#include "level.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct LevelData
{
  const char** data;
  int width;
  int height;
};

LevelData* LEVELS = NULL;
int LEVEL_COUNT = 0;

static char* readLine(FILE* file)
{
  
}


int loadLevelFromFile(const char* filename, LevelData* levelData)
{
  
}

void freeLevelData(LevelData* levelData)
{
  
}


int loadAllLevels(const char* folderPath)
{
  
}


void cleanupLevels(void)
{
  
}


const char* level1[] = {
"@@@@@@@@@@",
"@  G@@   @",
"@  B###  @",
"@P  @@   @",
"@         ",
"@         ",
"@   @@   @",
"@  B###  @",
"@   @@   @",
"@@@@@@@@@@"
};

const char* level2[] = {
"GGGGGGGGGG",
"G        G",
"G @ @@@@ G",
"G      @ G",
"G @ PB   G",
"G @    @ G",
"G @@@@ @ G",
"G      @ G",
"G@@@@@@@ G",
"GGGGGGGGGG"
};

const char* level3[] = {
"GGGGGGGGGG",
"G        G",
"G  P     G",
"G   B    G",
"G    G   G",
"G        G",
"G        G",
"G        G",
"G        G",
"GGGGGGGGGG"
};

LevelData LEVELS[] =
{
    { level1,10,10 },
    { level2,10,10 },
    { level3,10,10 }
};

int LEVEL_COUNT = sizeof(LEVELS)/sizeof(LevelData);
