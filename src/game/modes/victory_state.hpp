#pragma once
#include "game/foundation/string_records.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
namespace engine::modes {
struct Victory_Record {std::uint8_t Values[0x18];foundation::StringRecordVector Names;};
struct Victory_State {
 void* Owner;game_stl::Vector<Victory_Record> Records;std::uint8_t Enabled,Padding21[3];std::uint32_t State;
 std::int64_t Id;void* Target;std::uint32_t Count;std::uint16_t Flags3c;std::uint8_t Padding3e[2];
 foundation::StringRecordVector Names;std::uint32_t Field58,Field5c;DynamicVectorClass<std::uint64_t> Awaiting;
 std::uint16_t Flags78;std::uint8_t Flag7a,Padding7b[5];
};
static_assert(sizeof(Victory_Record)==0x30&&offsetof(Victory_Record,Names)==0x18&&sizeof(Victory_State)==0x80);
#define VICTORY_FIELD(f,o) static_assert(offsetof(Victory_State,f)==o)
VICTORY_FIELD(Owner,0);VICTORY_FIELD(Records,8);VICTORY_FIELD(Enabled,0x20);VICTORY_FIELD(State,0x24);VICTORY_FIELD(Id,0x28);VICTORY_FIELD(Target,0x30);VICTORY_FIELD(Count,0x38);VICTORY_FIELD(Flags3c,0x3c);VICTORY_FIELD(Names,0x40);VICTORY_FIELD(Field58,0x58);VICTORY_FIELD(Field5c,0x5c);VICTORY_FIELD(Awaiting,0x60);VICTORY_FIELD(Flags78,0x78);VICTORY_FIELD(Flag7a,0x7a);
#undef VICTORY_FIELD
void* Construct_Victory_State(void*,void*,std::uint32_t) noexcept;
void* Create_Victory_State(void*,std::uint32_t);
void* Replace_Victory_State(void*,void*,std::uint32_t);
// The score screen can be deferred until the local player leaves. The copy
// must retain its own strings, and must expire with this campaign.
Victory_Record* Capture_Campaign_Result(void* state);
Victory_Record* Pending_Campaign_Result() noexcept;
void Destroy_Victory_State(void*) noexcept;
void* Delete_Victory_State(void*,std::uint32_t) noexcept;
void Destroy_Victory_Records(void*) noexcept;
void Install_Victory_Awaiting(void*) noexcept;
void Destroy_Victory_Awaiting(void*) noexcept;
void* Delete_Victory_Awaiting(void*,std::uint32_t) noexcept;
}
