#pragma once
#include <cyclone/collide_fine.h>

#include "GameEntity.h"
#include "ShotSettings.h"
#include "PhysicsWorld.h"
#include "raylib.h"

namespace game {
	struct Color {

	};
}
class Projectile : public GameEntity
{
public:
    Projectile();
    void update(float dt);
    void fire(game::ShotSettings& settings);
    void draw() const override;
    void reset();

    bool isActive() const { return m_lifetime > 0.0f; }
	void init();
	void registerPhysics(PhysicsWorld& world) override;

    void unregisterColliders() override;

protected:
    cyclone::CollisionSphere m_sphere;
    Color color = RED;

private:
    void launchBody(game::ShotSettings& settings);

    float m_lifetime = 0.0f;
};