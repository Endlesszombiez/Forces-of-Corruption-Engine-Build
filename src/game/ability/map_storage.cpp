#include "game/ability/map_storage.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>

namespace engine::ability {
namespace {
struct Map {
    std::uint8_t Flags[4];
    float Load;
    void* Head;
    std::uint64_t Size;
    game_stl::Vector<void*> Buckets;
    std::uint64_t Mask, BucketCount;
};
static_assert(sizeof(Map) == 0x40);
static_assert(offsetof(Map, Head) == 8);
static_assert(offsetof(Map, Buckets) == 0x18);
static_assert(offsetof(Map, Mask) == 0x30);

template<std::size_t NodeSize, void (*Clear)(void*, void*)>
void Destroy(void* object) {
    auto* map = static_cast<Map*>(object);
    // Both recovered destructors use +0x20, not vector capacity at +0x28.
    // Keep their byte rounding and free/null/clear/sentinel-free ordering.
    const auto bytes = (reinterpret_cast<std::uintptr_t>(map->Buckets.Last) -
        reinterpret_cast<std::uintptr_t>(map->Buckets.First)) & ~std::uintptr_t{7};
    game_stl::Deallocate_Bytes(map->Buckets.First, bytes);
    map->Buckets.First = nullptr;
    map->Buckets.Last = nullptr;
    map->Buckets.End = nullptr;
    Clear(&map->Head, map->Head);
    game_stl::Game_Delete(map->Head, NodeSize);
}
}
void Destroy_Key_List_Map(void* map) {
    Destroy<0x30, leaf::Clear_Key_List_Nodes_KM>(map);
}
void Destroy_Nested_List_Map(void* map) {
    Destroy<0x28, leaf::Clear_Nested_List_Nodes_KM>(map);
}
}
REIMPL_REPLACE(0x14055d950, engine::ability::Destroy_Key_List_Map);
REIMPL_REPLACE(0x14055d9d0, engine::ability::Destroy_Nested_List_Map);
