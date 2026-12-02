#include "Projectile.h"
#include "raylib.h"

Projectile::Projectile()
{
	m_sphere.body = &m_body;

	m_sphere.radius = 0.5;
}

void Projectile::fire(game::ShotSettings settings)
{
	
}

void Projectile::draw()
{
	cyclone::Vector3 cyclonePosition = m_body.getPosition();
	Vector3 position(cyclonePosition.x,cyclonePosition.y,cyclonePosition.z);

	DrawSphere(position, m_sphere.radius, RED);
}

void Projectile::registerPhysics(PhysicsWorld& world)
{
	world.registerSphere(m_id, m_body, m_sphere);
}
