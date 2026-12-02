#pragma once

#include "GameEntity.h"

#include <cyclone/collide_fine.h>

class Block : public GameEntity
{
public:
    void registerPhysics(cyclone::World& world) override;
    void draw() override = 0;

    void configurePhysics() override = 0;

    cyclone::RigidBody& getBody()
    {
        return m_body;
    }

    cyclone::CollisionBox& getBox()
    {
        return m_box;
    }

protected:
    cyclone::CollisionBox m_box;
};