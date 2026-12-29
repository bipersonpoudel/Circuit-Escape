#include "Game.h"
#include "level2.h"
#include <cmath>
Game::Game() : player(1, 1)
{
    
    playerTexture = LoadTexture("player.png");
    doorTexture   = LoadTexture("door.png");
    keyTexture    = LoadTexture("key.png");
    currentState = STATE_MENU;
    startButton =
    {
        {330,410,200,60},
        "Start Game",
        DARKBLUE,
        BLUE,
        false
    };
    nextLevelButton =
    {
        {300,350,200,60},
        "Next Level",
        DARKBLUE,
        BLUE,
        false
    };
    nextLevel2Button =
{
    {300,350,200,60},
    "Next Level",
    DARKBLUE,
    BLUE,
    false
};
for (int i = 0; i < MAX_PARTICLES; i++)
    {
        particles[i].position = {
            (float)GetRandomValue(0, 800),
            (float)GetRandomValue(0, 800)
        };

        particles[i].speed =
            GetRandomValue(10, 30) / 4.0f ;

        particles[i].radius =
            GetRandomValue(1, 3);
        particles[i].timer = GetRandomValue(0,100)/10.0f;
    }

}
Game::~Game()
{
    UnloadTexture(playerTexture);
    UnloadTexture(doorTexture);
    UnloadTexture(keyTexture);
}
void Game::update()
{
    switch(currentState)
    {
        case STATE_MENU:
            updateMenu();
            break;

        case STATE_LOADING:
            updateLoading();
            break;

        case STATE_GAME:
            updateGame();
            break;

        case STATE_LEVEL1_CLEARED:
            // drawLevel3Cleared();
            break;
        

        case STATE_LEVEL2:
        level2.update();

        if(level2.isSolved())
        {
            

            currentState = STATE_LEVEL2_CLEARED;
        }
        break;

        case STATE_LEVEL3:

            level3.update();

            if(level3.isSolved())
            {
                currentState = STATE_LEVEL3_CLEARED;
            }

            break;

        

        case STATE_LEVEL2_CLEARED:
            updateLevel2Cleared();
            break;

        case STATE_LEVEL3_CLEARED:
            updateLevel3Cleared();
            break;

        case STATE_PAUSE:
            updatePause();
            break;
    }
}

void Game::updateMenu()
{
    menuScreen.update();
    Vector2 mouse = GetMousePosition();

    startButton.isHovered =
        CheckCollisionPointRec(mouse, startButton.bounds);

    if(startButton.isHovered &&
       IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        loadingFrames = 0;
        currentState = STATE_LOADING;
        startButton.buttonGlow += 4.0f * GetFrameTime();

    if (startButton.buttonGlow > 1.0f)
        startButton.buttonGlow = 1.0f;
    }
    else
    {
        startButton.buttonGlow -= 4.0f * GetFrameTime();

        if (startButton.buttonGlow < 0.0f)
            startButton.buttonGlow = 0.0f;
    }
}



void Game::updateLoading()
{
    loadingFrames++;

    if(loadingFrames >= 120)     
    {
        currentState = STATE_LEVEL3;
    }
}

void Game::updateGame()
{
    if(puzzle.isActive())
    {
        puzzle.update();

        if(puzzle.isSolved())
        {
            map.spawnKey();

            map.clearTile(player.getRow(), player.getColumn());
            puzzle.deactivate();
        }

        return;
    }

    moveTimer += GetFrameTime();

if(moveTimer >= moveDelay)
{
    int r = player.getRow();
    int c = player.getColumn();

    if(IsKeyDown(KEY_UP) && !map.isWall(r-1,c))
    {
        player.moveUp();
        moveTimer = 0;
    }
    else if(IsKeyDown(KEY_DOWN) && !map.isWall(r+1,c))
    {
        player.moveDown();
        moveTimer = 0;
    }
    else if(IsKeyDown(KEY_LEFT) && !map.isWall(r,c-1))
    {
        player.moveLeft();
        moveTimer = 0;
    }
    else if(IsKeyDown(KEY_RIGHT) && !map.isWall(r,c+1))
    {
        player.moveRight();
        moveTimer = 0;
    }
}
    if(map.getTile(player.getRow(),player.getColumn())=='T')
        puzzle.activate();

    if(player.getRow()==map.getKeyRow() &&
       player.getColumn()==map.getKeyCol())
    {
        player.pickKey();
    }

    if(player.getRow()==map.getDoorRow() &&
    player.getColumn()==map.getDoorCol() &&
    player.getKeystatus())
    {
        doorOpen = true;

    
        currentState = STATE_LEVEL1_CLEARED;
    }

    if(IsKeyPressed(KEY_K))
    {
        currentState = STATE_PAUSE;
    }
}

void Game::updateLevel1Cleared()
{
    Vector2 mouse = GetMousePosition();

    nextLevelButton.isHovered =
        CheckCollisionPointRec(
            mouse,
            nextLevelButton.bounds
        );

    if(nextLevelButton.isHovered &&
       IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        currentState = STATE_LEVEL2;
    }
}

void Game::updatePause()
{
    if(IsKeyPressed(KEY_K))
    {
        currentState = STATE_GAME;
    }
}
void Game::draw()
{
    BeginDrawing();

    switch(currentState)
    {
        case STATE_MENU:
            drawMenu();
            break;

        case STATE_LOADING:
            drawLoading();
            break;

        case STATE_GAME:
            drawGame();
            break;

        case STATE_LEVEL1_CLEARED:
            drawLevel1Cleared();
            break;

        case STATE_LEVEL2:
            level2.draw();
            break;

        case STATE_LEVEL2_CLEARED:
            drawLevel2Cleared();
            break;
        case STATE_LEVEL3:
            level3.draw();
            break;

        case STATE_LEVEL3_CLEARED:
            drawLevel3Cleared();
            break;

            

        case STATE_PAUSE:
            drawPause();
            break;
    }

    EndDrawing();
}
void Game::drawLevel2Cleared()
{
    ClearBackground(BLACK);

    DrawText(
        "LEVEL 2 CLEARED",
        210,
        150,
        40,
        WHITE
    );
    for (int i = 0; i < 250; i++)
    {
    float alpha =
        (sinf(particles[i].timer * 2.0f) + 1.0f) / 2.0f;
        DrawCircle(
            particles[i].position.x,
            particles[i].position.y,
            particles[i].radius,
            Fade(SKYBLUE, alpha)
        );

        
    }
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        particles[i].position.y -=
            particles[i].speed * GetFrameTime();

        if (particles[i].position.y < 0)
        {
            particles[i].position.y = 800;
        }
        particles[i].timer +=GetFrameTime();
    }

    DrawRectangleRec(
        nextLevel2Button.bounds,
        nextLevel2Button.isHovered
            ? nextLevel2Button.hoverColor
            : nextLevel2Button.normalColor
    );

    DrawText(
        nextLevel2Button.text,
        350,
        370,
        22,
        WHITE
    );
}

void Game::drawMenu()
{
    ClearBackground((Color){10,15,30,255});
    menuScreen.draw();

    Rectangle glowBounds = {
    startButton.bounds.x - 8,
    startButton.bounds.y - 8,
    startButton.bounds.width + 16,
    startButton.bounds.height + 16
};

DrawRectangleRounded(
    glowBounds,
    0.2f,
    10,
    Fade(BLUE, 0.15f * 1)
);
    DrawRectangleRec(
        startButton.bounds,
        // buttonColor);
        startButton.isHovered ?
        startButton.hoverColor :
        startButton.normalColor);

    DrawText(
        startButton.text,
        365,
        430,
        22,
        WHITE);
}

void Game::drawLoading()
{
    ClearBackground(BLACK);

    DrawText("Loading...",300,250,35,WHITE);

    DrawRectangle(200,350,400,25,DARKGRAY);

    DrawRectangle(
        200,
        350,
        loadingFrames * 400 / 120,
        25,
        GREEN);
}

void Game::drawGame()
{
    if(puzzle.isActive())
    {
        puzzle.draw();
        return;
    }

    

    ClearBackground(RED);

    map.draw(player.getKeystatus());

    Rectangle playerSrc =
    {
        0,
        0,
        (float)playerTexture.width,
        (float)playerTexture.height
    };
    

    Rectangle playerDest =
    {
        (float)(player.getColumn()*TILE_SIZE),
        (float)(player.getRow()*TILE_SIZE),
        (float)TILE_SIZE,
        (float)TILE_SIZE
    };
    DrawTexturePro(
        playerTexture,
        playerSrc,
        playerDest,
        {0,0},
        0,
        WHITE);
         Rectangle doorSrc =
    {
        0,
        0,
        (float)doorTexture.width,
        (float)doorTexture.height
    };
    Rectangle doorDest =
    {
        (float)(map.getDoorCol() * TILE_SIZE),
        (float)(map.getDoorRow() * TILE_SIZE),
        (float)TILE_SIZE,
        (float)TILE_SIZE
    };
    if (!doorOpen)
    {
        DrawTexturePro(
        doorTexture,
        doorSrc,
        doorDest,
        {0, 0},
        0.0f,
        WHITE
    );

    }
        

    if (!player.getKeystatus() &&
        map.getKeyRow() != -1 &&
        map.getKeyCol() != -1)
    {
        Rectangle keySrc =
        {
            0,
            0,
            (float)keyTexture.width,
            (float)keyTexture.height
        };

        Rectangle keyDest =
        {
            (float)(map.getKeyCol() * TILE_SIZE),
            (float)(map.getKeyRow() * TILE_SIZE),
            (float)TILE_SIZE,
            (float)TILE_SIZE
        };

        DrawTexturePro(
            keyTexture,
            keySrc,
            keyDest,
            {0, 0},
            0.0f,
            WHITE
        );
    }

    

    DrawText(
        "Find the key required to open the door",
        150,
        10,
        25,
        WHITE);
    }





void Game::drawPause()
{
    drawGame();

    DrawRectangle(
        0,
        0,
        GetScreenWidth(),
        GetScreenHeight(),
        Fade(BLACK,0.5f));

    DrawText("PAUSED",300,300,40,WHITE);
    DrawText("Press K to Resume",240,360,25,YELLOW);
}

void Game::drawLevel1Cleared()
{
    ClearBackground(BLACK);

    DrawText(
        "LEVEL 3 CLEARED",
        150,
        150,
        40,
        WHITE
    );
    DrawText(
        "CONGRATS ON ESCAPING ",
        100,
        270,
        50,
        WHITE
    );
    DrawText(
        "\n\nTHE CIRCUIT",
        170,
        270,
        50,
        WHITE
    );
    for (int i = 0; i < 250; i++)
    {
    float alpha =
        (sinf(particles[i].timer * 2.0f) + 1.0f) / 2.0f;
        DrawCircle(
            particles[i].position.x,
            particles[i].position.y,
            particles[i].radius,
            Fade(SKYBLUE, alpha)
        );
        
    }
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        particles[i].position.y -=
            particles[i].speed * GetFrameTime();

        if (particles[i].position.y < 0)
        {
            particles[i].position.y = 800;
        }
        particles[i].timer +=GetFrameTime();
    }

    // DrawRectangleRec(
    //     nextLevelButton.bounds,
    //     nextLevelButton.isHovered
    //         ? nextLevelButton.hoverColor
    //         : nextLevelButton.normalColor
    // );

    // DrawText(
    //     nextLevelButton.text,
    //     350,
    //     370,
    //     22,
    //     WHITE
    // );
}
void Game::updateLevel2Cleared()
{
    Vector2 mouse = GetMousePosition();

    nextLevel2Button.isHovered =
        CheckCollisionPointRec(
            mouse,
            nextLevel2Button.bounds
        );

    if(nextLevel2Button.isHovered &&
       IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        currentState = STATE_GAME;
    }
}

void Game::updateLevel3Cleared()
{
    Vector2 mouse = GetMousePosition();

    nextLevelButton.isHovered =
        CheckCollisionPointRec(
            mouse,
            nextLevelButton.bounds
        );

    if(nextLevelButton.isHovered &&
       IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        currentState = STATE_LEVEL2;
    }
}

void Game::drawLevel3Cleared()
{
    ClearBackground(BLACK);

    DrawText(
        "LEVEL 1 CLEARED",
        210,
        150,
        40,
        WHITE
    );

    for (int i = 0; i < 250; i++)
    {
        float alpha =
            (sinf(particles[i].timer * 2.0f) + 1.0f) / 2.0f;

        DrawCircle(
            particles[i].position.x,
            particles[i].position.y,
            particles[i].radius,
            Fade(SKYBLUE, alpha)
        );
    }

    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        particles[i].position.y -=
            particles[i].speed * GetFrameTime();

        if (particles[i].position.y < 0)
        {
            particles[i].position.y = 800;
        }

        particles[i].timer += GetFrameTime();
    }

    DrawRectangleRec(
        nextLevelButton.bounds,
        nextLevelButton.isHovered
            ? nextLevelButton.hoverColor
            : nextLevelButton.normalColor
    );

    DrawText(
        nextLevelButton.text,
        350,
        370,
        22,
        WHITE
    );
}
    // DrawRectangleRec(
    //     nextLevelButton.bounds,
    //     nextLevelButton.isHovered
    //         ? nextLevelButton.hoverColor
    //         : nextLevelButton.normalColor
    // );

    // DrawText(
    //     nextLevelButton.text,
    //     350,
    //     370,
    //     22,
    //     WHITE
    // );
// }


// void Game::drawLevel3Cleared()
// {
//     ClearBackground(BLACK);

//     DrawText(
//         "LEVEL 1 CLEARED",
//         180,
//         150,
//         40,
//         PINK
//     );
//     for (int i = 0; i < 250; i++)
//     {
//     float alpha =
//         (sinf(particles[i].timer * 2.0f) + 1.0f) / 2.0f;
//         DrawCircle(
//             particles[i].position.x,
//             particles[i].position.y,
//             particles[i].radius,
//             Fade(SKYBLUE, alpha)
//         );
        
//     }

//     DrawRectangleRec(
//         nextLevelButton.bounds,
//         nextLevelButton.isHovered
//             ? nextLevelButton.hoverColor
//             : nextLevelButton.normalColor
//     );

//     DrawText(
//         nextLevelButton.text,
//         350,
//         370,
//         22,
//         WHITE
//     );
// }