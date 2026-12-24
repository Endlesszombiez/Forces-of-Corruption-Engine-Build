#pragma once
#include <cstdint>
namespace leaf {
void Shutdown_Console_QN(void* self); // 0x14007d3a0
std::uintptr_t Apply_Camera_State_QN(void* self); // 0x14017f1d0
void Restore_Object_Lists_QN(void* self,void* object); // 0x1402b5ad0
void Dispatch_Received_Events_QN(void* self); // 0x1402c2910
void Read_Perception_Name_Maps_QN(void* cursor,void* table); // 0x1404e37b0
std::uint8_t GalacticPerceptionSystemClass_Save_QN(void* self,void* writer,std::uint8_t flag); // 0x1404e4110
std::uint32_t GameObjectTypeWrapper_Load_QN(void* self,void* context,void* reader); // 0x1406062c0
bool Load_Perception_Name_References_QN(void* self,void* reader,std::uint32_t key); // 0x14064e3f0
bool Can_Intercept_Moving_Object_QN(void* unused,void* object,void* target); // 0x140683260
}
