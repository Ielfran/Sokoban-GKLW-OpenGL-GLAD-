#pragma once
#include <vector>

enum TileType {
    TILE_EMPTY = 0,
    TILE_WALL,
	TILE_SPECIAL,
	TITLE_PLAYER,
    TILE_GOAL,
    TILE_BOX,
    TILE_BOX_ON_GOAL
};

struct Tile {
    TileType type;
    float r, g, b;
};

struct Grid {
    int width;
    int height;

    std::vector<Tile> tiles;

    int playerX;
    int playerY;

    int boxesRemaining;
};

struct Player {
    int x;
    int y;
};

struct OpenGLBuffers {
  unsigned int VAO;
  unsigned int VBO;
  unsigned int EBO;
  int count; 
};
