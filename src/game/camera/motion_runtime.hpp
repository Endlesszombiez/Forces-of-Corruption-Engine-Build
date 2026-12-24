#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::camera {
inline constexpr std::size_t kMotionBytes=0x3b0;
// Stable native storage aliases do not initialize or resurrect the owner.
void* Motion_Storage() noexcept;
template<class T=void,std::size_t Offset=0>T* Motion_Field() noexcept {static_assert(Offset<kMotionBytes);return reinterpret_cast<T*>(static_cast<unsigned char*>(Motion_Storage())+Offset);}
void* Peek_Motion_System() noexcept;
void* Motion_System();
int Initialize_Motion_System();
void Shutdown_Motion_System() noexcept;
// Twelve trivial-element vector identities; destruction also handles Heap storage.
void Install_Motion_Vector(void*,unsigned kind) noexcept;
void Destroy_Motion_Vector(void*,unsigned kind) noexcept;
void Destroy_Motion_Curve(void*);
void* Motion_Curve_Table() noexcept;
float Motion_Curve_Value(std::uint32_t) noexcept;
}

namespace engine::camera {
// Existing native GO routine: preserve enabled/mode/time/context gates.
void Update_Cursor_Target(void* motion,void* object);
}
