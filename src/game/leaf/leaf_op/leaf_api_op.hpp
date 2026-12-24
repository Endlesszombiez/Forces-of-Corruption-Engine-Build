#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Mark_Pending_OP(void* object); // 0x1400392d0
bool SteamAsyncSocketImpl_Packet_Available_OP(void* object,std::uint64_t* bytes); // 0x14006bec0
bool Steam_Set_Lobby_Data_OP(void*,std::uint64_t lobby,const void* key,const void* value); // 0x14006d7c0
bool Steam_Set_Lobby_Data_Alternate_OP(void* self,std::uint64_t lobby,const void* key,const void* value); // 0x1400733a0
std::int32_t Get_Back_Buffer_OP(std::uint32_t index,std::uint32_t type,void** output); // 0x1401771e0
std::uintptr_t alD3dTextureEffectParam_Set_Texture_OP(void* object,void* texture); // 0x14018cf60
std::int32_t Release_Render_Target_OP(void* object); // 0x140198320
std::int32_t Release_Depth_Surface_OP(void* object); // 0x140198b60
std::int32_t WinsockAsyncSocketImpl_Clear_Error_OP(void* object); // 0x1402271b0
std::uintptr_t Destroy_Lua_Pair_Range_OP(void*,void* first,void* last); // 0x14024c450
std::uintptr_t SceneClass_Set_Parent_OP(void* object,void* parent); // 0x140267f10
std::uintptr_t Detach_Scene_Model_OP(void* object); // 0x1402ff190
std::uintptr_t GameObject_Stop_Locomotor_OP(void* object); // 0x140391260
std::uintptr_t Reset_GUI_Component_OP(void* object); // 0x1403cec50
bool GameObject_Can_Move_OP(void* object); // 0x140509370
std::uintptr_t TradeRouteLineClass_Clear_Render_OP(void* object); // 0x1405c3080
std::uintptr_t Forward_Container_Locomotor_OP(void* object,void* target); // 0x1405c3c40
bool LandTeamInfantryLocomotorBehaviorClass_Has_Orders_OP(void* object,std::int32_t value); // 0x14062c980
std::uintptr_t Set_Plan_Behavior_OP(void* object,void* behavior); // 0x140693970
bool SpaceGoalSystemClass_Contains_Target_OP(void* object,void* target); // 0x1406b8900
std::uintptr_t SquadronCombatantClass_Set_Disabled_OP(void* object,std::uint8_t disabled); // 0x1406cbb30
void* Assign_Lua_Reference_OP(void* object,void* source); // 0x140254840
} // namespace leaf
