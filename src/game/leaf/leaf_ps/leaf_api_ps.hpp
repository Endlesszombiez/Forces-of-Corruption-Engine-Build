#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Request_Lobby_List_PS(void* self); // 0x14006d090
void* Copy_Texture_For_Format_PS(void* source,std::uint32_t format); // 0x14013e250
std::uintptr_t Finish_Water_Effect_PS(void* self); // 0x1401938a0
void* Get_Render_Target_Surface_PS(void* self,std::uint32_t face); // 0x1401984c0
std::uint32_t Create_Depth_Surface_PS(void* self); // 0x140198c00
void* Construct_Linear_Wipe_PS(void* self); // 0x1401b1b10
std::uint32_t Run_Art_Process_PS(const char* command); // 0x1401bdd40
std::uintptr_t Load_Uniscribe_PS(); // 0x1401d25b0
std::uintptr_t Register_Lua_Wrapper_PS(void* self); // 0x1402577e0
std::uintptr_t Refresh_Cursor_PS(void* self); // 0x140262af0
std::uint32_t Primitive_Has_Color_PS(void* self); // 0x14026efa0
float Acceleration_Time_PS(void* self,void* object); // 0x140371840
float Scaled_Movement_Speed_PS(void* self,void* object); // 0x140372fe0
float Turn_Time_PS(void* self,void* object); // 0x140374bd0
std::uint32_t LandMode_Query_Terrain_PS(void* self,void* object,const float* matrix); // 0x1403b88f0
std::uintptr_t Register_AI_Target_Wrapper_PS(void* self); // 0x14060df90
bool CompanyCombatant_Is_Active_PS(void* self); // 0x1406cc030
std::uintptr_t Request_Subscribed_UGC_PS(void* self); // 0x1400791b0
std::uint32_t Shutdown_D3d_Effects_PS(); // 0x14018a110
std::uintptr_t ButtonComponent_Destroy_PS(void* self); // 0x14034a790
void Broadcast_Copied_Packet_PS(void*,void* packet,std::uint8_t reliable); // 0x1403b07a0
void* Delete_Path_Entry_PS(void* self,std::uint32_t flags); // 0x1404eabd0
std::uintptr_t Clear_AI_Plan_Display_PS(void*,void* object); // 0x140716640
std::uintptr_t Clear_AI_Plan_Model_PS(void*,void* object); // 0x1407194b0
std::uintptr_t Sort_Three_Targets_PS(void* first,void* middle,void* last,std::uint32_t(*compare)(void*,void*)); // 0x140720560
std::uintptr_t Clear_AutoResolve_References_PS(void* self); // 0x14060b7f0
}
