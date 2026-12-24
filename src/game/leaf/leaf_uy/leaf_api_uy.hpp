#pragma once
#include <cstdint>
namespace leaf {
bool Queue_NAT_Type3_UY(void* self, std::uint16_t type, void* text); // 0x1402234b0
bool Resolve_Enum_Name_UY(void* self, const void* text, std::uint32_t* value); // 0x1401dc270
std::int32_t Append_Binding_UY(void* self, void* binding); // 0x14014e660
std::uint8_t Apply_Target_Initial_Effects_UY(void* self, void* source, void* target); // 0x1406f3fc0
}
namespace leaf {
void Parse_Light_Definition_UY(void* self,void* cursor); // 0x140489340
void Update_Bribe_Display_UY(void* unused,void* source,void* target); // 0x1403e3f20
void Update_Ability_Wait_UY(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140687ea0
void Remove_Movement_Target_UY(void* self,void* target); // 0x1404f7d30
}
namespace leaf {
std::uint32_t Load_Spline_Map_UY(void* self,void* input); // 0x140538de0
bool Reset_Grid_Storage_UY(void* self); // 0x14067ca20
}
namespace leaf {
void Update_Player_Status_Text_UY(void* self,void* players); // 0x140101ec0
void Print_Plan_History_UY(void* self); // 0x140586b00
}
namespace leaf {
void* Construct_Button_Component_UY(void* self,void* owner); // 0x1403484d0
bool Insert_Enum_Entry_UY(void* self,std::uint64_t value,const void* text); // 0x14046ab20
}
namespace leaf {
std::uint32_t Initialize_Sample_Pool_UY(void* self,void* sound); // 0x1402299a0
void Refresh_English_List_UY(); // 0x140121fd0
void Refresh_Local_List_UY(); // 0x1400f8b10
}
namespace leaf {
bool Remove_Group_Target_And_Tasks_UY(void* self,void* object); // 0x1406d0370
}
namespace leaf {
void Process_Dump_Table_Request_UY(void* unused,void* owner,void* input); // 0x14024dd40
}
namespace leaf {
void Update_Transfer_Progress_UY(); // 0x1400cc2d0
}
namespace leaf {
void Refresh_AI_Player_Choices_UY(std::int32_t dialog); // 0x1401013f0
}
namespace leaf {
void Configure_Object_Model_UY(void* self,void* object); // 0x1403be4b0
}
namespace leaf {
void Initialize_World_Grids_UY(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14035eb40
}
namespace leaf {
void Process_Fleet_Drag_UY(void* self,void* object,std::uint32_t value,void* destination); // 0x1403cf7d0
}
namespace leaf {
void Print_Plan_Composition_UY(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1405fa1a0
}
