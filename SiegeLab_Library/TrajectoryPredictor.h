#pragma once
#include <vector>
#include "ShotSettings.h"
#include "ObstacleSnapshot.h"

namespace game {

    class TrajectoryPredictor {
    public:
        static constexpr float kStep = 1.f / 60.f;
        static constexpr int kMaxSteps = 600;

        std::vector<cyclone::Vector3> predictUntilFirstContact(
            ShotSettings& settings,
            const std::vector<ObstacleSnapshot>& obstacles,
            int maxSteps = kMaxSteps) const;
    };

}