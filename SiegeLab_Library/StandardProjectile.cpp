#include "StandardProjectile.h"
#include "ProjectileProfile.h"

StandardProjectile::StandardProjectile()
{

}

void StandardProjectile::configurePhysics()
{
	const game::ProjectileProfile profile =
		game::profileFor(game::ProjectileKind::Standard);

	m_body.setMass(profile.mass);
	m_body.setDamping(game::kLinearDamping, game::kAngularDamping);
	m_body.setAcceleration(0, -game::kGravity, 0);
	m_sphere.radius = profile.radius;
}

void StandardProjectile::unregisterColliders()
{
	Projectile::unregisterColliders();
}
