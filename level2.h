#ifndef LEVEL2_H
#define LEVEL2_H

#include "raylib.h"

enum GateType
{
    AND_GATE,
    OR_GATE,
    XOR_GATE,
    NAND_GATE,
    NOR_GATE
};

class Level2
{
private:
    bool A;
    bool B;
    bool requiredOutput;

    bool gateSelected;
    bool puzzleSolved;

    GateType selectedGate;

    Rectangle andButton;
    Rectangle orButton;
    Rectangle xorButton;
    Rectangle nandButton;
    Rectangle norButton;

public:
    Level2();

    void update();
    void draw();

    bool isSolved() const;
};

#endif