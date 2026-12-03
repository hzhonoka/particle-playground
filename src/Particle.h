#pragma once
#include <raylib.h>
#include <cstdint>
#include <raymath.h>

class Particle
{
    private:
        std::uint64_t id_;
        Color color_;
        float mass_;
        float radius_;
        Vector2 position_;
        Vector2 velocity_;

    public:
        Particle(std::uint64_t id,Color color,float mass,float radius,Vector2 position = {},Vector2 velocity = {});

        std::uint64_t id() const noexcept {return id_;}
        float mass() const noexcept {return mass_;}
        float radius() const noexcept {return radius_;}
        Color color() const noexcept {return color_;}

        void update(float dt) noexcept;
        void accelerate(Vector2 a, float dt) noexcept;
        void bounce(const Rectangle& bounds, float restitution) noexcept;
        void resolveCollision(Particle& other, float restitution) noexcept;

        const Vector2& position() const noexcept {return position_;}
        const Vector2& velocity() const noexcept {return velocity_;}

        float speed() const noexcept {return Vector2Length(velocity_);}
};