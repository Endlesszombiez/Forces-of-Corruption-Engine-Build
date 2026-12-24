#pragma once
#include <cstdint>
namespace gameobject {
inline constexpr std::uint8_t Default_Flags[5]={1,0,0x60,0,3};
// Original initialized a2864b=1; zero restricts damage to causes0,8,13.
std::uint8_t& Damage_Enabled() noexcept;
std::uint8_t& Sync_Inspection() noexcept;
void* Radius_Objects() noexcept;
void* Update_Objects() noexcept;
// Clear borrowed update-object storage; retain the native descriptor and table.
void Clear_Update_Objects();
// Original4d07e0 carries the actual membership-removal boolean in AL.
bool Remove_Radius_Object(void* object);
void Remove_Update_Object(void* object);
float* Bounds_Scratch() noexcept;
}
