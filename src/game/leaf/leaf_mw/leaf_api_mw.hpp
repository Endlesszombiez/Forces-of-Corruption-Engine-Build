#pragma once
#include <cstdint>

namespace leaf {
std::uintptr_t Compile_Effect_File_MW(const char* source,const char* destination); // 0x14018ab60
void* alD3dTransitionEffectLinearWipe_Delete_MW(void* self,std::uint32_t flags); // 0x1401b2580
std::uintptr_t GUIGadgetTrackbarSliderClass_Reset_Color_MW(void* self); // 0x1401d60f0
std::uintptr_t GUIGadgetVScrollbarClass_Set_Visible_MW(void* self,std::uint8_t visible); // 0x1401ed700
std::uintptr_t GUIGadgetPushbuttonClass_Refresh_MW(void* self); // 0x1401ef4a0
std::uintptr_t GUIGadgetRadiobuttonClass_Set_Visible_MW(void* self,std::uint8_t visible); // 0x1401f1fb0
std::uint32_t Key_To_Unicode_MW(std::uint32_t key,std::int32_t state,void* layout); // 0x14020e1c0
bool Queue_Completed_Packet_MW(void* self,void* packet); // 0x14023d1b0
std::uint32_t LuaScriptClass_Equals_MW(void* self,void* value); // 0x140245b90
std::uintptr_t DrawRectClass_Set_Size_MW(void* self,float width,float height); // 0x14026ca70
void* String_DynamicVector_Delete_MW(void* self,std::uint32_t flags); // 0x140326200
bool IconComponentClass_Set_Texture_MW(void* self,void** texture,const float* color); // 0x140351bb0
std::uintptr_t Initialize_Render_Targets_MW(); // 0x14035c9c0
void* HardPointClass_Delete_MW(void* self,std::uint32_t flags); // 0x140381c20
bool TacticalAIManagerClass_Create_Products_MW(void* self,std::int32_t mode,void* owner); // 0x1405f55f0
std::uint32_t TeamLocomotorBehaviorClass_All_Ready_MW(void* self); // 0x14062fc70
std::uintptr_t TeamLocomotorBehaviorClass_Pop_Queued_MW(void* self,std::int32_t marker); // 0x14062fd50
std::uint32_t TeamLocomotorBehaviorClass_All_Enabled_MW(void* self); // 0x1406305a0
bool CombatantBehaviorClass_Has_Active_Member_MW(void* self); // 0x140638430
std::uintptr_t Remove_Object_From_Influence_Grid_MW(void* self,void* object); // 0x140658930
}
