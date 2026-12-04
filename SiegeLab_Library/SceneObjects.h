#pragma once
#include <concepts>
#include <type_traits>
#include <vector>
#include "ObjPool.h"
#include "GameEntity.h"
#include "ObstacleSnapshot.h"

namespace game {

    template <typename T>
    concept ConcreteGameEntity =
        std::derived_from<T, GameEntity> && !std::is_abstract_v<T>;

    class SceneObjects {
    public:
        SceneObjects();
        ~SceneObjects();

        SceneObjects(const SceneObjects&) = delete;
        SceneObjects& operator=(const SceneObjects&) = delete;

        template <typename T>
            requires ConcreteGameEntity<T>
        EntityId createEntity()
        {
            return m_pool.create<T>();
        }

        GameEntity* get(EntityId id) { return m_pool.get(id); }

        void requestRemove(EntityId id) { m_toRemove.push_back(id); }
        void flushRemovals();

        template <typename F>
        void forEach(F&& func) { m_pool.forEach(func); }

        std::vector<ObstacleSnapshot> readSnapshots() const
        {
            return m_obstacles;
        }

    private:
        static constexpr int kMaxEntities = 32;

        ObjectPool<GameEntity, kMaxEntities> m_pool;
        std::vector<EntityId> m_toRemove;
        std::vector<ObstacleSnapshot> m_obstacles;
    };

}