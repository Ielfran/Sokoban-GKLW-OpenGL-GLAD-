#pragma once

struct LevelData
{
  const char** data;
  int width;
  int height;
};

extern LevelData LEVELS[];
extern int LEVEL_COUNT;
