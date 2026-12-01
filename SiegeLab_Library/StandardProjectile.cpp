#include "StandardProjectile.h"

StandardProjectile::StandardProjectile()
{
	//color = RED;
}

void StandardProjectile::configurePhysics()
{
	m_body.setMass(1);
	m_sphere.radius = 0.28;
}

void StandardProjectile::unregisterColliders()
{
}
