#include "Particle.h"
#include <raylib.h>
#include <algorithm>
#include <iterator>
#include <vector>
#include <random>
#include <cstdint>

constexpr int kParticleCount = 100;
constexpr int kScreenWidth  = 1280;
constexpr int kScreenHeight = 720;
constexpr float kGravity     = 800.0f;
constexpr float kRestitution = 0.8f;
const Rectangle bounds{0.0f, 0.0f, kScreenWidth, kScreenHeight};
const Color palette[] = { SKYBLUE, ORANGE, LIME, PINK, VIOLET, GOLD};

void SpawnParticle(std::vector<Particle>& particles,
                   std::mt19937& gen,
                   Vector2 position,
                   std::uint64_t& nextId)
{
    std::uniform_real_distribution<float> mass(1.0f, 20.0f);
    std::uniform_real_distribution<float> radius(3.0f, 20.0f);
    std::uniform_real_distribution<float> velocityX(-200.0f, 200.0f);
    std::uniform_real_distribution<float> velocityY(-200.0f, 200.0f);
    std::uniform_int_distribution<int> colorPick(0, std::size(palette) - 1);

    particles.emplace_back(
    nextId++,
    palette[colorPick(gen)],
    mass(gen),
    radius(gen),
    position,
    Vector2{velocityX(gen), velocityY(gen)}
    );
}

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

    std::random_device rd;
    bool paused = false;
    bool gravityOn = true;
    std::uint64_t nextId = 0;

    std::vector<Particle> particles;
    particles.reserve(kParticleCount);
    
    std::uniform_real_distribution<float> posX(0.0f, kScreenWidth);
    std::uniform_real_distribution<float> posY(0.0f, kScreenHeight);
    std::mt19937 gen(rd());

    for (std::size_t i = 0; i < kParticleCount; i++)
    {
        SpawnParticle(particles, gen, {posX(gen),posY(gen)},nextId);
    }

    while(!WindowShouldClose())
    {
        const float dt = std::min(GetFrameTime(), 1.0f / 30.0f);

        if(IsKeyPressed(KEY_SPACE))
        {
            paused = !paused;
        }
        if (IsKeyPressed(KEY_C))
        {
            particles.clear();
        }
        if (IsKeyPressed(KEY_R))
        {
            particles.clear();
            for (std::size_t i = 0; i < kParticleCount; ++i)
            {
                SpawnParticle(particles, gen, {posX(gen), posY(gen)}, nextId);
            }
        }
        if (IsKeyPressed(KEY_G))
        {
            gravityOn = !gravityOn;
        }

        if(!paused)
        {
            for(auto& p : particles)
            {
                p.accelerate({0.0f, gravityOn ? kGravity : 0.0f}, dt);
                p.update(dt);
                p.bounce(bounds, kRestitution);
            }
            ResolveCollisions(particles, kRestitution);
        }
        

        BeginDrawing();
        ClearBackground(DARKGRAY);

        for(const auto& p : particles)
        {
            DrawCircleV(p.position(), p.radius(), p.color());
        }

        if (paused)
        {
            DrawText("PAUSED", 10, 40, 30, YELLOW);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}