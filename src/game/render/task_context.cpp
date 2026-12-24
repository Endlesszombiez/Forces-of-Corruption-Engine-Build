#include "task_context.hpp"
#include "game/net/packet_pool.hpp"
#include "game/render/particle_constants.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace engine::graphics {
namespace {
const void* List_Identity(const void*) {return Particle_List_Type_Identity();}
void* Destroy_Base_List(void* object,std::uint32_t flags);
const Render_Context_List_Vtable Base_List_Vtable{List_Identity,Destroy_Base_List};
const Render_Context_List_Vtable Task_List_Vtable{List_Identity,Destroy_Render_Context_List};
void* Destroy_Base_List(void* object,std::uint32_t flags) {
 static_cast<Render_Context_List*>(object)->Vtable=const_cast<Render_Context_List_Vtable*>(&Base_List_Vtable);
 if(flags&1)foundation::Deallocate_Sized(object,0x48);
 return object;
}
}
void* Initialize_Render_Context_Defaults(void* object) {
 auto* bytes=static_cast<std::uint8_t*>(object);
 const std::uint16_t flag=0;const float values[]={0.9f,1.0f,0.25f};
 std::memcpy(bytes,&flag,sizeof flag);std::memcpy(bytes+4,values,sizeof values);
 return object;
}
void* Construct_Render_Task_Context(void* object, void* context, void* target) {
    auto* self = static_cast<Render_Task_Context*>(object);
    self->Context = context;
    self->Count10 = 0;
    self->Target = target;
    self->Mask = 0xbff;
    self->Zero18 = 0;
    self->Enabled = 1;
    Initialize_Render_Context_Defaults(&self->Defaults);
    self->Task_Count = 0;
    self->QueueA_Count = 0;
    self->QueueB_Count = 0;
    for (auto& counter : self->Counters) counter = 0;
    for (auto& list : self->Lists) {
        list.Sentinel.Prev = nullptr;
        list.Sentinel.Links[0] = nullptr;
        list.Sentinel.Links[1] = nullptr;
        list.Sentinel.Links[2] = nullptr;
        list.Sentinel.Next = &list.Sentinel;
        list.Sentinel.Prev = &list.Sentinel;
        list.Count = 0;
        list.Enabled = 1;
        list.Tag = -999;
        list.Tail = nullptr;
        list.Sentinel.Links[1] = nullptr;
        list.Sentinel.Links[0] = nullptr;
        list.Vtable = const_cast<Render_Context_List_Vtable*>(&Task_List_Vtable);
    }
    std::memset(self->Tasks, 0, sizeof self->Tasks);
    std::memset(self->QueueA, 0, sizeof self->QueueA);
    std::memset(self->QueueB, 0, sizeof self->QueueB);
    std::memset(&self->Float_State, 0, sizeof self->Float_State);
    const auto count = self->Task_Count;
    self->State_Enabled = 1;
    self->Scale = 1.0f;
    self->Float_State.First = 1.0f;
    self->Tasks[count] = nullptr;
    ++self->Task_Count;
    self->Float_State.Second = 1.0f;
    self->Float_State.Third = 1.0f;
    return object;
}

void* Destroy_Render_Context_List(void* object,std::uint32_t flags) {
 auto& list=*static_cast<Render_Context_List*>(object);
 list.Vtable=const_cast<Render_Context_List_Vtable*>(&Task_List_Vtable);
 while(list.Sentinel.Prev!=&list.Sentinel) {void* removed;net::Take_Membership(object,&removed);}
 return Destroy_Base_List(object,flags);
}
void Destroy_Render_Task_Context(void* object) {
 auto* self=static_cast<Render_Task_Context*>(object);
 // Original decrements this stack depth before draining lists 11 through 0.
 --self->Task_Count;
 for(int i=11;i>=0;--i)Destroy_Render_Context_List(&self->Lists[i],0);
 // Defaults destructor 1401a20b0 is a single ret 0, verified offline.
}
}
REIMPL_REPLACE(0x140148db0,engine::graphics::Construct_Render_Task_Context);
REIMPL_REPLACE(0x140149330,engine::graphics::Destroy_Render_Task_Context);
REIMPL_REPLACE(0x140149ac0,engine::graphics::Destroy_Render_Context_List);
