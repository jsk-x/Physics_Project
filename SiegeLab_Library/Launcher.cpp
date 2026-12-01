#include "Launcher.h"
#include <algorithm>
#include <cyclone/core.h>

namespace game {

    namespace {
        constexpr float kYawRate = 30.f;
        constexpr float kPitchRate = 30.f;
        constexpr float kSpeedRate = 6.f;
    }

    Launcher::Launcher(cyclone::Vector3 origin)
        : origin_(origin)
    {
    }

    void Launcher::aim(InputController::InputsSnapshot& input, float dt)
    {
        if (input.keys[0])
            launch.yaw = std::clamp(launch.yaw + kYawRate * dt, kYawMin, kYawMax);
        if (input.keys[1])
            launch.yaw = std::clamp(launch.yaw - kYawRate * dt, kYawMin, kYawMax);
        if(input.keys[2]) launch.pitch = std::clamp(launch.pitch - kPitchRate * dt, kPitchMin, kPitchMax);
        if (input.keys[3]) launch.pitch = std::clamp(launch.pitch + kPitchRate * dt, kPitchMin, kPitchMax);
        _speed = std::clamp(_speed + 1 * kSpeedRate * dt, kSpeedMin, kSpeedMax);

        if (input.keys[6]) _kind = ProjectileKind::Standard;
        if (input.keys[7]) _kind = ProjectileKind::Heavy;

        if (input.keys[9]) _proj->fire(shotSettings());
    }

    ShotSettings Launcher::shotSettings() const
    {
        float alpha = _pitch * DEG2RAD;
        float beta = _yaw * DEG2RAD;

        cyclone::Vector3 direction;

        direction.x = cos(alpha) * sin(beta);
        direction.y = sin(alpha);
        direction.z = cos(alpha) * cos(beta);


        return ShotSettings{ origin_, direction, _speed, _kind };
    }
}