#pragma once
#include <cstdint>

namespace gameobject {
// Recovered behavior queries. The first argument remains part of the two-argument
// ABI even where the original getter reads only the second argument.
// Fleet: object+c0 -> +50. Neither link is checked.
void* Fleet_Target(const void* behavior, const void* object);
// Transport behavior slot 5 must be present. Both queries read the owner's
// live contents, which may change after removing or attaching a passenger.
void* Transport_Definition(const void* behavior, const void* object);
std::int32_t Transport_Member_Count(const void* behavior, const void* object);
// Planetary behavior+28 -> owner+b8 -> data+1d8, returning the exact low32 bits.
std::int32_t Planetary_Index(const void* behavior);
// Object+150 may be absent; null object/data returns null. Reference fields are
// the existing Tactical_Build_Data Build_Reference(+10)/Object_Reference(+8).
void* Tactical_Build_Reference(const void* behavior, const void* object);
void* Tactical_Object_Reference(const void* behavior, const void* object);
}

namespace gameobject {
// Object+100 may be absent;otherwise query native ability predicates at sub+8.
std::uint8_t Special_Ability_Accepts(void* object);
}

namespace gameobject {
// Ignore receiver;object+a8 may be absent;return exact pointer at inner+1f0.
void* Locomotor_Formation(const void* receiver,const void* object);
}

namespace gameobject {
// Ignore receiver;optional object+a8 path uses unchecked uint32(index+1).
// The result is the borrowed object found in the native mode-zero registry.
void* Fleet_Next_Path_Object(void* receiver,void* object);
}
