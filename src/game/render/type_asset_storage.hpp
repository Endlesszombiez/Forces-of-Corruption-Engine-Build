#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace foundation {struct Type_Directory_Storage;}
namespace engine::graphics {
// Final shutdown only. Types outlive the renderer, their cached models must not.
std::uint32_t Release_Type_Models(const foundation::Type_Directory_Storage& directory);
// Shared across type loads, including recursive loads, as in the engine loader.
game_stl::String& Type_Model_Variant_Name();
void Release_Type_Model_Variant_Name();
// Bone-index array without the DynamicVectorClass vtable word. Bit31 of
// Capacity selects process-heap ownership; low31 bits are capacity.
struct Type_Bone_Indices {
    std::int32_t* Data;
    std::int32_t Count;
    std::uint32_t Capacity;
};
static_assert(sizeof(Type_Bone_Indices)==0x10);
void Release_Type_Bone_Indices(Type_Bone_Indices&);
void Append_Type_Bone_Index(Type_Bone_Indices&,std::int32_t);
}
