#pragma once
#include "identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
namespace foundation {
using Pointer_Vector=game_stl::Vector<void*>;
using Nested_Pointer_Vector=game_stl::Vector<Pointer_Vector>;
struct Owner_Groups {
    std::uint8_t Padding00[0x20];std::int32_t Pair[2];std::uint8_t Padding28[8];
    std::uint8_t Flag30,Flag31;std::uint8_t Padding32[3];std::uint8_t Flag35,Flag36;
    std::uint8_t Padding37[0x21];Nested_Pointer_Vector Groups;IdentityMap Identities;
};
static_assert(offsetof(Owner_Groups,Pair)==0x20 && offsetof(Owner_Groups,Flag30)==0x30 && offsetof(Owner_Groups,Flag36)==0x36);
static_assert(offsetof(Owner_Groups,Groups)==0x58 && offsetof(Owner_Groups,Identities)==0x70 && sizeof(Owner_Groups)==0xb0);
void Destroy_Pointer_Vector(Pointer_Vector* values) noexcept;
void Move_Pointer_Vectors(void* owner,Pointer_Vector* first,Pointer_Vector* last,Pointer_Vector* destination) noexcept;
void Resize_Owner_Groups(Nested_Pointer_Vector& groups,std::uint64_t requested);
}
