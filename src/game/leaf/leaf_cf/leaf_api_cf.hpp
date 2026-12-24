#pragma once
#include <cstdint>
namespace leaf {
void* Find_Direct_Contained_Type_CF(const void* object, const void* type) noexcept;
void Append_Contained_Objects_CF(void* object, void* output, std::uint8_t include_attachments); // 0x1403965f0
void* Nearest_Contained_Object_CF(void* behavior, const float* position); // 0x140404fc0
std::uint32_t Consume_Render_Mode_CF(void* name); // 0x140427740
bool Story_Event_Allowed_CF(void* filter, std::int32_t event, const void* name, const void* value); // 0x140446220
void Update_Line_Segments_CF(void* line); // 0x14037f6f0
void* Find_Queued_Target_CF(void* queue, std::int32_t* ability_index, std::int32_t start_index); // 0x14041a2e0
}
