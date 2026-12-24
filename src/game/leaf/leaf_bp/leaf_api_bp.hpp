#pragma once
#include <cstdint>
#include <string>
namespace leaf {
void* Assign_Pointer_Vector_BP(void* self, void* source); // 0x140046b30
bool Erase_Pointer_Vector_BP(void* self, std::int32_t index); // 0x1400475e0
void Rotate_Matrix_Z_BP(void* self, float radians); // 0x1400480f0
void Normalize_Vector3_Fast_BP(void* self); // 0x14016f570
void Disable_Entry_By_Id_BP(void* self, std::int32_t id, std::uint8_t defer); // 0x1401c1d20
// Native result view:sentinel on ID miss,comparison/fade result on close.
// Count0 normalizes untouched incoming RAX to0 under CODEX_INDIRECT rule5.
std::uintptr_t Disable_Entry_By_Id_Result_BP(void*,std::int32_t,std::uint8_t);
std::uint32_t Read_Entry_Wide_Text_BP(void* self, std::int32_t id, const std::string* name, void* text, void* first, void* second, void* third); // 0x1401c45d0
void* Construct_Wide_From_UTF8_BP(void* result, const std::string* source); // 0x140200870
bool Erase_Dword_Vector_BP(void* self, std::int32_t index); // 0x1402052a0
bool Attach_Intrusive_Membership_BP(void* self, void* object, std::uint8_t unique); // 0x14020a9b0
void* Detach_Intrusive_Membership_BP(void* self, void* object); // 0x14020abe0
bool Lookup_Text_Attribute_BP(void* self, const char* key, void* output); // 0x140239d90
}
