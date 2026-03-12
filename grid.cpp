#include "grid.h"
#include <iostream>

void setTileColor(Tile& tile, TileType type)
{
    tile.type = type;

    switch(type)
    {
        case TILE_EMPTY: tile.r = 1; tile.g = 1; tile.b = 1; break;
        case TILE_WALL: tile.r = 0.5; tile.g = 0.5; tile.b = 0.5; break;
        case TILE_GOAL: tile.r = 0; tile.g = 1; tile.b = 0; break;
        case TILE_BOX: tile.r = 0; tile.g = 0; tile.b = 0; break;
        case TILE_BOX_ON_GOAL: tile.r = 0; tile.g = 0.5; tile.b = 0; break;
        default: break;
    }
}

bool isValidMove(const Grid& grid, int x, int y)
{
    if (x < 0 || y < 0 || x >= grid.width || y >= grid.height)
        return false;

    const Tile& tile = grid.tiles[y * grid.width + x];
    return tile.type != TILE_WALL;
}

bool tryPushBox(Grid& grid, int x, int y, int dx, int dy)
{
    int nx = x + dx;
    int ny = y + dy;
    
    std::cout << "tryPushBox: from (" << x << "," << y << ") to (" << nx << "," << ny << ")" << std::endl;

    if (!isValidMove(grid, nx, ny)) {
        std::cout << "Cannot push: target position invalid" << std::endl;
        return false;
    }

    Tile& target = grid.tiles[ny * grid.width + nx];
    Tile& box = grid.tiles[y * grid.width + x];
    
    std::cout << "Target tile type before: " << target.type << std::endl;

    if (target.type != TILE_EMPTY && target.type != TILE_GOAL) {
        std::cout << "Cannot push: target occupied by type " << target.type << std::endl;
        return false;
    }

    // Store states before moving
    bool boxWasOnGoal = (box.type == TILE_BOX_ON_GOAL);
    bool targetIsGoal = (target.type == TILE_GOAL);
    
    // Move the box
    if (targetIsGoal) {
        setTileColor(target, TILE_BOX_ON_GOAL);
        grid.boxesRemaining--;
        std::cout << "Box pushed onto goal! Boxes remaining: " << grid.boxesRemaining << std::endl;
    } else {
        setTileColor(target, TILE_BOX);
    }
    
    // Clear old box position
    if (boxWasOnGoal) {
        setTileColor(box, TILE_GOAL);
        std::cout << "Box was on goal, restoring goal" << std::endl;
        // IMPORTANT: Do NOT increment boxesRemaining here
        // The box was already counted when it was first placed on the goal
    } else {
        setTileColor(box, TILE_EMPTY);
    }
    
    std::cout << "Box pushed successfully. Boxes remaining: " << grid.boxesRemaining << std::endl;
    return true;
}
