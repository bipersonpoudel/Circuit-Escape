#ifndef PLAYER_H
#define PLAYER_H

class Player {
private:
    int row;
    int column;
    bool hasKey = false;

public:
    Player(int r, int c);

    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();

    void pickKey();
    bool getKeystatus() const;

    int getRow() const;
    int getColumn() const;
};

#endif