#pragma once
#include <cstdint>
namespace leaf {
void Update_Network_Load_Progress_MO(); // 0x1400cb1c0
void* Destroy_Particles_MO(void* self); // 0x14015e4f0
std::uintptr_t Save_Back_Buffer_MO(void* filename); // 0x140178d40
void* Create_Engine_Parameter_MO(void* context, void* parameter); // 0x1401b0980
void* Pop_Received_Packet_MO(void* self); // 0x140206200
void Resolve_Lua_Closure_Fixups_MO(); // 0x14024a3e0
std::uintptr_t LuaExternalFunction_Disconnect_MO(void* self); // 0x140259940
void* GameObject_Vector_Deleting_Destroy_MO(void* self, std::uint32_t flags); // 0x14035b160
bool Compare_Projected_Team_Positions_MO(void* left, void* right); // 0x1404207d0
void* Construct_Configuration_MO(void* self); // 0x140445180
void* StoryEvent_Vector_Deleting_Destroy_MO(void* self, std::uint32_t flags); // 0x1404509b0
void Decay_Visibility_MO(void* self, std::int32_t timestamp); // 0x1404c1670
void* FormationBlockStatus_Deleting_Destroy_MO(void* self, std::uint32_t flags); // 0x140511f10
std::uintptr_t FormationBlockStatus_Receive_Signal_MO(void* self, void* source, std::int32_t signal, void* data); // 0x1405123e0
std::uintptr_t TeamTargetingBehaviorClass_In_Range_MO(void* self, void* target, void* hardpoint); // 0x140567b40
std::uintptr_t TradeRouteLine_Set_Visible_MO(void* self, std::uint8_t visible); // 0x1405c30f0
void* GalacticGoalSystemClass_Find_Object_MO(void* self, void* target); // 0x1406b8590
std::uint8_t HeroProtectionAbilityClass_Apply_MO(void* self, void* source, void* target, void* first_owner, void* second_owner); // 0x140703550
std::uint8_t SiphonCreditsAbilityClass_Remove_MO(void* self, void* source, void* target); // 0x14070e940
}
