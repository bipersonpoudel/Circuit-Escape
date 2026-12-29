#include "Level2.h"

// --------------------------------------------------
// Calculate output of selected logic gate
// --------------------------------------------------

bool calculateGate(GateType gate, bool A, bool B)
{
    switch (gate)
    {
        case AND_GATE:
            return A && B;

        case OR_GATE:
            return A || B;

        case XOR_GATE:
            return A ^ B;

        case NAND_GATE:
            return !(A && B);

        case NOR_GATE:
            return !(A || B);

        default:
            return false;
    }
}


// --------------------------------------------------
// Constructor
// --------------------------------------------------

Level2::Level2()
{
    // Inputs
    A = GetRandomValue(0, 1);
    B = GetRandomValue(0, 1);

    // Required output
    requiredOutput = GetRandomValue(0, 1);

    // Puzzle state
    gateSelected = false;
    puzzleSolved = false;

    selectedGate = AND_GATE;

    // Gate buttons
    andButton  = {80, 350, 130, 80};
    orButton   = {220, 350, 130, 80};
    xorButton  = {360, 350, 130, 80};
    nandButton = {500, 350, 130, 80};
    norButton  = {640, 350, 130, 80};
}


// --------------------------------------------------
// Update
// --------------------------------------------------

void Level2::update()
{
    // Don't accept input after puzzle is solved
    if (puzzleSolved)
        return;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();

        // AND
        if (CheckCollisionPointRec(mouse, andButton))
        {
            selectedGate = AND_GATE;
            gateSelected = true;
        }

        // OR
        else if (CheckCollisionPointRec(mouse, orButton))
        {
            selectedGate = OR_GATE;
            gateSelected = true;
        }

        // XOR
        else if (CheckCollisionPointRec(mouse, xorButton))
        {
            selectedGate = XOR_GATE;
            gateSelected = true;
        }

        // NAND
        else if (CheckCollisionPointRec(mouse, nandButton))
        {
            selectedGate = NAND_GATE;
            gateSelected = true;
        }

        // NOR
        else if (CheckCollisionPointRec(mouse, norButton))
        {
            selectedGate = NOR_GATE;
            gateSelected = true;
        }
    }


    // --------------------------------------------------
    // Check selected gate
    // --------------------------------------------------

    if (gateSelected)
    {
        bool output = calculateGate(
            selectedGate,
            A,
            B
        );

        if (output == requiredOutput)
        {
            puzzleSolved = true;
        }
    }
}


// --------------------------------------------------
// Draw
// --------------------------------------------------

void Level2::draw()
{
    ClearBackground((Color){15, 20, 35, 255});


    // --------------------------------------------------
    // Title
    // --------------------------------------------------

    DrawText(
        "LEVEL 2",
        320,
        30,
        40,
        WHITE
    );

    DrawText(
        "SELECT THE CORRECT LOGIC GATE",
        220,
        85,
        22,
        LIGHTGRAY
    );


    // --------------------------------------------------
    // Input / Output section
    // --------------------------------------------------

    DrawText(
        "INPUT A",
        170,
        145,
        20,
        WHITE
    );

    DrawText(
        A ? "1" : "0",
        190,
        175,
        35,
        A ? GREEN : RED
    );


    DrawText(
        "INPUT B",
        600,
        145,
        20,
        WHITE
    );

    DrawText(
        B ? "1" : "0",
        620,
        175,
        35,
        B ? GREEN : RED
    );


    // --------------------------------------------------
    // Required output
    // --------------------------------------------------

    DrawText(
        "REQUIRED OUTPUT",
        330,
        140,
        20,
        WHITE
    );

    DrawText(
        requiredOutput ? "1" : "0",
        390,
        175,
        35,
        requiredOutput ? GREEN : RED
    );


    // --------------------------------------------------
    // Circuit representation
    // --------------------------------------------------

    DrawLineEx(
        {210, 190},
        {330, 190},
        4,
        WHITE
    );

    DrawLineEx(
        {570, 190},
        {470, 190},
        4,
        WHITE
    );


    // --------------------------------------------------
    // Gate selection title
    // --------------------------------------------------

    DrawText(
        "CHOOSE A GATE",
        325,
        300,
        22,
        YELLOW
    );


    // --------------------------------------------------
    // Gate buttons
    // --------------------------------------------------

    DrawRectangleRec(
        andButton,
        selectedGate == AND_GATE ? BLUE : DARKBLUE
    );

    DrawRectangleRec(
        orButton,
        selectedGate == OR_GATE ? BLUE : DARKBLUE
    );

    DrawRectangleRec(
        xorButton,
        selectedGate == XOR_GATE ? BLUE : DARKBLUE
    );

    DrawRectangleRec(
        nandButton,
        selectedGate == NAND_GATE ? BLUE : DARKBLUE
    );

    DrawRectangleRec(
        norButton,
        selectedGate == NOR_GATE ? BLUE : DARKBLUE
    );


    // Gate names
    DrawText("AND", 120, 380, 22, WHITE);
    DrawText("OR", 265, 380, 22, WHITE);
    DrawText("XOR", 400, 380, 22, WHITE);
    DrawText("NAND", 530, 380, 22, WHITE);
    DrawText("NOR", 675, 380, 22, WHITE);


    // --------------------------------------------------
    // Feedback
    // --------------------------------------------------

    if (puzzleSolved)
    {
        DrawText(
            "CORRECT!",
            335,
            260,
            30,
            GREEN
        );
    }
    else if (gateSelected)
    {
        DrawText(
            "WRONG GATE - TRY AGAIN",
            270,
            260,
            25,
            RED
        );
    }
}


// --------------------------------------------------
// Check whether puzzle is solved
// --------------------------------------------------

bool Level2::isSolved() const
{
    return puzzleSolved;
}