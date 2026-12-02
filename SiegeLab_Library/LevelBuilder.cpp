#include "LevelBuilder.h"

void LevelBuilder::buildPillarCube()
{
    m_pillar.configurePhysics();
    m_cube.configurePhysics();
}

void LevelBuilder::draw()
{
    m_pillar.draw();
    m_cube.draw();
}

std::vector<game::ObstacleSnapshot> LevelBuilder::getObstacleSnapshots()
{
    std::vector<game::ObstacleSnapshot> obstacles;

    // Sol
    game::ObstacleSnapshot ground;
    ground.isGround = true;
    ground.position = Vector3{ 0.0f, 0.0f, 0.0f };

    obstacles.push_back(ground);

    // Pilier
    game::ObstacleSnapshot pillar;

    cyclone::Vector3 pillarPosition = m_pillar.getBody().getPosition();

    pillar.position = Vector3{
        static_cast<float>(pillarPosition.x),
        static_cast<float>(pillarPosition.y),
        static_cast<float>(pillarPosition.z)
    };

    pillar.halfSize = Vector3{
        static_cast<float> (m_pillar.getBox().halfSize.x),
        static_cast<float> (m_pillar.getBox().halfSize.y),
        static_cast<float> (m_pillar.getBox().halfSize.z)
    };

    obstacles.push_back(pillar);

    // Cube
    game::ObstacleSnapshot cube;

    cyclone::Vector3 cubePosition = m_cube.getBody().getPosition();

    cube.position = Vector3{
        static_cast<float>(cubePosition.x),
        static_cast<float>(cubePosition.y),
        static_cast<float>(cubePosition.z)
    };

    cube.halfSize = Vector3{
        static_cast<float> (m_cube.getBox().halfSize.x),
        static_cast<float> (m_cube.getBox().halfSize.y),
        static_cast<float> (m_cube.getBox().halfSize.z)
    };

    obstacles.push_back(cube);

    return obstacles;
}