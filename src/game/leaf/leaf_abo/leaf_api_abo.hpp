#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Load_Script_Tables_ABO(void* self, void* input); // 0x140588c80
std::uint32_t IndigenousUnitBehaviorClass_Update_ABO(void* self, void* object, std::uint32_t frame); // 0x140621d80
void List_Console_Commands_ABO(void* self); // 0x14007ef10
void LandMovementCoordinatorClass_Add_Object_ABO(void* self, void* object); // 0x14043b470
bool Select_Next_Planet_By_Owner_ABO(void* self); // 0x1403cd3c0
void Issue_Global_Mouse_Movement_ABO(const float* point, std::uint8_t queued, std::uint8_t playSound); // 0x1400373d0
}
