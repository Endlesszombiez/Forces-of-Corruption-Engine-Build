#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace leaf {
void* Copy_Pointer_Vector_BS(void* self, const void* source); // 0x140046190
std::uint32_t Find_Resource_Name_Index_BS(void* self, const char* name); // 0x14012d520
void Append_Child_And_Set_Owner_BS(void* self, void* child); // 0x140136b00
void Fill_Spot_Light_BS(std::int32_t index, void* output); // 0x140197df0
void* Lock_Index_Buffer_Range_BS(void* self, std::int32_t count); // 0x1401ace10
void Dispatch_Gadget_Flag22_BS(void* self, std::int32_t id, const std::string* key, std::uint8_t flag); // 0x1401c0d30
void Dispatch_Gadget_Flag28_BS(void* self, std::int32_t id, const std::string* key, std::uint8_t flag, std::uint8_t first, std::uint8_t second); // 0x1401c24e0
void Set_Gadget_Image_By_Name_BS(void* self, std::int32_t id, const std::string* key, const std::string* image, const float* color, std::int32_t kind, std::uint8_t all); // 0x1401c39f0
void Wrap_Gadget_Text_By_Name_BS(void* self, std::int32_t id, const std::string* key, const std::wstring* text, std::vector<std::wstring>* output); // 0x1401c3f50
void Dispatch_Gadget_Flag21_BS(void* self, std::int32_t id, const std::string* key, std::uint8_t flag); // 0x1401c7560
void Set_Gadget_Text_Color_By_Name_BS(void* self, std::int32_t id, const std::string* key, const std::wstring* text, const float* color); // 0x1401c8f10
void Dispatch_Gadget_Float23_BS(void* self, std::int32_t id, const std::string* key, float value); // 0x1401c9080
bool Send_Packet_With_Rate_Limit_BS(void* self, void* packet, std::uint8_t* would_block, std::uint8_t force); // 0x140206120
bool Prepend_Intrusive_Membership_BS(void* self, void* target, std::uint8_t unique); // 0x14020aa60
void* Construct_Four_Pairs_BS(void* self, const void* first, const void* second, const void* third, const void* fourth); // 0x14020d080
}
