#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <memory>

namespace engine::modes {
struct Collision_Grid_Storage {
    game_stl::Vector<void*> Occupancy,Owners,First_Query,Second_Query;
    game_stl::Vector<game_stl::Vector<void*>>* Player_Cells;
    std::int32_t Columns,Rows;
    float World[4],Active_World[4];
    std::int32_t Tiles[4],Active_Tiles[4];
    std::uint32_t Layer,Override;
    std::uint8_t Dirty,Clear;
    ~Collision_Grid_Storage();
};
static_assert(offsetof(Collision_Grid_Storage,Active_Tiles)==0xa0);
static_assert(offsetof(Collision_Grid_Storage,Dirty)==0xb8 && sizeof(Collision_Grid_Storage)==0xc0);
inline Collision_Grid_Storage& Collision_Grid() {
    static Collision_Grid_Storage grid{};
    return grid;
}

// The two query types share the same point pool. Graph edges have a separate cursor.
struct Collision_Arena {
    void* Data;
    std::uint32_t Capacity,Used;
    std::uint8_t Locked;
};
static_assert(sizeof(Collision_Arena)==0x18 && offsetof(Collision_Arena,Locked)==0x10);
struct Collision_Pools {
    struct Pair {std::uint32_t Words[7];};
    struct Flagged {std::uint32_t Flag=1;std::uint32_t Words[5]{};};
    static_assert(sizeof(Pair)==0x1c && sizeof(Flagged)==0x18);
    std::unique_ptr<Pair[]> Pairs=std::make_unique<Pair[]>(50000);
    std::unique_ptr<Flagged[]> Flags=std::make_unique<Flagged[]>(50000);
    std::unique_ptr<std::uint64_t[]> Points=std::make_unique<std::uint64_t[]>(250000);
    std::unique_ptr<std::int32_t[]> Edges=std::make_unique<std::int32_t[]>(250000);
    Collision_Arena First{Pairs.get(),50000},Second{Flags.get(),50000};
    Collision_Arena Shared{Points.get(),250000},Graph{Edges.get(),250000};
    void Reset() {
        for(auto* pool:{&First,&Second,&Shared,&Graph}) {
            pool->Used=0;
            pool->Locked=0;
        }
    }
};
inline Collision_Pools& Grid_Pools() {
    static Collision_Pools pools;
    return pools;
}
}
