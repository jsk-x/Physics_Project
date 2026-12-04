#pragma once

namespace game
{
    struct EntityId {
        int slot = -1;
        unsigned int generation = 0;

        bool operator == (EntityId id)
        {
            return slot == id.slot && generation == id.generation;
        }
    };

    inline constexpr EntityId kInvalidEntityId{};
}