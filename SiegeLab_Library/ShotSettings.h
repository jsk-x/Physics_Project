#pragma once
#include <cyclone/cyclone.h>

namespace game {

    enum class ProjectileKind { Standard, Heavy };

    struct ShotSettings {
        cyclone::Vector3 origin{ 0.f, 0.f, 0.f };
        cyclone::Vector3 direction{ 1.f, 0.f, 0.f };
        float speed = 0.f;
        ProjectileKind projectileKind = ProjectileKind::Standard;

        cyclone::Vector3 initialVelocity() { return direction * speed; }
    };

}