#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Append_Parameter_ACK(void* self,void* parameter); // 0x1407d6470
void Compute_Grid_Bounds_ACK(void* self,std::uintptr_t context,std::int32_t width,std::int32_t height,void* output); // 0x1407dbdf0
void Filter_Grid_ACK(void* self,void* context,std::uint32_t width,std::int32_t height,void* source,void* baseline,std::int32_t amount,std::uint32_t mode,float scale); // 0x1407db070
void Resize_Assert_Records_ACK(void* self,std::int32_t capacity,std::uint8_t activate,std::uint8_t preserve); // 0x1407d7f70
void Filter_Grid_With_Callback_ACK(void* self,void* context,std::uint32_t width,std::int32_t height,void* source,void* baseline,std::int32_t amount,std::uint32_t mode,float scale,void* callback); // 0x1407db250
void Initialize_Camera_Spiral_Parameters_ACK(void* self); // 0x1407d9a80
void Initialize_Camera_Shake_Parameters_ACK(void* self); // 0x1407d9ed0
void Load_Saved_Asserts_ACK(); // 0x1407d76a0
void Report_Assertion_ACK(const char* expression,const char* filename,std::int32_t line); // 0x1407d6e10
}
