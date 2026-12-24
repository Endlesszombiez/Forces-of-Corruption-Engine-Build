#pragma once
#include <cstddef>
#include <cstdint>
namespace leaf {
void Update_Hero_Frame_UU(void* self,std::int32_t frame); // 0x1405dc450
void Change_Selection_UU(void* selected,std::uintptr_t unused_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1402531a0
std::uintptr_t Reset_Cursor_UU(); // 0x140033850
std::size_t Create_User_Data_Directory_UU(); // 0x140057560
std::uintptr_t Garrison_Vehicle_UU(void* self); // 0x140635f60
void Garrison_Infantry_UU(void* self); // 0x140635ee0
void Remove_Lobby_Player_UU(void* self,std::int32_t id); // 0x1400718f0
void Set_Model_Item_Flags_UU(void* self,const char* pattern,std::uint8_t enabled); // 0x140265950
void Notify_Abilities_UU(void* self,void* object); // 0x14037cf20
void Refresh_Abilities_UU(void* self); // 0x14037d0d0
std::uintptr_t Invoke_Ability_UU(void* self,std::int32_t id,void* argument); // 0x14037c380
std::uint32_t Apply_Player_Modifiers_UU(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1406f10b0
void Insert_Object_Evaluator_UU(void* self); // 0x1406d8040
bool Check_Evaluator_Keys_UU(void* self,std::int32_t key); // 0x14064c110
void Update_Hero_Movement_UU(void* self); // 0x1405cb750
void Clear_Object_Emitter_UU(void* self,void* object,void* target); // 0x1407060e0
void Send_Player_Name_UU(void* self,const void* text); // 0x140336830
void Clear_Player_Name_UU(void* self); // 0x140336c30
bool Find_Or_Add_Localized_Text_UU(void* self,const void* text,void* output,std::uint8_t add); // 0x1401fa1a0
void* Find_Or_Add_Wide_Text_UU(void* self,const void* text); // 0x1401fa840
void* Find_Uppercase_Name_UU(void* self,const void* name); // 0x140380990
bool Parse_AI_Template_UU(void* self,void* cursor,void* categories,void* goals,void* plans,void* references,void* plan_categories); // 0x140671fe0
void Add_Terrain_Shadow_UU(std::uint32_t id); // 0x140136d00
void Collect_Collision_Peers_UU(void* self,void* object,void* output); // 0x140505630
void Initialize_Moving_Object_List_UU(void* self); // 0x1406b0320
bool Initialize_Custom_Socket_UU(const void* name,void** socket); // 0x1402086f0
void Send_Steam_Chat_UU(void* self,std::uint32_t kind,std::uintptr_t data,const void* text); // 0x140078040
void Append_Formatted_Text_UU(void* self,const char* format,...); // 0x14007dab0
void Shutdown_Audio_UU(void* self); // 0x14021c940
void Configure_Player_Sky_UU(void* self,void* objects,std::uint32_t value,std::uint32_t mode,std::uint32_t type,float shadow,float sky,std::uint8_t flag,std::uint8_t secondary); // 0x140035f00
void Update_Object_Blob_UU(void* self,void* object); // 0x1407198d0
bool Reevaluate_Space_Production_UU(void* self,void* object,std::uint32_t limit); // 0x140402660
void Set_Unit_Order_UU(void* self,const void* order,std::uint8_t clear); // 0x140423c10
std::int32_t Find_Nearby_Position_UU(void* unused,void* object,float* position); // 0x140532140
std::uint32_t Validate_Render_Effect_UU(void* self,std::int32_t maximum); // 0x1401aead0
void Layout_Edit_Text_UU(void* self,std::uint8_t composition); // 0x1401f7350
}
