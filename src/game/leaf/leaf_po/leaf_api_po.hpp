#pragma once
#include <cstdint>
namespace leaf {
void* Hit_Test_Reticle_PO(void* self,const float* point); // 0x14003fe80
void Resize_Texture_References_PO(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x140047c20
void Resize_Submeshes_PO(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x14014e1b0
void* Copy_D3d_Texture_PO(void* self,void* source,std::uint32_t format,std::int32_t width,std::int32_t height); // 0x14018d6f0
void Set_Custom_Image_PO(void* self,void* texture,const float* color,std::int32_t layer,std::uint8_t opaque); // 0x1401eb330
bool Create_IPC_Mapping_PO(const char* name,void* mapping,std::int32_t bytes); // 0x1402019b0
void* Acquire_Packet_PO(void* self,std::int32_t size); // 0x1402093c0
void Update_Scene_Primitives_PO(void* self,float delta); // 0x14025ca30
std::uintptr_t Select_Cursor_PO(void* self,std::int32_t index,std::uint8_t force); // 0x140263070
float Adjust_Movement_Speed_PO(void* type,void* object,float speed); // 0x140376990
void* Delete_Bomber_States_PO(void* self,std::uint32_t flags); // 0x140492670
void Resize_Bool_Vector_PO(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x1404f5cb0
void* Register_Event_Factory_PO(void* unused,void* factory); // 0x140512930
}
