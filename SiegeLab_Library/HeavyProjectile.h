#pragma once
#include "Projectile.h"

class HeavyProjectile : public Projectile
{
public:

	HeavyProjectile();
	void configurePhysics() override;

	// Hérité via Projectile
	void unregisterColliders() override;
};

