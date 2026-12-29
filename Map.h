
#pragma once

#include "constants.h"
#include <raylib.h>

class Map {
public:
    Map();
    bool isWall(int row, int col) const;
    void spawnKey();
    void clearTile(int row, int col);

    int getKeyRow() const { return keyRow; }
    int getKeyCol() const { return keyCol; }
    int getDoorRow() const { return doorRow; }
    int getDoorCol() const { return doorCol; }

    void draw(bool hasKey) const;
    char getTile(int row,int col) const;

private:
    char grid[MAP_ROWS][MAP_COLS];
    int keyRow = -1;
    int keyCol = -1;
    int doorRow = 3;
    int doorCol = 18;
};