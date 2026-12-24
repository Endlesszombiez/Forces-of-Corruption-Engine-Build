#include "game/audio/sound_manager_storage.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <memory>
#include <cstring>
void leaf_ha::Reset_Object_D4CF0(void* object) {
    auto* state=static_cast<audio::SoundManagerStorage*>(object);
    state->Enabled=0;state->Counter=0;
    state->Name.Size=0;const_cast<char*>(state->Name.c_str())[0]=0;
    auto* head=state->Files.Head;
    foundation::Erase_String_Tree50(&state->Files,&state->Files,head->Parent);
    head->Parent=head->Left=head->Right=head;state->Files.Count=0;
    auto* list=state->FileList.Head;
    foundation::Free_String_List38(&state->FileList,list);
    list->Next=list->Prev=list;state->FileList.Count=0;
    state->Epoch=1;foundation::Clear_UInt32_Pointer_Map(&state->Resources);
    state->Definitions.Last=state->Definitions.First;state->Pending.Last=state->Pending.First;
    // This reset releases pointer storage only; stopping playback and destroying
    // definitions are separate manager operations in the recovered engine.
    if(state->Active.Vector){
        if(state->Active.IsAllocated)HeapFree(GetProcessHeap(),0,state->Active.Vector);
        else foundation::Deallocate(state->Active.Vector);
        state->Active.VectorMax=0;state->Active.Vector=nullptr;state->Active.ActiveCount=0;
    }
    state->Flag=0;state->Flags=0x01010101;for(auto& index:state->Indices)index=-1;state->Gain=1;
}
REIMPL_REPLACE(0x1402d4cf0,leaf_ha::Reset_Object_D4CF0);

namespace {
struct ActiveDispatch{void* (*Destroy)(void*,std::uint32_t) noexcept;};
const ActiveDispatch active_dispatch{audio::Delete_Active_Sound_Array};
struct Free{void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct MapStage{foundation::UInt32PointerMap* Map;~MapStage(){if(Map)foundation::Destroy_UInt32_Pointer_Map(Map);}};
}
void audio::Bind_Active_Sound_Array(void* object) noexcept {
    static_cast<DynamicVectorClass<void*>*>(object)->VTable=const_cast<ActiveDispatch*>(&active_dispatch);
}
void audio::Destroy_Active_Sound_Array(void* object) noexcept {
    Bind_Active_Sound_Array(object);auto* array=static_cast<DynamicVectorClass<void*>*>(object);
    if(!array->Vector)return;
    if(array->IsAllocated)HeapFree(GetProcessHeap(),0,array->Vector);
    else foundation::Deallocate(array->Vector);
    array->VectorMax=0;array->Vector=nullptr;array->ActiveCount=0;
}
REIMPL_REPLACE(0x1402d3ce0,audio::Destroy_Active_Sound_Array);
void* audio::Delete_Active_Sound_Array(void* object,std::uint32_t flags) noexcept {
    Destroy_Active_Sound_Array(object);if(flags&1)foundation::Deallocate_Sized(object,0x18);return object;
}
REIMPL_REPLACE(0x1402d3d50,audio::Delete_Active_Sound_Array);
void audio::Initialize_Sound_Manager_Storage(void* object) {
    auto* state=static_cast<SoundManagerStorage*>(object);
    SoundManagerStorage staged;std::memcpy(&staged,state,sizeof(staged));
    foundation::Initialize_UInt32_Pointer_Map(&staged.Resources);MapStage map{&staged.Resources};
    std::unique_ptr<foundation::StringTreeLinks,Free> tree(static_cast<foundation::StringTreeLinks*>(foundation::Allocate(0x50)));
    std::unique_ptr<game_stl::ListNode,Free> list(static_cast<game_stl::ListNode*>(foundation::Allocate(0x38)));
    tree->Left=tree->Parent=tree->Right=tree.get();tree->Color=1;tree->IsNil=1;
    list->Next=list->Prev=list.get();
    staged.Files={tree.get(),0};staged.FileList={list.get(),0};
    staged.Definitions={nullptr,nullptr,nullptr};staged.Pending={nullptr,nullptr,nullptr};
    Bind_Active_Sound_Array(&staged.Active);staged.Active.Vector=nullptr;staged.Active.ActiveCount=0;staged.Active.VectorMax=0;staged.Active.IsAllocated=0;
    staged.Name.Pointer=nullptr;staged.Name.Size=0;staged.Name.Capacity=15;
    leaf_ha::Reset_Object_D4CF0(&staged);
    std::memcpy(state,&staged,sizeof(staged));map.Map=nullptr;tree.release();list.release();
}
void audio::Destroy_Sound_Manager_Storage(void* object) noexcept {
    auto* state=static_cast<SoundManagerStorage*>(object);leaf_ha::Reset_Object_D4CF0(state);
    foundation::Free_String_List38(&state->FileList,state->FileList.Head);
    foundation::Deallocate_Sized(state->FileList.Head,0x38);
    foundation::Erase_String_Tree50(&state->Files,&state->Files,state->Files.Head->Parent);
    foundation::Deallocate_Sized(state->Files.Head,0x50);
    foundation::Tidy_Trivial_Vector12(&state->Pending);game_stl::Tidy(&state->Name);
    Destroy_Active_Sound_Array(&state->Active);
    if(state->Definitions.First)game_stl::Free_Storage(&state->Definitions);
    foundation::Destroy_UInt32_Pointer_Map(&state->Resources);
}
