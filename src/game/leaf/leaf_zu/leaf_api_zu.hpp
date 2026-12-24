#pragma once
#include <cstdint>
namespace leaf {
void Spawn_Indigenous_Owner_ZU(void* self, void* object); // 0x1405314f0
void Clear_Radioactive_Contamination_ZU(void* self, void* object, std::int32_t force); // 0x140712c60
bool Eliminate_Hero_ZU(void* self, void* object, void* target); // 0x1406f8c20
bool Infect_Target_ZU(void* self, void* object, void* target); // 0x1406cc640
bool Plant_Remote_Bomb_ZU(void* self, void* object, void* target); // 0x140719c90
std::uint8_t Restore_Unit_Modifiers_ZU(void* self,void* object,void* target); // 0x1406f4cf0
void Begin_Locomotor_Transition_ZU(void* self,std::int32_t kind); // 0x1405c9a80
bool Spawn_Buzz_Droids_ZU(void* self,void* object,void* target); // 0x14071c430
void* Spawn_Unteamed_Unit_ZU(void* unused,void* type,void* vector,void* source); // 0x1404b6e80
void Finish_Locomotor_Transition_ZU(void* self); // 0x14063d0a0
void Move_Selected_Objects_ZU(void* self,const void* point,std::uint8_t initialize); // 0x1407389a0
std::uintptr_t Remove_Duel_Target_ZU(void* self,void* object); // 0x1406ac940
}

namespace leaf {
void Remove_Named_Objects_ZU(void* self); // 0x1404612a0
void Update_Hardpoint_Repair_ZU(void* self); // 0x140387170
}

namespace leaf {
bool Spawn_Area_Bombs_ZU(void* self,void* source,const void* point); // 0x14071a650
}

namespace leaf {
void Notify_Object_Target_Event_ZU(void* self,void* other,void* target); // 0x1403a06a0
}

namespace leaf {
void* Create_AI_Player_ZU(void* owner,const void* name); // 0x1404aff90
}

namespace leaf {
std::uintptr_t Update_Selection_Drag_ZU(void* self,const void* point); // 0x140039540
}

namespace leaf {
void Spawn_Environment_Decorations_ZU(void* self); // 0x1403bc1c0
}

namespace leaf {
void Update_Target_Beams_ZU(void* self,void* object); // 0x14070cb90
}

namespace leaf {
bool Load_And_Cache_Script_ZU(void* self,const void* name,std::uint8_t reload,std::uint8_t direct); // 0x1405e7cb0
}

namespace leaf {
std::uintptr_t Update_Fleet_Panel_ZU(void* self); // 0x1403e83a0
}

namespace leaf {
bool Assassinate_Target_ZU(void* self,void* source,void* target,void* context); // 0x140702790
}

namespace leaf {
bool Neutralize_Hero_ZU(void* self,std::uint32_t sourceId,void* target); // 0x140616740
}

namespace leaf {
std::uint32_t Update_Capture_ZU(void* self,void* unused,std::int32_t frame); // 0x140501980
}

namespace leaf {
bool Load_Story_State_ZU(void* self,void* input); // 0x14052f0a0
}

namespace leaf {
void* Spawn_Projectile_ZU(void* self); // 0x14054ade0
}
