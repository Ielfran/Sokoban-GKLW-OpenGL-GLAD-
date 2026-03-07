#include "level.h"

const char* level1[] = {
"@@@@@@@@@@",
"@   @@   @",
"@  B###  @",
"@   @@   @",
"@@@@@@@@@@"
};

const char* level2[] = {
"GGGGGGGGGG",
"G        G",
"G @@@@@@ G",
"G @    @ G",
"G @ PB# @ G",
"G @ @@ @ G",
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
    { level1,10,5 },
    { level2,10,10 },
    { level3,10,10 }
};

int LEVEL_COUNT = sizeof(LEVELS)/sizeof(LevelData);
