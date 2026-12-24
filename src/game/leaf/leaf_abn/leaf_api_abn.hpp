#pragma once
#include <cstdint>

namespace leaf {
void Save_Dialog_Event_ABN(void* event); // 0x1400de420
void Update_Object_Ground_Displays_ABN(void* self, void* object); // 0x1403c2710
void SelectAllEvent_Execute_ABN(void* self); // 0x140437fa0
void PlanetForceEvaluator_Receive_Signal_ABN(void* self, std::uintptr_t pass_rdx, std::uint32_t signal, void* data); // 0x1406ddf10
void Execute_Command_If_Selection_ABN(void* control); // 0x140346d20
void Store_Scene_Color_ABN(const float* color); // 0x14013d920
}
