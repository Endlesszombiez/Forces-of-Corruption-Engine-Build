#pragma once
#include <cstdint>
namespace leaf {
void Move_Fleet_Event_YE(void* source,void* event); // 0x140346a50
bool Set_Selected_Spline_Value_YE(void* self,float value); // 0x140156240
std::int32_t Play_Editor_Sound_YE(); // 0x1400e8e70
void Sell_Object_Event_YE(void* unused,void* object); // 0x140524a80
void Garrison_Object_Event_YE(void* unused,void* object); // 0x1400453b0
std::uintptr_t Invoke_Action_YE(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140350cc0
void Refresh_Object_Children_YE(void* self); // 0x14038ed10
}
namespace leaf {
bool Register_Visible_Evaluators_YE(void* self); // 0x140738010
void Update_Movie_Frame_YE(void* self); // 0x14044dea0
bool Start_Planet_Zoom_YE(void* self,void* planet,void* callback,std::uint32_t argument); // 0x1403c3ee0
bool Refund_Selected_Force_YE(); // 0x1400f0c30
void Dispatch_Command_List_YE(void* context,void* list); // 0x140181670
void Update_Damage_Animation_YE(void* self); // 0x1403ac290
}
namespace leaf {
void Cancel_Tactical_List_YE(void* self,std::int32_t owner,std::uint8_t cancel); // 0x140534f40
void Check_Tactical_Advantage_YE(void* self,std::int32_t frame); // 0x140364920
}
namespace leaf {
bool Produce_Tactical_Object_YE(void* self,void* type,void* producer,std::uint32_t argument); // 0x140496a20
void Retreat_Clicked_YE(void* self); // 0x14030d710
}
namespace leaf {
std::uintptr_t Drag_Reinforcement_YE(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1402ea5d0
void* Insert_Inspection_Record_YE(void* self,void* position,const void* source); // 0x14010c540
}
namespace leaf {
void Initiate_Space_Conflict_YE(void* self,void* planet,std::int32_t owner,std::int32_t enemy,const char* name,std::uint8_t prepend); // 0x1402af7c0
void Recolor_Text_Id_YE(const void* color); // 0x1401234b0
}
namespace leaf {
void Populate_Speech_List_YE(); // 0x1400f7d00
void Handle_In_Game_Chat_YE(void* event); // 0x1400a4c80
}
namespace leaf {
void Handle_Scroll_Event_YE(void* self,void* event); // 0x1401d6de0
}
namespace leaf {
void Run_Story_Sequence_YE(std::uint32_t frame); // 0x1401089e0
}
namespace leaf {
void Update_Planet_Display_YE(std::int32_t index,std::int32_t slot); // 0x14011c020
}
namespace leaf {
void* Find_Target_YE(void* self,void* script,void* arguments); // 0x140698360
}
