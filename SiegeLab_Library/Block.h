#pragma once

#include "GameEntity.h"
#include "raylib.h"
#include <cyclone/collide_fine.h>

class Block : public GameEntity
{
public:
    void registerPhysics(PhysicsWorld& world) override;
    void draw() const override;
    void configurePhysics() override = 0;
    void unregisterColliders() override;

    cyclone::RigidBody& getBody() { return m_body; }
    cyclone::CollisionBox& getBox() { return m_box; }
    const cyclone::RigidBody& getBody() const { return m_body; }
    const cyclone::CollisionBox& getBox() const { return m_box; }

protected:
    Block() = default;
    Block(Color fill, Color wire);

    void setupBox(const cyclone::Vector3& halfSize,
        cyclone::real mass,
        const cyclone::Vector3& position);

    cyclone::CollisionBox m_box;

private:
    void setupMass(cyclone::real mass);
    void setupMotion(const cyclone::Vector3& position);

    Color m_fill = GRAY;
    Color m_wire = DARKGRAY;
};