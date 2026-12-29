#pragma once

#include <raylib.h>


class MenuScreen
{
public:
    MenuScreen();

    void update();
    void draw();

private:
    
    float pulsePosition = 0.0f;
    float glowTimer = 0.0f;

    
    static const int MAX_PARTICLES = 250;

    struct Particle
    {
        Vector2 position;
        float speed;
        float radius;
        float timer;
    };

    Particle particles[MAX_PARTICLES];

    // Private helper functions
    void updateParticles();
    void drawParticles();

    void drawCircuit();
    void drawTitle();
};