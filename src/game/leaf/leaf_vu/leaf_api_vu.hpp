#pragma once
#include <cstdint>
namespace leaf {
bool Is_Unit_Ability_Enabled_VU(void* object, std::int32_t ability, std::uint8_t recurse); // 0x14039b950
bool Has_Restricted_Unit_VU(void* self, void* object); // 0x1402f9b10
bool Can_Target_Parented_Unit_VU(void* self, void* source, void* target); // 0x140710540
void* Construct_Speech_Event_VU(void* self, void* cursor); // 0x14052c950
void* Split_Patch_Tree_VU(void* self,const std::int32_t* bounds); // 0x1401ba2b0
void* Get_Selection_Or_Localized_Name_VU(void* self,void* object); // 0x140371a50
void Shutdown_Network_Services_VU(); // 0x14002d750
void Clear_Record_UI_VU(void* self); // 0x1403d24b0
void Clear_Detail_UI_VU(void* self); // 0x1403d25d0
void* Construct_Text_Crawl_VU(void* self,void* cursor); // 0x1406b6260
void* Construct_Black_Market_Item_VU(void* self,void* cursor); // 0x1405afc00
void Print_Parameter_Bindings_C_VU(void* owner,void* input); // 0x140666080
void Print_Parameter_Bindings_A_VU(void* owner,void* input); // 0x14072c780
bool Ensure_Minimap_Textures_VU(void* self,std::int32_t width,std::int32_t height,std::uint8_t force); // 0x14026c1e0
void Update_Minimap_Terrain_VU(void* self); // 0x1402696f0
void Update_Minimap_Overlay_VU(void* self); // 0x140268fb0
bool Dispatch_Unexcluded_Events_VU(void* self,void* object,void* argument); // 0x1402e59b0
bool Dispatch_Alternate_Events_VU(void* self,void* object,void* argument); // 0x1402e6d80
bool Has_Any_Unit_Ability_VU(void* object); // 0x140398470
void Sort_Inspection_By_Key_VU(std::int32_t key); // 0x14010a250
std::uint32_t Load_Reference_Object_VU(void* self,void* context,void* input); // 0x1406adc60
void Select_Unit_Type_Name_VU(void* self,void* input,void* output,std::uint8_t fleetOnly); // 0x1403d15b0
bool Filter_And_Dispatch_References_VU(void* self,void* input,std::uint8_t force,void** owned); // 0x14060aac0
bool Register_Enum_Name_VU(void* self,std::int32_t id,const void* input); // 0x140341ce0
std::uint32_t Load_Lua_Map_Vector_VU(void* self,void* context,void* input); // 0x140255f40
void Destroy_UI_Records_VU(void* self); // 0x1403ced60
void Populate_Type_Buttons_VU(void* self); // 0x140311380
}
