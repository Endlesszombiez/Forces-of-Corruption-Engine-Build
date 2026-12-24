#pragma once
#include <cstdint>
namespace leaf {
bool Restore_Global_Camera_YF(void* unused,std::uint8_t environment); // 0x14044cd80
void Play_Owner_Sound_YF(void* owner); // 0x1400c5870
void Play_Notification_Name_YF(const char* name); // 0x140109790
bool Set_Selected_Spline_Point_YF(void* self,const float* point); // 0x140156190
void Update_Mode_Components_YF(void* self,float delta); // 0x140362c60
void Apply_Difficulty_Event_YF(void* self); // 0x14044d670
void Request_Space_Retreat_YF(void* unused,void* object); // 0x14030e1b0
bool Activate_Tactical_Super_Weapon_YF(void* self); // 0x14042b8d0
}
namespace leaf {
void Clear_Selection_References_YF(void* self,std::uint8_t play_sound); // 0x1400343e0
bool Remove_Queued_Task_YF(void* self,void* object,std::int32_t category,void* type,void* player,std::int32_t index,std::uint8_t refund); // 0x140403770
void Neutralize_Selected_Hero_YF(); // 0x1400d2cf0
void Sell_Selected_Structure_YF(void* self); // 0x1403471d0
void Format_Hardware_Settings_YF(void* self); // 0x14025ef20
void Invoke_Force_Ability_YF(void* self,std::uint32_t ability); // 0x1402f93f0
}
namespace leaf {
std::uint8_t Change_Object_Animation_YF(void* self,std::int32_t group,std::uint32_t animation,std::uint8_t mode,float duration,float speed,std::int32_t repeats,std::int32_t transition,std::uint8_t force,std::uint8_t events); // 0x1403a92f0
void Warn_Enemy_Fleet_YF(void* self,void* fleet,void* location,std::uint8_t enabled); // 0x1402854c0
std::uint8_t Begin_Path_Query_YF(void* self,const void* input,void* output); // 0x1405a2e00
std::uint32_t Cursor_For_Command_YF(void* self,std::uint32_t command,const float* point,std::uint8_t alternate); // 0x140038b60
}
namespace leaf {
void Update_Bombing_Runs_YF(void* self,std::uint32_t time); // 0x140495dd0
bool Initialize_Tactical_Player_Evaluators_YF(void* self); // 0x140736790
}
namespace leaf {
void Populate_Slice_List_YF(); // 0x1400f54c0
void Populate_Skirmish_Buy_List_YF(); // 0x1400ef9f0
void Populate_Sound_Audition_List_YF(); // 0x140059a80
}
namespace leaf {
void Receive_LAN_Chat_YF(void* player,const void* message); // 0x1400b3360
void Show_Reinforcement_Dialog_YF(); // 0x1400dbab0
}
namespace leaf {
void Handle_Button_Event_YF(void* self,const std::int32_t* event); // 0x1401ef5d0
}
