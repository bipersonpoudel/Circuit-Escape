
#include "MenuScreen.h"
#include <cmath>

MenuScreen::MenuScreen()
{
    pulsePosition = 0.0f;
    glowTimer = 0.0f;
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

void MenuScreen::update()
{
    glowTimer += GetFrameTime();
    pulsePosition += 120.0f* GetFrameTime();;

    if (pulsePosition > 1850)
        pulsePosition = 0;

    

    updateParticles();
}

void MenuScreen::draw()
{
    drawParticles();
    drawCircuit();
    drawTitle();
}

void MenuScreen::updateParticles()
{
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
}

void MenuScreen::drawParticles()
{
    for (int i = 0; i < MAX_PARTICLES; i++)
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
}

void MenuScreen::drawCircuit()
{
    DrawLineEx({0,220}, {100,220}, 4, BLUE); // x
    DrawLineEx({100,220}, {100,370}, 4, BLUE); //y 
    DrawLineEx({100,370}, {200,370}, 4, BLUE); // x
    DrawLineEx({200,370}, {200,220}, 4, BLUE); // y
    DrawLineEx({200,220}, {300,220}, 4, BLUE);
    DrawLineEx({300,220}, {300,370}, 4, BLUE);
    DrawLineEx({300,370}, {400,370}, 4, BLUE);
    DrawLineEx({400,370}, {400,220}, 4, BLUE);
    DrawLineEx({400,220}, {500,220}, 4, BLUE);
    DrawLineEx({500,220}, {500,370}, 4, BLUE);
    DrawLineEx({500,370}, {600,370}, 4, BLUE); 
    DrawLineEx({600,370}, {600,220}, 4, BLUE);
    DrawLineEx({600,220}, {700,220}, 4, BLUE);
    DrawLineEx({700,220}, {700,370}, 4, BLUE);
    DrawLineEx({700,370}, {800,370}, 4, BLUE);
       // x
    // DrawLineEx({300,370}, {400,370}, 4, BLUE);
    // DrawLineEx({200,220}, {300,320}, 4, BLUE);
    // DrawLineEx({300,320}, {220,370}, 4, BLUE);

    // DrawCircle(50,100,6,SKYBLUE);
    // DrawCircle(250,100,6,SKYBLUE);
    // DrawCircle(250,250,6,SKYBLUE);
    float glow = (sinf(glowTimer * 3.0f) + 1.0f) / 2.0f;
    float radius = 6.0f + glow * 5.0f;
    DrawCircle(0, 220, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(100, 220, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(100, 370, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(200, 370, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(200, 220, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(300, 220, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(300, 370, radius + 8, Fade(SKYBLUE, 0.20f));
    

    DrawCircle(400, 370, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(400, 220, radius + 8, Fade(SKYBLUE, 0.20f));


    DrawCircle(500, 370, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(500, 220, radius + 8, Fade(SKYBLUE, 0.20f));

    DrawCircle(600, 220, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(600, 370, radius + 8, Fade(SKYBLUE, 0.20f));

    DrawCircle(700, 220, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(700, 370, radius + 8, Fade(SKYBLUE, 0.20f));

    DrawCircle(800, 220, radius + 8, Fade(SKYBLUE, 0.20f));
    DrawCircle(800, 370, radius + 8, Fade(SKYBLUE, 0.20f));

    // DrawCircle(500, 300, radius + 8, Fade(SKYBLUE, 0.20f));
    // DrawCircle(700, 300, radius + 8, Fade(SKYBLUE, 0.20f));
    // DrawCircle(600, 450, radius + 8, Fade(SKYBLUE, 0.20f));
    
    // DrawCircle(50, 300, radius + 8, Fade(SKYBLUE, 0.20f));
    // DrawCircle(250, 300, radius + 8, Fade(SKYBLUE, 0.20f));
    // DrawCircle(250, 450, radius + 8, Fade(SKYBLUE, 0.20f));






    DrawCircle(0, 220, 6, SKYBLUE);
    DrawCircle(100, 220, 6, SKYBLUE);
    DrawCircle(100, 370, 6, SKYBLUE);
    DrawCircle(200, 370, 6, SKYBLUE);
    DrawCircle(200, 220, 6, SKYBLUE);
    DrawCircle(300, 220, 6, SKYBLUE);
    DrawCircle(300, 370, 6, SKYBLUE);
    

    DrawCircle(400, 370, 6, SKYBLUE);
    DrawCircle(400, 220, 6, SKYBLUE);


    DrawCircle(500, 370, 6, SKYBLUE);
    DrawCircle(500, 220, 6, SKYBLUE);

    DrawCircle(600, 220, 6, SKYBLUE);
    DrawCircle(600, 370, 6, SKYBLUE);

    DrawCircle(700, 220, 6, SKYBLUE);
    DrawCircle(700, 370, 6, SKYBLUE);

    DrawCircle(800, 220, 6, SKYBLUE);
    DrawCircle(800, 370, 6, SKYBLUE);
    float tailLength = 80.0f;
    float tailStart = pulsePosition - tailLength;

    if (tailStart < 0)
        tailStart = 0;


float pulseX;
float pulseY;


if (pulsePosition <= 100)
{
    pulseX = pulsePosition;
    pulseY = 220;

    float tailStart = pulseX - tailLength;

    if (tailStart < 0)
        tailStart = 0;

    DrawLineEx(
        {tailStart, 220},
        {pulseX, 220},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 250)
{
    pulseX = 100;
    pulseY = 220 + (pulsePosition - 100);

    float tailStart = pulseY - tailLength;

    if (tailStart < 220)
        tailStart = 220;

    DrawLineEx(
        {100, tailStart},
        {100, pulseY},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 350)
{
    pulseX = 100 + (pulsePosition - 250);
    pulseY = 370;

    float tailStart = pulseX - tailLength;

    if (tailStart < 100)
        tailStart = 100;

    DrawLineEx(
        {tailStart, 370},
        {pulseX, 370},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 500)
{
    pulseX = 200;
    pulseY = 370 - (pulsePosition - 350);

    float tailStart = pulseY + tailLength;

    if (tailStart > 370)
        tailStart = 370;

    DrawLineEx(
        {200, tailStart},
        {200, pulseY},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 600)
{
    pulseX = 200 + (pulsePosition - 500);
    pulseY = 220;

    float tailStart = pulseX - tailLength;

    if (tailStart < 200)
        tailStart = 200;

    DrawLineEx(
        {tailStart, 220},
        {pulseX, 220},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 750)
{
    pulseX = 300;
    pulseY = 220 + (pulsePosition - 600);

    float tailStart = pulseY - tailLength;

    if (tailStart < 220)
        tailStart = 220;

    DrawLineEx(
        {300, tailStart},
        {300, pulseY},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 850)
{
    pulseX = 300 + (pulsePosition - 750);
    pulseY = 370;

    float tailStart = pulseX - tailLength;

    if (tailStart < 300)
        tailStart = 300;

    DrawLineEx(
        {tailStart, 370},
        {pulseX, 370},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 1000)
{
    pulseX = 400;
    pulseY = 370 - (pulsePosition - 850);

    float tailStart = pulseY + tailLength;

    if (tailStart > 370)
        tailStart = 370;

    DrawLineEx(
        {400, tailStart},
        {400, pulseY},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 1100)
{
    pulseX = 400 + (pulsePosition - 1000);
    pulseY = 220;

    float tailStart = pulseX - tailLength;

    if (tailStart < 400)
        tailStart = 400;

    DrawLineEx(
        {tailStart, 220},
        {pulseX, 220},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 1250)
{
    pulseX = 500;
    pulseY = 220 + (pulsePosition - 1100);

    float tailStart = pulseY - tailLength;

    if (tailStart < 220)
        tailStart = 220;

    DrawLineEx(
        {500, tailStart},
        {500, pulseY},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 1350)
{
    pulseX = 500 + (pulsePosition - 1250);
    pulseY = 370;

    float tailStart = pulseX - tailLength;

    if (tailStart < 500)
        tailStart = 500;

    DrawLineEx(
        {tailStart, 370},
        {pulseX, 370},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 1500)
{
    pulseX = 600;
    pulseY = 370 - (pulsePosition - 1350);

    float tailStart = pulseY + tailLength;

    if (tailStart > 370)
        tailStart = 370;

    DrawLineEx(
        {600, tailStart},
        {600, pulseY},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 1600)
{
    pulseX = 600 + (pulsePosition - 1500);
    pulseY = 220;

    float tailStart = pulseX - tailLength;

    if (tailStart < 600)
        tailStart = 600;

    DrawLineEx(
        {tailStart, 220},
        {pulseX, 220},
        6,
        SKYBLUE
    );
}
else if (pulsePosition <= 1750)
{
    pulseX = 700;
    pulseY = 220 + (pulsePosition - 1600);

    float tailStart = pulseY - tailLength;

    if (tailStart < 220)
        tailStart = 220;

    DrawLineEx(
        {700, tailStart},
        {700, pulseY},
        6,
        SKYBLUE
    );
}
else
{
    pulseX = 700 + (pulsePosition - 1750);
    pulseY = 370;

    float tailStart = pulseX - tailLength;

    if (tailStart < 700)
        tailStart = 700;

    DrawLineEx(
        {tailStart, 370},
        {pulseX, 370},
        6,
        SKYBLUE
    );
}

DrawCircle(
    pulseX,
    pulseY,
    14,
    Fade(SKYBLUE, 0.25f)
);

DrawCircle(
    pulseX,
    pulseY,
    8,
    WHITE
);
// float pulseX;
// float pulseY;
    // if (pulsePosition <= 100)
    // {
    //     // Segment 1: right
    //     pulseX = pulsePosition;
    //     pulseY = 220;
    //     float tailStart = pulseX - 80;

    // if (tailStart < 0)
    //     tailStart = 0;

    // DrawLineEx(
    //     {tailStart, 220},
    //     {pulseX, 220},
    //     6,
    //     SKYBLUE
    // );
    // }
    // else if (pulsePosition <= 250)
    // {
    //     // Segment 2: down
    //     pulseX = 100;
    //     pulseY = 220 + (pulsePosition - 100);
    //      // Previous horizontal section
    // DrawLineEx(
    //     {20, 220},
    //     {100, 220},
    //     6,
    //     SKYBLUE
    // );

    // // Vertical tail/current section
    // float tailStart = pulseY - 80;

    // if (tailStart < 220)
    //     tailStart = 220;

    // DrawLineEx(
    //     {100, tailStart},
    //     {100, pulseY},
    //     6,
    //     SKYBLUE
    // );
    // }
    // else if (pulsePosition <= 350)
    // {
    //     // Segment 3: right
    //     pulseX = 100 + (pulsePosition - 250);
    //     pulseY = 370;
    //     DrawLineEx(
    //     {0, 220},
    //     {100, 220},
    //     6,
    //     SKYBLUE
    // );

    // DrawLineEx(
    //     {100, 220},
    //     {100, 370},
    //     6,
    //     SKYBLUE
    // );

    // // Current segment
    // DrawLineEx(
    //     {100, 370},
    //     {pulseX, 370},
    //     6,
    //     SKYBLUE
    // );
    // }
    // else if (pulsePosition <= 500)
    // {
    //    // Segment 4: up
    //     pulseX = 200;
    //     pulseY = 370 - (pulsePosition - 350);
    // }
    // else if (pulsePosition <= 600)
    // {
    //     // Segment 5: right
    //     pulseX = 200 + (pulsePosition - 500);
    //     pulseY = 220;
    // }
    // else if (pulsePosition <= 750)
    // {
    //     // Segment 6: down
    //     pulseX = 300;
    //     pulseY = 220 + (pulsePosition - 600);
    // }
    // else if (pulsePosition <= 850)
    // {
    //    // Segment 7: right
    //   pulseX = 300 + (pulsePosition - 750);
    //   pulseY = 370;
    // }
    // else if (pulsePosition <= 1000)
    // {
    //     // Segment 8: up
    //    pulseX = 400;
    //    pulseY = 370 - (pulsePosition - 850);
    // }
   
    // else if (pulsePosition <= 1100)
    // {
    //     // Segment 9: right
    //     pulseX = 400 + (pulsePosition - 1000);
    //     pulseY = 220;
    // }
    // else if (pulsePosition <= 1250)
    // {
    //     // Segment 10: down
    //     pulseX = 500;
    //     pulseY = 220 + (pulsePosition - 1100);
    // }
    // else if (pulsePosition <= 1350)
    // {
    //     // Segment 11: right
    //     pulseX = 500 + (pulsePosition - 1250);
    //     pulseY = 370;
    // }
    // else if (pulsePosition <= 1500)
    // {
    //     // Segment 12: up
    //     pulseX = 600;
    //     pulseY = 370 - (pulsePosition - 1350);
    // }
    // else if (pulsePosition <= 1600)
    // {
    //     // Segment 13: right
    //     pulseX = 600 + (pulsePosition - 1500);
    //     pulseY = 220;
    // }
    // else if (pulsePosition <= 1750)
    // {
    //     // Segment 14: down
    //     pulseX = 700;
    //   pulseY = 220 + (pulsePosition - 1600);
    // }
    // else
    // {
    //     // Segment 15: right
    //     pulseX = 700 + (pulsePosition - 1750);
    //     pulseY = 370;
    // }
    // DrawCircle(pulseX, pulseY, 8, WHITE);
    // DrawCircle(
    //     pulseX,
    //     pulseY,
    //     14,
    //     Fade(SKYBLUE, 0.25f)
    // );
}

void MenuScreen::drawTitle()
{
    DrawText(
        "CIRCUIT ESCAPE",
        180,
        120,
        45,
        WHITE
    );
}