#pragma once
#include "raylib.h"

namespace game {

    struct ObstacleSnapshot {
        bool isGround = false;
        Vector3 position{ 0.f, 0.f, 0.f };
        Quaternion orientation{ 0.f, 0.f, 0.f, 1.f };
        Vector3 halfSize{ 1.f, 1.f, 1.f };
    };

}