#pragma once
#include <cstdint>
namespace leaf {
void Add_Global_Text_TQ(const char* text); // 0x14018a3b0
void Advance_Token_Cursor_TQ(void* unused, void* unused2, void* cursor); // 0x1401df2c0
void* Query_Dword_Vector_Empty_TQ(void* self); // 0x140512180
bool Read_Quoted_Token_TQ(void* output, const char* text, std::uint32_t length, std::uint32_t* position); // 0x1401e0010
bool Collect_Void_Pointers_TQ(void* self, std::uint32_t key, void* output); // 0x1405f4530
}
namespace leaf {
void* Insert_Path_Record_TQ(void* self, void** result, void* position, const void* value); // 0x14054e1e0
std::int32_t Find_Text_TQ(const char* text, const char* pattern, std::uint8_t fold_case, std::uint8_t search); // 0x140200ea0
std::uint64_t Make_Bit_Gap_TQ(void* self, const void* position, std::uint64_t count); // 0x1403f2b40
void Trim_Thread_Text_TQ(void* self); // 0x140200480
void* Release_Reservation_TQ(void* self); // 0x1406a11d0
void Apply_Render_Options_TQ(void* self, std::uint32_t mode); // 0x140267c90
}
namespace leaf {
void Build_Box_Faces_TQ(void* self, const void* source); // 0x14019b030
bool Convert_Grid_Path_TQ(void* self, const void* nodes, void* output); // 0x1405a0220
void Post_Selection_Event_TQ(); // 0x1400375c0
}
namespace leaf {
void Advance_Text_Rows_TQ(void* self); // 0x14007e6c0
std::uint32_t Load_Build_Task_List_TQ(void* input, void** output); // 0x14053b140
std::uint32_t Contains_Locked_Name_TQ(void* self, const char* text); // 0x1402172e0
void Force_Hero_Respawn_TQ(void* self); // 0x14045f1d0
void Clear_Pending_UI_Event_TQ(void* self); // 0x1401e8160
}
namespace leaf {
void Refresh_UI_Texture_TQ(void* self); // 0x1401f14a0
bool Endpoint_Overlaps_Unit_TQ(void* unused, void* first, void* second); // 0x140684710
void* Choose_Collision_Yield_Unit_TQ(void* self); // 0x140687010
}

namespace leaf {
void Populate_Profile_Statistics_TQ(std::int32_t dialog); // 0x140100970
void Populate_Sound_Samples_TQ(); // 0x1400e7f40
}

namespace leaf {
void Wrap_Wide_Text_TQ(void* self,const void* source,void* destination,std::uint32_t width); // 0x1402e4cc0
}

namespace leaf {
bool Load_Ship_Name_Lists_TQ(void* self); // 0x1404e6b20
}

namespace leaf {
void* Construct_Player_TQ(void* self); // 0x14027e4a0
}

namespace leaf {
float* Choose_Unit_Location_TQ(void* self,float* output,void* object); // 0x140627d40
}

namespace leaf {
void Rebuild_Dialog_Frame_TQ(void* self); // 0x1401e07a0
}
