#pragma once
#include <cstdint>
namespace leaf {
bool MoveActionClass_Begin_ZY(void* self); // 0x1405ea820
bool RadioactiveContaminateAbilityClass_Reset_ZY(void* self, void* object, void* context); // 0x1407127e0
void TeamLocomotorBehaviorClass_Stop_ZY(void* self, std::uint8_t flag); // 0x14062f800
}
namespace leaf {
bool SummonAbilityClass_Activate_ZY(void* self, void* object, void* target); // 0x14071cde0
void SummonAbilityClass_Target_Removed_ZY(void* self, void* object, void* target); // 0x14071de50
}
namespace leaf {
void* Create_Galactic_Fleet_ZY(void* unused, std::int32_t owner); // 0x14029e740
void Select_Automatic_Graphics_Detail_ZY(std::uint8_t changeDisplay); // 0x14025db90
}
namespace leaf {
void SpaceModeClass_Create_Backgrounds_ZY(void* self); // 0x1404d98c0
void Remove_Object_From_Timed_Triggers_ZY(void* self, void* removed); // 0x140492910
}
namespace leaf {
std::uint32_t Choose_Potential_Plan_ZY(void* self, void* context); // 0x1406bae50
}
namespace leaf {
bool FreeStore_Load_Script_ZY(void* self, const char* filename, std::uint8_t create); // 0x1404d31e0
}
namespace leaf {
void TeamLocomotorBehaviorClass_Finish_Stop_ZY(void* self); // 0x140630390
void Issue_Attack_Order_To_Members_ZY(void* self, void* target, std::uint8_t refresh); // 0x14073c140
}
namespace leaf {
void Dispatch_Movement_Order_ZY(void* self, void* input, const float* destination, void* order, std::uint8_t stop, std::uint8_t skipState); // 0x1402a8240
}
namespace leaf {
bool Place_Named_Terrain_Effect_ZY(void* self, const float* matrix, std::int32_t index); // 0x1405ede70
}
namespace leaf {
void GrenadeAttackAbilityClass_Update_ZY(void* self, void* object); // 0x140700d00
}
namespace leaf {
void Spawn_Type_At_Screen_ZY(void* self); // 0x140038970
}
namespace leaf {
bool Complete_Slice_Action_ZY(void* self,std::uint8_t advance,std::int32_t id,float effort,void* context); // 0x140619160
}
namespace leaf {
void Spawn_Map_Indicator_ZY(void* self,const float* point,std::uint8_t removePrevious,std::uint8_t alternate,std::uint8_t special); // 0x1400418b0
}
namespace leaf {
void Combine_Objects_ZY(void* self,void* objects,void* geometry,void* type,std::int32_t owner,std::uint8_t mergeFlag,std::uint8_t retainAttachment); // 0x14029efe0
}
namespace leaf {
void Submit_Selection_Move_ZY(void* self,void* input,std::uint8_t playSound); // 0x14003bd20
}
namespace leaf {
void Spawn_Object_Transition_Effects_ZY(void* self,void* input,std::int32_t mode); // 0x14058cf90
}
namespace leaf {
bool Start_Tactical_Construction_ZY(void* self,void* input,void* requestedType,std::int32_t owner,std::uint8_t charge,std::uint8_t playSound); // 0x14042dbd0
}
namespace leaf {
std::uint32_t Populate_Ground_Detail_ZY(void* self,std::int32_t index,void* control); // 0x1402f25a0
}
namespace leaf {
std::uint32_t Load_Object_Core_ZY(void* self,void* reader,std::uint8_t compact,std::uint8_t updateTransform); // 0x14039ce40
}
namespace leaf {
void* Create_Ground_Company_ZY(void* self,void* input,void* planet,std::int32_t owner); // 0x140400f30
}
namespace leaf {
void Update_Production_Spawns_ZY(void* self,void* input); // 0x140593960
}
namespace leaf {
void Update_Movement_Coordinator_ZY(void* self); // 0x1404192b0
}
namespace leaf {
std::uint8_t Activate_Troop_Groups_ZY(void* self,void* object); // 0x140590bb0
}
