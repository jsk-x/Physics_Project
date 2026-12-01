#pragma once
#include <cyclone/world.h>
#include "PhysicsWorld.h"

class GameEntity {
public:
    virtual ~GameEntity() = default;

    virtual void draw() = 0;

    virtual void registerPhysics(PhysicsWorld& world) = 0;

    virtual void configurePhysics() = 0;

    virtual void unregisterColliders() = 0;

    void setEntityID(game::EntityId id) { m_id = id; }

protected:

    cyclone::RigidBody m_body;
    game::EntityId m_id;
};
