#include "HeavyProjectile.h"
#include "ProjectileProfile.h"

HeavyProjectile::HeavyProjectile()
{
	color = BLACK;
}

void HeavyProjectile::configurePhysics()
{
	const game::ProjectileProfile profile =
		game::profileFor(game::ProjectileKind::Heavy);

	m_body.setMass(profile.mass);
	m_body.setDamping(game::kLinearDamping, game::kAngularDamping);
	m_body.setAcceleration(0, -game::kGravity, 0);
	m_sphere.radius = profile.radius;
}

void HeavyProjectile::unregisterColliders()
{
	Projectile::unregisterColliders();
}
