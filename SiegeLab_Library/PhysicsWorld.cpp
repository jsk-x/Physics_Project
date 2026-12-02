#include "PhysicsWorld.h"

void PhysicsWorld::registerSphere(game::EntityId id, cyclone::RigidBody& body, cyclone::CollisionSphere& sphere)
{
	reg.push_back(PhysicsRegistration{ id, &body, &sphere });
}

void PhysicsWorld::registerBox(game::EntityId id, cyclone::RigidBody& body, cyclone::CollisionBox& box)
{
	reg.push_back(PhysicsRegistration{ id, &body, &box });
}

void PhysicsWorld::registerPlane(cyclone::CollisionPlane plane)
{
	
}

void PhysicsWorld::unregisterObject(game::EntityId id)
{
	for (auto it = reg.begin(); it != reg.end();)		
		{
			if ((*it).id == id)
				it = reg.erase(it);
			else
				++it;
		};
}

void PhysicsWorld::step(float dt)
{
	for (int i = 0; i < reg.size(); ++i) 
	{
		if (reg[i].m_body->getInverseMass() <= 0)
			continue;

		reg[i].m_body->clearAccumulators();
		reg[i].m_body->calculateDerivedData();
		reg[i].m_body->integrate(dt);
		reg[i].m_collider->calculateInternals();
	}
}

void PhysicsWorld::reset()
{
}