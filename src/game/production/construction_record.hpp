#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::production {
// ObjectUnderConstructionClass: borrowed type/result, with an unaligned clock.
#pragma pack(push,1)
struct Construction_Record {
 const void* Table;
 void* Type;
 float Time;
 std::uint32_t Clock[2];
 float Remaining;
 std::uint32_t Player;
 std::uint32_t Flags;
 float Cost;
 std::int32_t Building;
 void* Result;
};
#pragma pack(pop)
static_assert(sizeof(Construction_Record)==0x38);
static_assert(offsetof(Construction_Record,Clock)==0x14);
static_assert(offsetof(Construction_Record,Player)==0x20);
static_assert(offsetof(Construction_Record,Flags)==0x24);
static_assert(offsetof(Construction_Record,Result)==0x30);
// Borrowed payload of the ownership-change signal, original table868450.
struct Ownership_Change {
 const void* Table;
 void* OldFaction;void* NewFaction;void* OldPlayer;void* NewPlayer;void* Object;
};
static_assert(sizeof(Ownership_Change)==0x30 && alignof(Ownership_Change)==8);
static_assert(offsetof(Ownership_Change,OldFaction)==8 && offsetof(Ownership_Change,NewFaction)==0x10);
static_assert(offsetof(Ownership_Change,OldPlayer)==0x18 && offsetof(Ownership_Change,NewPlayer)==0x20);
static_assert(offsetof(Ownership_Change,Object)==0x28);
const void* Ownership_Change_Type() noexcept;
const void* Ownership_Change_Descriptor(void*) noexcept;
const void* Ownership_Change_Table() noexcept;
void Install_Ownership_Change_Table(void*) noexcept;
void* Delete_Ownership_Change(void*,std::uint32_t flags) noexcept;
// Borrowed old/new player payload of ObjectOwnerChangedDataClass,table866170.
struct Object_Owner_Change {const void* Table;void* Old_Player;void* New_Player;};
static_assert(sizeof(Object_Owner_Change)==0x18 && alignof(Object_Owner_Change)==8);
static_assert(offsetof(Object_Owner_Change,Old_Player)==8 && offsetof(Object_Owner_Change,New_Player)==0x10);
const void* Object_Owner_Change_Type() noexcept;
const void* Object_Owner_Change_Descriptor(void*) noexcept;
const void* Object_Owner_Change_Table() noexcept;
void Install_Object_Owner_Change_Table(void*) noexcept;
void* Delete_Object_Owner_Change(void*,std::uint32_t flags) noexcept;
const void* Construction_Type() noexcept;
// AbilitySignalDataClass: native two-slot table, original 866188/type a2bf40.
struct Ability_Signal {const void* Table;std::int32_t Ability;};
static_assert(sizeof(Ability_Signal)==0x10&&offsetof(Ability_Signal,Ability)==8);
const void* Ability_Signal_Type() noexcept;
const void* Ability_Signal_Descriptor(void*) noexcept;
const void* Ability_Signal_Table() noexcept;
void Install_Ability_Signal_Table(void*) noexcept;
void* Delete_Ability_Signal(void*,std::uint32_t flags) noexcept;
const void* Signal_Data_Type() noexcept;
void Install_Signal_Data_Table(void*) noexcept;
const void* Reinforcements_Unloaded_Type() noexcept;
void Install_Reinforcements_Unloaded_Table(void*) noexcept;
void* Delete_Reinforcements_Unloaded(void*,std::uint32_t flags) noexcept;
// Install only the table; callers initialize their recovered payload fields.
void Install_Construction_Table(void*) noexcept;
void* Delete_Construction_Record(void*,std::uint32_t flags) noexcept;
}

namespace engine::production {
// Borrowed UnitDamagedSignalData payload: original table87af80/typea2bf00.
struct Unit_Damaged {const void* Table;void* Target;std::uint8_t Attached,Padding[7];};
static_assert(sizeof(Unit_Damaged)==0x18&&offsetof(Unit_Damaged,Target)==8&&offsetof(Unit_Damaged,Attached)==0x10);
const void* Unit_Damaged_Type() noexcept;
const void* Unit_Damaged_Descriptor(void*) noexcept;
const void* Unit_Damaged_Table() noexcept;
void Install_Unit_Damaged_Table(void*) noexcept;
}
