#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Tidy_Texture_References_OU(void* self); // 0x1400471e0
void Tidy_Targeting_Reticles_OU(void* self); // 0x1400472a0
void Clear_Global_Draw_Text_OU(); // 0x1400fc9a0
void* Delete_Terrain_Materials_OU(void* self,std::uint32_t flags); // 0x1401388a0
std::uint32_t Resolve_Model_Id_OU(void* self,void** out); // 0x14013c870
void* Ensure_D3d_Depth_Buffer_OU(void* self); // 0x140193f60
void* Construct_Alpha_Fade_OU(void* self); // 0x1401b20b0
void Refresh_Listbox_Scrollbar_OU(void* self); // 0x1401d01e0
std::int32_t Analyse_Text_OU(void* self); // 0x1401d2210
void Drain_Keyed_Queue_OU(void* self); // 0x140205d20
std::uint32_t Select_Control_Group_OU(void* self,std::int32_t index); // 0x140287ce0
void* Delete_Selection_Records_OU(void* self,std::uint32_t flags); // 0x14029b5c0
void Append_Replay_Event_OU(void* self,void* event); // 0x1402c1cf0
std::uintptr_t Sort_Three_Records_OU(void* first,void* middle,void* last,std::uintptr_t (*compare)(const void*,const void*)); // 0x1402d8d90
std::uintptr_t Sift_Record_Heap_OU(void* data,std::int64_t top,std::uint64_t count,const void* value,std::uintptr_t (*compare)(const void*,const void*)); // 0x1402d9060
float Object_Extent_In_Tiles_OU(void* self); // 0x140397830
void Destroy_Named_Records_OU(void* self); // 0x1404464c0
std::int32_t Count_Active_Player_Status_OU(void* unused,std::int32_t player_index); // 0x1404b2080
std::uint32_t Count_Unset_Goal_Flags_OU(void* self,std::uint64_t key,void* target); // 0x140588870
void* Erase_Reference_Vector_OU(void* self,void* out,void* position); // 0x140600c00
} // namespace leaf

namespace leaf {void Refresh_Listbox_Frame_OU(void* self);}
