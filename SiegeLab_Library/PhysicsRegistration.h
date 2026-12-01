#pragma once

#include <cyclone/collide_fine.h>
#include <cyclone/world.h>
#include "ObjPool.h"

enum class ShapeKind {Sphere, Box};

struct PhysicsRegistration
{

	game::EntityId id;
	cyclone::RigidBody* m_body;
	cyclone::CollisionPrimitive* m_collider;
	ShapeKind kind;

};