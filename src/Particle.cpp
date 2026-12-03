#include "Particle.h"
#include <stdexcept>

Particle::Particle(uint64_t id,Color color,float mass,float radius,Vector2 position,Vector2 velocity):
id_(id),color_(color),mass_(mass),radius_(radius),position_(position),velocity_(velocity)
{
    if(mass <= 0.0f)
    {
        throw std::invalid_argument("Particle mass must be > 0.0");
    }
    if(radius <= 0.0f)
    {
        throw std::invalid_argument("Particle radius must be > 0.0");
    }
}

void Particle::update(float dt) noexcept
{
    position_ = Vector2Add(position_, velocity_*dt);
}
