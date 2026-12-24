#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Forward_Activation_AAF(std::uintptr_t action); // 0x14013ef50
void Ensure_Contrast_Definitions_AAF(); // 0x1405f2b50
void Advance_Frame_Time_AAF(); // 0x14013ce50
bool Remove_Ability_And_Loop_Audio_AAF(void* self, void* object, void* target); // 0x1406f9dc0
void Start_Event_Construction_AAF(void* self); // 0x1405d78a0
void End_Light_Effect_AAF(void* self, void* object); // 0x14063ee80
bool Spawn_Named_Projectile_AAF(void* self, void* source, void* target); // 0x14071a200
std::uint32_t Execute_Ability_With_Objects_AAF(void* self, void* object, void* target, const void* objects); // 0x14071f2e0
}
namespace leaf {
bool Begin_Object_Pair_AAF(void* self, const void* objects); // 0x1406ac780
void Update_Move_Progress_AAF(void* self); // 0x1405eaab0
bool Begin_Move_Command_AAF(void* self, void* source, void* target, const void* objects); // 0x1405e9ce0
}
namespace leaf {
bool Remove_Contained_Unit_AAF(void* self,void* object,void* members,void* source,std::int32_t category); // 0x1404bb4a0
void Update_Formations_AAF(void* self); // 0x140426eb0
bool Spawn_Radial_Projectiles_AAF(void* self,void* object); // 0x140718ad0
bool Clear_Deployment_AAF(void* self,void* object); // 0x14058f890
void Recompute_Group_Path_AAF(void* self,std::uint8_t refresh); // 0x14073bc50
}
namespace leaf {
void Update_State_Ribbon_AAF(void* self,void** ribbon,const float* point,std::int32_t state,void* terrain); // 0x1405f03a0
void Clear_Modal_State_AAF(void* self); // 0x14044b130
void Update_Mode_Camera_AAF(void* self,float delta); // 0x1404d9110
}
namespace leaf {
void Remove_Fleet_Contained_Object_AAF(void* self,void* source,void* object); // 0x140434d30
void Remove_Spawned_Effect_AAF(void* self,void* source,void* target); // 0x14071dff0
}
namespace leaf {
std::uint32_t Update_Perception_Grid_AAF(void* self,void* object,std::int32_t frame); // 0x1404f6070
bool Update_Path_Movement_AAF(void* self); // 0x1406420e0
}
namespace leaf {
bool Deflect_Projectile_AAF(void* self,void* source,void* target); // 0x140709c90
}
namespace leaf {
void Update_Consume_Ability_AAF(void* self,void* object); // 0x1406f8260
}
namespace leaf {
void Update_State_Effects_AAF(void* self,void* object,std::uint32_t desired); // 0x1405ee820
}
namespace leaf {
void Update_Planetary_Bombardment_AAF(void* self,std::uint32_t time); // 0x14052a110
}
namespace leaf {
bool Fire_Weapon_At_Object_AAF(void* self,void* object,void* hardpoint); // 0x1403825b0
}
