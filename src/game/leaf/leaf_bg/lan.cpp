#include "core/hook.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/io/dynamic_vector.hpp"
#include <algorithm>
#include <cstddef>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
namespace leaf {
namespace {
// Original names unknown; LAN player payload is owned by the original assignment helper.
struct LanPlayerRecord { std::uint8_t Payload[0x1d8]; };
static_assert(sizeof(LanPlayerRecord) == 0x1d8);
struct LobbyPointerArray {
    std::uint8_t Prefix[0x10];
    const void** Pointers;
    std::int32_t Count;
};
static_assert(offsetof(LobbyPointerArray, Pointers) == 0x10);
static_assert(offsetof(LobbyPointerArray, Count) == 0x18);
struct LanPlayerCallbacks {
    std::uint8_t Prefix[0xc8];
    DynamicVectorClass<LanPlayerRecord> Players;
    std::uint8_t Gap[0x1a0 - 0xe0];
    void (*PlayerCallback)(void*);
};
static_assert(offsetof(LanPlayerCallbacks, Players) == 0xc8);
static_assert(offsetof(LanPlayerCallbacks, PlayerCallback) == 0x1a0);
}
std::uint32_t Find_Lobby_Pointer_Index(void* object, const void* pointer) {
    const auto* self = static_cast<LobbyPointerArray*>(object);
    if (self->Pointers) {
        for (std::int32_t i = 0; i < self->Count; ++i)
            if (self->Pointers[i] == pointer) return static_cast<std::uint32_t>(i);
    }
    return 0xffffffffu;
}
REIMPL_REPLACE(0x140331c00, Find_Lobby_Pointer_Index);

bool Add_Lan_Player_Record(void* object, const void* player) {
    auto* self = static_cast<DynamicVectorClass<LanPlayerRecord>*>(object);
    std::int32_t count = self->ActiveCount;
    const std::int32_t capacity = self->VectorMax;
    if (count >= capacity) {
        leaf::Resize_Internet_Players_UP(self, capacity + std::max(capacity / 10, 10),
                           std::uint8_t{0}, std::uint8_t{1});
        count = self->ActiveCount;
    }
    self->ActiveCount = count + 1;
    static_cast<void*>(leaf::Assign_Configuration_TR(&self->Vector[count], player));
    return true;
}
REIMPL_REPLACE(0x140333250, Add_Lan_Player_Record);

void Set_Lan_Player_Callback(void* object, void (*callback)(void*)) {
    auto* self = static_cast<LanPlayerCallbacks*>(object);
    self->PlayerCallback = callback;
    // Descending traversal and a fresh vector/callback load on each iteration matter
    // when a callback changes the registered callback or the player's vector.
    for (std::int32_t i = self->Players.ActiveCount - 1; i >= 0; --i)
        self->PlayerCallback(&self->Players.Vector[i]);
}
REIMPL_REPLACE(0x1403364f0, Set_Lan_Player_Callback);
}
