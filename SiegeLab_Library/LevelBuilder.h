#pragma once

#include "PillarBlock.h"
#include "CubeBlock.h"
#include "ObstacleSnapshot.h"

#include <vector>

class LevelBuilder
{
public:
    void buildPillarCube();
    void draw();

    std::vector<game::ObstacleSnapshot> getObstacleSnapshots() const;

private:
    PillarBlock m_pillar;
    CubeBlock m_cube;
};