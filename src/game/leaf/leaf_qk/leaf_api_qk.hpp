#pragma once
#include <cstdint>
namespace leaf {
void* Construct_Weather_State_QK(void* self); // 0x1403227b0
std::uint32_t Increment_Story_Flag_QK(const char* name,std::int32_t delta); // 0x1403285a0
void Rehash_Unsigned_Dword_Nodes_QK(void* self,std::uint64_t requested); // 0x14032f610
void* Insert_Moved_String_Word_QK(void* self,void* result,void* value); // 0x14032fd50
void* Insert_Copied_String_Dword_QK(void* self,void* result,const void* value); // 0x140341320
void* Insert_Integer_String_QK(void* self,void* result,const void* value); // 0x140341550
void Update_Radar_Bounds_QK(void* self,const float* lower,const float* upper); // 0x140358cd0
void* Select_Weighted_Record_QK(void* self,void* output); // 0x140378b70
void* Construct_Tactical_Combatant_Data_QK(void* self); // 0x140380540
void Recompute_Hardpoint_Weight_QK(void* self); // 0x140384740
void* Construct_Game_Object_QK(void* self,void* mode); // 0x140388720
void* Ensure_Planetary_Data_QK(void* self); // 0x140390bc0
void Remove_Hardpoint_Model_QK(void* self,std::int32_t index); // 0x1403a5700
void* Find_Object_For_Owner_QK(void* self,void* source,std::int32_t owner); // 0x1403f7f20
void* Relocate_Triples_QK(void* self,std::int32_t destination,std::int32_t source,std::int32_t count); // 0x140405550
void* Insert_Integer_Dword_QK(void* self,void* result,const void* value); // 0x14040bd20
void Destroy_Formation_QK(void* self); // 0x14040d940
float Formation_Radius_QK(void* self); // 0x14041a740
void Set_Formation_Primary_Position_QK(void* self,void* object,const float* position); // 0x140423ae0
void Set_Formation_Secondary_Position_QK(void* self,void* object,const float* position); // 0x140423ec0
void* Nearest_Other_Faction_Object_QK(void* self); // 0x14042a330
bool All_Planetary_Objects_Unavailable_QK(void*,void* player,std::uint8_t include_built); // 0x140451bd0
void Clear_Trade_Routes_QK(void* self); // 0x140467f40
float Type_Setting_Float_QK(void* self,std::int32_t key,void* object); // 0x140468510
float Category_Setting_Float_QK(void* self,std::uint32_t key,void* object); // 0x140468750
} // namespace leaf
