#pragma once
#ifndef GAME_H
#define GAME_H
#include "types.h"
#include "level.h"

bool loadLevel(const LevelData& level, Grid& grid, Player& player);
#endif
