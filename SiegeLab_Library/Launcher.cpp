#include "Launcher.h"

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

    Launcher::Launcher(Vector3 origin)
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

        _yaw = Clamp(_yaw + yawAxis * kYawRate * dt, kYawMin, kYawMax);
        _pitch = Clamp(_pitch + pitchAxis * kPitchRate * dt,
            kPitchMin, kPitchMax);
    }

    void Launcher::updateSpeed(
        const InputController::InputsSnapshot& input,
        float dt)
    {
        using Key = InputController::InputKey;

        const float speedAxis =
            axis(input, Key::kSpeedUp, Key::kSpeedDown);

        _speed = Clamp(_speed + speedAxis * kSpeedRate * dt,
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
        const Matrix rotation = MatrixMultiply(
            MatrixRotateZ(_pitch * DEG2RAD),
            MatrixRotateY(_yaw * DEG2RAD));

        const Vector3 direction = Vector3Normalize(
            Vector3Transform(Vector3{ 1.f, 0.f, 0.f }, rotation));

        return ShotSettings{ origin_, direction, _speed, _kind };
    }
}