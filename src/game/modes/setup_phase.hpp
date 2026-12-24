#pragma once
#include "game/foundation/owner_groups.hpp"
#include <cstddef>
namespace engine::modes {
// Listener at0, reference subobject at10; fixed recovered SetupPhaseManager ABI.
struct Setup_Phase {
 void** Table;void* Chain;void** ReferenceTable;std::uint32_t References,Padding1c;
 std::uint64_t RegistryValue;void* Owner;std::uint32_t State;std::uint16_t Enabled;std::uint8_t Flag,Padding37;
 game_stl::WString Name;foundation::Nested_Pointer_Vector Groups;foundation::IdentityMap Identities;
 foundation::Pointer_Vector Attachments,Models;void* Drawable;void* Pending;
 std::uint8_t UnknownF0[0x24];std::uint32_t Times[5];std::uint64_t Deadline;void* Last;void* Last2;std::uint32_t FinalState,Padding144;
};
#define SETUP_FIELD(n,o) static_assert(offsetof(Setup_Phase,n)==o)
SETUP_FIELD(Table,0);SETUP_FIELD(Chain,8);SETUP_FIELD(ReferenceTable,0x10);SETUP_FIELD(References,0x18);SETUP_FIELD(RegistryValue,0x20);SETUP_FIELD(Owner,0x28);SETUP_FIELD(State,0x30);SETUP_FIELD(Enabled,0x34);SETUP_FIELD(Flag,0x36);SETUP_FIELD(Name,0x38);SETUP_FIELD(Groups,0x58);SETUP_FIELD(Identities,0x70);SETUP_FIELD(Attachments,0xb0);SETUP_FIELD(Models,0xc8);SETUP_FIELD(Drawable,0xe0);SETUP_FIELD(Pending,0xe8);SETUP_FIELD(Times,0x114);SETUP_FIELD(Deadline,0x128);SETUP_FIELD(Last,0x130);SETUP_FIELD(Last2,0x138);SETUP_FIELD(FinalState,0x140);
#undef SETUP_FIELD
static_assert(sizeof(Setup_Phase)==0x148);
void* Construct_Setup_Phase(void*,void*);
void* Create_Setup_Phase(void*);
void* Replace_Setup_Phase(void* previous,void* owner);
void* Delete_Setup_Phase(void*,std::uint32_t);
void* Delete_Setup_Phase_Reference(void*,std::uint32_t);
void Handle_Setup_Phase_Signal(void*,void*,std::uint32_t,void*);
void Clear_Setup_Models(void*);
std::uintptr_t Clear_Setup_Attachments(void*);
std::size_t Setup_Phase_Owner_Count() noexcept;
}
