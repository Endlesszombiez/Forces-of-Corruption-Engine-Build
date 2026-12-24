#pragma once
#include <cstdint>

namespace leaf {
bool Equal_Float4_ACI(const float* first, const float* second); // 0x1407b7d10
void* Copy_Cable_Edge_Range_ACI(void* unused, const void* first, const void* last, void* destination); // 0x1407b7f60
void Move_Cable_Edge_Range_ACI(void* unused, const void* first, const void* last, void* destination); // 0x1407b8080
void* Grow_Cable_Edge_Vector_ACI(void* self, void* where, const void* value); // 0x1407b79d0
void Build_Cable_End_ACI(void* self, std::int32_t index); // 0x1407b50a0
float* Cable_Side_Direction_ACI(void* self, float* result, std::int32_t index, std::uint8_t end); // 0x1407b4d70
void Build_Cable_Join_ACI(void* self, std::int32_t index); // 0x1407b5620
void Clip_Cable_Joins_ACI(void* self); // 0x1407b6ae0
void Project_Cable_Nodes_ACI(void* self); // 0x1407b71a0
void Project_Cable_Edges_ACI(void* self); // 0x1407b75a0
void Update_Cable_Camera_ACI(void* self, void* camera); // 0x1407b49a0
void Draw_Cable_Debug_Edges_ACI(void* self); // 0x1407b5b00
void Draw_Cable_Debug_Nodes_ACI(void* self); // 0x1407b5fd0
void Draw_Cable_Mesh_ACI(void* self); // 0x1407b61a0
void Draw_Cable_ACI(void* self, void* camera); // 0x1407b3b10
void Submit_Cable_Buffers_ACI(void* self, std::uintptr_t unused, std::int32_t buffer, std::int32_t indices); // 0x1407b4200
void Submit_Cable_Render_Task_ACI(void* self, void* camera); // 0x1407b2bc0
bool Set_Cable_Node_ACI(void* self, std::uint32_t index, const float* position, std::uint8_t force); // 0x1407b4840
void Prepare_Cable_Buffers_ACI(void* self, void* camera); // 0x1407b3bf0
void Prepare_Cable_ACI(void* self, void* camera); // 0x1407b1cf0
void Render_Cable_ACI(void* self, void* camera); // 0x1407b1bd0
void Prepare_Cable_Render_Task_ACI(void* self, void* camera, std::int32_t buffer, std::int32_t first, std::int32_t indices); // 0x1407b2c50
void Rebuild_Cable_ACI(void* self); // 0x1407b59c0
}
