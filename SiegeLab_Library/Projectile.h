#pragma once
#include "GameEntity.h"
#include "ShotSettings.h"
#include <cyclone/collide_fine.h>
#include "raylib.h"

class Projectile : public GameEntity
{
public:
    Projectile();
    void update(float dt);
    void fire(const game::ShotSettings& settings);
    void draw() const override;
    void registerPhysics(cyclone::World& world) override;
    void reset();

    bool isActive() const { return m_lifetime > 0.0f; }

protected:
    cyclone::CollisionSphere m_sphere;
    Color color = RED;

private:
    void launchBody(const game::ShotSettings& settings);

    float m_lifetime = 0.0f;
};