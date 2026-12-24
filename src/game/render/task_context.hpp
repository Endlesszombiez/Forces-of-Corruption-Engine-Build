#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
// MultiLinkedListClass<alRenderTask>, RTTI at 140819588. Each list embeds its
// five-qword sentinel and keeps count, enabled flag, -999 tag and final pointer.
struct Render_Context_Node {
    Render_Context_Node* Next;
    Render_Context_Node* Prev;
    void* Links[3];
};
static_assert(sizeof(Render_Context_Node) == 0x28);
static_assert(offsetof(Render_Context_Node, Next) == 0);
static_assert(offsetof(Render_Context_Node, Prev) == 8);
static_assert(offsetof(Render_Context_Node, Links) == 0x10);
struct Render_Context_List {
    void* Vtable;
    Render_Context_Node Sentinel;
    std::uint32_t Count;
    std::uint32_t Enabled;
    std::int32_t Tag;
    std::uint8_t Unknown3C[4];
    void* Tail;
};
static_assert(sizeof(Render_Context_List) == 0x48);
static_assert(offsetof(Render_Context_List, Sentinel) == 8);
static_assert(offsetof(Render_Context_List, Count) == 0x30);
static_assert(offsetof(Render_Context_List, Enabled) == 0x34);
static_assert(offsetof(Render_Context_List, Tag) == 0x38);
static_assert(offsetof(Render_Context_List, Tail) == 0x40);
struct Render_Context_Defaults { std::uint8_t Storage[0x10]; };
struct Render_Context_Floats { float First, Second, Third; std::uint8_t Rest[0x100]; };
static_assert(sizeof(Render_Context_Floats) == 0x10c);
static_assert(offsetof(Render_Context_Floats, First) == 0);
static_assert(offsetof(Render_Context_Floats, Second) == 4);
static_assert(offsetof(Render_Context_Floats, Third) == 8);
struct Render_Task_Context {
    void* Context;
    void* Target;
    std::uint32_t Count10, Mask, Zero18, Enabled;
    Render_Context_Defaults Defaults;
    void* Tasks[16];
    std::int32_t Task_Count;
    float Scale;
    Render_Context_Floats Float_State;
    std::uint32_t State_Enabled;
    void* QueueA[16];
    std::uint32_t QueueA_Count;
    std::uint8_t Unknown24C[4];
    void* QueueB[16];
    std::uint32_t QueueB_Count;
    std::uint8_t Unknown2D4[0x6c000];
    std::uint32_t Counters[5];
    Render_Context_List Lists[12];
};
static_assert(offsetof(Render_Task_Context, Context) == 0);
static_assert(offsetof(Render_Task_Context, Target) == 8);
static_assert(offsetof(Render_Task_Context, Count10) == 0x10);
static_assert(offsetof(Render_Task_Context, Mask) == 0x14);
static_assert(offsetof(Render_Task_Context, Zero18) == 0x18);
static_assert(offsetof(Render_Task_Context, Enabled) == 0x1c);
static_assert(offsetof(Render_Task_Context, Defaults) == 0x20);
static_assert(offsetof(Render_Task_Context, Tasks) == 0x30);
static_assert(offsetof(Render_Task_Context, Task_Count) == 0xb0);
static_assert(offsetof(Render_Task_Context, Scale) == 0xb4);
static_assert(offsetof(Render_Task_Context, Float_State) == 0xb8);
static_assert(offsetof(Render_Task_Context, State_Enabled) == 0x1c4);
static_assert(offsetof(Render_Task_Context, QueueA) == 0x1c8);
static_assert(offsetof(Render_Task_Context, QueueA_Count) == 0x248);
static_assert(offsetof(Render_Task_Context, QueueB) == 0x250);
static_assert(offsetof(Render_Task_Context, QueueB_Count) == 0x2d0);
static_assert(offsetof(Render_Task_Context, Counters) == 0x6c2d4);
static_assert(offsetof(Render_Task_Context, Lists) == 0x6c2e8);
static_assert(sizeof(Render_Task_Context)==0x6c648);
// The recovered lists have two virtual slots: shared list identity and
// scalar deleting destructor. Context teardown detaches; Clear_Render_Tasks
// owns task deletion. Storage cannot move while memberships refer to it.
struct Render_Context_List_Vtable {
 const void* (*Type_Identity)(const void*);
 void* (*Destroy)(void*,std::uint32_t);
};
void* Initialize_Render_Context_Defaults(void* object);
void* Construct_Render_Task_Context(void* object,void* camera,void* target);
void Destroy_Render_Task_Context(void* object);
void* Destroy_Render_Context_List(void* object,std::uint32_t flags);
}
