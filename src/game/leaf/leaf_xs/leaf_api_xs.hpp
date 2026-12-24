#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Get_Named_Integer_XS(void* self,const void* name); // 0x1401dc1d0
bool Get_Named_Integer_Output_XS(void* self,const void* name,std::int64_t* output); // 0x1401dc300
void* Copy_Record24_Tree_XS(void* self,void* source); // 0x14010e050
std::int32_t Start_Named_Object_Sfx_XS(void* self,const void* name,void* object,float volume,std::uint8_t force); // 0x1402d50e0
void* Build_Cube_Face_View_XS(void* output,std::uint32_t face); // 0x1401aa250
void Load_Integer_Effect_Parameter_XS(void* self,void* reader); // 0x14018c050
}
namespace leaf {
void* Construct_Game_Object_Type_Wrapper_XS(void* self); // 0x140604a10
void Bucket_Sort_Positions_XS(void* unused,void* pointers,std::int32_t axis,std::uint32_t first,std::uint32_t last); // 0x1406b5750
}
namespace leaf {
bool Initialize_Tactical_Evaluators_XS(void* self); // 0x140731490
void Initialize_Spatial_Arrays_XS(void* self,std::int32_t count,void* mode,std::uint8_t enabled); // 0x1402af130
}
namespace leaf {
void Build_Particle_Render_Records_XS(void* self); // 0x14016abe0
void Accumulate_Light_Irradiance_XS(void* self,const float* position,float* coefficients); // 0x14014af00
}
namespace leaf {
bool Load_Identity_Pairs_XS(void* reader,void* target,std::uint8_t legacy); // 0x1403bc890
bool Object_Passes_Owner_Filter_XS(void* self); // 0x1402c0510
void Collect_Production_Records_XS(void* unused,void* context,void* key); // 0x140727490
}namespace leaf {
std::uint32_t Update_Path_State_XS(void* self,std::uintptr_t pass_rdx,std::uint32_t frame); // 0x1405ad690
std::uint8_t Load_Reference_List_Vectors_XS(void* self,void* script,void* input); // 0x14025a2e0
}namespace leaf {
void Append_Notification_XS(void* self,const void* text,const float* color,const char* image,std::uint64_t callback,std::uint64_t context); // 0x140049810
}namespace leaf {
void Build_Spline_Mesh_XS(void* self); // 0x140156c20
}
namespace leaf {
std::uint32_t Place_Formation_On_Arc_XS(void* self,void** first,void** last,const void* target,const float* destination,float distance,float* output,std::uintptr_t ignored,void* exclusions); // 0x1405d31e0
}