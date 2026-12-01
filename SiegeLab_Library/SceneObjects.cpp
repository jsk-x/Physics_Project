#include "SceneObjects.h"

namespace game {

    namespace {
        ObstacleSnapshot makeBox(Vector3 position, Vector3 halfSize)
        {
            ObstacleSnapshot o;
            o.position = position;
            o.halfSize = halfSize;
            return o;
        }
    }

    SceneObjects::SceneObjects()
    {
        ObstacleSnapshot ground;
        ground.isGround = true;
        m_obstacles.push_back(ground);

        // Positions provisoires juste pour tester
        m_obstacles.push_back(makeBox({ 10.f, 2.f, 0.f }, { 1.f, 2.f, 1.f })); //pilier

        m_obstacles.push_back(makeBox({ 10.f, 5.f, 0.f }, { 1.f, 1.f, 1.f })); // cube

        m_obstacles.push_back(makeBox({ 20.f, 1.f, 0.f }, { 1.f, 1.f, 1.f })); // cage
    }

    SceneObjects::~SceneObjects()
    {
        m_pool.forEach([](GameEntity* entity)
            {
                entity->unregisterColliders();
                delete entity;
            });
        m_pool.clear();
    }

    void SceneObjects::flushRemovals()
    {
        for (const EntityId& id : m_toRemove)
        {
            GameEntity* entity = m_pool.get(id);
            if (entity == nullptr)
                continue;

            entity->unregisterColliders();
            m_pool.destroy(id);
            delete entity;
        }
        m_toRemove.clear();
    }

}