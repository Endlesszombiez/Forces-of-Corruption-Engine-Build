#pragma once
#include <cstdint>
namespace leaf {
void Set_Weather_Source_ZT(void* self, void* source); // 0x14046a2f0
bool Initialize_Render_Window_ZT(void* window); // 0x14013efd0
std::uint32_t Save_Production_System_ZT(void* self, void* writer); // 0x1406bb440
void Attach_Locomotor_With_Destination_ZT(void* self, void* object); // 0x140625090
}
namespace leaf {
void Separate_Object_Pair_ZT(void* self); // 0x1406abde0
bool Check_Queued_Movement_ZT(void* self, void* target, void* argument); // 0x14042d2a0
}
namespace leaf {
void Issue_Degenerate_Move_ZT(void* self); // 0x1404f7360
}
namespace leaf {
void Update_Galaxy_Connection_ZT(void* self, void* object); // 0x140717d60
void Apply_Ion_Stun_ZT(void* self, void* object, void* type); // 0x14062b920
}
namespace leaf {
void Find_And_Queue_Ring_Position_ZT(void* self); // 0x140640880
}
namespace leaf {
void Destroy_Object_And_Refund_ZT(void* self); // 0x1405327a0
void Spawn_Command_Object_ZT(void* self); // 0x140436540
}
namespace leaf {
void Process_Deferred_Spawns_ZT(void* registry, void* owner); // 0x1402afdb0
bool Begin_Transport_Landing_ZT(void* self, void* state, std::uint32_t* result); // 0x1405cd010
}
namespace leaf {
void Finish_Transport_Landing_ZT(void* self, void* state); // 0x140642c70
void Move_To_Nearest_Targets_ZT(void* self); // 0x1405355d0
}

namespace leaf {
void Update_Animation_Command_ZT(void* self,void* object); // 0x1406cc8d0
}

namespace leaf {
std::uint8_t Render_Cube_Faces_ZT(void* target,void* depth,void* scene,const float* position); // 0x140181db0
}

namespace leaf {
void Handle_Command_Signal_ZT(void* self,void* source,std::int32_t signal); // 0x1404d4aa0
}

namespace leaf {
std::uint8_t Begin_Special_Ability_ZT(void* self,void* object,void* source,void* target); // 0x140704b50
}

namespace leaf {
void Clear_Resource_Manager_ZT(void* self); // 0x140030770
}

namespace leaf {
std::uint8_t Move_Around_Collision_ZT(void* self); // 0x1406859a0
}

namespace leaf {
void Update_Object_Connections_ZT(void* self,void* input); // 0x140701c10
}

namespace leaf {
void Refresh_Text_Id_List_ZT(); // 0x140121940
}

namespace leaf {
std::uint8_t Perform_Black_Market_Action_ZT(void* self,void* object,void* reference); // 0x14061a4a0
}

namespace leaf {
void Arrange_Attacker_Entry_ZT(void* self); // 0x140534110
}

namespace leaf {
void Take_Damage_ZT(void* self,std::uint32_t cause,float amount,void* source,const char* targetName,std::uint8_t* shieldHit,float* hullScale,std::uint8_t distributed,std::uint8_t raw,std::uint32_t variant,std::int32_t damageGroup,void* outputName,std::uint8_t explicitTarget,std::uint8_t* blocked); // 0x1403a9e30
}
