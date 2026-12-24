#pragma once
#include <cstdint>
namespace leaf {
void* Get_Attachment_Position_BU(void* self, void* output, std::int32_t index); // 0x140396ce0
void Set_Engine_Moving_Audio_BU(void* self, std::uint8_t enable); // 0x1403a7e30
void Set_Object_Loop_Audio_BU(void* self, std::uint8_t enable, void* event); // 0x1403a7f70
std::uint32_t Collect_Objects_By_Tag_BU(void* self, void* owner, std::int32_t kind, void* output); // 0x1403f9370
void* Get_First_Recharge_Entry_BU(void* self, void* owner, std::int32_t index, float* ratio, float* span, std::int32_t* id); // 0x140401960
void Initialize_Object_Command_BU(void* self, void* objects, std::uint32_t kind, std::uint32_t mode, const void* position, std::uint8_t flag, std::uint32_t argument); // 0x1404305d0
float Compute_Path_Length_BU(void* self); // 0x14054f610
void Process_Pending_Objects_BU(void* self, void* owner); // 0x1404b7450
bool Object_Is_Visible_To_Owner_BU(void* self, std::int32_t owner); // 0x14050b3f0
}
