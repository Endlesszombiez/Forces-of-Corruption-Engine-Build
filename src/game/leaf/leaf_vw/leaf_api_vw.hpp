#pragma once
#include <cstdint>
namespace leaf {
void Clear_Effect_VW(void* self); // 0x140598f20
void Release_Connection_Pair_VW(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14006a3f0
bool Can_Use_Owner_Action_VW(void* self,void* owner,void* target); // 0x140711590
void Push_Script_Vector_VW(void* state,void* input); // 0x140247310
void Print_Budget_Bindings_VW(void* self,void* input); // 0x1406509f0
void Print_Goal_Bindings_VW(void* self,void* input); // 0x1406d3790
void Print_Script_Bindings_VW(void* self,void* input); // 0x140734870
void* Construct_Decal_FX_VW(void* self,void* cursor); // 0x1405f04d0
void Sort_By_Distance_VW(void** first,void** last,std::int64_t budget,const float* point); // 0x1403c5b20
void Query_Spatial_Bounds_VW(void* self,const void* box); // 0x14020e780
void Clear_Shadow_Registry_VW(void* self); // 0x140427fc0
void Build_Path_Points_VW(void* self,void* output); // 0x1405a3ba0
bool Activate_Object_Action_VW(void* self,std::uint8_t check); // 0x1403a1ce0
std::uint32_t Refresh_Nearby_Abilities_VW(void* self,void* object,std::int32_t frame); // 0x140636260
bool Advance_Pair_Action_VW(void* self); // 0x140684450
bool Matches_Type_Filter_VW(void* self,void* owner,void* target); // 0x140452510
void Discover_Nearby_Objects_VW(void* self,void* object); // 0x1406f6e30
std::uint32_t Load_Weighted_Values_VW(void* self,void* reader); // 0x1405f4870
bool Dispatch_Hierarchy_Events_VW(void* self,void* object,void* argument); // 0x1402e5c20
bool Initialize_Network_Mode_VW(std::int32_t mode,std::uint16_t port); // 0x14002d640
void Clear_UI_Resources_VW(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1402fc390
void Copy_Art_VW(const void* source,const void* destination,std::uint8_t queue); // 0x1401bc6c0
std::uint32_t Compute_XML_Checksum_VW(); // 0x14004e480
}
