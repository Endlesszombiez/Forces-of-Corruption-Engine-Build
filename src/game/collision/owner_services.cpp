#include "game/collision/collision_common.hpp"

#include <cstdint>

namespace collision {

// Owner registry: items pointer at +0x20, count at +0x28.
void* Find_Owner_By_Index(void* manager, std::int32_t index) {
    if (!manager || index < 0 || index >= Field<std::int32_t>(manager, 0x28)) return nullptr;
    auto** owners = Field<void**>(manager, 0x20);
    return owners ? owners[index] : nullptr;
}

// Owner vector at +0 (begin) and +8 (end). Returns the first owner whose
// component at +0x68 has its flag at +0x108 set. An owner entry is dereferenced
// without a null check, as in the original.
void* Find_Flagged_Owner(void* manager) {
    void** begin = Field<void**>(manager, 0);
    void** end = Field<void**>(manager, 8);
    const std::int32_t count =
        static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(end) - reinterpret_cast<std::intptr_t>(begin)) >> 3);
    for (std::int32_t i = 0; i < count; ++i) {
        void* component = Field<void*>(begin[i], 0x68);
        if (component && Field<std::uint8_t>(component, 0x108) != 0) return begin[i];
    }
    return nullptr;
}

// Relation table at +0x370, indexed by the other owner's index at +0x4c.
bool Owners_Related(void* owner, void* other) {
    std::int32_t* relations = Field<std::int32_t*>(owner, 0x370);
    return relations[Field<std::int32_t>(other, 0x4c)] == 1;
}

// Session object: owner index at +0x1c (-1 = none); object list at +0x38 with count at +0x40.
bool Session_Has_Owner(void* session) { return Field<std::int32_t>(session, 0x1c) != -1; }

void* Find_Session_Owner(void* session) {
    const std::int32_t index = Field<std::int32_t>(session, 0x1c);
    if (index == -1) return nullptr;
    return Find_Owner_By_Index(Owner_Manager(), index);
}

bool Session_Contains_Object_Id(void* session, std::int32_t object_id) {
    if (Field<std::int32_t>(session, 0x1c) == -1) return false;
    const std::int32_t count = Field<std::int32_t>(session, 0x40);
    if (count <= 0) return false;
    void** items = Field<void**>(session, 0x38);
    for (std::int32_t i = 0; i < count; ++i) {
        void* object = items[i];
        if (object && Field<std::int32_t>(object, 0x50) == object_id) return true;
    }
    return false;
}

bool Session_Contains_Object(void* session, void* object) {
    if (Field<std::int32_t>(session, 0x1c) == -1) return false;
    const std::int32_t count = Field<std::int32_t>(session, 0x40);
    if (count <= 0) return false;
    void** items = Field<void**>(session, 0x38);
    if (!items) return false;
    for (std::int32_t i = 0; i < count; ++i) {
        if (items[i] == object) return true;
    }
    return false;
}

}  // namespace collision

REIMPL_REPLACE(0x140294bc0, collision::Find_Owner_By_Index);
REIMPL_REPLACE(0x140294aa0, collision::Find_Flagged_Owner);
REIMPL_REPLACE(0x1402824f0, collision::Owners_Related);
REIMPL_REPLACE(0x1403400b0, collision::Session_Has_Owner);
REIMPL_REPLACE(0x140340060, collision::Find_Session_Owner);
REIMPL_REPLACE(0x1403400c0, collision::Session_Contains_Object_Id);
REIMPL_REPLACE(0x140340100, collision::Session_Contains_Object);
