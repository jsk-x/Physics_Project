#pragma once
#include "ShotSettings.h"

namespace game {

    constexpr float kGravity = 9.81f;
    constexpr float kLinearDamping = 0.99f;
    constexpr float kAngularDamping = 0.8f;

    struct ProjectileProfile {
        float mass;
        float radius;
    };

    inline ProjectileProfile profileFor(ProjectileKind kind)
    {
        if (kind == ProjectileKind::Heavy)
            return ProjectileProfile{ 2.f, 0.36f };
        return ProjectileProfile{ 1.f, 0.28f };
    }

}