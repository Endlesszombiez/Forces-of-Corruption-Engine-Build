#pragma once
#include <cstdint>
namespace leaf {
void Set_Hardpoint_Disabled_ZW(void* self, std::uint8_t disabled); // 0x140387d10
void Preview_Selection_Placement_ZW(void* self, std::uint64_t key, const float* screen); // 0x1403beb30
void Commit_Selection_Placement_ZW(void* self, std::uint64_t key, const float* screen); // 0x1403bec30
void Reset_Command_Mode_ZW(void* self); // 0x1400370d0
void Cleanup_Space_Retreat_ZW(void* self); // 0x1405335f0
void Apply_Shield_Regeneration_ZW(void* self, void* object); // 0x140549250
void Move_Group_To_Target_ZW(void* self); // 0x1403b0040
bool Attack_With_Movement_Group_ZW(void* unused, void* object, void* target); // 0x14062b270
void Cleanup_Land_Retreat_ZW(void* self); // 0x140535900
void* Spawn_Near_Object_ZW(void* self, void* object, std::uint8_t override_position, const float* origin); // 0x140531b60
std::uint8_t Apply_Combat_Bonuses_ZW(void* self, void* source, void* target); // 0x1406f42d0
void Restore_Fighter_Locomotion_ZW(void* self); // 0x1405c9800
void Restore_Locomotion_From_State_ZW(void* self, void* state); // 0x140624dc0
}

namespace leaf {
void Advance_Retreat_Visibility_ZW(void* self, std::int32_t step);
void Advance_Retreat_Sound_ZW(void* self);
bool Update_Space_Retreat_ZW(void* self, std::int32_t step); // 0x140533ac0
void Cleanup_Destroyed_Objects_ZW(void* self); // 0x1402b5360
}

namespace leaf {
void Approach_Garrison_ZW(void* self); // 0x140443700
std::uint32_t Update_Garrison_State_ZW(void* self, void* object, std::uint32_t frame); // 0x140443ff0
}

namespace leaf {
void Create_Persisted_Tactical_Object_ZW(void* self, void* object); // 0x14042d8b0
}

namespace leaf {
void Load_Contrast_Definitions_ZW(std::uint64_t* minimum, std::uint64_t* maximum, void* output); // 0x1405f2b80
}

namespace leaf {
void Remove_Object_Effect_And_Resources_ZW(void* self, void* object, void* target); // 0x140717f70
}

namespace leaf {
bool Deploy_Objects_At_Bones_ZW(void* self, void* object); // 0x140590730
}

namespace leaf {
void Update_Pursuit_Formation_ZW(void* self); // 0x1404f6470
}

namespace leaf {
void* Create_Galactic_Fleet_ZW(void* self, void* type, std::int32_t owner, void* position, void* planet); // 0x140400650
}

namespace leaf {
void Update_Production_Queues_ZW(void* self); // 0x140498170
}

namespace leaf {
void Update_Special_Weapon_Aura_ZW(void* self); // 0x14061bec0
}

namespace leaf {
void Create_Starting_Skirmish_Forces_ZW(void* self, std::int32_t player, std::uint8_t team_markers); // 0x1402a4fc0
}
namespace leaf { bool Regroup_Deployment_ZW(void* behavior, void* animated_object); } // 0x14058fb80
namespace leaf { bool Load_Directory_Plan_ZW(void* manager,const void* name,std::uint8_t force,bool space); }
namespace leaf { bool Load_Plan_Definition_ZW(void* manager, const void* name, std::uint8_t force); } // 0x1404e7170
