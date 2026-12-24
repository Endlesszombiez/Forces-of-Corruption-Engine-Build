#pragma once
#include <cstdint>
namespace leaf {
void* Find_Or_Insert_String_Qword_NG(void* self, const void* key); // 0x140254890
void* Insert_Pair_Qword_NG(void* self, void* result, const void* value); // 0x140257ab0
void* Insert_Unsigned_Default_Qword_NG(void* self, void* result, const void* key); // 0x1402d3740
void* Insert_Unsigned_Qword_NG(void* self, void* result, const void* value); // 0x1402d39a0
void* Insert_Signed_Default_Byte_NG(void* self, void* result, const void* key); // 0x14035a100
void* Insert_Signed_Byte_NG(void* self, void* result, const void* value); // 0x14035a370
std::int32_t Related_Owner_Cost_NG(void* self, void* object); // 0x140374590
void* Insert_Unsigned_Default_Dword_NG(void* self, void* result, const void* key); // 0x1403b4d40
void* Insert_Unsigned_Dword_NG(void* self, void* result, const void* value); // 0x1403b4fa0
void Set_Object_Byte_State_NG(void* self, void* object, std::uint8_t state); // 0x140423fe0
void* Insert_Signed_Block_NG(void* self, void* result, const void* value); // 0x1404d1c30
void Insert_Signed_Qword_Range_NG(void* self, void* first, void* last); // 0x1404e1500
void* Insert_Signed_NameRef_NG(void* self, void* result, const void* key); // 0x140515680
std::uint8_t Save_Owner_Collections_NG(void* self, void* writer); // 0x140539930
void* Insert_Signed_Qword_NG(void* self, void* result, const void* value); // 0x140610750
} // namespace leaf
