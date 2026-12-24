#pragma once
#include <cstdint>
namespace leaf {
void* Copy_Texture_Shader_Bindings_OZ(void* unused,void* begin,void* end,void* output); // 0x14014ec50
std::uint32_t Update_Hardware_Cursor_OZ(); // 0x140177540
void* alD3dTransitionEffectAlphaFade_Destroy_OZ(void* self); // 0x1401b2160
std::int32_t alD3dEffect_Find_Parameter_OZ(void* self,const char* name); // 0x1401b5640
std::uintptr_t GUIGadgetComboboxClass_Set_Alpha_OZ(void* self,float alpha); // 0x1401e9800
float GUIGadgetVScrollbarClass_Get_Fraction_OZ(void* self); // 0x1401ec690
void Audio_Set_Service_Preferences_OZ(std::uintptr_t unused1,std::uintptr_t unused2,std::uintptr_t unused3,std::int32_t first,std::int32_t second); // 0x14021d0f0
std::int32_t Audio_File_Seek_OZ(void* self,std::int32_t offset,std::uint32_t origin); // 0x14021d6e0
std::uintptr_t Shutdown_Symbols_OZ(); // 0x14023bb10
std::uintptr_t Update_Timer_Budget_OZ(void* self,std::uint32_t now); // 0x14023c3a0
void Destroy_Callback_Owner_OZ(void* self); // 0x14023c5a0
std::uintptr_t RadarMapClass_Set_Texture_OZ(void* self,void* texture); // 0x140269d50
std::uintptr_t DrawRectClass_Refresh_OZ(void* self); // 0x14026c7e0
std::uintptr_t DrawRectClass_Set_Alpha_OZ(void* self,float alpha); // 0x14026ca00
std::uintptr_t Destroy_Text_Record_OZ(void* self); // 0x14026cf20
void* TextureClass_Construct_OZ(void* self,void* resource); // 0x140271bb0
std::uintptr_t RtsSceneClass_Set_Camera_OZ(void* self,void* input); // 0x140276930
std::uint32_t Destroy_Nested_String_Vector_OZ(void* self); // 0x140326b80
std::uintptr_t GameObjectClass_Get_Render_Scene_OZ(void* self); // 0x140397680
std::uintptr_t Remove_Pending_Selection_OZ(void* self); // 0x1403dd680
std::uintptr_t LandMovementCoordinatorClass_Run_OZ(void* self); // 0x1404f8080
void* Create_Event_By_Type_OZ(void* unused,std::int32_t type); // 0x140512b50
void* Get_Combat_Target_OZ(void* self); // 0x14054c190
void* ActionDrivenHeroClashClass_Clear_Actions_OZ(void* self); // 0x1406aae00
}
