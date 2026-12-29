#ifndef LEVEL3_H
#define LEVEL3_H

#include "raylib.h"

class Level3
{
private:

    enum PatternType
    {
        ADDITION,
        MULTIPLICATION,
        SQUARE,
        ALTERNATING
    };

    PatternType pattern;

    int sequence[6];
    int correctAnswer;

    int userAnswer;
    bool enteringAnswer;

    bool solved;
    bool wrongAnswer;

    float messageTimer;

    Rectangle submitButton;
    Rectangle newPuzzleButton;

    void generatePuzzle();
    void drawPuzzle();

    void handleInput();
    void checkAnswer();

public:

    Level3();

    void update();
    void draw();

    bool isSolved() const;
};

#endif