#include "Launcher.h"
#include <algorithm>
#include <cyclone/core.h>

namespace game {

    namespace {
        constexpr float kYawRate = 30.f;
        constexpr float kPitchRate = 30.f;
        constexpr float kSpeedRate = 6.f;

        bool isDown(const InputController::InputsSnapshot& input,
            InputController::InputKey key)
        {
            return input.keys[static_cast<int>(key)];
        }

        float axis(const InputController::InputsSnapshot& input,
            InputController::InputKey positive,
            InputController::InputKey negative)
        {
            return static_cast<float>(isDown(input, positive))
                - static_cast<float>(isDown(input, negative));
        }
    }

    Launcher::Launcher(cyclone::Vector3 origin)
        : origin_(origin)
    {
    }

    std::optional<ShotSettings> Launcher::aim(
        const InputController::InputsSnapshot& input,
        float dt)
    {
        updateAngles(input, dt);
        updateSpeed(input, dt);
        updateKind(input);

        const bool spaceDown =
            isDown(input, InputController::InputKey::kSpace);
        const bool justPressed = spaceDown && !_spaceWasDown;
        _spaceWasDown = spaceDown;

        if (justPressed)
            return shotSettings();

        return std::nullopt;
    }

    void Launcher::updateAngles(
        const InputController::InputsSnapshot& input,
        float dt)
    {
        using Key = InputController::InputKey;

        const float yawAxis = axis(input, Key::kLeft, Key::kRight);
        const float pitchAxis = axis(input, Key::kUp, Key::kDown);

        _yaw = std::clamp(_yaw + yawAxis * kYawRate * dt, kYawMin, kYawMax);
        _pitch = std::clamp(_pitch + pitchAxis * kPitchRate * dt,
            kPitchMin, kPitchMax);
    }

    void Launcher::updateSpeed(
        const InputController::InputsSnapshot& input,
        float dt)
    {
        using Key = InputController::InputKey;

        const float speedAxis =
            axis(input, Key::kSpeedUp, Key::kSpeedDown);

        _speed = std::clamp(_speed + speedAxis * kSpeedRate * dt,
            kSpeedMin, kSpeedMax);
    }

    void Launcher::updateKind(
        const InputController::InputsSnapshot& input)
    {
        using Key = InputController::InputKey;

        if (isDown(input, Key::kSelectStandard))
            _kind = ProjectileKind::Standard;

        if (isDown(input, Key::kSelectHeavy))
            _kind = ProjectileKind::Heavy;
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