#pragma once
#include <cstdint>
namespace leaf {
void Update_Object_Target_Effects_Thunk_AAL(void* self); // 0x140298310
void Advance_Area_Damage_Radius_AAL(void* self,void* object); // 0x1406fef80
std::uintptr_t Deployment_Receive_Signal_AAL(void* self,void* generator,std::uint32_t signal,std::uintptr_t data); // 0x140591900
std::uint32_t Load_Modifier_State_AAL(void* self,void* reader); // 0x140690690
bool Apply_Modifier_To_Target_AAL(void* self,void* object,void* target,std::uintptr_t pass_r9); // 0x140706320
void Update_Charged_Effect_AAL(void* self,void* object); // 0x14071c190
void Select_Campaign_Object_AAL(void* self); // 0x1403e48a0
}
namespace leaf {
void Eject_Requested_Garrison_AAL(void* self); // 0x140440b10
double Measure_Render_Effect_Precise_AAL(void* self,void* argument,void* provider,std::int32_t index);
std::uint32_t Measure_Render_Effect_AAL(void* self,void* argument,void* provider,std::int32_t index); // 0x140184980
void Build_Preview_Scene_AAL(void* self); // 0x1403bc590
bool Pick_Campaign_Star_Base_AAL(void* self); // 0x1403cb4a0
}
namespace leaf {
std::uint32_t Deactivate_Player_AAL(void* self,void* object,std::uint8_t allow_ai); // 0x1402940c0
bool Purchase_Production_Entry_AAL(void* entry,float cost,float delay,std::uint32_t payer,void* object,std::uint8_t free); // 0x1405b21a0
void Spawn_Squadron_Team_AAL(void* self,void* object); // 0x140531eb0
void Create_Sandbox_Subplot_AAL(void* self,void* opponent); // 0x140329530
}
namespace leaf {
std::uint32_t Update_Deployment_AAL(void* self,void* object,std::int32_t frame); // 0x140591a90
std::uintptr_t Update_Hero_Clash_State_AAL(void* self,std::int32_t frame,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1406acc30
void Update_Battle_Retreat_AAL(void* self,std::int32_t frame); // 0x1405337c0
bool Update_Formation_Order_AAL(void* self); // 0x140423760
}
namespace leaf {
std::int32_t Fill_Squadron_From_Donors_AAL(void* target,void* fleet,void** candidates,std::int32_t count);
void Consolidate_Fleet_Squadrons_AAL(void* registry,std::uintptr_t unused,void* planet); // 0x1402b4660
void Prepare_Persistent_Battle_Units_AAL(void* self,std::uint8_t humans_only,void* preferred_type); // 0x1402bc6a0
}
namespace leaf {
std::uint32_t Start_Fleet_Journey_AAL(void* self,void* object,void* destination); // 0x140431c80
}

namespace leaf {
void Spawn_Deployment_Objects_AAL(void* self); // 0x140644330
}
