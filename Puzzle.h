#pragma once


#include <raylib.h>

class Puzzle
{
    enum PuzzleStage
    {
        BINARY,
        LOGIC,
        FINISHED

    };

    private:
    PuzzleStage currentStage;
    Rectangle box1{200, 250, 70, 70};
    Rectangle box2{300, 250, 70, 70};
    Rectangle box3{400, 250, 70, 70};
    Rectangle box4{500, 250, 70, 70};
    Vector2 position;
    bool active= false;
    int decimalNumber;
    bool wrong=false;
    int bit1 = 0;
    int bit2 = 0;
    int bit3 = 0;
    int bit4 = 0;

    public:

    void activate();
    void update();
    void draw();
    bool isActive();
    bool isSolved();
    void deactivate();


};