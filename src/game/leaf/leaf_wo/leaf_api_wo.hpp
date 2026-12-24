#pragma once
#include <cstdint>
namespace leaf {
bool Count_Eligible_Default_WO(void* self,void* request,double* output); // 0x14066aa70
bool Evaluate_Inactive_Ability_WO(void* self,void* request,double* output); // 0x14072d5b0
std::uint8_t Evaluate_Default_Context_WO(void* self,void* request,double* output); // 0x1406d95a0
bool Play_Startup_Movie_WO(); // 0x1400942f0
void* Construct_Distribution_WO(void* self); // 0x1406a36a0
void* Allocate_Distribution_WO(std::uint32_t type); // 0x1406a3a50
void* Construct_SFX_Commands_WO(void* self); // 0x1406a9d40
void Select_Listbox_Row_WO(void* self,std::int32_t index); // 0x1401d1420
void* Construct_Fx_Definition_WO(void* self,void* cursor); // 0x1405eb4b0
void* Construct_Weather_Emitter_WO(void* self,void* cursor); // 0x1405dc810
void Configure_Font_WO(void* self,const std::uint32_t* position,const std::uint32_t* extent,std::uint8_t flag58,std::uint8_t flag59,std::uint8_t callbacks,const char* name,std::int32_t height); // 0x140049110
void* Delete_Collision_System_WO(void* self,std::uint32_t flags); // 0x1405047a0
void Visit_Goal_Diagnostics_WO(void* self); // 0x1406c7ee0
std::int32_t Compare_Hero_Speed_WO(void* first,void* second); // 0x14041a080
bool Filter_Perception_Owner_WO(void* self,void** object); // 0x1403f2400
void Reattach_Predicted_Movement_WO(void* self,void* object,std::uint8_t enabled); // 0x14063d470
std::uintptr_t Refresh_Player_Build_State_WO(void* self,void* player); // 0x1403fd930
void Load_Megafile_Manifest_WO(void* self,const char* root); // 0x140217740
void Partition_Spatial_Pointers_WO(void* self,std::int32_t selector,void* left,void* right); // 0x140210610
bool Evaluate_Area_Threat_WO(void* self,void* request,double* output,std::uint8_t relation); // 0x14072db60
bool Prune_Goal_Vectors_WO(void* self,void* comparison); // 0x140721b60
bool Update_Pair_Facing_Speeds_WO(void* self); // 0x140682930
bool Parse_Font_Overrides_WO(void* self,void* cursor); // 0x1401c4ed0
bool Load_Text_Crawl_Database_WO(void* self,const void* input); // 0x140489d30
bool Load_Surface_Effects_WO(void* self,const void* input,std::uint8_t reload); // 0x140470750
void Collect_Firing_Entries_WO(void* self,void* output,void* target); // 0x140394eb0
bool Validate_Placement_WO(void* self,void* input); // 0x140642ef0
void Set_Component_Text_WO(void* self,const void* input,std::uintptr_t,std::uint8_t force); // 0x140352250
float Update_Ability_Button_WO(void* self,void* button,void* object,std::int32_t ability,std::uint8_t secondary); // 0x1403108b0
void Update_Special_Ability_UI_WO(void* self); // 0x14031a450
void* Update_Object_Button_WO(void* self,void* input,std::int32_t* index,std::uint8_t enabled,std::int32_t last,std::int32_t stride,std::uint8_t allowed); // 0x140309af0
}
