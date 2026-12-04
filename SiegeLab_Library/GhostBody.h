#pragma once
#include "ShotSettings.h"
#include <cyclone/collide_fine.h>

namespace game {

    class GhostBody {
    public:
        explicit GhostBody(const ShotSettings& shot);

        GhostBody(const GhostBody&) = delete;
        GhostBody& operator=(const GhostBody&) = delete;

        void step(float dt);
        cyclone::Vector3 position() const;
        const cyclone::CollisionSphere& collider() const { return m_sphere; }

    private:
        cyclone::RigidBody m_body;
        cyclone::CollisionSphere m_sphere;
    };

}