#pragma once
#include "GameEntity.h"
#include <cyclone\collide_fine.h>
#include <cyclone\contacts.h>

class Block : public GameEntity
{
public:
	void registerPhysics(cyclone::World world) override;
	void draw() override;

protected:

	cyclone::CollisionBox m_box;
};