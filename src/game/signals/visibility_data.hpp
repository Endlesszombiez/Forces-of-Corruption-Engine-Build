#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::signals {
// VisibilitySignalDataClass: level mask and a borrowed player; original table85b918.
struct Visibility_Data {const void* Table;std::int32_t Level;std::uint32_t Padding;void* Player;};
static_assert(sizeof(Visibility_Data)==0x18&&offsetof(Visibility_Data,Level)==8&&offsetof(Visibility_Data,Player)==0x10);
const void* Visibility_Data_Type() noexcept;
const void* Visibility_Data_Descriptor(void*) noexcept;
const void* Visibility_Data_Table() noexcept;
void Install_Visibility_Data(void*) noexcept;
}
