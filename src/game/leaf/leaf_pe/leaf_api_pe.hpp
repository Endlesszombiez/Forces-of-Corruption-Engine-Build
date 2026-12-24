#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Initialize_Main_Thread_PE(); // 0x140014fa0
void Register_Public_Lobby_PE(void* self); // 0x14006d140
bool alEmitter_Clear_PE(void* self); // 0x14013c6c0
std::uint32_t alD3dEffectInstance_Get_Parameter_Type_PE(void* self,std::int32_t index); // 0x14018b730
const char* alD3dEffectInstance_Get_Parameter_Name_PE(void* self,std::int32_t index); // 0x14018b770
std::uintptr_t alD3dEffectInstance_Set_Float_PE(void* self,std::int32_t index,float value); // 0x14018b840
std::uintptr_t alD3dEffectInstance_Set_Vector2_PE(void* self,std::int32_t index,const void* value); // 0x14018b880
std::uintptr_t alD3dEffectInstance_Set_Vector3_PE(void* self,std::int32_t index,const void* value); // 0x14018b8d0
std::uintptr_t alD3dEffectInstance_Set_Vector4_PE(void* self,std::int32_t index,const void* value); // 0x14018b920
std::uintptr_t alD3dEffectInstance_Set_Int_PE(void* self,std::int32_t index,const void* value); // 0x14018b970
std::uintptr_t alD3dEffectInstance_Set_Texture_PE(void* self,std::int32_t index,void* texture); // 0x14018b9c0
std::uintptr_t alD3dTransitionEffectLinearWipe_Set_Gradient_PE(void* self,void* texture); // 0x1401b1d20
bool DrawTextClass_Destroy_PE(void* self); // 0x14025b390
void* DrawTextClass_Delete_PE(void* self,std::uint32_t flags); // 0x14025b4e0
std::uintptr_t DrawRectClass_Set_Tint_PE(void* self,const void* color); // 0x14026c9a0
std::uintptr_t Destroy_Preview_Scene_PE(void* self); // 0x140271360
void* Find_Next_Mode_Object_PE(void* self); // 0x14028a890
std::uintptr_t Update_Mode_Elapsed_PE(void* self,float delta); // 0x14028c580
bool Has_Population_Headroom_PE(void* self,std::int32_t player,void* adjustment); // 0x1402b03e0
std::uintptr_t GameObjectClass_Disconnect_Garrison_PE(void* self); // 0x14038f770
std::uintptr_t ProjectileBehaviorClass_Remove_Render_Object_PE(void*,void* object); // 0x1404d0160
std::uintptr_t Destroy_Lua_Tuples_PE(void* begin,void* end); // 0x14056cf40
std::uintptr_t GalacticModeClass_Set_Camera_PE(void* self,void* camera); // 0x1404b32e0
std::uint32_t CompanyCombatantClass_Clear_Member_PE(void* self); // 0x1406cc0e0
std::uintptr_t Destroy_Waypoint_Holder_PE(void* self); // 0x140428680
} // namespace leaf
