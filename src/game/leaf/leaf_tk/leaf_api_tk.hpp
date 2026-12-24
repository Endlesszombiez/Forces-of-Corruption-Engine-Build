#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Lock_Pooled_Indices_TK(std::int32_t count,std::int32_t* index); // 0x1401801e0
void* Return_Owner_Flag_TK(void* self); // 0x140511ce0
void Initialize_Property_Lists_TK(); // 0x1406c0e60
std::uint32_t Save_Named_Records_TK(void* self,void* unused,void* output); // 0x14068e4c0
void Queue_Blob_TK(void* self,void* state); // 0x14013a960
void Queue_Visible_Blob_TK(void* self,void* state); // 0x14013b070
float* Sample_Orbit_Position_TK(void* self,float* out,std::int32_t frame); // 0x14049c540
std::uintptr_t Draw_Instance_Terrain_TK(void* self,void* input); // 0x140194ca0
bool Remove_Object_Signals_TK(void* self,void* object); // 0x1406e8aa0
void Set_Story_Dialog_TK(void* unused,void* object,std::uint32_t chapter,const char* name); // 0x1404beb00
void Reload_Texture_File_TK(void* self,std::uint32_t kind); // 0x140185f40
void* Remove_Finished_Objects_TK(void* self); // 0x1406c6720
std::uint32_t Remove_Dependency_Closure_TK(void* unused,void* source,std::uint32_t initial,void* destination); // 0x1401743f0
void* Insert_Pair_Record_TK(void* self,void* where,const void* value); // 0x140618210
void Discover_Effect_Parameters_TK(void* self); // 0x1401af110
void Add_Weighted_Name_TK(void* self,char* key,char* percent,char* type,const char* name); // 0x140476e10
void Select_Lua_Debug_Frame_TK(void* self,std::int32_t frame); // 0x140252ff0
void Start_Speech_Stream_TK(void* self,const void* text,float volume); // 0x14022cf30
void Resolve_Object_Definitions_TK(void* self); // 0x140479400
void Build_Formation_Grid_TK(const float* radii,float spacing,std::uint32_t count,void* points,float* bounds); // 0x1405abc00
std::uint8_t Load_Keyed_Records_TK(void* self,void* input); // 0x140282950
std::uint8_t Load_UI_Fields_TK(void* self,void* input); // 0x14045afc0
void Populate_Buttons_TK(void* unused,void* input,std::int32_t count,std::int32_t maximum,std::int32_t first); // 0x1403e6220
void Select_Grid_Position_TK(void* self,void* input,std::int32_t* output,std::uint8_t add); // 0x1404fb160
void Render_Queued_Layers_TK(void* self,std::int32_t first,std::int32_t last); // 0x1402ffcb0
std::int64_t Open_Archive_File_TK(void* self,const char* filename); // 0x14021a260
}
