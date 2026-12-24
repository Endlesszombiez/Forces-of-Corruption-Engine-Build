#pragma once
#include <cstdint>
#include <cstddef>
#include <type_traits>
namespace engine::application {
// Original initialized record1409cf080; adjacent data begins at+14.
struct Demo_State {
 std::int32_t Index=-1;
 std::uint32_t Start=0,Activity=0;
 std::uint8_t Active=0,Enabled=0,Padding[2]{};
 std::int32_t Saved_Filter=0;
};
static_assert(sizeof(Demo_State)==0x14 && offsetof(Demo_State,Activity)==8);
Demo_State& Demo() noexcept;
template<class T,std::size_t Offset=0>T* Demo_Field() noexcept{
 if constexpr(!std::is_void_v<T>)static_assert(Offset+sizeof(T)<=sizeof(Demo_State));
 return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&Demo())+Offset);
}
void Stamp_Demo_Activity(void*);
void Refresh_Demo_Activity(void*);
bool Reset_Selection_Activity();
}
