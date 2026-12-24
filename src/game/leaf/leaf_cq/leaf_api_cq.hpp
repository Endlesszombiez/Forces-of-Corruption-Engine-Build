#pragma once
#include <cstdint>
namespace leaf {
void Copy_Renderable_Bounds_CQ(const void* self,void* output); // 0x14013e960
bool Append_Removed_Effect_CQ(void* self,void* effect); // 0x14027f480
bool Append_Applied_Effect_CQ(void* self,void* effect); // 0x14027f4f0
void Change_Selection_Index_CQ(void* self,std::int32_t index); // 0x140351990
bool Append_Vector3_CQ(void* self,const void* value); // 0x14035b2f0
void* Select_Override_Sound_CQ(void* self,void* type,void* object); // 0x140373820
bool Has_Named_Tag_CQ(void* self,const void* tag); // 0x140374c80
void* Select_Minimum_Ranked_Object_CQ(void* self,std::int32_t* rank,std::int32_t* priority); // 0x14037a4c0
void* Select_Maximum_Ranked_Object_CQ(void* self,std::int32_t* rank,std::int32_t* priority); // 0x14037a5c0
void* Project_Bone_Marker_CQ(void* self,void* output); // 0x140383580
void* Find_Space_Or_Ground_Descendant_CQ(void* self); // 0x140394bf0
void* Select_Random_Active_Child_CQ(void* self); // 0x140395190
bool Stop_Planet_Zoom_CQ(void* self); // 0x1403c4080
bool Planet_Is_In_Viewport_CQ(void* self,void* planet); // 0x1403d6b70
bool Production_Contains_Type_CQ(void* self,void* type); // 0x140401a20
std::int32_t Count_Production_Flag_CQ(void* self,void* object,std::int32_t bit); // 0x140401c60
std::int32_t Total_Production_Value_CQ(void* self); // 0x140401cf0
bool Select_Next_Owned_Planet_CQ(void* self); // 0x1403d6610
bool Select_Previous_Owned_Planet_CQ(void* self); // 0x1403dcf20
void Apply_Named_Bone_Z_Rotation_CQ(void* self); // 0x140387e60
std::int32_t Collect_Same_Parent_And_Base_CQ(void* self,void* output,void* object,void* source,std::int32_t limit); // 0x1403cfe70
}
