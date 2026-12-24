#pragma once
#include <cstdint>
#include <string>
namespace leaf {
std::uint64_t alHModel_Set_Child_Flag_NY(void* self,std::uint8_t flag); // 0x14012cf90
std::uintptr_t Append_Renderable_Reference_NY(void* self,void* object); // 0x140137070
void* Find_Scene_Child_NY(void* self); // 0x14013fee0
std::uintptr_t alLightSource_Detach_NY(void* self,void* scene); // 0x14014abb0
std::uint32_t Query_Renderable_Chain_NY(void*,void* chain,void* query); // 0x1401b3f80
std::uintptr_t Set_Gadget_Visible_NY(void* self,std::int32_t id,const std::string* name,std::uint8_t visible); // 0x1401c30d0
std::uintptr_t Set_Gadget_Text_NY(void* self,std::int32_t id,const std::string* name,void* text); // 0x1401c8ea0
void* Construct_Synchronized_Record_NY(void* self); // 0x1402096a0
std::uintptr_t LuaScriptWrapper_Invalidate_NY(void* self,void* signal); // 0x140258960
std::uintptr_t TextureRect_Align_Bottom_NY(void* self,float bottom); // 0x1402607d0
std::uintptr_t TextureRect_Align_Right_NY(void* self,float right); // 0x140260850
std::uintptr_t Detach_Animated_Resource_NY(void* self); // 0x140264f00
std::uintptr_t Render_Primary_Scenes_NY(); // 0x140271740
std::uintptr_t Render_Secondary_Scenes_NY(); // 0x1402717c0
std::uintptr_t Remove_Player_Object_NY(void* self,void* target); // 0x1402b6a20
std::uintptr_t Clear_Text_Crawl_Database_NY(void* self); // 0x14048a180
std::uintptr_t Execute_Special_Ability_NY(void* self,void* source,void* target,void* context,std::uint8_t* enabled); // 0x14048cc30
void* Resolve_Transport_Target_NY(void* self,void* target); // 0x140566aa0
void* Find_Object_Emitter_NY(void* self); // 0x1405ee500
void* AITargetLocationWrapper_Delete_NY(void* self,std::uint32_t flags); // 0x14060e020
std::uintptr_t AITargetLocationWrapper_Invalidate_NY(void* self,void* signal); // 0x14060e890
void* Create_Planet_Type_Evaluator_NY(void* type); // 0x140651140
bool Object_Evaluator_Remaining_Count_NY(void* self,void*,double* output); // 0x14065e900
}
