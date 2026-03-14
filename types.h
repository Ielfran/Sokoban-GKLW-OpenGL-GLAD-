#pragma once
#include <vector>

enum MenuState {
  MENU_STATE_MAIN,
  MENU_STATE_PLAYING,
  MENU_STATE_LEVEL_SELECT,
  MENU_STATE_SETTINGS,
  MENU_STATE_HELP
};

struct Button {
  float x, y, w, h;
  const char* label;
  int hovered;
  float normalColor[3];
  float hoverColor[3];
  float textNormalColor[3];
  float textHoverColor[3];
  void (*onClick)(void);//Function pointer for click handler
};

struct MenuSystem {
  MenuState currentState;
  MenuState previousState;
  Button mainMenuButtons[4];
  Button levelSelectButtons[10];
  Button settingsButtons[3];
  int selectedLevel;
  int showMenu;
  int windowWidth;
  int windowHeight;
};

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
    Tile* tiles;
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
