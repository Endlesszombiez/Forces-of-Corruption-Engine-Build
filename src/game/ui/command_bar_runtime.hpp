#pragma once
#include <cstddef>
#include <cstdint>
#include <type_traits>
namespace engine::ui {
inline constexpr std::size_t kCommandBarBytes=0x2b78;
enum class CommandVector { Buttons, Named, Blips, Quads, Text, Planets, Types, Components, Tutorials, Objects, Corruption };
void Install_Command_Vector(void*,CommandVector) noexcept;
std::uintptr_t Destroy_Command_Vector(void*,CommandVector);
// Full static owner: publication follows successful XA construction.
int Initialize_Command_Bar();
void* Command_Bar();
template<class T,std::size_t Offset> T* Command_Bar_Field(){
 static_assert(Offset+sizeof(T)<=kCommandBarBytes);
 return reinterpret_cast<T*>(static_cast<unsigned char*>(Command_Bar())+Offset);
}
// Canonical original interior address translated to the one native owner.
template<class T,std::uintptr_t Address> T* Command_Bar_At(){
 static_assert(Address>=0x140b27f60 && Address<0x140b27f60+kCommandBarBytes);
 constexpr auto offset=Address-0x140b27f60;
 if constexpr (!std::is_void_v<T>) static_assert(offset+sizeof(T)<=kCommandBarBytes);
 return reinterpret_cast<T*>(static_cast<unsigned char*>(Command_Bar())+offset);
}
void* Peek_Command_Bar() noexcept;
void Shutdown_Command_Bar() noexcept;
// Retire payloads even before Ready is published; tree storage remains owned by WR.
void Clear_Command_Settings_Payloads(void*) noexcept;
void Clear_Named_Bindings() noexcept;
void*& Named_Binding(std::int32_t) noexcept;
}

namespace engine::ui {
// Native tactical icon owner; legacy protected ZO/WK adapters remain unchanged.
void Refresh_Object_Icons(void* command_bar);
std::uintptr_t Refresh_Object_Button(void* bar,void* object,void* pair);
const char* Component_String_At(void* component,std::int32_t index);
}

namespace engine::ui {
// Shared process GUI sample,original b2bc80. Does not initialize the bar or reset on shutdown.
float& GUI_Elapsed_Seconds() noexcept;
}
