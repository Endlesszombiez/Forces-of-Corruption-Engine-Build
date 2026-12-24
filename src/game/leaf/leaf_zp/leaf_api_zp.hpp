#pragma once
#include <cstdint>
namespace leaf {
void Dispatch_List_Row_ZP(void* unused, void* gadget, void* columns, std::uint32_t id, std::uint32_t data, std::uint8_t select, std::uint8_t update, const char* image); // 0x1401c3ef0
void Update_Production_List_ZP(void* self); // 0x140725bc0
void Validate_Evade_Detection_ZP(void* self); // 0x1406ff390
std::int32_t Reset_Device_With_Timer_ZP(); // 0x140176610
std::int32_t Toggle_Display_Mode_ZP(); // 0x1401766e0
std::int32_t Update_Client_Size_ZP(); // 0x14017a220
std::uint8_t Save_Visible_Evaluator_ZP(void* self, void* writer, std::uint8_t mode); // 0x140661c70
void* Find_Terrain_Track_ZP(void* self, const void* name); // 0x14046fe30
}
namespace leaf {
void Register_Planet_Force_Evaluators_ZP(void* self); // 0x1406dcb70
std::uintptr_t Set_Event_Parameter_ZP(void* self, void* script, void* parameters); // 0x14073eaa0
void Build_Object_Description_ZP(void* self, void* type, void* object); // 0x1402ec250
void Attach_Object_To_Task_Force_ZP(void* self, void* object); // 0x1406bf3d0
}
namespace leaf {
void Activate_Battle_Load_ZP(std::uint32_t mode, std::int32_t kind, void* object, std::uint32_t value, const char* map, std::uint64_t context, const char* originalMap); // 0x14008d930
void Activate_Battle_Load_Record_ZP(void* record); // 0x14008dc40
std::uint32_t Refresh_Weather_ZP(void* self, std::uint8_t force); // 0x140468a50
}
namespace leaf {
std::uint8_t Build_Income_Tooltip_ZP(void* self, void* object); // 0x1402f2ad0
}
namespace leaf { void Update_Ability_Rows_ZP(void* self); } // 0x140312b90
