#pragma once
#include <optional>
#include "InputController.h"
#include "ShotSettings.h"

namespace game {

    class Launcher {
    public:
        static constexpr float kYawMin = -30.f, kYawMax = 30.f;
        static constexpr float kPitchMin = 5.f, kPitchMax = 55.f;
        static constexpr float kSpeedMin = 8.f, kSpeedMax = 22.f;

        explicit Launcher(cyclone::Vector3 origin);

        std::optional<ShotSettings> aim(
            const InputController::InputsSnapshot& input,
            float dt);
        ShotSettings shotSettings() const;

    private:
        cyclone::Vector3 origin_;
        void updateAngles(
            const InputController::InputsSnapshot& input,
            float dt);
        void updateSpeed(
            const InputController::InputsSnapshot& input,
            float dt);
        void updateKind(const InputController::InputsSnapshot& input);

        Vector3 origin_;
        float _yaw = 0.f;
        float _pitch = kPitchMin;
        float _speed = kSpeedMin;
        LauncherInput launch;
        Projectile* _proj;
        ProjectileKind _kind = ProjectileKind::Standard;
    };
}