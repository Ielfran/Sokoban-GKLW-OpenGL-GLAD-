#include "game.h"
#include "types.h"
#include "level.h"
#include "grid.h"
#include <stdio.h>
#include <stdlib.h>

int loadLevel(const LevelData& level, Grid& grid, Player& player)  // Keep as references
{
    if (!level.data || level.width <= 0 || level.height <= 0) {
        return 0;
    }

    grid.width = level.width;
    grid.height = level.height;
    grid.tiles = (Tile*)malloc(sizeof(Tile) * grid.width * grid.height);
    if (!grid.tiles) return 0;
    
    grid.boxesRemaining = 0;
    
    // Initialize player to invalid position
    player.x = -1;
    player.y = -1;

    for (int y = 0; y < grid.height; y++) {
        for (int x = 0; x < grid.width; x++) {
            char c = level.data[y][x];
            Tile* tile = &grid.tiles[y * grid.width + x];

            switch(c) {
                case '@': 
                    setTileColor(*tile, TILE_WALL);  // Pass by dereference
                    break;
                case 'G': 
                    setTileColor(*tile, TILE_GOAL); 
                    break;
                case 'B':
                    setTileColor(*tile, TILE_BOX);
                    grid.boxesRemaining++;
                    break;
                case 'P':
                    setTileColor(*tile, TILE_EMPTY);
                    player.x = x;
                    player.y = y;
                    grid.playerX = x;
                    grid.playerY = y;
                    printf("Found player at (%d,%d)\n", x, y);
                    break;
                case '#':
                    setTileColor(*tile, TILE_SPECIAL);
                    break;
                default:
                    setTileColor(*tile, TILE_EMPTY);
                    break;
            }
        }
    }
    
    // Verify player was found
    if (player.x == -1 || player.y == -1) {
        fprintf(stderr, "Warning: No player found in level!\n");
        return 0;
    }
    
    printf("Level loaded. Boxes to place: %d\n", grid.boxesRemaining);
    return 1;
}
// #include <iostream>
// #include "game.h"
// #include "types.h"
// #include "level.h"
// #include "grid.h"


// bool loadLevel(const LevelData& level, Grid& grid, Player& player)
// {
//     if (!level.data || level.width <= 0 || level.height <= 0) {
//         return false;
//     }

//     grid.width = level.width;
//     grid.height = level.height;
//     grid.tiles.resize(grid.width * grid.height);
//     grid.boxesRemaining = 0;
    
//     // Initialize player to invalid position
//     player.x = -1;
//     player.y = -1;

//     for (int y = 0; y < grid.height; y++) {
//         for (int x = 0; x < grid.width ; x++) {
//             char c = level.data[y][x];
//             Tile& tile = grid.tiles[y * grid.width + x];

//             switch(c) {
//                 case '@': 
//                     setTileColor(tile, TILE_WALL); 
//                     break;
//                 case 'G': 
//                     setTileColor(tile, TILE_GOAL); 
//                     break;
//                 case 'B':
//                     setTileColor(tile, TILE_BOX);
//                     grid.boxesRemaining++;
//                     break;
//                 case 'P':
//                     setTileColor(tile, TILE_EMPTY);  // Player tile is empty (will be drawn red separately)
//                     player.x = x;
//                     player.y = y;
//                     grid.playerX = x;
//                     grid.playerY = y;
//                     std::cout << "Found player at (" << x << "," << y << ")" << std::endl;
//                     break;
//                 case '#':
//                     setTileColor(tile, TILE_SPECIAL);  // Handle special tiles
//                     break;
//                 default:
//                     setTileColor(tile, TILE_EMPTY);
//                     break;
//             }
//         }
//     }
    
//     // Verify player was found
//     if (player.x == -1 || player.y == -1) {
//         std::cerr << "Warning: No player found in level!" << std::endl;
//         return false;
//     }
    
//     std::cout << "Level loaded. Boxes to place: " << grid.boxesRemaining << std::endl;
//     return true;
// }

// bool loadLevel(const LevelData& level, Grid& grid, Player& player)
// {
//   if (!level.data || level.width <= 0 || level.height <= 0) {
// 	return false;
//   }

//   grid.width = level.width;
//   grid.height = level.height;
//   grid.tiles.resize(grid.width * grid.height);
//   grid.boxesRemaining = 0;

//   for (int y = 0; y < grid.height; y++) {
// 	for (int x = 0; x < grid.width ; x++) {
// 	  char c = level.data[y][x];
// 	  Tile& tile = grid.tiles[y * grid.width + x];

// 	  switch(c) {
// 		case '@': setTileColor(tile, TILE_WALL); break;
// 	    case 'G': setTileColor(tile, TILE_GOAL); break;
// 	    case 'B':
// 		  setTileColor(tile, TILE_BOX);
// 		  grid.boxesRemaining++;
// 		  break;
// 	    case 'P':
// 		  setTileColor(tile, TILE_EMPTY);
// 		  player.x = x;
// 		  player.y = y;
// 		  grid.playerX = x;
// 		  grid.playerY = y;
// 		  break;
// 	    default:
// 		  setTileColor(tile, TILE_EMPTY);
// 		  break;
// 	  }
// 	}
//   }
//   return true;
// }
