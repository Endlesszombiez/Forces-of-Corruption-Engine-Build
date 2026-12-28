#pragma once
#include <cstdint>
namespace leaf {
void GalacticTaskForceClass_Update_AAC(void* self,float fraction); // 0x1406d0320
void Update_Mode_And_Camera_AAC(void* self,float delta); // 0x1404b2c00
void Submit_Selection_Event_AAC(void* self); // 0x14003e1a0
void* Return_Movement_Flag_AAC(void* self); // 0x1406b04a0
bool Remove_Object_And_Clear_Target_AAC(void* self,void* object,void* target); // 0x140717c70
void Remove_Transport_Member_AAC(void* self,void* owner,void* member); // 0x1404f3fd0
void Close_Campaign_Modal_AAC(void* self); // 0x1403ce970
void Reload_Type_Script_AAC(void* self,std::uint8_t discard); // 0x140375040
void Damage_Team_And_Owner_AAC(void* self,std::uint32_t cause,float amount,void* source); // 0x1406cc150
std::uint32_t TeamLocomotorBehaviorClass_Stop_AAC(void* self,void* object,std::uint32_t frame); // 0x140630210
void Reset_Tactical_Panel_AAC(void* self); // 0x1402f8ff0
void Attach_Movement_Hop_AAC(void* self,void* value,void* first,void* second,std::uint32_t flags); // 0x1406af230
}
namespace leaf {
void Execute_Garrison_Event_AAC(void* self); // 0x1403ad620
void Execute_Move_Event_AAC(void* self); // 0x1403ae090
bool Move_Squad_To_Point_AAC(void* self,const float* point); // 0x1406218f0
std::int32_t Execute_Matching_Abilities_AAC(void* self,std::int32_t id,void* target,void* context,std::uint8_t* enabled,std::uint8_t all); // 0x14037b580
bool Load_Behavior_Script_AAC(void* self,const void* name,std::uint8_t fresh,std::uint8_t discard); // 0x14052e4f0
}
namespace leaf {
bool Advance_Travel_State_AAC(void* self,void* data,std::uint32_t* result); // 0x1406269f0
bool Remove_Attached_Ability_AAC(void* self,void* source,void* target); // 0x1406f80d0
void ArcSweepAbilityClass_Update_AAC(void* self,void* object); // 0x1406eeff0
}
namespace leaf {
void Publish_Frame_Checksum_AAC(void* self); // 0x14027cb70
bool Emit_Terrain_Impact_AAC(void* self,const float* matrix); // 0x1405edab0
}
namespace leaf {
// A starbase changes planetary state without creating a separate game object.
struct Construction_Result_AAC {
    void* Object;
    bool Starbase_Applied;
};
Construction_Result_AAC Construct_Galactic_Type_AAC(void* self,void* input,void* planet,std::int32_t player);
void* Create_Constructed_Object_AAC(void* self,void* input,void* planet,std::int32_t player); // 0x140400b40
void Damage_And_Emit_Surface_Effect_AAC(void* unused,void* object,void* source,float damage); // 0x140436920
}
namespace leaf {
std::uint32_t Update_Firing_Behavior_AAC(void* self,void* object,std::uint32_t frame); // 0x14054d090
}
namespace leaf {
std::uint32_t Load_Saved_Script_State_AAC(void* self,void* reader); // 0x1404d3d10
}
namespace leaf {
std::uint32_t Group_Movement_Formations_AAC(void* self,void* order,void* output,void* excluded,std::uint8_t stagger); // 0x14043c1b0
}
