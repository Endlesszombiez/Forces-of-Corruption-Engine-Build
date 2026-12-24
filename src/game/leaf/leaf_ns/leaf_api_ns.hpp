#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t alD3dTexture2D_Get_Size_NS(void* self, std::uint32_t* width, std::uint32_t* height); // 0x14018db50
std::uint32_t alD3dTextureCube_Get_Size_NS(void* self, std::uint32_t* width, std::uint32_t* height); // 0x140199290
std::uint32_t Registry_Read_String_NS(void* key, const char* name, char* output, std::uint32_t capacity, const char* fallback); // 0x1401a7120
std::uint32_t Registry_Read_String_Alternate_NS(void* key, const char* name, char* output, std::uint32_t capacity, const char* fallback); // 0x1401a71a0
std::uintptr_t alD3dEffect_Destroy_Texture_Record_NS(void* self); // 0x1401b12f0
std::uintptr_t alSimpleScene_Render_Query_NS(void*, void* context, const void* planes, void* query); // 0x1401b3f00
void* LuaScriptWrapper_Delete_NS(void* self, std::uint32_t flags); // 0x140257f80
std::uint32_t Set_Mode_Difficulty_NS(void* self, std::uint32_t tactical, std::uint32_t galactic); // 0x14027bf00
bool Remove_Managed_Game_Object_NS(void* self, void* object); // 0x1402b69b0
std::uintptr_t Fade_To_Clear_NS(void* self); // 0x14044ca50
std::uintptr_t Fade_To_Black_NS(void* self); // 0x14044cad0
std::uintptr_t StoryEventDifficulty_Set_Parameter_NS(void* self, std::int32_t index, const void* parameters); // 0x1404652f0
std::uintptr_t Clear_XML_Reference_Vector_NS(void* self); // 0x14051f5a0
void* HeroClashManager_Find_Object_NS(void* self, void* object); // 0x14056c720
std::uintptr_t Collision_Notify_Object_NS(void* self, void* object); // 0x1405c7cb0
std::uint32_t ServicedAISystem_Load_Chunks_NS(void* self, void* reader); // 0x14064c2e0
std::uint32_t PerceptualEvaluator_Load_Chunks_NS(void* self, void* reader); // 0x14064dd50
bool ObjectEvaluator_Query_Ratio_130_NS(void* self, void*, double* output); // 0x14065c1a0
bool ObjectEvaluator_Query_Ratio_148_NS(void* self, void*, double* output); // 0x14065ea30
std::uintptr_t Clear_Task_Force_Definitions_NS(void* self); // 0x14066ef30
void Destroy_Signal_Map_Nodes_NS(void* self); // 0x1402415e0
void* Find_Object_Emitter_NS(void* self); // 0x1404b7f90
bool PlayerEvaluator_Can_Retreat_NS(void* self, void*, double* output); // 0x140734fc0
} // namespace leaf
