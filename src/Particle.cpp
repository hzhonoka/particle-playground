#include "Particle.h"

#include <cassert>
#include <cmath>
#include <stdexcept>

Particle::Particle(std::uint64_t id, Color color, float mass, float radius, Vector2 position,
                   Vector2 velocity)
    : id_(id), color_(color), mass_(mass), radius_(radius), position_(position), velocity_(velocity)
{
    if (!std::isfinite(mass) || mass <= 0.0f)
    {
        throw std::invalid_argument("Particle mass must be > 0.0");
    }
    if (!std::isfinite(radius) || radius <= 0.0f)
    {
        throw std::invalid_argument("Particle radius must be > 0.0");
    }
}

void Particle::update(float dt) noexcept { position_ = position_ + velocity_ * dt; }

void Particle::accelerate(Vector2 acceleration, float dt) noexcept
{
    velocity_ = velocity_ + acceleration * dt;
}

void Particle::bounce(const Rectangle& bounds, float restitution) noexcept
{
    const float minX = bounds.x + radius_;
    const float maxX = bounds.x + bounds.width - radius_;
    const float minY = bounds.y + radius_;
    const float maxY = bounds.y + bounds.height - radius_;
    constexpr float kRestSpeed = 30.0f;  // 低于这个速度就当作静止

    if (position_.x < minX)
    {
        position_.x = minX;
        velocity_.x = (std::abs(velocity_.x) < kRestSpeed) ? 0.0f : -velocity_.x * restitution;
    }
    if (position_.x > maxX)
    {
        position_.x = maxX;
        velocity_.x = (std::abs(velocity_.x) < kRestSpeed) ? 0.0f : -velocity_.x * restitution;
    }
    if (position_.y < minY)
    {
        position_.y = minY;
        velocity_.y = (std::abs(velocity_.y) < kRestSpeed) ? 0.0f : -velocity_.y * restitution;
    }
    if (position_.y > maxY)
    {
        position_.y = maxY;
        velocity_.y = (std::abs(velocity_.y) < kRestSpeed) ? 0.0f : -velocity_.y * restitution;
        velocity_.x *= 0.95f;  // 地面摩擦
    }
}

void Particle::resolveCollision(Particle& other, float restitution) noexcept
{
    Vector2 delta = other.position_ - position_;
    float distSq = Vector2DotProduct(delta, delta);
    float minDist = radius_ + other.radius_;
    if (distSq >= minDist * minDist) return;

    float dist = std::sqrt(distSq);
    if (dist < 1e-6f) return;

    Vector2 normal = delta / dist;

    const float invMass1 = 1.0f / mass_;
    const float invMass2 = 1.0f / other.mass_;
    const float invSum = invMass1 + invMass2;

    // 位置修正：允许一点点重叠，而且每帧只推 20%
    constexpr float kSlop = 0.5f;
    constexpr float kPercent = 0.2f;

    float overlap = minDist - dist;
    float correction = std::max(overlap - kSlop, 0.0f) * kPercent;

    position_ -= normal * (correction * (invMass1 / invSum));
    other.position_ += normal * (correction * (invMass2 / invSum));

    // 速度响应
    Vector2 relVelocity = velocity_ - other.velocity_;
    float vn = Vector2DotProduct(relVelocity, normal);
    if (vn <= 15.0f) return;

    float j = -(1.0f + restitution) * vn / invSum;
    velocity_ += normal * (j * invMass1);
    other.velocity_ -= normal * (j * invMass2);
}