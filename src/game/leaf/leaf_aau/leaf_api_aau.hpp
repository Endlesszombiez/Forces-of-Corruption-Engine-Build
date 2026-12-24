#pragma once
#include <cstdint>
namespace leaf {
double Benchmark_Fill_Rate_Forward_AAU(); // 0x14013f3f0
void TransportLandingBehaviorClass_Cancel_AAU(void* self); // 0x1406442d0
bool ConcentrateFireAttackAbilityClass_Activate_AAU(void* self,void* object,void* target); // 0x1406f5370
bool GalacticModeClass_Initialize_AAU(void* self,std::int32_t mode,std::int32_t tactical); // 0x1404b21f0
void Update_Hardpoint_AAU(void* self,std::uint32_t frame); // 0x140387010
void BaseCombatantClass_Update_Level_AAU(void* self,std::uintptr_t unused,float elapsed); // 0x1406cb930
std::uintptr_t TerrainCollisionClass_Start_AAU(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140687ff0
}
namespace leaf {
void ModeClass_Clear_Resources_AAU(void* self); // 0x140365300
std::uintptr_t Start_Hyperspace_AAU(void* self,std::uint32_t destination,std::uint8_t skipSpecial); // 0x14039f580
std::uint32_t Update_Infection_AAU(void* self,void* object,std::uint32_t frame); // 0x140636e80
void Update_Projectile_Ability_AAU(void* self,void* object); // 0x140707190
}
namespace leaf {
void Benchmark_Render_Effects_AAU(double* results); // 0x140182680
std::uint32_t SquadronSpawner_Update_AAU(void* self,void* object,std::uint32_t frame); // 0x140531760
void Prune_Instantiated_Goals_AAU(void* self,std::int32_t key,void* budget); // 0x140722a30
}
namespace leaf {
void PlanetaryBehavior_Fixup_AAU(void* self,void* object); // 0x1403f8100
void ReinforcementEvent_Execute_AAU(void* self); // 0x140403cb0
void Refresh_Objects_In_Dependency_Order_AAU(void* self); // 0x1402b5660
}
namespace leaf {
std::int32_t Fill_Transport_From_Donors_AAU(void* transport,void* owner,void* definition,
                                            void** donors,std::int32_t size);
void Rebalance_Transport_Groups_AAU(void* self); // 0x1402b3e90
}

namespace leaf {
void Update_Ability_Ray_AAU(void* self,void* target,void* endpoint); // 0x140715a70
void Update_Energy_Weapon_Line_AAU(void* self,void* target,void* endpoint,void* endpointObject); // 0x1406fa340
}

namespace leaf {
void* Place_Task_Reinforcements_AAU(void* self,std::uintptr_t pass_rdx,const float* position,float distance); // 0x1406ee010
}

namespace leaf {
void FleetManagementEvent_Execute_AAU(void* self); // 0x1405af260
}

namespace leaf {
std::uint8_t Load_Story_Manager_AAU(void* self,void* input); // 0x140328a70
}

namespace leaf {
std::uint8_t Load_Mode_Manager_AAU(void* self,void* input,std::uint8_t loading,std::uint32_t options,std::uint32_t flags); // 0x14028b080
}
