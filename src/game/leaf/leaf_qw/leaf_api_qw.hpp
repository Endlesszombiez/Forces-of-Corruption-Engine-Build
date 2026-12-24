#pragma once
#include <cstdint>
namespace leaf {
std::uint64_t PlanetAITargetLocationClass_Find_Evaluator_QW(void* self); // 0x140665670
float CollisionClass_Get_Speed_QW(void*,void* object); // 0x1405c78e0
bool DepthBuffer_Create_Secondary_QW(void* self); // 0x140198bb0
void Forward_Global_Movement_QW(void*,float* position,float duration,float x,float y,float z,std::uint8_t polar,void* identity,std::uint8_t flag,std::uint8_t identityFlag); // 0x14044d0b0
std::uintptr_t GarrisonVehicleBehaviorClass_Stop_QW(void* self); // 0x140636090
void Scene_Assign_Reference_QW(void* self,void* object); // 0x1402681e0
std::uintptr_t ModelComponent_Query_QW(void* self); // 0x14034bef0
std::uintptr_t Restore_Cursor_QW(); // 0x1400c7610
std::uintptr_t Remove_Object_And_Clash_QW(void* self,void* object); // 0x1403b7a70
std::uintptr_t SteamFriends_Activate_Overlay_QW(void*,const void* text); // 0x140071f00
std::uintptr_t Detach_And_Release_QW(void* self,void* object); // 0x1401372c0
void* ContrastInstantiationMarshallerClass_Delete_QW(void* self,std::uint32_t flags); // 0x14072aa90
std::uintptr_t Dispatch_Track_QW(void* self,std::uintptr_t value,std::uintptr_t first,std::uintptr_t second); // 0x1402ff200
void* HeroClashInterface_Delete_QW(void* self,std::uint32_t flags); // 0x140724800
void Release_Owned_References_QW(void* self); // 0x14007d770
bool HackSuperWeaponAbilityClass_Can_Target_QW(void*,void* source,void* target); // 0x14061b9b0
void Remove_Build_Task_QW(void* self); // 0x140695560
void Update_Active_Cursor_QW(void* self,float elapsed); // 0x140262aa0
void* ThreadValue_Delete_QW(void* self,std::uint32_t flags); // 0x140254ae0
void* LuaDiscreteDistributionClass_Delete_QW(void* self,std::uint32_t flags); // 0x1406a3880
void Release_Secondary_References_QW(void** first,void** last); // 0x140366b40
void Clear_Global_Render_Objects_QW(); // 0x14044e530
void* TheShipNamesManagerClass_Delete_QW(void* self,std::uint32_t flags); // 0x1404e5ae0
}
