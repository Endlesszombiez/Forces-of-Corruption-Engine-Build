#pragma once
#include <cstdint>
namespace leaf {
void* Select_Status_Image_LH(void* self, void* subject, void* element, void* selected, void* selection); // 0x14003f8d0
void* Extract_Tree_Node_LH(void* self, void* node); // 0x140069ba0
bool Validate_Lobby_Teams_LH(void* self); // 0x14006e240
void Reset_Lobby_State_LH(void* self); // 0x140077d80
void Rehash_Pair_Table_LH(void* self, std::uint64_t requested); // 0x14007c500
void* Partition_Wide_Names_LH(void* output, void** first, void** last, std::uintptr_t unused); // 0x1400da980
void* Insert_Id_Dword_LH(void* self, void* output, const std::uint64_t* key); // 0x1400db2c0
void* Insert_String_Pointer_LH(void* self, void* output, const void* key); // 0x14011f790
void Rotate_Left_LH(void* tree, void* node); // 0x140069f40
void Rotate_Right_LH(void* tree, void* node); // 0x140069fa0
void Clear_Ring_LH(void* ring); // 0x14007c950
std::uint32_t Byte_6f_Or_Id_Contained_LH(void* self, std::int32_t index); // 0x140386120
bool Cursor_Scan_Flagged_Ratio_LH(void* self, void* list, void* subject); // 0x140041ca0
void Clear_Five_Strings_LH(void* self); // 0x14007b520
void Append_Through_Holder_LH(void* self, std::uintptr_t value); // 0x14028a4a0
bool Write_Object_Records_LH(void* self, void* writer, std::int32_t count); // 0x140133550
void Handle_Server_Filter_LH(void* event); // 0x1400c47a0
void Post_Player_Mode_Events_LH(); // 0x1400cac70
void Refresh_Story_Text_LH(); // 0x140106680
void Destroy_Container_Owner_LH(void* self); // 0x140046760
void Copy_Records64_LH(void* self, std::int32_t destination, std::int32_t source, std::int32_t count); // 0x14004a6c0
std::uint32_t Closest_Int_Triple_LH(std::int32_t x, std::int32_t y, std::int32_t z); // 0x140127e00
}
