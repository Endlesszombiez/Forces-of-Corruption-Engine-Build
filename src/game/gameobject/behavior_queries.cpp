#include "behavior_queries.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

namespace gameobject {
void* Transport_Definition(const void* behavior, const void* object) {
    return reinterpret_cast<void*>(tiny::Get_Qword_Through_Second<0xc8,0x48>(behavior,object));
}
std::int32_t Transport_Member_Count(const void* behavior, const void* object) {
    return static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc8,0x18>(behavior,object));
}
void* Fleet_Target(const void* behavior, const void* object) {
    return reinterpret_cast<void*>(tiny::Get_Qword_Through_Second<0xc0,0x50>(behavior,object));
}
std::int32_t Planetary_Index(const void* behavior) {
    return statics::Nested_Field<0xb8,0x1d8>(static_cast<const std::uint8_t*>(behavior));
}
void* Tactical_Build_Reference(const void* behavior, const void* object) {
    return statics::Field_Of_Field_Or_Null<0x150,0x10>(behavior,static_cast<const std::uint8_t*>(object));
}
void* Tactical_Object_Reference(const void* behavior, const void* object) {
    return statics::Field_Of_Field_Or_Null<0x150,0x8>(behavior,static_cast<const std::uint8_t*>(object));
}
}

void* gameobject::Locomotor_Formation(const void* receiver,const void* object) {
 return statics::Field_Of_Field_Or_Null<0xa8,0x1f0>(receiver,static_cast<const std::uint8_t*>(object));
}
