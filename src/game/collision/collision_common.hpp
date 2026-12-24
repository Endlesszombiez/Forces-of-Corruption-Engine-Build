#pragma once
// Shared helpers for the collision, speed-service and owner-service recoveries.
// The original structure names are unknown, so fields are addressed by their
// byte offsets in the original objects.
#include "game/players/registry_access.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"

namespace collision {

// Typed field at a byte offset from an original object.
template <class T>
T& Field(void* base, std::size_t offset) noexcept {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

// Stores a value at a possibly unaligned byte offset (the original writes
// 8-byte values at offsets that are not 8-byte aligned).
template <class T>
void Store(void* base, std::size_t offset, T value) noexcept {
    std::memcpy(static_cast<std::uint8_t*>(base) + offset, &value, sizeof(T));
}

// The owner registry global (DAT_140a16fd0).
inline void* Owner_Manager() noexcept { return ::players::Primary_Field<void>(); }

void* Find_Owner_By_Index(void* manager, std::int32_t index);
bool Session_Contains_Object_Id(void* session, std::int32_t object_id);  // 0x1403400c0
bool Session_Contains_Object(void* session, void* object);  // 0x140340100
void* Find_Flagged_Owner(void* manager);
bool Owners_Related(void* owner, void* other);
void* Collision_Last_Ticket(void* object);
void* Initialize_Collision_Bounds(void* bounds);
bool Team_Member_Bounds(void* interface_object, float* out);
void Collision_Object_Dimensions(void* object, float* width, float* height);
// Vtable helpers: slot 2 (+0x10) is the interface query; predicates are read at a byte offset.
void* Query_Interface(void* object, std::int32_t id);
bool Virtual_Predicate(void* object, std::size_t slot_offset);
// Speed and behavior services (speed_services.cpp).
float Object_Component_Speed(void* object);
bool Object_Component_State_Is_Seven(void* object);
bool Behavior_Has_Assigned_Object(void* behavior);
bool Session_Has_Owner(void* session);
void* Find_Session_Owner(void* session);
float Behavior_Factor(void* behavior, std::uint32_t index);
std::uint32_t Type_Behavior_Index(void* owner, std::int32_t index);
std::int32_t Interface_Member_Count(void* object);
void* Interface_Member_At(void* object, std::int32_t index);
// Speeds (speeds.cpp).
float Interface_Minimum_Member_Speed(void* interface_object);
float Collision_Type_Unadjusted_Speed(void* object, void* owner);
float Collision_Type_Speed(void* object, void* owner);

// State queries (collision_state.cpp).
void* Collision_Select_Peer(void* collision, void* object); // 0x1405c7100

// Queries (collision_queries.cpp).
float Collision_Object_Radius(void* object);  // 0x1403969f0
float Object_Behavior_Factor(void* object, std::uint32_t param);
// True when the component measurement uses the alternate helper pair (see object_dimensions.cpp).
bool Use_Alternate_Extent(void* object);

}  // namespace collision
