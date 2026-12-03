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

void ResolveCollisions(std::vector<Particle>& particles, float restitution)
{
    for (std::size_t i = 0; i < particles.size(); ++i)
    {
        for (std::size_t j = i + 1; j < particles.size(); ++j)
        {
            particles[i].resolveCollision(particles[j], restitution);
        }
    }
}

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
    std::uniform_real_distribution<float> radius(3.0f, 20.0f);
    std::uniform_real_distribution<float> velocityX(-200.0f, 200.0f);
    std::uniform_real_distribution<float> velocityY(-200.0f, 200.0f);
    
    
    const Color palette[] = { SKYBLUE, ORANGE, LIME, PINK, VIOLET, GOLD };
    std::uniform_int_distribution<int> colorPick(0, std::size(palette) - 1);

    for (int i = 0; i < kParticleCount; ++i)
    {
        particles.emplace_back(
    i,
    palette[colorPick(gen)],
    mass(gen),
    radius(gen),
    Vector2{posX(gen), posY(gen)},
    Vector2{velocityX(gen), velocityY(gen)}
        );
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
        ResolveCollisions(particles, kRestitution);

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