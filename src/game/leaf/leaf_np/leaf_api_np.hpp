#pragma once
#include <cstdint>
namespace leaf {
void Resize_Color_Vector_NP(void* self, std::uint32_t capacity, std::uint8_t set_count, std::uint8_t copy_old); // 0x140139b40
void Resize_Story_Text_Vector_NP(void* self, std::uint32_t capacity, std::uint8_t set_count, std::uint8_t copy_old); // 0x14032aeb0
void Resize_Style28_Vector_NP(void* self, std::uint32_t capacity, std::uint8_t set_count, std::uint8_t copy_old); // 0x1404aa560
void Resize_Style20_Vector_NP(void* self, std::uint32_t capacity, std::uint8_t set_count, std::uint8_t copy_old); // 0x1404aa7a0
void Resize_Pointer_Id_Vector_NP(void* self, std::uint32_t capacity, std::uint8_t set_count, std::uint8_t copy_old); // 0x1404fc8a0
}
namespace leaf {
void Collect_Unattached_Type_Ids_NP(void* self, void* object); // 0x140449f10
void* Erase_Persistent_Unit_Range_NP(void* self, void* first, void* last); // 0x1404f2ff0
std::uint32_t CombatantBehaviorClass_Select_Candidate_NP(void* self, void* input, void** output); // 0x140638c80
}
namespace leaf {
std::uintptr_t Set_Planet_Restricted_NP(void* self); // 0x140461850
std::uint8_t ProduceForceBlockStatus_Save_NP(void* self, void* context, void* output); // 0x1406c6ae0
}
namespace leaf {
std::uintptr_t GalacticCameraClass_Reset_NP(void* self); // 0x1403c2c00
void IconComponentClass_Update_NP(void* self, float delta); // 0x140350360
}
