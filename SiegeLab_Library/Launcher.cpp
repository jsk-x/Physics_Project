
#include "Launcher.h"

namespace game {

    namespace {
        constexpr float kYawRate = 30.f;
        constexpr float kPitchRate = 30.f;
        constexpr float kSpeedRate = 6.f;

        bool isDown(const InputController::InputsSnapshot& input,
            InputController::InputKey key)
        {
            return input.keys[static_cast<unsigned>(key)];
        }
    }

    Launcher::Launcher(Vector3 origin)
        : origin_(origin)
    {
    }

    std::optional<ShotSettings> Launcher::aim(
        InputController::InputsSnapshot& input,
        float dt)
    {
        using Key = InputController::InputKey;

        if (isDown(input, Key::kRight))
            _yaw = Clamp(_yaw - kYawRate * dt, kYawMin, kYawMax);

        if (isDown(input, Key::kLeft))
            _yaw = Clamp(_yaw + kYawRate * dt, kYawMin, kYawMax);

        if (isDown(input, Key::kUp))
            _pitch = Clamp(_pitch + kPitchRate * dt, kPitchMin, kPitchMax);

        if (isDown(input, Key::kDown))
            _pitch = Clamp(_pitch - kPitchRate * dt, kPitchMin, kPitchMax);

        if (isDown(input, Key::kSpeedUp))
            _speed = Clamp(_speed + kSpeedRate * dt, kSpeedMin, kSpeedMax);

        if (isDown(input, Key::kSpeedDown))
            _speed = Clamp(_speed - kSpeedRate * dt, kSpeedMin, kSpeedMax);

        if (isDown(input, Key::kSelectStandard))
            _kind = ProjectileKind::Standard;

        if (isDown(input, Key::kSelectHeavy))
            _kind = ProjectileKind::Heavy;

        const bool spaceDown = isDown(input, Key::kSpace);

        if (spaceDown && !_spaceWasDown)
        {
            _spaceWasDown = true;
            return shotSettings();
        }

        _spaceWasDown = spaceDown;

        return std::nullopt;
    }

    ShotSettings Launcher::shotSettings() const
    {
        const Matrix rotation = MatrixMultiply(
            MatrixRotateZ(-_pitch * DEG2RAD),
            MatrixRotateY(-_yaw * DEG2RAD));

        const Vector3 direction = Vector3Normalize(
            Vector3Transform(Vector3{ 1.f, 0.f, 0.f }, rotation));

        return ShotSettings{ origin_, direction, _speed, _kind };
    }
}
