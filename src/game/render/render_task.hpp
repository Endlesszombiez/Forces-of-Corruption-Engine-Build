#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
#define TASK_FIELD(type,field,offset) static_assert(offsetof(type,field)==offset)
struct Render_Task_Type {std::uintptr_t Opaque;const Render_Task_Type* Parent;};
static_assert(sizeof(Render_Task_Type)==16);
struct Task_Rectangle { std::uint32_t Words[4]; };
static_assert(sizeof(Task_Rectangle) == 16);
// alRenderTask (RTTI 140819118), selected rectangle and context copied from state.
struct Render_Task {
    void* VTable;
    std::uint64_t Link;
    void* Task;
    void* Context;
    void* Argument;
    std::uint32_t Flags;
    Task_Rectangle Rectangle;
    std::uint8_t Unknown3c[0x14];
    void* SelectedContext;
    std::uint64_t Pending;
    std::uint32_t Status;
};
TASK_FIELD(Render_Task, VTable, 0); TASK_FIELD(Render_Task, Link, 8);
TASK_FIELD(Render_Task, Task, 0x10); TASK_FIELD(Render_Task, Context, 0x18);
TASK_FIELD(Render_Task, Argument, 0x20); TASK_FIELD(Render_Task, Flags, 0x28);
TASK_FIELD(Render_Task, Rectangle, 0x2c); TASK_FIELD(Render_Task, SelectedContext, 0x50);
TASK_FIELD(Render_Task, Pending, 0x58); TASK_FIELD(Render_Task, Status, 0x60);
struct Task_Construction_State {
    std::uint8_t Unknown00[0xa4];
    Task_Rectangle Rectangles[18];
    std::int32_t RectangleIndex;
    std::uint8_t Unknown1c8[0x80];
    void* Contexts[17];
    std::int32_t ContextIndex;
};
TASK_FIELD(Task_Construction_State, Rectangles, 0xa4); TASK_FIELD(Task_Construction_State, RectangleIndex, 0x1c4);
TASK_FIELD(Task_Construction_State, Contexts, 0x248); TASK_FIELD(Task_Construction_State, ContextIndex, 0x2d0);


#undef TASK_FIELD
static_assert(sizeof(Render_Task)==0x68);
// Recovered base/simple task has zero dynamic buffer counts. Simple slot2
// forwards all integer argument positions to its renderable's slot9.
// Recovered slot3 is a RET for tasks that use existing geometry.
void Existing_Render_Task_Geometry_Fill() noexcept;
const void* Render_Task_Identity() noexcept;
void Install_Base_Render_Task_Table(void* object) noexcept;
void* Construct_Base_Render_Task(void* object,const void* state,void* source,void* material,void* position);
void* Construct_Simple_Render_Task(void* object,const void* state,void* source,void* material,void* position);
std::uintptr_t Draw_Simple_Render_Task(void* object,std::uintptr_t rdx,std::uintptr_t r8,std::uintptr_t r9);
void* Delete_Render_Task_68(void* object,std::uint32_t flags);
void* Delete_Render_Task_70(void* object,std::uint32_t flags);
void* Delete_Render_Task_78(void* object,std::uint32_t flags);
void* Delete_Render_Task_80(void* object,std::uint32_t flags);
void* Delete_Render_Task_88(void* object,std::uint32_t flags);
}
