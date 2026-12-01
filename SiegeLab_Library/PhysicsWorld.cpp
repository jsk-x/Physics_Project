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
	std::remove_if(reg.begin(), reg.end(),
		[&id](PhysicsRegistration& regs)
		{
			if (regs.id == id) return true;
			else return false;
		});
}

void PhysicsWorld::step(float dt)
{
	for (int i = 0; i < reg.size(); ++i) 
	{
		if (reg[i].m_body->getInverseMass() <= 0)
			continue;

		reg[i].m_body->integrate(dt);
	}

}

void PhysicsWorld::reset()
{
}