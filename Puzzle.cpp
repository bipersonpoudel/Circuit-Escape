#include "puzzle.h"
#include <cstdlib>
#include <ctime>

void Puzzle::activate()
{
    active=true;
    currentStage=BINARY;
    decimalNumber=rand() % 16;
    bit1 = 0;
    bit2 = 0;
    bit3 = 0;
    bit4 = 0;

}

bool Puzzle::isActive()
{
    return active;
}

bool Puzzle::isSolved()
{
    return currentStage == FINISHED;
}

void Puzzle::deactivate()
{
    active = false;
}

void Puzzle::draw()
{
    if(currentStage==BINARY)
    {
        ClearBackground(BLUE);
        DrawText("Binary Decoder", 250,40,35,YELLOW);
        DrawText("Convert Decimal to Binary", 200, 100,25, WHITE);
        DrawText(TextFormat("Decimal NUmber : %d", decimalNumber), 240, 150, 30, GREEN);

        DrawRectangleLines(box1.x,box1.y,box1.width,box1.height,WHITE);
        DrawRectangleLines(box2.x,box2.y,box2.width,box2.height,WHITE);
        DrawRectangleLines(box3.x,box3.y,box3.width,box3.height,WHITE);
        DrawRectangleLines(box4.x,box4.y,box4.width,box4.height,WHITE);

        DrawText(TextFormat("%d", bit1), 220,260, 50, WHITE);
        DrawText(TextFormat("%d", bit2), 320,260, 50, WHITE);
        DrawText(TextFormat("%d", bit3), 420,260, 50, WHITE);
        DrawText(TextFormat("%d", bit4), 520,260, 50, WHITE);

        DrawText("Click each box to toggle",230,380,25,WHITE);
        DrawText("0 -> 1",330,420,25,GREEN);
        DrawText("1 -> 0",330,455,25,RED);
        if(wrong)
        {
            DrawText("Wrong Answer! Try Again.", 230, 500, 28, RED);
        }
        DrawText("Press ENTER to Submit",230,540,28,YELLOW);

        

        







    }
    
   
}


void Puzzle::update()
{
    Vector2 position=GetMousePosition();
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
{
    if(CheckCollisionPointRec(position, box1))
    {
        wrong=false;
        if(bit1 == 0)
            bit1 = 1;
            
        else
            bit1 = 0;
    }

    if(CheckCollisionPointRec(position, box2))
    {
        wrong=false;
        if(bit2 == 0)
            bit2 = 1;
        else
            bit2 = 0;
    }
    if(CheckCollisionPointRec(position, box3))
    {
        wrong=false;
        if(bit3 == 0)
            bit3 = 1;
        else
            bit3 = 0;
    }
    if(CheckCollisionPointRec(position, box4))
    {
        wrong=false;
        if(bit4 == 0)
            bit4 = 1;
        else
            bit4 = 0;
    }

}

if(IsKeyPressed(KEY_ENTER))
{
    if(bit1 == ((decimalNumber >> 3) & 1) &&
   bit2 == ((decimalNumber >> 2) & 1) &&
   bit3 == ((decimalNumber >> 1) & 1) &&
   bit4 == ((decimalNumber >> 0) & 1))
{
    currentStage = FINISHED;
}
else
{
    wrong = true;
}



}

}


