#include "Particle.h"
#include <stdexcept>
#include <cmath>
#include <cassert>

Particle::Particle(std::uint64_t id,Color color,float mass,float radius,Vector2 position,Vector2 velocity):
id_(id),color_(color),mass_(mass),radius_(radius),position_(position),velocity_(velocity)
{
    if(!std::isfinite(mass) || mass <= 0.0f)
    {
        throw std::invalid_argument("Particle mass must be > 0.0");
    }
    if(!std::isfinite(radius) || radius <= 0.0f)
    {
        throw std::invalid_argument("Particle radius must be > 0.0");
    }
}

void Particle::update(float dt) noexcept
{
    position_ = position_ + velocity_*dt;
}

void Particle::accelerate(Vector2 acceleration,float dt) noexcept
{
    velocity_ = velocity_ + acceleration*dt;
}

void Particle::bounce(const Rectangle& bounds, float restitution) noexcept
{
    const float minX = bounds.x + radius_;
    const float maxX = bounds.x + bounds.width - radius_;
    const float minY = bounds.y + radius_;
    const float maxY = bounds.y + bounds.height - radius_;

    if (position_.x < minX) { position_.x = minX; velocity_.x = -velocity_.x * restitution; }
    if (position_.x > maxX) { position_.x = maxX; velocity_.x = -velocity_.x * restitution; }
    if (position_.y < minY) { position_.y = minY; velocity_.y = -velocity_.y * restitution; }
    if (position_.y > maxY) { position_.y = maxY; velocity_.y = -velocity_.y * restitution; }
}

void Particle::resolveCollision(Particle& other, float restitution) noexcept
{
    Vector2 delta = other.position_ - position_;
    float distSq = Vector2DotProduct(delta,delta);
    float minDist = radius_ + other.radius_;
    if(distSq >= minDist * minDist)
    {
        return;
    }
    float dist = std::sqrt(distSq);

    if (dist < 1e-6f) 
    {
        return;
    }
    Vector2 normal = delta / dist;
    Vector2 relVelocity = velocity_ - other.velocity_;

    float vn = Vector2DotProduct(relVelocity, normal);
    float overlap = minDist - dist;
    position_ -= normal * (overlap * 0.5f);
    other.position_ += normal * (overlap * 0.5f);

    if(vn <= 0.0f)
    {
        return;
    }

    float invMass1 = 1.0f / mass_;
    float invMass2 = 1.0f / other.mass_;
    float j = -(1.0f + restitution) * vn / (invMass1 + invMass2);

    velocity_ += normal * (j * invMass1);
    other.velocity_ -= normal * (j * invMass2);
}