// Map.cpp
#include "Map.h"
#include <cstdlib>
#include <ctime>

Map::Map() 
{
    
        const char* level[20] =
        {
               
            "####################",
            "#..................#",
            "#######.############",
            "#.....#.....#......#",
            "#.###.#####.#.######",
            "#.#.......#.#......#",
            "#.#.#####.#.######.#",
            "#.#.#...#.#......#.#",
            "#...#.###.##.###.#.#",
            "###.#.....#....#.#.#",
            "#...#####.#.##T#.#.#",
            "#.#.....#.#.##.#.#.#",
            "#.#####.#.#.##.#.#.#",
            "#.....#.#.#....#.#.#",
            "#####.#.#.######.#.#",
            "#.....#.#........#.#",
            "#######.##########.#",
            "#..................#",
            "#..................#",
            "####################"
        };
    

    for (int r = 0; r < MAP_ROWS; ++r)
        for (int c = 0; c < MAP_COLS; ++c)
            grid[r][c] = level[r][c];

    srand(static_cast<unsigned>(time(nullptr)));
}

bool Map::isWall(int row, int col) const {
    if (row < 0 || row >= MAP_ROWS || col < 0 || col >= MAP_COLS)
        return true;
    return grid[row][col] == '#';
}

void Map::spawnKey() {
    while (true) {
        int r = rand() % 18 + 1;
        int c = rand() % 18 + 1;
        if (grid[r][c] == '.') {
            keyRow = r;
            keyCol = c;
            break;
        }
    }
}
char Map::getTile(int row,int col) const
{
    if(row<0 || row>=MAP_ROWS || col<0 || col>=MAP_COLS)
        return '#';

    return grid[row][col];
}

void Map::clearTile(int row, int col) {
    if (row >= 0 && row < MAP_ROWS && col >= 0 && col < MAP_COLS)
        grid[row][col] = '.';
}

void Map::draw(bool hasKey) const {
    for (int r = 0; r < MAP_ROWS; ++r) {
        for (int c = 0; c < MAP_COLS; ++c) {
            if (grid[r][c] == '#') {
                DrawRectangle(c * TILE_SIZE, r * TILE_SIZE,
                              TILE_SIZE, TILE_SIZE, BLACK);
            }
            if (grid[r][c] == 'T') {
                DrawCircle(
                    c * TILE_SIZE+20,
                    r * TILE_SIZE+10,
                    10,
                    YELLOW
                );

    
}
        }
    }

    
    if (!hasKey && keyRow >= 0) {
        DrawCircle(keyCol * TILE_SIZE + TILE_SIZE/2,
                   keyRow * TILE_SIZE + TILE_SIZE/2,
                   10, RED);
    }
}