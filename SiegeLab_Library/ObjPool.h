#pragma once
#include <array>
#include <utility>
#include <functional>

namespace game {

    struct EntityId {
        int slot = -1;
        unsigned int generation = 0;

        bool operator == (EntityId id)
        {
            return slot == id.slot && generation == id.generation;
        }
    };

    inline constexpr EntityId kInvalidEntityId{};

    template <typename T, int Capacity>
    class ObjectPool {
    public:
        template <typename U>
        EntityId create() {
            for (int i = 0; i < Capacity; ++i) {
                if (!_slots[i].alive) {
                    _slots[i].value = new U();
                    _slots[i].alive = true;
                    return EntityId{ i, _slots[i].generation };
                }
            }
            return kInvalidEntityId;
        }

        T* get(EntityId id) {
            if (!isAlive(id)) {
                return nullptr;
            }
            return _slots[id.slot].value;
        }

        bool destroy(EntityId id) {
            if (!isAlive(id)) {
                return false;
            }

            reset(_slots[id.slot]);
            return true;
        }

        using Callback = std::function<void(T*)>;

        void forEach(Callback func) {
            for (Slot& slot : _slots) {
                if (slot.alive) {
                    func(slot.value);
                }
            }
        }

        void clear() {
            for (Slot& slot : _slots) {
                if (slot.alive) {
                    reset(slot);
                }
            }
        }

    private:
        struct Slot {
            T* value;
            unsigned int generation = 0;
            bool alive = false;
        };

        bool isAlive(EntityId id) const {
            if (id.slot < 0 || id.slot >= Capacity) {
                return false;
            }
            return _slots[id.slot].alive &&
                _slots[id.slot].generation == id.generation;
        }

        void reset(Slot& slot) {
            slot.value = nullptr;
            slot.alive = false;
            ++slot.generation;
        }
        std::array<Slot, Capacity> _slots;
    };

}