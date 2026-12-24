#pragma once
#include <cstdint>
namespace leaf {
bool alHModel_Remove_Child_PN(void* self,void* target); // 0x14012d860
std::uintptr_t Swap_Referenced_Objects_PN(void* first,void* second); // 0x140175cd0
std::uintptr_t Write_Art_Process_Log_PN(const char* format,...); // 0x1401bde60
std::uintptr_t Update_IME_Status_PN(void* window); // 0x1401d2ed0
std::uintptr_t Probe_Keyboard_Mapping_PN(std::uint32_t layout); // 0x1401d3ad0
std::uint32_t Paste_Clipboard_PN(void* self); // 0x1401f6740
std::uint8_t Translate_Key_PN(std::uint32_t key,std::int32_t state); // 0x14020e030
void* Get_Glyph_PN(void* self,std::uint16_t character,std::int32_t* width); // 0x140270340
std::uintptr_t Resize_Small_Vector_PN(void* self,std::int8_t capacity); // 0x1403a59f0
std::uintptr_t Append_Small_Vector_PN(void* self,std::uint64_t value); // 0x14059ee20
std::uintptr_t Clear_Setup_Attachments_PN(void* self); // 0x1403be390
std::uintptr_t Clear_Formation_Secondary_PN(void* self); // 0x140410c60
std::uintptr_t Clear_Formation_Primary_PN(void* self); // 0x140410d80
std::uintptr_t Clear_Collision_Attachments_PN(void* self); // 0x140506f90
std::uintptr_t Clear_Path_Attachments_PN(void* self); // 0x1405a17f0
float Sort_Three_Collisions_PN(void* first,void* second,void* third); // 0x140503a30
void* Create_Build_Task_PN(void* self,void* a,void* b,void* c,std::uint32_t value,std::uint8_t flag); // 0x140524ee0
std::uintptr_t Copy_Lua_Tuples_PN(void*,void* first,void* last,void* destination); // 0x140582310
bool Capture_Object_Motion_PN(void* self,void* object,const std::uint32_t* start,const std::uint32_t* end); // 0x14059d120
void* Construct_Packet_Handler_PN(void* self,const char* name); // 0x1402053b0
std::uintptr_t Apply_Scaled_Player_Effect_PN(void* self,std::int32_t player,void* data,float first,float second,std::uint64_t extra); // 0x14035d080
std::uintptr_t Check_Mode_Filter_PN(void* self,void* rule,void* mode); // 0x14037c270
std::uintptr_t Restart_Camera_Shake_PN(void* self,std::int32_t duration); // 0x1404ab780
std::uintptr_t Destroy_Production_Data_PN(void* self); // 0x1405597e0
std::uintptr_t Move_Object_Owner_Lists_PN(void* self,void* object,std::int32_t owner); // 0x1402b3ac0
}
