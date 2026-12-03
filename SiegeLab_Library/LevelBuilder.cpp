#include "LevelBuilder.h"

namespace {

    Vector3 toRaylib(const cyclone::Vector3& v)
    {
        return Vector3{ static_cast<float>(v.x),
            static_cast<float>(v.y), static_cast<float>(v.z) };
    }

    game::ObstacleSnapshot makeSnapshot(const Block& block)
    {
        game::ObstacleSnapshot snapshot;
        snapshot.position = toRaylib(block.getBody().getPosition());
        snapshot.halfSize = toRaylib(block.getBox().halfSize);
        return snapshot;
    }

}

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

std::vector<game::ObstacleSnapshot>
LevelBuilder::getObstacleSnapshots() const
{
    game::ObstacleSnapshot ground;
    ground.isGround = true;

    return { ground, makeSnapshot(m_pillar), makeSnapshot(m_cube) };
}