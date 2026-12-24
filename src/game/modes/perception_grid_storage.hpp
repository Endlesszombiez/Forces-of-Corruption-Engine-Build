#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include <cstdint>
namespace engine::modes {
struct Perception_Grid_Table {
    void*(*Delete)(void*,std::uint32_t);
    void(*Receive)(void*,void*,std::int32_t,void*);
    bool(*Accept)(void*);
    void(*Refresh)(void*,void*,std::int32_t);
};
// Recovered storage ABI. The +c4 padding is deliberately not initialized.
struct Perception_Grid_Storage {
    const Perception_Grid_Table* Table;
    MultiLinkedListNode* Chain;
    game_stl::Vector<void*> Cells;
    game_stl::Vector<game_stl::Vector<std::uint32_t>> Source;
    game_stl::Vector<game_stl::Vector<void*>> Memberships;
    game_stl::Vector<game_stl::Vector<std::uint32_t>> Cache,Timestamps;
    game_stl::Vector<void*> Objects;
    float Minimum[2],Maximum[2];
    std::int32_t Width,Height;
    float Cell_Width,Cell_Height,Radius;
    std::uint32_t PaddingC4;
    std::uint64_t Tail;
};
static_assert(sizeof(Perception_Grid_Table)==32);
static_assert(sizeof(Perception_Grid_Storage)==0xd0);
static_assert(offsetof(Perception_Grid_Storage,Cells)==0x10);
static_assert(offsetof(Perception_Grid_Storage,Source)==0x28);
static_assert(offsetof(Perception_Grid_Storage,Memberships)==0x40);
static_assert(offsetof(Perception_Grid_Storage,Cache)==0x58);
static_assert(offsetof(Perception_Grid_Storage,Timestamps)==0x70);
static_assert(offsetof(Perception_Grid_Storage,Objects)==0x88);
static_assert(offsetof(Perception_Grid_Storage,Minimum)==0xa0);
static_assert(offsetof(Perception_Grid_Storage,Radius)==0xc0);
static_assert(offsetof(Perception_Grid_Storage,Tail)==0xc8);
void* Construct_Perception_Grid_Storage(void*,const Perception_Grid_Table*) noexcept;
void Clear_Perception_Grid_Storage(void*);
void* Delete_Perception_Grid_Storage(void*,std::uint32_t,const Perception_Grid_Table*);
// After failed fresh initialization has drained owning lists and before any
// signal subscription: free all buffers/owner without dispatcher acquisition.
void Discard_Failed_Perception_Grid_Initialization(void*) noexcept;

}
