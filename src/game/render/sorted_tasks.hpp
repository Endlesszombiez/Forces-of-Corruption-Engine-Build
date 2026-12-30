#pragma once
#include <cstdint>
namespace engine::graphics {
void Append_Effect_Task(void* effect,std::uint64_t task);
void Process_Sorted_Effect_Tasks(void* effect,void* context);
void Process_All_Sorted_Effect_Tasks(void* context);
std::uint64_t Draw_Depth_Sorted_Tasks(void* context,void* list);
// Includes unsorted rendering, effect grouping/instance-key order, deferred
// task rendering/deletion, or camera distance ordering for passes8/11.
class Scene_Depth_Work;
namespace opaque { struct Work; }
void Draw_Queued_Bucket(void* context,void* list,bool depth_sorted,Scene_Depth_Work& depth,unsigned pass,opaque::Work& groups);
}
