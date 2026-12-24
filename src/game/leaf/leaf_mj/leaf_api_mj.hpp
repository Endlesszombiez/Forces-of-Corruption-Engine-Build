#pragma once
#include <cstdint>
namespace leaf {
bool Remove_Emitter_By_Id_MJ(void* self, std::int32_t id); // 0x140143370
std::uintptr_t alD3dTerrainRender_Update_Region_MJ(void* self, std::int32_t x0, std::int32_t y0, std::int32_t x1, std::int32_t y1, std::uint8_t a, std::uint8_t b, std::uint8_t c); // 0x14018f960
bool Load_Emitter_Record_MJ(void* self, void* input); // 0x1401bae70
std::uintptr_t Remove_Packet_Magic_MJ(void* packet); // 0x140207860
bool Selection_Matches_Category_Limits_MJ(void* unused, void* input); // 0x140432c90
void Destroy_Hero_Clash_Type_MJ(void* self); // 0x140480a70
void Integrate_Speed_Profile_MJ(void* self, float time, float speed, float distance, std::uint32_t mode, float* outTime, float* outSpeed); // 0x140599170
float Team_Rear_Member_Speed_MJ(void* self); // 0x1405ab640
float CollisionClass_Crowd_Cost_MJ(void* self); // 0x1405c7700
void PlanetPerceptualEvaluatorClass_Gather_Nearby_MJ(void* self); // 0x140661890
void PlanetForcePerceptualEvaluatorClass_Gather_Nearby_MJ(void* self); // 0x1406ddca0
std::uint32_t TacticalUnitAITargetLocationClass_Load_MJ(void* self, void* input); // 0x140724d60
} // namespace leaf
