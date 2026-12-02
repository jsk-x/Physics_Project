#pragma once
#include <cyclone/collide_fine.h>

#include "GameEntity.h"
#include "ShotSettings.h"
#include "PhysicsWorld.h"

namespace game {
	struct Color {

	};
}
class Projectile : public GameEntity
{
public:
	
	Projectile();
	void init();
	void fire(game::ShotSettings settings);
	void draw() override;
	void registerPhysics(PhysicsWorld& world) override;

protected:

	cyclone::CollisionSphere m_sphere;
	game::Color color;
};

