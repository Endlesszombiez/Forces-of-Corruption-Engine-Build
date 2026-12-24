#pragma once
#include "game/io/dynamic_vector.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
namespace engine::modes {
enum class Retreat_Kind {Base,Space,Land};
struct Retreat_Coordinator {
 void** Table;void** ReferenceTable;std::uint32_t References;std::uint8_t Padding14[4];
 std::int64_t Id;void* Owner;std::int32_t State;std::uint8_t Padding2c[4];
 DynamicVectorClass<void*> Objects,Pending;std::uint32_t Count;std::uint8_t Padding64[4];
 void* Target;void* Context;std::uint32_t Flags;std::uint16_t State7c;std::uint8_t State7e,Padding7f;void* Callback;
};
static_assert(sizeof(Retreat_Coordinator)==0x88);
#define RETREAT_FIELD(f,o) static_assert(offsetof(Retreat_Coordinator,f)==o)
RETREAT_FIELD(Table,0);RETREAT_FIELD(ReferenceTable,8);RETREAT_FIELD(References,0x10);RETREAT_FIELD(Id,0x18);RETREAT_FIELD(Owner,0x20);RETREAT_FIELD(State,0x28);RETREAT_FIELD(Objects,0x30);RETREAT_FIELD(Pending,0x48);RETREAT_FIELD(Count,0x60);RETREAT_FIELD(Target,0x68);RETREAT_FIELD(Context,0x70);RETREAT_FIELD(Flags,0x78);RETREAT_FIELD(State7c,0x7c);RETREAT_FIELD(State7e,0x7e);RETREAT_FIELD(Callback,0x80);
#undef RETREAT_FIELD
using Retreat_Table=std::array<void*,16>;
using Retreat_Reference_Table=std::array<void*,4>;
const Retreat_Table& Native_Retreat_Table(Retreat_Kind);
const Retreat_Reference_Table& Native_Retreat_Reference_Table(Retreat_Kind);
void* Construct_Retreat(void*,Retreat_Kind);
void* Create_Retreat(Retreat_Kind);
using Retreat_Initializer=void(*)(void*,void*);
void* Replace_Retreat(void*,Retreat_Kind,Retreat_Initializer=nullptr,void* context=nullptr);
void* Replace_Initialized_Retreat(void*,Retreat_Kind,std::uint32_t);
void Reset_Retreat(void*);
void* Destroy_Retreat(void*);
void* Delete_Retreat(void*,std::uint32_t);
void* Delete_Retreat_Reference(void*,std::uint32_t);
std::uint32_t Retain_Retreat(void*);
std::uint32_t Retain_Retreat_Reference(void*);
std::uint32_t Release_Retreat(void*);
std::uint32_t Release_Retreat_Reference(void*);
std::size_t Retreat_Owner_Count() noexcept;
}
