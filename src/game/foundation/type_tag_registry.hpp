#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace foundation {
struct Type_Tag_Node {Type_Tag_Node *Left,*Parent,*Right;std::uint8_t Color,IsNil,Padding[6];std::uint32_t Hash,Padding24;game_stl::String Value;};
struct Type_Tag_Tree {Type_Tag_Node* Head;std::uint64_t Count;};
static_assert(sizeof(Type_Tag_Node)==0x48&&offsetof(Type_Tag_Node,Value)==0x28&&sizeof(Type_Tag_Tree)==16);
Type_Tag_Tree& Type_Tags();
void Initialize_Type_Tags();
void Destroy_Type_Tags() noexcept;
std::int32_t& Type_Parse_Depth() noexcept;
std::int32_t& Type_Checksum_Depth() noexcept;
}
