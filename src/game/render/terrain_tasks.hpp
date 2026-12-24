#pragma once
#include "render_task.hpp"
namespace engine::graphics {
struct Terrain_Render_Task {Render_Task Base;void* Renderer;};
static_assert(sizeof(Terrain_Render_Task)==0x70&&offsetof(Terrain_Render_Task,Renderer)==0x68);
void* Construct_Terrain_Render_Task(void* memory,const void* context,void* renderer,void* bounds);
Terrain_Render_Task* Queue_Terrain_Render_Task(void* context,void* renderer,void* bounds);
void* Construct_Terrain_Water_Task(void* memory,const void* context,void* renderer,void* bounds);
Terrain_Render_Task* Queue_Terrain_Water_Task(void* context,void* renderer,void* bounds);
std::uintptr_t Draw_Terrain_Water_Task(void* task,void* context);
std::uintptr_t Draw_Terrain_Render_Task(void* task,void* context);
// Mode0 decoration task. The recovered trailing padding now captures the
// caller's explicit quality for consistent selection, fill and draw this frame.
struct Terrain_Shadow_Task {Render_Task Base;void* Renderer;std::int32_t Mode,Quality;};
static_assert(sizeof(Terrain_Shadow_Task)==0x78&&offsetof(Terrain_Shadow_Task,Mode)==0x70&&offsetof(Terrain_Shadow_Task,Quality)==0x74);
void* Construct_Terrain_Shadow_Task(void* memory,const void* context,void* renderer,void* bounds,int quality);
Terrain_Shadow_Task* Queue_Terrain_Shadow_Task(void* context,void* renderer,void* bounds,int quality);
void Fill_Terrain_Shadow_Task(void* task,void* context,std::int32_t narrow,std::int32_t wide,std::int32_t indices);
void Draw_Terrain_Shadow_Task(void* task,void* context);
}
