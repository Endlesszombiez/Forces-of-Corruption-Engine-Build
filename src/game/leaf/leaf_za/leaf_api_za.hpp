#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
void Remove_Particle_Curve_Entry_ZA(void* self,std::int32_t index); // 0x140162820
void* Construct_Terrain_Track_ZA(void* self); // 0x140153be0
void Set_Scene_Model_ZA(void* self,const char* filename); // 0x1402faae0
bool Query_Swept_History_ZA(void* self,const float* rect,float time,std::int32_t skip_a,std::int32_t skip_b); // 0x1405d7b20
void* Load_Texture_With_Fallback_ZA(void* stream,std::uint8_t fallback,std::uint8_t managed); // 0x14013dd10
std::uintptr_t Update_Galactic_Summary_At_Time_ZA(void* self,std::int32_t time); // 0x140118b60
void Clear_Particle_Dependencies_ZA(void* self,std::int32_t index); // 0x1401748e0
bool Find_Path_With_Retry_ZA(void* self,const void* parameters,void* output); // 0x14067b730
std::uint8_t Save_Script_Callback_ZA(void* self,void* script,ChunkWriterClass* writer); // 0x1406ae140
std::uint32_t Save_Script_Table_ZA(void* self,ChunkWriterClass* writer); // 0x1406892e0
}
namespace leaf {
void* Clone_Particle_Group_ZA(void* self); // 0x140171bb0
void Destroy_Story_Subplot_ZA(void* self); // 0x14052e220
void Reset_Mode_References_ZA(void* self); // 0x140370b80
std::uint32_t Save_Task_Lists_ZA(void* self,ChunkWriterClass* writer); // 0x14055ab30
}
namespace leaf {
void Open_Sabotage_Menu_ZA(void* self,std::int32_t kind,float cost,void* target); // 0x1403c82f0
void* Create_Fill_Rate_Test_ZA(std::int32_t triangles,std::int32_t layers); // 0x140184580
bool Initialize_Script_State_ZA(void* self); // 0x1402457f0
}
class ChunkReaderClass;
namespace leaf {
std::uint32_t Load_Interface_State_ZA(void* self,ChunkReaderClass* reader); // 0x1402f9c60
}
namespace leaf {
void Build_Popup_Frame_ZA(void* self); // 0x14030a210
}
namespace leaf {
void Find_Free_Position_ZA(void* self,const float* position,float* output,void* type,float radius,float angle,void* excluded); // 0x1402a9670
}
namespace leaf {
void Open_Neutralize_Menu_ZA(void* self,void* records,std::int32_t kind,void* target); // 0x1403c8d90
}
namespace leaf {
void Update_Sell_Button_ZA(void* self,void* object); // 0x1402e8fb0
}
namespace leaf {
void Show_Queued_Tooltip_ZA(void* self); // 0x1402e4260
}
