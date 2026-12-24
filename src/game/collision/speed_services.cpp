#include "game/collision/collision_common.hpp"

#include <cstdint>

namespace collision {

// Component speed at +0xa8 -> +0x2a0; zero when there is no component.
float Object_Component_Speed(void* object) {
    void* component = Field<void*>(object, 0xa8);
    if (!component) return 0.0f;
    return Field<float>(component, 0x2a0);
}

bool Behavior_Has_Assigned_Object(void* behavior) { return Field<std::int32_t>(behavior, 0x18) != 0x3fffff; }

// The state object is taken from +0x2b0 when set, otherwise from the object
// itself, and must have a last ticket whose state at +0x48 is 7.
bool Object_Component_State_Is_Seven(void* object) {
    void* base = Field<void*>(object, 0x2b0) ? Field<void*>(Field<void*>(object, 0x2b0), 0xa8)
                                             : Field<void*>(object, 0xa8);
    if (!base) return false;
    void* ticket = Collision_Last_Ticket(base);
    if (!ticket) return false;
    return Field<std::int32_t>(ticket, 0x48) == 7;
}

// Behavior table at +0x1ab0 (begin) and +0x1ab8 (end) of 8-byte entries. The
// entry's index value is at +0x18; zero when out of range or missing.
std::uint32_t Type_Behavior_Index(void* owner, std::int32_t index) {
    void** begin = Field<void**>(owner, 0x1ab0);
    void** end = Field<void**>(owner, 0x1ab8);
    const std::int64_t count =
        (static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(end)) -
         static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(begin))) >> 3;
    if (count != 0 && index >= 0 && static_cast<std::int32_t>(count) > index) {
        void* entry = begin[index];
        if (entry) return Field<std::uint32_t>(entry, 0x18);
    }
    return 0;
}

// Factor table of 13 floats at +0xac. Indices above 12 give 1.0.
float Behavior_Factor(void* behavior, std::uint32_t index) {
    if (index <= 12) return Field<float>(behavior, 0xac + static_cast<std::size_t>(index) * 4);
    return 1.0f;
}

// Member list at object+0x28 -> +0x110; count at list+0x18 (the original does
// not null-check the object's +0x28 link here).
std::int32_t Interface_Member_Count(void* object) {
    void* list = Field<void*>(Field<void*>(object, 0x28), 0x110);
    if (!list) return 0;
    return Field<std::int32_t>(list, 0x18);
}

void* Interface_Member_At(void* object, std::int32_t index) {
    void* link = Field<void*>(object, 0x28);
    if (!link) return nullptr;
    void* list = Field<void*>(link, 0x110);
    if (!list) return nullptr;
    if (index < 0 || index >= Field<std::int32_t>(list, 0x18)) return nullptr;
    return Field<void**>(list, 0x10)[index];
}

// Last element of a 0x70-byte-entry vector at +0x138 (begin) / +0x140 (end);
// null when empty.
void* Collision_Last_Ticket(void* object) {
    const std::int64_t begin = Field<std::int64_t>(object, 0x138);
    const std::int64_t end = Field<std::int64_t>(object, 0x140);
    const std::int64_t count = (end - begin) / 0x70;
    if (count == 0) return nullptr;
    return reinterpret_cast<void*>((count - 1) * 0x70 + begin);
}

}  // namespace collision

REIMPL_REPLACE(0x140397140, collision::Object_Component_Speed);
REIMPL_REPLACE(0x14053e1c0, collision::Behavior_Has_Assigned_Object);
REIMPL_REPLACE(0x14039a5b0, collision::Object_Component_State_Is_Seven);
REIMPL_REPLACE(0x140374b50, collision::Type_Behavior_Index);
REIMPL_REPLACE(0x140565990, collision::Behavior_Factor);
REIMPL_REPLACE(0x140405300, collision::Interface_Member_Count);
REIMPL_REPLACE(0x1404052d0, collision::Interface_Member_At);
REIMPL_REPLACE(0x1405569b0, collision::Collision_Last_Ticket);
