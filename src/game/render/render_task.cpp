#include "render_task.hpp"
#include "mesh_batch.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <cstdlib>
namespace engine::graphics {
namespace {
// Slot2 of the abstract original base is CRT purecall, not a rendering method.
std::uintptr_t Abstract_Task_Draw(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t) {return static_cast<std::uintptr_t>(_purecall());}
// Slot3 in both recovered tables is the single-RET function14001fa90. These
// tasks use existing renderable geometry rather than the streaming fill path.

void* const Base_Task_Table[]={reinterpret_cast<void*>(Delete_Render_Task_68),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Abstract_Task_Draw),reinterpret_cast<void*>(Existing_Render_Task_Geometry_Fill)};
void* const Simple_Task_Table[]={reinterpret_cast<void*>(Delete_Render_Task_68),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Draw_Simple_Render_Task),reinterpret_cast<void*>(Existing_Render_Task_Geometry_Fill)};
void* Delete_Task(void* object,std::uint32_t flags,std::size_t bytes) {
 Install_Base_Render_Task_Table(object);
 static_cast<MultiLinkedListMember*>(object)->Unlink_All();
 if(flags&1)foundation::Deallocate_Sized(object,bytes);
 return object;
}
}
void Existing_Render_Task_Geometry_Fill() noexcept {}
const void* Render_Task_Identity() noexcept {static const Render_Task_Type identity{0,nullptr};return &identity;}
void Install_Base_Render_Task_Table(void* object) noexcept {static_cast<Render_Task*>(object)->VTable=const_cast<void**>(Base_Task_Table);}
void* Construct_Base_Render_Task(void* self, const void* state, void* task, void* context, void* argument) {
    auto* result = static_cast<Render_Task*>(self);
    auto* source = static_cast<const Task_Construction_State*>(state);
    Install_Base_Render_Task_Table(self);
    result->SelectedContext = nullptr;
    result->Argument = argument; result->Link = 0; result->Flags = 0;
    result->Pending = 0; result->Status = 0; result->Task = task; result->Context = context;
    // The source index is loaded once before the four dword reads/stores.
    const auto rectangle_index = source->RectangleIndex;
    for (int i = 0; i != 4; ++i) result->Rectangle.Words[i] = source->Rectangles[rectangle_index].Words[i];
    result->SelectedContext = source->Contexts[source->ContextIndex];
    return self;
}

void* Construct_Simple_Render_Task(void* object,const void* state,void* source,void* material,void* position) {
 Construct_Base_Render_Task(object,state,source,material,position);
 static_cast<Render_Task*>(object)->VTable=const_cast<void**>(Simple_Task_Table);
 return object;
}
std::uintptr_t Draw_Simple_Render_Task(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    void* object = static_cast<Render_Task*>(self)->Task;
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Fn**>(object))[9](object, pass_rdx, pass_r8, pass_r9);
}

void* Delete_Render_Task_68(void* object,std::uint32_t flags){return Delete_Task(object,flags,0x68);}
void* Delete_Render_Task_70(void* object,std::uint32_t flags){return Delete_Task(object,flags,0x70);}
void* Delete_Render_Task_78(void* object,std::uint32_t flags){return Delete_Task(object,flags,0x78);}
void* Delete_Render_Task_80(void* object,std::uint32_t flags){// Always perform native unlink and base-table installation.
 if((flags&1)&&mesh_batch::Arena::Retire(object))flags&=~1u;
 return Delete_Task(object,flags,0x80);}
void* Delete_Render_Task_88(void* object,std::uint32_t flags){return Delete_Task(object,flags,0x88);}
}
REIMPL_REPLACE(0x14015e020,engine::graphics::Construct_Base_Render_Task);
REIMPL_REPLACE(0x14015e0b0,engine::graphics::Draw_Simple_Render_Task);
REIMPL_REPLACE(0x14013b800,engine::graphics::Render_Task_Identity);
REIMPL_REPLACE(0x14013b790,engine::graphics::Delete_Render_Task_68);
REIMPL_REPLACE(0x140194680,engine::graphics::Delete_Render_Task_70);
REIMPL_REPLACE(0x140175e00,engine::graphics::Delete_Render_Task_78);
REIMPL_REPLACE(0x14015e290,engine::graphics::Delete_Render_Task_80);
REIMPL_REPLACE(0x14013b750,engine::graphics::Delete_Render_Task_88);
