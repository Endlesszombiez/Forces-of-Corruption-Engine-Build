#pragma once
#include <cstdint>

namespace leaf {
void Register_UI_Object(void* object); // 0x1401d4060
void* Reset_UI_Text_Input(); // 0x1401d40f0
void Notify_Scroll_Value(void* object); // 0x1401ed480
void* Color_From_Bytes(void* color, std::uint8_t red, std::uint8_t green, std::uint8_t blue, std::uint8_t alpha); // 0x1401f9370
bool Color_Equal(const void* left, const void* right); // 0x1401f9680
bool Color_Not_Equal(const void* left, const void* right); // 0x1401f96c0
std::uint32_t Lookup_Language_Code_Page(std::uint32_t language); // 0x140200200
void* Address_To_Sockaddr(const void* address, void* output); // 0x1402023e0
void* Find_Connection_By_Address(void* vector, const void* address); // 0x140208210
void* Find_Connection_By_Name(void* vector, const char* name); // 0x1402082f0
bool Send_Connection_Message(void* connection, void* message); // 0x140209e70
void* Box_Lower_Corner(const void* box, void* output); // 0x14020d340
float Box_Overlap_Fraction(const void* left, const void* right); // 0x14020d7a0
void* Find_Containing_Box(void* tree, const void* box); // 0x140210480
void Scale_Box_Extents(void* tree, float scale); // 0x140210d30
std::uint32_t Set_Executable_Working_Directory(); // 0x140215190
void Delete_Profile_Subtree(void* node); // 0x140215e90
void Print_Profile_Subtree(void* node); // 0x140215fd0
void Write_Profile_Output(const char* filename); // 0x1402162b0
float Cache_Audio_Channel_Gain(void* manager, std::uint32_t channel); // 0x14021cf60
std::uint32_t Sample_Status_Or_Done(void* sample); // 0x14021d4b0
void Queue_NAT_Reset(void* manager); // 0x1402239c0
void Suspend_Active_Samples(void* pool); // 0x140228410
} // namespace leaf
