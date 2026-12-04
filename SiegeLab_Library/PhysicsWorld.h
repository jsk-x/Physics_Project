#pragma once

#include "PhysicsRegistration.h"

class PhysicsWorld
{

public:

	void registerSphere(game::EntityId id, cyclone::RigidBody &body, cyclone::CollisionSphere &sphere);
	void registerBox(game::EntityId id, cyclone::RigidBody &body, cyclone::CollisionBox &box);
	void registerPlane(cyclone::CollisionPlane plane);
	void unregisterObject(game::EntityId id);
	void step(float dt);
	void reset();

	int registerSize() { return reg.size(); }

private:

	std::vector<PhysicsRegistration> reg;
	std::array<cyclone::CollisionData, 4> m_collisionData;
};