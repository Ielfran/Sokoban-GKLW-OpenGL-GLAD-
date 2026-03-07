#pragma once
#include "types.h"
#include "level.h"

//void loadLevel(const LevelData& level, Grid& grid, Player& player);

bool isValidMove(const Grid& grid,int x,int y);
bool tryPushBox(Grid& grid,int x,int y,int dx,int dy);

void setTileColor(Tile& tile,TileType type);
