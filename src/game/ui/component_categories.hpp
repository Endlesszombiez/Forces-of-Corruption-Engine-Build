#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::ui {
struct Component_Category_Node {Component_Category_Node* Next;Component_Category_Node* Previous;void* Value;};
struct Component_Category_List {Component_Category_Node* Head;std::uint64_t Count;};
struct Component_Category {Component_Category_List Members;game_stl::String Name;};
static_assert(sizeof(Component_Category_Node)==0x18 && sizeof(Component_Category)==0x30);
static_assert(offsetof(Component_Category,Name)==0x10);
Component_Category_List& Component_Categories(void*) noexcept;
const char* Component_Category_Name(const void*) noexcept;
void Append_Component_Category(void*,void*);
void Associate_Component_Category(void*,void*);
void Detach_Component_Category(void*,void*) noexcept;
void Clear_Component_Categories(void*) noexcept;
}
