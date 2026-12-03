#pragma once
#include <cyclone/world.h>
#include "PhysicsWorld.h"

class GameEntity {
public:
    virtual ~GameEntity() = default;

    virtual void draw() const = 0;

    virtual void configurePhysics() {}

    virtual void registerPhysics(PhysicsWorld& world) = 0;

    void setPosition(const cyclone::Vector3& position) { m_body.setPosition(position); }
    void getPosition(const cyclone::Vector3& position) { m_body.getPosition(); }

    void setDamping(const cyclone::real linearDamping, const cyclone::real angularDamping) { m_body.setDamping(linearDamping, angularDamping); }

    void setLinearDamping(const cyclone::real linearDamping) { m_body.setLinearDamping(linearDamping); }
    void getLinearDamping(const cyclone::real linearDamping) { m_body.getLinearDamping(); }
    void setAngularDamping(const cyclone::real angularDamping) { m_body.setAngularDamping(angularDamping); }
    void getAngularDamping(const cyclone::real angularDamping) { m_body.getAngularDamping(); }

    void setMass(const cyclone::real& mass) { m_body.setMass(mass); }
    void getMass(const cyclone::real& mass) { m_body.getMass(); }

    void setAcceleration(const cyclone::Vector3& acceleration) { m_body.setAcceleration(acceleration); }
    void getAcceleration(const cyclone::Vector3& acceleration) { m_body.getAcceleration(); }

    virtual void configurePhysics() = 0;

    virtual void unregisterColliders() = 0;

    void setEntityID(game::EntityId id) { m_id = id; }

protected:

    cyclone::RigidBody m_body;
    game::EntityId m_id;
};
