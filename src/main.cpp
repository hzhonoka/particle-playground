#include "Particle.h"
#include <raylib.h>
#include <algorithm>
#include <iterator>
#include <vector>
#include <random>

constexpr int kParticleCount = 100;
constexpr int kScreenWidth  = 1280;
constexpr int kScreenHeight = 720;
constexpr float kGravity     = 800.0f;
constexpr float kRestitution = 0.8f;
const Rectangle bounds{0.0f, 0.0f, kScreenWidth, kScreenHeight};

int main()
{
    InitWindow(kScreenWidth,kScreenHeight,"Particle Playground");
    SetTargetFPS(60);

    std::vector<Particle> particles;
    particles.reserve(kParticleCount);
    
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_real_distribution<float> posX(0.0f, kScreenWidth);
    std::uniform_real_distribution<float> posY(0.0f, kScreenHeight);
    std::uniform_real_distribution<float> mass(1.0f, 20.0f);
    std::uniform_real_distribution<float> radius(3.0f, 8.0f);
    std::uniform_real_distribution<float> velocityX(-200.0f, 200.0f);
    std::uniform_real_distribution<float> velocityY(-200.0f, 200.0f);
    
    
    const Color palette[] = { SKYBLUE, ORANGE, LIME, PINK, VIOLET, GOLD };
    std::uniform_int_distribution<int> colorPick(0, std::size(palette) - 1);

    for (int i = 0; i < kParticleCount; ++i)
    {
         Particle p(i, palette[colorPick(gen)],mass(gen), radius(gen),
             Vector2{posX(gen), posY(gen)},Vector2{velocityX(gen), velocityY(gen)});
        particles.push_back(p);
    }

    while(!WindowShouldClose())
    {
        const float dt = std::min(GetFrameTime(), 1.0f / 30.0f);
        for(auto& p : particles)
        {
            p.accelerate({0.0f, kGravity}, dt);
            p.update(dt);
            p.bounce(bounds, kRestitution);
        }

        BeginDrawing();
        ClearBackground(DARKGRAY);

        for(const auto& p : particles)
        {
            DrawCircleV(p.position(), p.radius(), p.color());

        }
        EndDrawing();
    }

    CloseWindow();

    return 0;
}