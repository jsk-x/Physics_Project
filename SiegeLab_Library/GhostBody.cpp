#include "GhostBody.h"
#include "ProjectileProfile.h"

namespace game {

    GhostBody::GhostBody(const ShotSettings& shot)
        : m_body(),
        m_sphere()
    {
        const ProjectileProfile profile = profileFor(shot.projectileKind);
        const cyclone::Vector3 v = shot.initialVelocity();

        m_body.setMass(profile.mass);
        m_body.setDamping(kLinearDamping, kAngularDamping);
        m_body.setPosition(shot.origin.x, shot.origin.y, shot.origin.z);
        m_body.setOrientation(1, 0, 0, 0);
        m_body.setVelocity(v.x, v.y, v.z);
        m_body.setAcceleration(0, -kGravity, 0);
        m_body.setAwake(true);
        m_body.calculateDerivedData();

        m_sphere.body = &m_body;
        m_sphere.radius = profile.radius;
        m_sphere.calculateInternals();
    }

    void GhostBody::step(float dt)
    {
        m_body.integrate(dt);
        m_sphere.calculateInternals();
    }

    cyclone::Vector3 GhostBody::position() const
    {
        const cyclone::Vector3 p = m_body.getPosition();
        return cyclone::Vector3{ static_cast<float>(p.x),
                        static_cast<float>(p.y),
                        static_cast<float>(p.z) };
    }

}