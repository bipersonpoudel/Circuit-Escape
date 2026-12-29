#include "level3.h"

// --------------------------------------------------
// Constructor
// --------------------------------------------------

Level3::Level3()
{
    solved = false;
    wrongAnswer = false;

    userAnswer = 0;
    enteringAnswer = false;

    messageTimer = 0.0f;

    submitButton =
    {
        340,
        450,
        120,
        50
    };

    newPuzzleButton =
    {
        330,
        500,
        180,
        50
    };

    generatePuzzle();
}


// --------------------------------------------------
// Generate random puzzle
// --------------------------------------------------

void Level3::generatePuzzle()
{
    solved = false;
    wrongAnswer = false;

    userAnswer = 0;
    enteringAnswer = false;

    messageTimer = 0.0f;

    // Randomly choose one of the four patterns
    pattern =
        static_cast<PatternType>(
            GetRandomValue(0, 3)
        );

    // -----------------------------------------------
    // ADDITION
    // -----------------------------------------------

    if (pattern == ADDITION)
    {
        int start = GetRandomValue(1, 20);
        int difference = GetRandomValue(2, 10);

        sequence[0] = start;

        for (int i = 1; i < 6; i++)
        {
            sequence[i] =
                sequence[i - 1] + difference;
        }
    }

    // -----------------------------------------------
    // MULTIPLICATION
    // -----------------------------------------------

    else if (pattern == MULTIPLICATION)
    {
        int start = GetRandomValue(1, 5);
        int multiplier = GetRandomValue(2, 4);

        sequence[0] = start;

        for (int i = 1; i < 6; i++)
        {
            sequence[i] =
                sequence[i - 1] * multiplier;
        }
    }

    // -----------------------------------------------
    // SQUARE
    // -----------------------------------------------

    else if (pattern == SQUARE)
    {
        int start = GetRandomValue(1, 5);

        for (int i = 0; i < 6; i++)
        {
            int number = start + i;

            sequence[i] =
                number * number;
        }
    }

    // -----------------------------------------------
    // ALTERNATING
    // -----------------------------------------------

    else if (pattern == ALTERNATING)
    {
        int start = GetRandomValue(1, 10);

        int addition = GetRandomValue(2, 6);
        int multiplier = GetRandomValue(2, 3);

        sequence[0] = start;

        for (int i = 1; i < 6; i++)
        {
            if (i % 2 == 1)
            {
                sequence[i] =
                    sequence[i - 1] + addition;
            }
            else
            {
                sequence[i] =
                    sequence[i - 1] * multiplier;
            }
        }
    }

    // Last number is the answer
    correctAnswer = sequence[5];
}


// --------------------------------------------------
// Handle keyboard input
// --------------------------------------------------

void Level3::handleInput()
{
    // If puzzle is already solved
    // if (solved)
    // {
    //     if (IsKeyPressed(KEY_ENTER))
    //     {
    //         generatePuzzle();
    //     }

    //     return;
    // }

    // -----------------------------------------------
    // Get characters typed from keyboard
    // -----------------------------------------------

    int key = GetCharPressed();

    while (key > 0)
    {
        // Accept only numbers 0-9
        if (key >= '0' && key <= '9')
        {
            // Prevent excessively large numbers
            if (userAnswer < 1000000)
            {
                userAnswer =
                    userAnswer * 10 + (key - '0');

                enteringAnswer = true;
            }
        }

        key = GetCharPressed();
    }


    // -----------------------------------------------
    // Backspace
    // -----------------------------------------------

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        userAnswer /= 10;

        if (userAnswer == 0)
        {
            enteringAnswer = false;
        }
    }


    // -----------------------------------------------
    // Enter
    // -----------------------------------------------

    if (IsKeyPressed(KEY_ENTER))
    {
        if (enteringAnswer)
        {
            checkAnswer();
        }
    }
}


void Level3::checkAnswer()
{
    if (userAnswer == correctAnswer)
    {
        solved = true;
        wrongAnswer = false;
    }
    else
    {
        wrongAnswer = true;

        messageTimer = 2.0f;

        userAnswer = 0;
        enteringAnswer = false;
    }
}


void Level3::update()
{
    handleInput();

    // Timer for wrong answer message
    if (messageTimer > 0)
    {
        messageTimer -= GetFrameTime();

        if (messageTimer <= 0)
        {
            wrongAnswer = false;
        }
    }
}


void Level3::drawPuzzle()
{
    // Title
    DrawText(
        "LEVEL 1 - NUMBER SEQUENCE",
        220,
        40,
        30,
        WHITE
    );

    DrawText(
        "Find the missing number",
        285,
        85,
        20,
        LIGHTGRAY
    );


    int startX = 100;

    for (int i = 0; i < 6; i++)
    {
        int x = startX + i * 115;

        DrawRectangle(
            x,
            160,
            100,
            70,
            DARKGRAY
        );

        DrawRectangleLines(
            x,
            160,
            100,
            70,
            WHITE
        );

        // Display first five numbers
        if (i < 5)
        {
            DrawText(
                TextFormat(
                    "%d",
                    sequence[i]
                ),
                x + 25,
                180,
                25,
                WHITE
            );
        }

        // Hide final number
        else
        {
            DrawText(
                "?",
                x + 38,
                175,
                35,
                YELLOW
            );
        }
    }


    
    DrawText(
        "Find the pattern and enter the missing number.",
        190,
        270,
        18,
        LIGHTGRAY
    );


    DrawText(
        "Type your answer using the keyboard:",
        230,
        315,
        20,
        WHITE
    );


    DrawRectangle(
        300,
        350,
        200,
        60,
        BLACK
    );

    DrawRectangleLines(
        300,
        350,
        200,
        60,
        WHITE
    );


    DrawText(
        TextFormat(
            "%d",
            userAnswer
        ),
        320,
        365,
        28,
        GREEN
    );


    
    DrawText(
        "ENTER = Submit",
        315,
        425,
        18,
        LIGHTGRAY
    );

    DrawText(
        "BACKSPACE = Delete",
        290,
        450,
        18,
        LIGHTGRAY
    );


    // -----------------------------------------------
    // Wrong answer
    // -----------------------------------------------

    if (wrongAnswer)
    {
        DrawText(
            "WRONG! TRY AGAIN",
            290,
            500,
            25,
            RED
        );
    }


    // -----------------------------------------------
    // Correct answer
    // -----------------------------------------------

    if (solved)
    {
        DrawText(
            "CORRECT!",
            325,
            500,
            30,
            GREEN
        );

        DrawText(
            TextFormat(
                "Answer: %d",
                correctAnswer
            ),
            335,
            540,
            20,
            WHITE
        );

        DrawText(
            "Press ENTER for next puzzle",
            270,
            580,
            20,
            YELLOW
        );
    }
}


// --------------------------------------------------
// Draw
// --------------------------------------------------

void Level3::draw()
{
    ClearBackground(BLACK);
    drawPuzzle();
}


// --------------------------------------------------
// Check if solved
// --------------------------------------------------

bool Level3::isSolved() const
{
    return solved;
}