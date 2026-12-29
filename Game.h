#pragma once
#include <raylib.h>
#include "Player.h"
#include "Map.h"
#include "Puzzle.h"
#include "menuScreen.h"
#include "level2.h"

#include "level3.h"
enum GameState
{
    STATE_MENU,
    STATE_LOADING,
    STATE_GAME,
    STATE_PAUSE,
    STATE_LEVEL1_CLEARED,
    STATE_LEVEL2,
    STATE_LEVEL2_CLEARED,
    STATE_LEVEL3,
    STATE_LEVEL3_CLEARED,

    
    
};
struct Button
{
    Rectangle bounds;
    const char* text;
    Color normalColor;
    Color hoverColor;
    bool isHovered;
    float buttonGlow = 0.0f;
    
};
 
static const int MAX_PARTICLES = 250;
struct Particle
    {
        Vector2 position;
        float speed;
        float radius;
        float timer;
    };
class Game
{
public:
    Game();
    ~Game();
    void update();
    void draw();
private:
    Player player;
    Map map;
    Puzzle puzzle;
    MenuScreen menuScreen;
    Level2 level2;
    Level3 level3;
    Texture2D playerTexture{};
    Texture2D doorTexture{};
    Texture2D keyTexture{};
    bool doorOpen = false;
    


    
    GameState nextClearedState;
    
    GameState currentState = STATE_LEVEL3;
    // GameState nextClearedState;
    Button startButton;
    Button nextLevelButton;
    Button nextLevel2Button;
    int loadingFrames = 0;
    Particle particles[MAX_PARTICLES];
    void updateMenu();
    void updateLoading();
    void updateGame();
    void updateLevel3Cleared();
    void updatePause();
    void drawMenu();
    void drawLoading();
    void drawGame();
    void drawPause();
    void drawLevel1Cleared();
    void updateLevel2Cleared();
    void updateLevel1Cleared();
    
    void drawLevel2Cleared();
    void drawLevel3Cleared();
    void updateLoading1();
    void drawLoading1();
    float moveTimer = 0.0f;
    float moveDelay = 0.15f;
};