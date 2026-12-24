#pragma once
#include "game/foundation/modifier_records.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
namespace engine::modes {
using Reduction=engine::modifiers::Reduction<float>;
struct ActionNode {ActionNode* Next;ActionNode* Prev;std::uint32_t Kind,Expiry,Crc,Pad1c;engine::modifiers::ObjectKeyRecord Key;};
struct ActionList {ActionNode* Head;std::uint64_t Size;};
struct ValueList {ActionList List;std::uint32_t Value,Pad14;};
struct TimedActions {ActionList List;std::uint64_t Value;std::uint16_t Flags;std::uint8_t Padding1a[6];};
struct NestedNode {NestedNode* Left;NestedNode* Parent;NestedNode* Right;std::uint8_t Color,Nil,Pad1a[6];std::uint64_t Key;Reduction Values;};
struct NestedTree {NestedNode* Head;std::uint64_t Size;};
struct ActionSettings {
    engine::modifiers::Settings Base;Reduction Tree160;ValueList Lists180[5];Reduction Tree1f8;
    ValueList List218;TimedActions List230;ValueList List250;Reduction Trees268[3];ValueList List2c8;
    NestedTree Tree2e0;std::uint8_t Enabled;
};
static_assert(sizeof(ActionNode)==0x40 && offsetof(ActionNode,Key)==0x20);
static_assert(sizeof(NestedNode)==0x48 && offsetof(NestedNode,Values)==0x28);
static_assert(sizeof(ActionSettings)==0x2f8);
static_assert(offsetof(ActionSettings,Tree160)==0x160 && offsetof(ActionSettings,Lists180)==0x180 && offsetof(ActionSettings,Tree1f8)==0x1f8);
static_assert(offsetof(ActionSettings,List218)==0x218 && offsetof(ActionSettings,List230)==0x230 && offsetof(ActionSettings,List250)==0x250);
static_assert(offsetof(ActionSettings,Trees268)==0x268 && offsetof(ActionSettings,List2c8)==0x2c8 && offsetof(ActionSettings,Tree2e0)==0x2e0 && offsetof(ActionSettings,Enabled)==0x2f0);
// Owned zero-filled field formerly b26fe8;both recovered readers share this storage.
std::uint32_t* Action_Default_Field() noexcept;
void Append_Action(void* list,std::uint32_t kind,std::uint32_t expiry,std::uint32_t crc,const void* key);
void Destroy_Action_List_Storage(void* list);
void Clear_Land_Player_Settings(void* mode);
void Clear_Space_Player_Settings(void* mode);
}
