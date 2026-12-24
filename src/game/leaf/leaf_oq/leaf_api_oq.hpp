#pragma once
#include <cstdint>
namespace leaf {
void* Delete_Targeting_Reticles_OQ(void* self,std::uint32_t flags); // 0x140046cf0
void Reserve_Renderable_Children_OQ(void* self,std::uint64_t capacity); // 0x14012f260
std::uint32_t alD3dMesh_Release_Storage_OQ(void* self); // 0x1401889d0
std::uintptr_t Update_Keyboard_Locale_OQ(); // 0x1401d2d90
void* Reserve_Lua_References_OQ(void* self,std::uint64_t capacity); // 0x14024c540
void* SimpleSceneClass_Construct_OQ(void* self); // 0x140266940
void* Delete_Object_Vector_Records_OQ(void* self,std::uint32_t flags); // 0x1402dc750
void* Copy_Component_Style_OQ(void* self,void* source); // 0x14034b090
std::uintptr_t Set_Component_Position_OQ(void* self,const float* position,void* reference,std::uint8_t project); // 0x140352650
float Object_Type_Mode_Scale_OQ(void* self,void* object); // 0x1403728f0
std::uintptr_t Set_Matching_Component_Fade_OQ(void* self,void* key,std::uint8_t enabled,float duration); // 0x1403d01d0
bool Point_Outside_Object_Radii_OQ(void*,std::int32_t player,const float* point); // 0x140528a70
void* ProductionDataPackClass_Construct_OQ(void* self); // 0x140559680
bool Objects_Heading_Differs_OQ(void* self,void* target); // 0x140568120
void Clear_Surface_Reference_Pair_OQ(void* self); // 0x1405ee110
bool Find_Lua_Hash_Reference_OQ(void* self,std::uint32_t key,void** result); // 0x1405f40e0
void Reserve_Weighted_Lua_OQ(void* self,std::uint64_t capacity); // 0x1406a4370
bool LandLocationPerceptualEvaluatorClass_Visible_OQ(void* self,void* context,double* result,std::uint8_t matches); // 0x1406d5760
std::uintptr_t Update_Dialog_Fade_OQ(void* self); // 0x1401e3b00
std::uint8_t Save_Collision_Record_OQ(void* self,void* output); // 0x1405c7ff0
} // namespace leaf

namespace leaf {
void Install_Ability_Group_Vector_Table_OQ(void*) noexcept;
void Destroy_Ability_Group_Vector_OQ(void*); // Original2da7f0/StackStruct vector.
}
