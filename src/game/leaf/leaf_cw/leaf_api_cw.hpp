#pragma once
#include <string>
#include <vector>
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
void Push_Value_Vector_88_AF(void* self,std::uintptr_t unused,std::uintptr_t value); // 0x1404d31a0
bool Check_AI_Plan_Constraints_CW(void* self,void* first,void* second); // 0x1406bff00
bool Query_AI_Plan_Ranges_CW(void* self,void** first,void** second,void** third,void** fourth); // 0x1406bff90
bool Has_Unfilled_AI_Plan_Slot_CW(void* self); // 0x1406bffe0
void* Query_AI_Plan_Record_CW(void* self,std::int32_t index); // 0x1406c09b0
std::uint32_t Clamp_Lobby_Record_Keys_CW(void* self,std::int32_t limit); // 0x14006e450
std::int32_t Query_Common_Lobby_Record_Value_CW(std::int32_t key,const void* first,const void* second); // 0x140102320
void* Construct_Space_Perception_System_CW(void* self,void* context); // 0x1406b9a20
void Assign_AI_Plan_Slot_Index_CW(void* self,std::int32_t value,void* object); // 0x1406bf790
void Skip_Optional_Map_Header_CW(void* unused,void* file); // 0x1400579a0
void Set_Group_Movement_State_CW(void* unused,void* object); // 0x140044fe0
void Set_Video_Options_Dirty_CW(std::uint8_t state); // 0x140081520
void Set_Advanced_Options_Dirty_CW(std::uint8_t state); // 0x140127d10
void Refresh_Image_Control_CW(); // 0x140109bf0
void Set_Tactical_Speed_Slider_CW(std::int32_t value); // 0x1400a2050
void Set_Strategic_Speed_Slider_CW(std::int32_t value); // 0x1400a2170
void Set_Scroll_Speed_Slider_CW(float value); // 0x1400a22a0
void Set_Group_Hover_Opacity_CW(void* unused,void* object,float opacity); // 0x140044f00
std::int32_t Get_Skirmish_Credits_Slider_CW(); // 0x1400ecaf0
void Refresh_Skirmish_Credits_Value_CW(); // 0x1400ecc20
void Set_Skirmish_Credits_Slider_CW(); // 0x1400ec9d0
void* Construct_ServicedAI_Object(void* self,void* context); // shared0x14064c250
void* Construct_AI_Template_System_CW(void* self,void* context); // 0x1406bb9e0
std::uint8_t Save_Render_Parameters_CW(void* self,ChunkWriterClass* writer); // 0x140267db0
void Set_Lobby_Record_Color_CW(void* self,std::uint64_t identity,std::int32_t requested); // 0x140078840
void Set_Lobby_Record_Key_CW(void* self,std::uint64_t identity,std::int32_t requested); // 0x140078970
void Begin_Camera_Drag_CW(void* self); // 0x140039170
void Clear_Selection_Renderables_CW(void* self); // 0x14003d950
void Apply_Gamma_Slider_CW(); // 0x14012ac10
void Select_Object_With_Modifiers_CW(void* self,void* object,std::uint8_t notify); // 0x14003a0e0
void Attach_Proposal_Plan_Behavior_CW(void* self,void* proposal); // 0x1406bad60
void Release_AI_Plan_Reservations_CW(void* self); // 0x1406c0be0
void* Construct_AI_Planning_System_CW(void* object,void* context); // 0x1406bac00
void* Construct_Land_Perception_System_CW(void* object,void* context); // 0x1406b8980
void Set_Disconnect_Kick_Buttons_CW(std::uint8_t enabled); // 0x14009c3c0
void Append_Disconnect_Chat_CW(const std::wstring* message,const void* color); // 0x14009baa0
void* Move_Lobby_Session_Descriptor_CW(void* object,void* source); // 0x14007bd10
void Refresh_Sample_Counts_CW(); // 0x14005d630
std::uint8_t Set_Chat_Display_Visibility_CW(void* object,std::uint8_t visible); // 0x14007de90
bool Does_Lobby_Content_Exist_CW(const std::wstring* name,std::int32_t kind); // 0x140101290
void Enumerate_Mod_Directories_CW(std::vector<std::string>* output); // 0x140024400
void Set_Text_Overlay_Enabled_CW(void* object,std::uint8_t enabled); // 0x140050240
void Close_Active_Object_Dialog_CW(); // 0x14008ddc0
void Close_Load_Game_Dialog_CW(); // 0x1400ce370
void Refresh_Staging_Map_Description_CW(); // 0x1400e4c70
void Refresh_Steam_Persona_CW(void* object); // 0x1400736c0
}
