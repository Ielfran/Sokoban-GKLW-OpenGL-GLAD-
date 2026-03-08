#include "grid.h"
#include <iostream>

void setTileColor(Tile& tile,TileType type)
{
    tile.type=type;

    switch(type)
    {
        case TILE_EMPTY: tile.r=1; tile.g=1; tile.b=1; break;
        case TILE_WALL: tile.r=.5; tile.g=.5; tile.b=.5; break;
        case TILE_GOAL: tile.r=0; tile.g=1; tile.b=0; break;
        case TILE_BOX: tile.r=0; tile.g=0; tile.b=0; break;
        case TILE_BOX_ON_GOAL: tile.r=0; tile.g=.5; tile.b=0; break;
    }
}

// void loadLevel(const LevelData& level, Grid& grid, Player& player)
// {
//     grid.width = level.width;
//     grid.height = level.height;

//     grid.tiles.resize(grid.width*grid.height);
//     grid.boxesRemaining=0;

//     for(int y=0;y<grid.height;y++)
//     {
//         for(int x=0;x<grid.width;x++)
//         {
//             char c = level.data[y][x];
//             Tile& tile = grid.tiles[y*grid.width+x];

//             switch(c)
//             {
//                 case '@': setTileColor(tile,TILE_WALL); break;
//                 case 'G': setTileColor(tile,TILE_GOAL); break;

//                 case 'B':
//                     setTileColor(tile,TILE_BOX);
//                     grid.boxesRemaining++;
//                 break;

//                 case 'P':
//                     setTileColor(tile,TILE_EMPTY);
//                     player.x=x;
//                     player.y=y;
//                     grid.playerX=x;
//                     grid.playerY=y;
//                 break;

//                 default:
//                     setTileColor(tile,TILE_EMPTY);
//             }
//         }
//     }
// }

bool isValidMove(const Grid& grid,int x,int y)
{
    if(x<0||y<0||x>=grid.width||y>=grid.height)
        return false;

    const Tile& tile=grid.tiles[y*grid.width+x];

    return tile.type!=TILE_WALL;
}

bool tryPushBox(Grid& grid,int x,int y,int dx,int dy)
{
    int nx = x + dx;
    int ny = y + dy;
    
    std::cout << "tryPushBox: from (" << x << "," << y << ") to (" << nx << "," << ny << ")" << std::endl;
    std::cout << "Box type at source: " << grid.tiles[y*grid.width+x].type << std::endl;

    if(!isValidMove(grid, nx, ny)) {
        std::cout << "Cannot push: target position invalid" << std::endl;
        return false;
    }

    Tile& target = grid.tiles[ny*grid.width+nx];
    Tile& box = grid.tiles[y*grid.width+x];
    
    std::cout << "Target tile type before: " << target.type << std::endl;

    if(target.type != TILE_EMPTY && target.type != TILE_GOAL) {
        std::cout << "Cannot push: target occupied by type " << target.type << std::endl;
        return false;
    }

    // Store original box type to check if it was on goal
    bool boxWasOnGoal = (box.type == TILE_BOX_ON_GOAL);
    
    // Move the box
    if(target.type == TILE_GOAL) {
        setTileColor(target, TILE_BOX_ON_GOAL);
        grid.boxesRemaining--;
        std::cout << "Box pushed onto goal! Boxes remaining: " << grid.boxesRemaining << std::endl;
    } else {
        setTileColor(target, TILE_BOX);
    }
    
    // Clear old box position
    if(boxWasOnGoal) {
        setTileColor(box, TILE_GOAL);
        std::cout << "Box was on goal, restoring goal" << std::endl;
    } else {
        setTileColor(box, TILE_EMPTY);
    }
    
    std::cout << "Box pushed successfully" << std::endl;
    return true;
}

// bool tryPushBox(Grid& grid,int x,int y,int dx,int dy)
// {
//     int nx=x+dx;
//     int ny=y+dy;

//     if(!isValidMove(grid,nx,ny))
//         return false;

//     Tile& target=grid.tiles[ny*grid.width+nx];
//     Tile& box=grid.tiles[y*grid.width+x];

//     if(target.type!=TILE_EMPTY && target.type!=TILE_GOAL)
//         return false;

//     if(target.type==TILE_GOAL)
//     {
//         setTileColor(target,TILE_BOX_ON_GOAL);
//         grid.boxesRemaining--;
//     }
//     else
//         setTileColor(target,TILE_BOX);

//     if(box.type==TILE_BOX_ON_GOAL)
//         setTileColor(box,TILE_GOAL);
//     else
//         setTileColor(box,TILE_EMPTY);

//     return true;
// }
