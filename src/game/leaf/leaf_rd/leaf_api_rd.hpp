#pragma once
#include <cstdint>
#include <string>
namespace leaf {
std::uintptr_t ShellComponent_Release_Track_RD(void* self); // 0x140354ee0
void* GalacticStealthAbility_Delete_RD(void* self,std::uint32_t flags); // 0x1406ff200
void* MainLogWindow_Delete_RD(void* self,std::uint32_t flags); // 0x140530c10
std::uintptr_t Drain_Membership_Objects_RD(void* self); // 0x14019dbb0
std::uintptr_t DebugWindowManager_Close_RD(void* self); // 0x14047fd90
void* MovementClassManager_Delete_RD(void* self,std::uint32_t flags); // 0x140477980
void Destroy_Texture_Records_RD(void* unused,void* first,void* last); // 0x14014ec00
std::uint32_t FighterLocomotor_Attach_RD(void* self,void* object); // 0x1405cafc0
void* SystemSpyAbility_Delete_RD(void* self,std::uint32_t flags); // 0x14070f440
float SimpleSpace_Movement_Factor_RD(void* self); // 0x140625040
std::uintptr_t Invoke_Named_Control_Slot12_RD(void* self,std::int32_t id,const std::string* name); // 0x1401c29e0
std::uintptr_t SteamFriends_Set_Played_With_RD(std::uintptr_t initial,const std::uint64_t* id); // 0x14006c5d0
bool FighterLocomotor_Set_Direction_RD(void* self,const void* direction); // 0x1405cb490
void Replace_Render_Child_RD(void* self,std::int32_t index,void* object); // 0x14014d300
void* FoggedPlanetUnitEvaluator_Delete_RD(void* self,std::uint32_t flags); // 0x140659f00
std::uintptr_t Query_Gated_Renderable_RD(void* self,void* argument); // 0x140265fd0
std::uintptr_t AbilityBlockStatus_Detach_RD(void* self,void* sender); // 0x1406ae4f0
std::uintptr_t Steam_Lobby_Joined_RD(void* self,const void* result,std::uint8_t failed); // 0x140072b60
void* DebugWindowManager_Delete_RD(void* self,std::uint32_t flags); // 0x14047fb60
std::uintptr_t Destroy_Marshaller_Record_RD(void* self); // 0x1407294d0
std::uintptr_t Validate_Activation_Ranges_RD(void* self); // 0x1405b1070
void* BountyOnFactionAbility_Delete_RD(void* self,std::uint32_t flags); // 0x1406f1a20
}
