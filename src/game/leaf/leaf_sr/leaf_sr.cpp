#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/foundation/type_value_copy.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_il/leaf_api_il.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/cleanup.hpp"
#include "game/events/ev_b/production_event.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/lua/script/thread_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/events/ev_a/frame_sync_event.hpp"
#include <new>
#include "game/net/connection_metrics.hpp"
#include "game/render/color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_fragments.hpp"
#include "game/net/packet_chain.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "leaf_api_sr.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_gg/leaf_api_gg.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include <cstddef>
#include <bit>
#include <winsock2.h>
#include <windows.h>

namespace {
// GUIGadgetEditboxClass, cursor state from 1401e75d0; vtable 1408503c8.
struct Editbox {
    void** Vtable;
    std::uint8_t Pad08[0x70];
    std::uint8_t Enabled;
    std::uint8_t Pad79[0x19];
    std::uint8_t Focused;
    std::uint8_t Pad93[0x85];
    std::uint8_t Cursor_On;
    std::uint8_t Pad119[3];
    std::int32_t Cursor_Ticks;
};
static_assert(offsetof(Editbox, Enabled)==0x78);
static_assert(offsetof(Editbox, Focused)==0x92);
static_assert(offsetof(Editbox, Cursor_On)==0x118);
static_assert(offsetof(Editbox, Cursor_Ticks)==0x11c);
struct UIEvent { std::uint8_t Pad[0xa8]; std::int32_t ID; };
static_assert(offsetof(UIEvent, ID)==0xa8);
struct Target { std::uint8_t Pad[0x1648]; std::uint64_t Mask; };
static_assert(offsetof(Target, Mask)==0x1648);
struct MinimumHolder { std::uint8_t Pad[0x160]; void* Minimum; };
static_assert(offsetof(MinimumHolder, Minimum)==0x160);
struct ObjectType { std::uint8_t Pad[0x520]; void* Minimum; };
static_assert(offsetof(ObjectType, Minimum)==0x520);
struct Object {
    std::uint8_t Pad[0xf0]; MinimumHolder* Holder;
    std::uint8_t PadF8[0x18]; void* Links;
    std::uint8_t Pad118[0x180]; ObjectType* Type;
    std::uint8_t Pad2A0[0xa8]; std::int8_t Owner;
};
static_assert(offsetof(Object, Holder)==0xf0);
static_assert(offsetof(Object, Links)==0x110);
static_assert(offsetof(Object, Type)==0x298);
static_assert(offsetof(Object, Owner)==0x348);
struct Behavior { std::uint8_t Pad[0x28]; Object* Owner; };
static_assert(offsetof(Behavior, Owner)==0x28);
struct QueuedValue { std::uint8_t Pad[0x20]; std::int32_t ID; };
static_assert(offsetof(QueuedValue, ID)==0x20);
struct QueueNode { QueueNode* Next; QueueNode* Prev; QueuedValue* Value; };
static_assert(offsetof(QueueNode, Next)==0);
static_assert(offsetof(QueueNode, Value)==0x10);
struct Queue {
    QueueNode* Head; std::uint64_t Size; std::uint8_t Pad10[0x18];
    HANDLE Mutex; const char* Mutex_Owner;
};
static_assert(offsetof(Queue, Head)==0);
static_assert(offsetof(Queue, Size)==8);
static_assert(offsetof(Queue, Mutex)==0x28);
static_assert(offsetof(Queue, Mutex_Owner)==0x30);
struct NamedInt { game_stl::String Name; std::int32_t Value; std::uint8_t Pad[4]; };
static_assert(sizeof(NamedInt)==0x28);
static_assert(offsetof(NamedInt, Name)==0);
static_assert(offsetof(NamedInt, Value)==0x20);
struct PlayerState { std::uint8_t Pad[0x108]; std::uint8_t Disconnected; };
static_assert(offsetof(PlayerState, Disconnected)==0x108);
struct Player {
    std::uint8_t Pad[0x28]; game_stl::WString Name;
    std::uint8_t Pad48[4]; std::int32_t Connection_ID;
    std::uint8_t Pad50[8]; std::uint16_t Connection_Word;
    std::uint8_t Pad5A[8]; std::uint8_t Active;
    std::uint8_t Pad63[5]; PlayerState* State;
};
static_assert(offsetof(Player, Name)==0x28);
static_assert(offsetof(Player, Connection_ID)==0x4c);
static_assert(offsetof(Player, Connection_Word)==0x58);
static_assert(offsetof(Player, Active)==0x62);
static_assert(offsetof(Player, State)==0x68);
struct Connection {
    std::int32_t Kind; std::uint8_t Pad04[0x14]; std::int32_t ID;
    std::uint8_t Pad1C[0x24]; std::uint16_t Word;
};
static_assert(offsetof(Connection, Kind)==0);
static_assert(offsetof(Connection, ID)==0x18);
static_assert(offsetof(Connection, Word)==0x40);
}
namespace leaf {
void Set_Global_Uniform_Quad_Thunk_SR(float value) { Set_Global_Uniform_Quad_SD(value); }
REIMPL_REPLACE(0x14013d9a0, leaf::Set_Global_Uniform_Quad_Thunk_SR);

std::uintptr_t Tick_Editbox_Cursor_SR(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto* box=static_cast<Editbox*>(self);
    const auto saved=Save_Current_Dword_SD(self);
    if (box->Enabled && box->Focused) {
        box->Cursor_Ticks=static_cast<std::int32_t>(static_cast<std::uint32_t>(box->Cursor_Ticks)-1);
        if (box->Cursor_Ticks<=0) {
            const bool was_on=box->Cursor_On!=0;
            box->Cursor_On=!was_on;
            // GUIGadgetEditboxClass slots 25/26: 1401e5150/1401e5100;
            // IME overrides 1401f42d0/1401f42a0. Integer-only tails, rule 5.
            // Only rcx is consumed by these implementations; preserve all tail positions.
            using Fn=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
            return reinterpret_cast<Fn>(box->Vtable[was_on?26:25])(self,pass_rdx,pass_r8,pass_r9);
        }
    }
    return saved;
}
REIMPL_REPLACE(0x1401e75d0, leaf::Tick_Editbox_Cursor_SR);

void Create_UI_Event_SR(void*, void* event) {
    const auto id=static_cast<UIEvent*>(event)->ID;
    if (static_cast<std::uint32_t>(id)-0x1d5u>9) return;
    void* value=events::Create_Production_Event();
    Store_Record_0x48_To_0x5c(value,0,0x3fffff,-1,1,id<=0x1d9?3:2,id-(id<=0x1d9?0x1d5:0x1da));
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),value);
}
REIMPL_REPLACE(0x1402e71b0, leaf::Create_UI_Event_SR);

float Get_Target_Minimum_SR(void* self, void* target) {
    auto* behavior=static_cast<Behavior*>(self);
    if (!target || Has_Mask_SE(behavior->Owner->Type,static_cast<Target*>(target)->Mask))
        return -::engine::constants::Scalar_One;
    auto* object=behavior->Owner;
    if (!object->Holder) return ::engine::constants::Scalar_One;
    void* minimum=object->Holder->Minimum;
    if (!minimum) {
        auto* type=object->Type;
        if (object->Owner!=-1) {
            if (!object->Links || !Get_First_Node_Link(object->Links)) return ::engine::constants::Scalar_One;
            type=static_cast<Object*>(Get_First_Node_Link(behavior->Owner->Links))->Type;
        }
        minimum=type->Minimum;
        if (!minimum) return ::engine::constants::Scalar_One;
    }
    return Minimum_Matching_Value_LA(minimum,target);
}
REIMPL_REPLACE(0x140566ba0, leaf::Get_Target_Minimum_SR);

std::uint32_t Has_Queued_ID_SR(void* self, std::int32_t id) {
    auto* queue=static_cast<Queue*>(self);
    if (!queue->Size) return 0;
    using Wait=DWORD(WINAPI*)(HANDLE,DWORD);
    if ((*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(queue->Mutex,10000)==0) queue->Mutex_Owner=nullptr;
    else Debug_Printf("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012",queue->Mutex_Owner?queue->Mutex_Owner:"Unknown");
    std::uint32_t found=0;
    for(auto* node=queue->Head->Next;node!=queue->Head;node=node->Next) {
        if(node->Value && node->Value->ID==id) { found=1; break; }
    }
    const auto* owner=queue->Mutex_Owner;
    queue->Mutex_Owner=nullptr;
    using Release=BOOL(WINAPI*)(HANDLE);
    if (!(*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(queue->Mutex)) {
        using Error=DWORD(WINAPI*)();
        const auto error=(*reimpl::at<Error>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner);
    }
    return found;
}
REIMPL_REPLACE(0x1402174b0, leaf::Has_Queued_ID_SR);

void* Assign_Named_Int_Vector_SR(void* self,const void* source) {
    auto* dst=static_cast<game_stl::Vector<NamedInt>*>(self);
    auto* src=static_cast<const game_stl::Vector<NamedInt>*>(source);
    if(dst==src)return self;
    const auto count=src->First?src->size():0;
    auto size=dst->First?dst->size():0;
    const auto capacity=dst->First?dst->capacity():0;
    if(size<count){
        if(capacity<count){Discard_And_Reserve_Names_SI(self,count);size=0;}
        if(size)Copy_Named_Int_Entries_BA(src->First,src->First+size,dst->First);
        for(auto i=size;i<count;++i){
            game_stl::String pending;game_stl::Construct_Empty(&pending);
            struct Cleanup{game_stl::String& Value;~Cleanup(){game_stl::Tidy(&Value);}} cleanup{pending};
            Assign_String_TA(&pending,src->First[i].Name.c_str(),src->First[i].Name.Size);
            dst->Last->Name=pending;game_stl::Construct_Empty(&pending);
            dst->Last->Value=src->First[i].Value;++dst->Last;
        }
    }else{
        if(count)Copy_Named_Int_Entries_BA(src->First,src->Last,dst->First);
        auto* end=count?dst->First+count:dst->First;
        if(size>count)statics::Destroy_Range_Strings<0x28>(reinterpret_cast<std::uint8_t*>(end),reinterpret_cast<std::uint8_t*>(dst->Last));
        dst->Last=end;
    }
    return self;
}
REIMPL_REPLACE(0x14036beb0, leaf::Assign_Named_Int_Vector_SR);

void Fixup_Loaded_Connections_SR() {
    auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
    const auto count=static_cast<std::int32_t>(players->size());
    for(std::int32_t i=1;i<count;++i) {
        auto* player=reimpl::original<Player*(*)(void*,std::int32_t)>(0x140294be0)(players,i);
        if(!player->Active || (player->State && player->State->Disconnected)) continue;
        game_stl::String name;
        Construct_Utf8_From_Wide_BV(&name,player->Name.c_str());
        auto* connection=static_cast<Connection*>(Find_Connection_By_Name(net::Primary_Connections(),name.c_str()));
        if(connection && connection->Kind==4) {
            if(player->Connection_ID!=connection->ID) {
                Debug_Printf("%s -- Player: %s(%d) post load connection id change to %d\012","MPConnectDialogClass::Fixup_Connection_IDs_From_Load",name.c_str(),connection->ID,player->Connection_ID);
                connection->ID=player->Connection_ID;
            }
            Copy_Word_RW(&player->Connection_Word,&connection->Word);
        }
        if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    }
}
REIMPL_REPLACE(0x1400cc650, leaf::Fixup_Loaded_Connections_SR);
}

namespace {
// Original names unknown; ownership and tree links from 1400cd060/1404ea900.
struct RefMember { void** Vtable; };
struct RefObject { std::uint8_t Pad[0x18]; RefMember Reference; };
static_assert(offsetof(RefObject, Reference)==0x18);
struct FogType { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(FogType, Name)==0xf8);
struct FogModel { void* Model; std::uint8_t Pad08[0x18]; std::int32_t ID; std::uint8_t Pad24[4]; FogType* Type; };
static_assert(offsetof(FogModel, Model)==0);
static_assert(offsetof(FogModel, ID)==0x20);
static_assert(offsetof(FogModel, Type)==0x28);
struct FogNode {
    FogNode* Left; FogNode* Parent; FogNode* Right;
    std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad1A[0xe]; FogModel* Value;
};
static_assert(offsetof(FogNode, Left)==0);
static_assert(offsetof(FogNode, Parent)==8);
static_assert(offsetof(FogNode, Right)==0x10);
static_assert(offsetof(FogNode, Nil)==0x19);
static_assert(offsetof(FogNode, Value)==0x28);
struct FogManager { FogNode* Head; std::uint64_t Size; void* Scene; void* Scene_Owner; };
static_assert(offsetof(FogManager, Head)==0);
static_assert(offsetof(FogManager, Scene)==0x10);
static_assert(offsetof(FogManager, Scene_Owner)==0x18);
FogNode* Next_Fog_Node(FogNode* node) {
    if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; return node; }
    auto* parent=node->Parent;
    while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; }
    return parent;
}
struct CreditPlayer { std::uint8_t Pad[0x70]; float Credits; };
static_assert(offsetof(CreditPlayer, Credits)==0x70);
}
namespace leaf {
void Discard_And_Grow_References_SR(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<RefObject*>*>(self);
    constexpr std::uint64_t max=0x1fffffffffffffff;
    if(count>max) Throw_Container_Length_RX();
    const auto capacity=v->capacity();
    const auto half=capacity>>1;
    const auto grown=capacity>max-half?max:(capacity+half<count?count:capacity+half);
    if(v->First) {
        auto* last=v->Last;
        for(auto* item=v->First;item!=last;++item) if(*item) {
            // signature from call site 1400cd0e7: rcx is reference subobject,
            // other registers are volatile/unused. Slot 1 release, result ignored.
            auto* ref=&(*item)->Reference;
            reinterpret_cast<void(*)(void*)>(ref->Vtable[1])(ref);
        }
        game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
        v->First=nullptr; v->Last=nullptr; v->End=nullptr;
    }
    auto* first=static_cast<RefObject**>(game_stl::Allocate_Bytes(grown*8));
    v->First=first; v->Last=first; v->End=first+grown;
}
REIMPL_REPLACE(0x1400cd060,leaf::Discard_And_Grow_References_SR);
void Restore_Fogged_Models_SR(void* self) {
    auto* manager=static_cast<FogManager*>(self);
    if(!manager->Scene_Owner) return;
    // signature from call site 1404ea919: only rcx defined; full rax stored.
    using GetScene=void*(*)(void*);
    manager->Scene=(*reinterpret_cast<GetScene**>(manager->Scene_Owner))[32](manager->Scene_Owner);
    if(!manager->Scene) return;
    for(auto* node=manager->Head->Left;node!=manager->Head;) {
        auto* model=node->Value;
        if(!model) {
            auto* next=Next_Fog_Node(node);
            auto* erased=Extract_Tree_Node_LH(manager,node);
            game_stl::Game_Delete(erased,0x30); node=next;
        } else {
            if(model->Model) {
                // signature from call site 1404ea9ce: rcx scene, rdx model;
                // return ignored. Slot 5 adds a render object to the scene.
                using Add=void(*)(void*,void*);
                (*reinterpret_cast<Add**>(manager->Scene))[5](manager->Scene,model->Model);
                Debug_Printf("y",model->ID,model->Type->Name.c_str());
            }
            node=Next_Fog_Node(node);
        }
    }
}
REIMPL_REPLACE(0x1404ea900,leaf::Restore_Fogged_Models_SR);
void Update_Command_Cost_SR(void* self,void* button) {
    auto* root=static_cast<leaf_c::ParentSlotNode*>(button);
    const auto id=static_cast<std::uint32_t>(leaf_c::Root_Slot(root,0));
    auto* type=foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(),id);
    if(!type) return;
    auto* object=reinterpret_cast<void*>(leaf_c::Root_Slot(root,1));
    if(!object) return;
    // signature from call site 1402feea1: rcx object, edx behavior ID 41;
    // r8 holds its vtable, not an argument. Full rax is a behavior pointer.
    using Query=void*(*)(void*,std::uint32_t);
    auto* behavior=(*reinterpret_cast<Query**>(object))[2](object,0x29);
    if(!behavior) { CommandBar_Set_Selection_OT(self,0,0); return; }
    auto* player=static_cast<CreditPlayer*>(Current_Pointer(::players::Primary_Field<void>()));
    bool affordable=true;
    if(static_cast<float>(Scaled_Tactical_Cost_QB(type,player))>player->Credits && !Flag62_Zero_Or_Global_Byte(player)) affordable=false;
    Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(std::uintptr_t{affordable?3u:2u}),2);
    const bool ready=Record150_Level_Le_Global_Level_Entry(behavior,object);
    if(!ready) {
        const float ratio=reimpl::original<float(*)(void*,void*)>(0x14042e210)(behavior,object);
        // signature from call site 1402fef43: rcx button, xmm1 ratio, r8d 0.
        using Ratio=void(*)(void*,float,std::uint32_t);
        (*reinterpret_cast<Ratio**>(button))[30](button,ratio,0);
    }
    const bool enabled=ready && affordable;
    // signature from call sites 1402fef55/1402fefb1: rcx, dl/edx only.
    using Disable=void(*)(void*,std::uint32_t);
    (*reinterpret_cast<Disable**>(button))[16](button,enabled?0:1);
    float color[4];
    const auto shade=enabled?255:128;
    engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,shade,shade,shade,255);
    // signature from call site 1402fef7f: rcx button, rdx color; no result.
    using Color=void(*)(void*,const float*);
    (*reinterpret_cast<Color**>(button))[2](button,color);

}
REIMPL_REPLACE(0x1402fee40,leaf::Update_Command_Cost_SR);
}

namespace {
// std::deque map fields, 14007c6b0. The map contains qword block pointers.
struct DequeMap { std::uint64_t Unknown; std::uint64_t* Map; std::uint64_t Capacity; std::uint64_t Offset; };
static_assert(offsetof(DequeMap, Map)==8);
static_assert(offsetof(DequeMap, Capacity)==0x10);
static_assert(offsetof(DequeMap, Offset)==0x18);
struct PairDwords { std::uint32_t A,B; };
static_assert(sizeof(PairDwords)==8);
struct RefValue { void* Reference; std::uint32_t Value; std::uint8_t Pad[4]; };
static_assert(sizeof(RefValue)==0x10);
static_assert(offsetof(RefValue, Reference)==0);
static_assert(offsetof(RefValue, Value)==8);
std::uint64_t Grow_Capacity(std::uint64_t capacity,std::uint64_t need,std::uint64_t maximum,bool clamp) {
    if(capacity>maximum-(capacity>>1)) {
        if(clamp) return maximum;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    const auto grown=capacity+(capacity>>1); return grown<need?need:grown;
}
// signature from call sites 1406a35b0/1406a35f9: rcx reference,
// other argument registers are not parameters; result ignored, slot 0 retain.
void Retain_Reference(void* object) {
    if(object) { using Fn=void(*)(void*); (*reinterpret_cast<Fn**>(object))[0](object); }
}
}
namespace leaf {



void Grow_Reference_Value_Vector_SR(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<RefValue>*>(self);
    if(count>0xfffffffffffffff) Throw_Container_Length_RX();
    const auto size=v->size();
    const auto cap=Grow_Capacity(v->capacity(),count,0xfffffffffffffff,false);
    auto* data=static_cast<RefValue*>(game_stl::Allocate_Bytes(cap*16));
    for(auto* out=data+size;out!=data+count;++out) { out->Reference=nullptr; out->Value=0; }
    auto* out=data;
    for(auto* in=v->First;in!=v->Last;++in,++out) std::memcpy(out,in,16);
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*16);
    v->First=data; v->Last=data+count; v->End=data+cap;
}
REIMPL_REPLACE(0x140693a50,leaf::Grow_Reference_Value_Vector_SR);
void* Insert_Moved_Named_Int_SR(void* self,void* position,void* value) {
    auto* v=static_cast<game_stl::Vector<NamedInt>*>(self);
    auto* pos=static_cast<NamedInt*>(position);
    auto* source=static_cast<NamedInt*>(value);
    const auto index=pos-v->First; const auto size=v->size();
    if(size==0x666666666666666) Throw_Container_Length_RX();
    const auto cap=Grow_Capacity(v->capacity(),size+1,0x666666666666666,true);
    auto* data=static_cast<NamedInt*>(statics::Allocate<40>(self,cap));
    auto* inserted=data+index;
    inserted->Name.Pointer=nullptr; inserted->Name.Size=0; inserted->Name.Capacity=0;
    std::memcpy(&inserted->Name,&source->Name,16);
    std::memcpy(reinterpret_cast<std::uint8_t*>(&inserted->Name)+16,reinterpret_cast<std::uint8_t*>(&source->Name)+16,16);
    game_stl::Construct_Empty(&source->Name); inserted->Value=source->Value;
    using Move=void*(*)(void*,void*,void*,std::uintptr_t);
    if(pos==v->Last) Move_Name_Dword_Records_JC(v->First,v->Last,data);
    else {
        Move_Name_Dword_Records_JC(v->First,pos,data);
        Move_Name_Dword_Records_JC(pos,v->Last,inserted+1);
    }
    Reset_Vector_Records40_JN(self,data,size+1,cap); return inserted;
}
REIMPL_REPLACE(0x1405f85d0,leaf::Insert_Moved_Named_Int_SR);
void* Insert_Reference_Value_SR(void* self,void* position,void* value) {
    auto* v=static_cast<game_stl::Vector<RefValue>*>(self);
    auto* pos=static_cast<RefValue*>(position); auto* source=static_cast<RefValue*>(value);
    const auto index=pos-v->First; const auto size=v->size();
    if(size==0xfffffffffffffff) Throw_Container_Length_RX();
    const auto cap=Grow_Capacity(v->capacity(),size+1,0xfffffffffffffff,true);
    auto* data=static_cast<RefValue*>(Allocate_Count_Records_16_IY(self,cap));
    struct Pending {RefValue* Data;std::uint64_t Capacity,Index,Prefix=0,Suffix=0;bool Inserted=false;};Pending pending{data,cap,static_cast<std::uint64_t>(index)};
    return engine::lua::With_Cleanup(&pending,+[](void* p) noexcept{
        auto* s=static_cast<Pending*>(p);if(!s->Data)return;
        auto release=[](void* value){if(value)(*reinterpret_cast<void(***)(void*)>(value))[1](value);};
        if(s->Inserted)release(s->Data[s->Index].Reference);
        for(std::uint64_t i=0;i<s->Prefix;++i)release(s->Data[i].Reference);
        for(std::uint64_t i=0;i<s->Suffix;++i)release(s->Data[s->Index+1+i].Reference);
        game_stl::Deallocate_Bytes(s->Data,s->Capacity*16);
    },[&]()->void*{
        auto* inserted=data+index;inserted->Reference=source->Reference;Retain_Reference(source->Reference);pending.Inserted=true;inserted->Value=source->Value;
        for(auto* in=v->First;in!=pos;++in){auto* out=data+pending.Prefix;out->Reference=in->Reference;Retain_Reference(in->Reference);++pending.Prefix;out->Value=in->Value;}
        for(auto* in=pos;in!=v->Last;++in){auto* out=inserted+1+pending.Suffix;out->Reference=in->Reference;Retain_Reference(in->Reference);++pending.Suffix;out->Value=in->Value;}
        Reset_Weighted_Lua_Vector_MT(self,data,size+1,cap);pending.Data=nullptr;return inserted;
    });
}
REIMPL_REPLACE(0x1406a34f0,leaf::Insert_Reference_Value_SR);
}

namespace {
struct Record28 { std::uint32_t Words[7]; };
static_assert(sizeof(Record28)==28);
struct TwoStrings80 { std::uint64_t Prefix; game_stl::String First; std::uint64_t Middle; game_stl::String Second; };
static_assert(sizeof(TwoStrings80)==0x50);
static_assert(offsetof(TwoStrings80,First)==8);
static_assert(offsetof(TwoStrings80,Second)==0x30);
// WinsockAsyncSocketImpl, offsets from 140227410.
struct AsyncSocket {
    void** Vtable; std::uint64_t Unknown08; SOCKET Socket;
    std::uint8_t Address[8]; std::int32_t Receive_Size,Send_Size;
    std::uint8_t Nonblocking,Broadcast;
};
static_assert(offsetof(AsyncSocket,Socket)==0x10);
static_assert(offsetof(AsyncSocket,Address)==0x18);
static_assert(offsetof(AsyncSocket,Receive_Size)==0x20);
static_assert(offsetof(AsyncSocket,Send_Size)==0x24);
static_assert(offsetof(AsyncSocket,Nonblocking)==0x28);
static_assert(offsetof(AsyncSocket,Broadcast)==0x29);

}
namespace leaf {
void* Insert_Record28_SR(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record28>*>(self); auto* pos=static_cast<Record28*>(position);
    const auto index=pos-v->First,size=v->Last-v->First;
    if(size==0x924924924924924) Throw_Container_Length_RX();
    const auto cap=Grow_Capacity(v->capacity(),static_cast<std::uint64_t>(size)+1,0x924924924924924,true);
    auto* data=static_cast<Record28*>(statics::Allocate<28>(self,cap));
    auto* inserted=data+index; *inserted=*static_cast<const Record28*>(value);
    if(pos==v->Last) { auto* out=data; for(auto* in=v->First;in!=v->Last;++in,++out) *out=*in; }
    else {
        using Copy=void*(*)(void*,void*,void*,void*);
        reimpl::original<Copy>(0x140231be0)(self,v->First,pos,data);
        reimpl::original<Copy>(0x140231be0)(self,pos,v->Last,inserted+1);
    }
    reimpl::original<void(*)(void*,void*,std::uint64_t,std::uint64_t)>(0x140170790)(self,data,static_cast<std::uint64_t>(size)+1,cap);
    return inserted;
}
REIMPL_REPLACE(0x140231900,leaf::Insert_Record28_SR);
void Grow_Two_String_Vector_SR(void* self,std::uint64_t count,const std::uint8_t* tag) {
    auto* v=static_cast<game_stl::Vector<TwoStrings80>*>(self);
    if(count>0x333333333333333) Throw_Container_Length_RX();
    const auto size=v->size(); const auto cap=Grow_Capacity(v->capacity(),count,0x333333333333333,false);
    auto* data=static_cast<TwoStrings80*>(game_stl::Allocate_Bytes(cap*80));
    reimpl::original<void*(*)(void*,void*,std::uint64_t,std::uint8_t)>(0x140250620)(self,data+size,count-size,*tag);
    Move_Two_String_Records_KK(self,v->First,v->Last,data);
    if(v->First) {
        reimpl::original<void(*)(void*,void*,void*)>(0x14024c6c0)(v->First,v->Last,self);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*80);
    }
    v->First=data; v->Last=data+count; v->End=data+cap;
}
REIMPL_REPLACE(0x14024cc00,leaf::Grow_Two_String_Vector_SR);



}

namespace {
// Original names unknown. UI icon fields established by 1403d9c10/1403e1280.
struct IconType { std::uint8_t Pad[0x1820]; game_stl::String Icon; };
static_assert(offsetof(IconType,Icon)==0x1820);
struct IconObject { std::uint8_t Pad[0x50]; std::uint32_t ID; std::uint8_t Pad54[0x244]; IconType* Type; };
static_assert(offsetof(IconObject,ID)==0x50);
static_assert(offsetof(IconObject,Type)==0x298);
struct CommandOwner { std::uint8_t Pad[0x2150]; void* Production; std::uint8_t Pad2158[0x98c]; std::uint8_t Disabled; };
static_assert(offsetof(CommandOwner,Production)==0x2150);
static_assert(offsetof(CommandOwner,Disabled)==0x2ae4);
struct DynamicObjects { std::uint64_t Unknown; IconObject** Data; std::int32_t Count; };
static_assert(offsetof(DynamicObjects,Data)==8);
static_assert(offsetof(DynamicObjects,Count)==0x10);
void* Root_Value(void* object,std::int32_t slot) { return reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(object),slot)); }
// signatures from call sites 1403d9cb0/1403d9e66 and 1403e135a/1403e1368:
// rcx receiver, edx or dl flag; results ignored, slots 16 / 15.
void Icon_Flag(void* object,std::size_t slot,std::uint32_t flag) { using Fn=void(*)(void*,std::uint32_t); (*reinterpret_cast<Fn**>(object))[slot](object,flag); }
// signature from 1403d9cfe / 1403e133d: rcx, rdx icon string, r8d 0.
void Icon_Texture(void* object,const char* name) { using Fn=void(*)(void*,const char*,std::uint32_t); (*reinterpret_cast<Fn**>(object))[20](object,name,0); }
// signature from 1403e1376/1403e14af: rcx, rdx color, ignored result, slot 3.
void Icon_Color(void* object,const float* color) { using Fn=void(*)(void*,const float*); (*reinterpret_cast<Fn**>(object))[3](object,color); }
void White(float* color) { engine::graphics::Color_Constructor<float*(*)(float*,int,int,int,int)>(color,255,255,255,255); }

void Set_Object_Icon(void* icon,IconObject* object) {
    game_stl::String copy; leaf::Copy_String_Construct(&copy,&object->Type->Icon);
    Icon_Texture(icon,copy.c_str());
    if(copy.Capacity>=16) game_stl::Deallocate_Bytes(copy.Pointer,copy.Capacity+1);
}
void Post_Marker_Event(IconObject* object,void* icon) {
    auto id=*static_cast<std::uint32_t*>(Root_Value(icon,1));
    void* event=game_stl::Game_New(0x50);
    if(event) event=leaf::Construct_SetMarkerID_Event(event);
    leaf::Set_Dword_Pair_RV(event,object->ID,id);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
struct StringPair80 { game_stl::String First,Second; std::uint64_t A,B; };
static_assert(sizeof(StringPair80)==80);
static_assert(offsetof(StringPair80,First)==0);
static_assert(offsetof(StringPair80,Second)==0x20);
static_assert(offsetof(StringPair80,A)==0x40);
static_assert(offsetof(StringPair80,B)==0x48);
// Pointer chain and hash record layouts from 1406c2b20.
struct HashNode { HashNode* Next; HashNode* Prev; void* Key; std::uint8_t Pad18[0x18]; void* Owner; };
static_assert(offsetof(HashNode,Prev)==8);
static_assert(offsetof(HashNode,Key)==0x10);
static_assert(offsetof(HashNode,Owner)==0x30);
struct HashBucket { HashNode* First; HashNode* Last; };
struct HashTable { std::uint64_t Unknown; HashNode* Head; std::uint64_t Size; HashBucket* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(HashTable,Head)==8);
static_assert(offsetof(HashTable,Buckets)==0x18);
static_assert(offsetof(HashTable,Mask)==0x30);
struct LinkManager { void** Vtable; std::uint8_t Pad08[0x38]; HashTable* Table; };
static_assert(offsetof(LinkManager,Table)==0x40);
struct Link50 { std::uint8_t Pad[0x38]; LinkManager* Manager; };
static_assert(offsetof(Link50,Manager)==0x38);
struct Link28 { std::uint8_t Pad[0x50]; Link50* Link; };
static_assert(offsetof(Link28,Link)==0x50);
struct Link90 { std::uint8_t Pad[0x28]; Link28* Link; };
static_assert(offsetof(Link90,Link)==0x28);
struct Link20 { std::uint8_t Pad[0x90]; Link90* Link; };
static_assert(offsetof(Link20,Link)==0x90);
struct LinkOwner {
    std::uint8_t Pad[0x20]; Link20* Link; std::uint8_t Pad28[0xe0];
    game_stl::Vector<void*> Keys; game_stl::Vector<std::int32_t> IDs;
    game_stl::Vector<void*> Aux; game_stl::Vector<void*> Objects;
    std::uint8_t Pad168[0x30]; std::int32_t Loaded;
};
static_assert(offsetof(LinkOwner,Link)==0x20);
static_assert(offsetof(LinkOwner,Keys)==0x108);
static_assert(offsetof(LinkOwner,IDs)==0x120);
static_assert(offsetof(LinkOwner,Aux)==0x138);
static_assert(offsetof(LinkOwner,Objects)==0x150);
static_assert(offsetof(LinkOwner,Loaded)==0x198);
LinkManager* Manager(LinkOwner* owner) { return owner->Link->Link->Link->Link->Manager; }
}
namespace leaf {
void Swap_Command_Objects_SR(void* self,void* first,void* second) {
    auto* a=static_cast<IconObject*>(Root_Value(first,0)); auto* b=static_cast<IconObject*>(Root_Value(second,0));
    if(!b) return;
    const auto kind=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(Root_Value(first,3)));
    if(kind!=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(Root_Value(second,3))) || kind-1u>1) return;
    Set_Pointer_Slot_RX(first,b,0); Set_Pointer_Slot_RX(second,a,0);
    if(!a) { Icon_Flag(second,16,1); Icon_Texture(second,nullptr); }
    else { Set_Object_Icon(second,a); Post_Marker_Event(a,second); }
    Post_Marker_Event(b,first); Set_Object_Icon(first,b);
    Icon_Flag(first,16,static_cast<CommandOwner*>(self)->Disabled!=0);
}
REIMPL_REPLACE(0x1403d9c10,leaf::Swap_Command_Objects_SR);
void Populate_Command_Icons_SR(void* self,void* objects,std::int32_t first,std::int32_t last,std::int32_t visible) {
    auto* list=static_cast<DynamicObjects*>(objects); auto index=first;
    if(list) {
        float color[4]; White(color);
        for(std::int32_t i=0;i<list->Count;++i) {
            auto* object=list->Data[i];
            game_stl::String name; Copy_String_Construct(&name,&object->Type->Icon);
            if(index>last) { if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1); break; }
            void* icon=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));
            Icon_Texture(icon,name.c_str()); Set_Pointer_Slot_RX(icon,object,0);
            Icon_Flag(icon,16,0); Icon_Flag(icon,15,0); Icon_Color(icon,color); ++index;
            if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
        }

    }
    for(;index<=last;++index) {
        void* icon=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));
        Icon_Texture(icon,nullptr); float color[4]; White(color);
        if(!Has_Combined_Production_Visibility_QL(static_cast<CommandOwner*>(self)->Production,-1))
            engine::graphics::Set_Color_Alpha(color,128);
        if(index-first<visible) { Icon_Flag(icon,16,1); Icon_Flag(icon,15,0); Icon_Color(icon,color); }
        else Icon_Flag(icon,15,1);
        Set_Pointer_Slot_RX(icon,nullptr,0);
    }
}
REIMPL_REPLACE(0x1403e1280,leaf::Populate_Command_Icons_SR);
void* Insert_String_Pair_SR(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<StringPair80>*>(self); auto* pos=static_cast<StringPair80*>(position);
    const auto index=v->First?pos-v->First:0; const auto size=v->size();
    if(size==0x333333333333333) Throw_Container_Length_RX();
    const auto cap=Grow_Capacity(v->capacity(),size+1,0x333333333333333,false);
    auto* data=static_cast<StringPair80*>(game_stl::Allocate_Bytes(cap*80)); auto* inserted=data+index;
    auto* source=static_cast<const StringPair80*>(value);
    game_stl::Construct_Empty(&inserted->First);game_stl::Construct_Empty(&inserted->Second);
    try {
        Copy_String_Construct(&inserted->First,&source->First);
        Copy_String_Construct(&inserted->Second,&source->Second);
    } catch(...) { Tidy_String_Pair_KQ_Entry(inserted);game_stl::Deallocate_Bytes(data,cap*80);throw; }
    inserted->A=source->A; inserted->B=source->B;
    // Stage the aliased inserted value before the no-throw move of old records.
    Relocate_String_Pairs_IL(v->First,pos,data);
    Relocate_String_Pairs_IL(pos,v->Last,inserted+1);
    if(v->First) {
        for(auto* in=v->First;in!=v->Last;++in) Tidy_String_Pair_KQ_Entry(in);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*80);
    }
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x140513d80,leaf::Insert_String_Pair_SR);
void Restore_Link_Owners_SR(void* self) {
    auto* owner=static_cast<LinkOwner*>(self);
    if(owner->Loaded) {
        auto* manager=Manager(owner);
        for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->IDs.size());++i) if(owner->IDs.First[i]>=0) {
            // signature from call site 1406c2b90: rcx manager, edx ID, r8 owner,
            // ignored return, slot 28.
            using Fn=void(*)(void*,std::int32_t,void*);
            reinterpret_cast<Fn>(manager->Vtable[28])(manager,owner->IDs.First[i],owner);
        }
        if(owner->Loaded) {
            manager=Manager(owner); std::uint32_t object_index=0;
            for(std::uint32_t i=0;i<owner->Aux.size();++i) {
                auto* auxiliary=owner->Aux.First[i];
                if(auxiliary) { auto* object=owner->Objects.First[object_index]; if(object) { ++object_index; Update_Hash_Entry_KL(manager,object,reinterpret_cast<std::uint64_t>(owner),reinterpret_cast<std::uint64_t>(auxiliary)); } }
            }
        }
    }
    auto* manager=Manager(owner);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->Keys.size());++i) {
        if(!owner->Keys.First[i]) continue;
        auto* table=manager->Table;
        const auto bucket=Get_Obfuscated_Id_SC(table,owner->Keys.First[i])&table->Mask;
        auto* node=table->Buckets[bucket].Last;
        if(node!=table->Head) {
            auto* first=table->Buckets[bucket].First;
            while(Compare_Record_Order_RY(table,owner->Keys.First[i],node->Key)) {
                if(node==first) { node=table->Head; break; }
                node=node->Prev;
            }
            if(node!=table->Head && Compare_Record_Order_RY(table,node->Key,owner->Keys.First[i])) node=table->Head;
        }
        if(node!=manager->Table->Head) node->Owner=owner;
    }
}
REIMPL_REPLACE(0x1406c2b20,leaf::Restore_Link_Owners_SR);
}

namespace {
// Lua name map object, constructor/copy/destroy 140254520/140253b10/140249cc0.
struct LuaMap64 { std::uint64_t Trait; void* Head; std::uint64_t Size; game_stl::Vector<void*> Buckets; std::uint64_t Mask,Maximum; };
static_assert(sizeof(LuaMap64)==64);
struct Record12 { std::uint32_t Words[3]; };
static_assert(sizeof(Record12)==12);
struct KeyedText40 { std::uint32_t ID; std::uint8_t Pad[4]; game_stl::String Text; };
static_assert(sizeof(KeyedText40)==40);
static_assert(offsetof(KeyedText40,ID)==0);
static_assert(offsetof(KeyedText40,Text)==8);
struct Debugger { std::uint8_t Pad[0x30]; void* Listener; };
static_assert(offsetof(Debugger,Listener)==0x30);
struct DebugMessage { std::uint8_t Pad[0x18]; std::uint32_t ID; };
static_assert(offsetof(DebugMessage,ID)==0x18);
}
namespace leaf {
void Grow_Lua_Map_Vector_SR(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<LuaMap64>*>(self);
    if(count>0x3ffffffffffffff) Throw_Container_Length_RX();
    const auto size=v->size(),cap=Grow_Capacity(v->capacity(),count,0x3ffffffffffffff,true);
    auto* data=static_cast<LuaMap64*>(game_stl::Allocate_Bytes(cap*64));
    auto* suffix=data+size;auto* constructed=suffix;auto* copied=data;
    try{
        constructed=static_cast<LuaMap64*>(engine::lua::Construct_Thread_Maps(suffix,count-size));
        for(auto* in=v->First,*last=v->Last;in!=last;++in,++copied)Copy_Lua_Name_Map_ND(copied,in);
    }catch(...){for(auto* p=data;p!=copied;++p)engine::lua::Tidy_Member_Map(p);for(auto* p=suffix;p!=constructed;++p)engine::lua::Tidy_Member_Map(p);game_stl::Deallocate_Bytes(data,cap*64);throw;}
    if(v->First){for(auto* in=v->First,*last=v->Last;in!=last;++in)engine::lua::Tidy_Member_Map(in);game_stl::Deallocate_Bytes(v->First,v->capacity()*64);}
    v->First=data; v->Last=data+count; v->End=data+cap;
}
REIMPL_REPLACE(0x140253d30,leaf::Grow_Lua_Map_Vector_SR);
void* Insert_Record12_SR(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record12>*>(self); auto* pos=static_cast<Record12*>(position);
    const auto index=pos-v->First; const auto size=v->size();
    if(size==0x1555555555555555) Throw_Container_Length_RX();
    const auto cap=Grow_Capacity(v->capacity(),size+1,0x1555555555555555,false);
    auto* data=static_cast<Record12*>(game_stl::Allocate_Bytes(cap*12)); auto* inserted=data+index;
    std::memcpy(inserted,value,8); inserted->Words[2]=static_cast<const Record12*>(value)->Words[2];
    auto* out=data;
    for(auto* in=v->First;in!=pos;++in,++out) { std::memcpy(out,in,8); out->Words[2]=in->Words[2]; }
    out=inserted+1;
    for(auto* in=pos;in!=v->Last;++in,++out) { std::memcpy(out,in,8); out->Words[2]=in->Words[2]; }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*12);
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x1402d33e0,leaf::Insert_Record12_SR);
void Process_Scripts_Response_SR(void* self,void* message,void* stream) {
    const auto count=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x1402043b0)(stream,32);
    game_stl::Vector<KeyedText40> records{};
    for(std::int32_t i=0;i<count;++i) {
        const auto old=records.size(),next=old+1;
        if(next<old) {
            auto* end=records.First+next;
            for(auto* item=end;item!=records.Last;++item) game_stl::Tidy(&item->Text);
            records.Last=end;
        } else if(next>old) {
            if(next>records.capacity()) Grow_Keyed_Text_SL(&records,next);
            else { auto* item=records.Last; item->ID=0; item->Text.Pointer=nullptr; item->Text.Size=0; item->Text.Capacity=15; ++records.Last; }
        }
        auto* item=records.Last-1;
        item->ID=reimpl::original<std::uint32_t(*)(void*,std::uint32_t)>(0x1402043b0)(stream,32);
        reimpl::original<void(*)(void*,void*)>(0x140204930)(stream,&item->Text);
        Debug_Printf(".\012",item->ID,item->Text.c_str());
    }
    if(auto* listener=static_cast<Debugger*>(self)->Listener) {
        // signature from call site 14024f687: rcx listener, edx message ID,
        // r8 vector address; result ignored, slot 8.
        using Fn=void(*)(void*,std::uint32_t,void*);
        (*reinterpret_cast<Fn**>(listener))[8](listener,static_cast<DebugMessage*>(message)->ID,&records);
    }
    if(records.First) {
        for(auto* item=records.First;item!=records.Last;++item) game_stl::Tidy(&item->Text);
        game_stl::Deallocate_Bytes(records.First,records.capacity()*40);
    }
}
REIMPL_REPLACE(0x14024f4b0,leaf::Process_Scripts_Response_SR);
}

namespace {
// Composite state is copied/destroyed by its recovered members; only stride is used here.
struct CompositeState632 { std::uint8_t Storage[0x278]; };
static_assert(sizeof(CompositeState632)==0x278);
struct LatencyRecord { std::int32_t Latency; std::uint32_t Unknown; };
static_assert(sizeof(LatencyRecord)==8);
static_assert(offsetof(LatencyRecord,Latency)==0);
struct NetworkTiming {
    std::uint32_t Tick; std::uint32_t Unknown04; std::int32_t Interval,Period,Multiplier;
    std::uint8_t Paused; std::uint8_t Pad15[3]; std::int32_t Current_Rate,Previous_Rate;
    std::uint8_t Pad20[0x14]; std::uint8_t Check_Period;
    std::uint8_t Pad35[0xc43]; LatencyRecord* Latencies; std::int32_t Maximum_Latency;
    std::uint8_t PadC84[0xa430]; std::uint8_t Fast_Mode; std::uint8_t PadB0B5; std::uint8_t Disabled;
};
static_assert(offsetof(NetworkTiming,Tick)==0);
static_assert(offsetof(NetworkTiming,Interval)==8);
static_assert(offsetof(NetworkTiming,Period)==0xc);
static_assert(offsetof(NetworkTiming,Multiplier)==0x10);
static_assert(offsetof(NetworkTiming,Paused)==0x14);
static_assert(offsetof(NetworkTiming,Current_Rate)==0x18);
static_assert(offsetof(NetworkTiming,Previous_Rate)==0x1c);
static_assert(offsetof(NetworkTiming,Check_Period)==0x34);
static_assert(offsetof(NetworkTiming,Latencies)==0xc78);
static_assert(offsetof(NetworkTiming,Maximum_Latency)==0xc80);
static_assert(offsetof(NetworkTiming,Fast_Mode)==0xb0b4);
static_assert(offsetof(NetworkTiming,Disabled)==0xb0b6);
struct NetworkPlayer { std::uint8_t Pad[0x61]; std::uint8_t Host; };
static_assert(offsetof(NetworkPlayer,Host)==0x61);
}
namespace leaf {
void* Insert_Composite_State_SR(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<CompositeState632>*>(self); auto* pos=static_cast<CompositeState632*>(position);
    const auto index=pos-v->First; const auto size=v->size();
    if(size==0x67b23a5440cf64) Throw_Container_Length_RX();
    const auto cap=Grow_Capacity(v->capacity(),size+1,0x67b23a5440cf64,true);
    auto* data=static_cast<CompositeState632*>(game_stl::Allocate_Bytes(cap*0x278)); auto* inserted=data+index;
    Copy_Composite_State_PV(inserted,value);
    auto* last=v->Last; auto* out=data;
    if(pos==last) { for(auto* in=v->First;in!=last;++in,++out) Copy_Composite_State_PV(out,in); }
    else {
        for(auto* in=v->First;in!=pos;++in,++out) Copy_Composite_State_PV(out,in);
        last=v->Last; out=inserted+1;
        for(auto* in=pos;in!=last;++in,++out) Copy_Composite_State_PV(out,in);
    }
    if(v->First) { last=v->Last; for(auto* in=v->First;in!=last;++in) Destroy_Formation_QK(in); game_stl::Deallocate_Bytes(v->First,v->capacity()*0x278); }
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x14040af80,leaf::Insert_Composite_State_SR);
std::uintptr_t Update_Network_Timing_SR(void* self) {
    auto* n=static_cast<NetworkTiming*>(self);
    const auto mode=*engine::modes::Manager_Field<std::uint32_t,0x18>()-2u;
    if((mode&0xfffffffdu)!=0 || n->Disabled) return mode;
    auto* player=static_cast<NetworkPlayer*>(Current_Pointer(::players::Primary_Field<void>()));
    if(player->Host!=1 || n->Paused || (n->Check_Period && n->Period<=0)) return reinterpret_cast<std::uintptr_t>(player);
    const auto period=static_cast<std::uint32_t>(n->Period)<<6;
    const auto quotient=n->Tick/period;
    if(n->Tick%period) return quotient;
    std::int32_t maximum=0;
    const auto count=::players::kPlayerCapacity;
    for(std::int32_t i=0;i<count;++i) if(n->Latencies[i].Latency>maximum) maximum=n->Latencies[i].Latency;
    std::int32_t remote=0;
    const auto connections=net::Primary_Connection_Count();
    for(std::int32_t i=0;i<connections;++i) {
        auto* connection=net::Manager_At<std::int32_t>(net::Primary_Connections(),i);
        if(connection && !net::Connection_Timed_Out(connection) && *connection==4) {
            if(remote<=static_cast<std::int32_t>(net::Connection_Round_Trip(connection))) remote=static_cast<std::int32_t>(net::Connection_Round_Trip(connection));
        }
    }
    if(maximum>remote) remote=maximum;
    n->Maximum_Latency=remote;
    const auto scaled=static_cast<std::int32_t>(static_cast<std::uint32_t>(remote)*120u)/100;
    auto rate=n->Current_Rate;
    auto difference=static_cast<std::int32_t>(static_cast<std::uint32_t>(rate)-static_cast<std::uint32_t>(n->Previous_Rate));
    if(difference>10) { difference/=2; rate=static_cast<std::int32_t>(static_cast<std::uint32_t>(n->Previous_Rate)+static_cast<std::uint32_t>(difference)); }
    if(rate<=5) return static_cast<std::uint32_t>(difference);
    auto adjusted=static_cast<std::int32_t>(static_cast<std::uint32_t>(scaled/(1000/rate))*2u)/3;
    const auto minimum=n->Fast_Mode?4:6; if(adjusted<minimum) adjusted=minimum;
    auto multiplier=64/n->Multiplier; const auto half=adjusted/2;
    if(multiplier>=half) multiplier=half;
    const auto interval=static_cast<std::int32_t>(static_cast<std::uint32_t>(n->Multiplier)*static_cast<std::uint32_t>(multiplier));
    if(interval==n->Interval) return static_cast<std::uint32_t>(half);
    void* event=game_stl::Game_New(0x50);
    if(event) event=new(event)FrameSyncEventClass();
    Set_Flags_RZ(event,static_cast<std::uint8_t>(interval),static_cast<std::uint8_t>(multiplier));
    return Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x14027bff0,leaf::Update_Network_Timing_SR);
}

namespace {
// Smart reference has a secondary reference-count interface at +8.
struct ReferenceInterface8 { void* Primary; void** Reference_Vtable; };
static_assert(offsetof(ReferenceInterface8,Reference_Vtable)==8);
void Retain_Interface8(void* object) {
    if(!object) return;
    auto* member=&static_cast<ReferenceInterface8*>(object)->Reference_Vtable;
    // signature from call sites 140514e9b, 140514ef8, 140514f87,
    // 14051501f: only rcx (secondary interface) is defined; slot 0, result ignored.
    using Fn=void(*)(void*);
    (*reinterpret_cast<Fn**>(member))[0](member);
}
void Release_Interface8(void* object) {
    if(!object) return;
    auto* member=&static_cast<ReferenceInterface8*>(object)->Reference_Vtable;
    // signature from call site 140515086: rcx secondary interface, slot 1;
    // no other argument register is defined after the preceding call.
    using Fn=void(*)(void*);
    (*reinterpret_cast<Fn**>(member))[1](member);
}
}
namespace leaf {
void* Insert_Interface_Reference_SR(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<void*>*>(self);
    auto* pos=static_cast<void**>(position);
    const auto index=v->First?pos-v->First:0;const auto size=v->First?v->size():0;
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto cap=Grow_Capacity(v->First?v->capacity():0,size+1,0x1fffffffffffffff,false);
    auto** data=static_cast<void**>(game_stl::Allocate_Bytes(cap*8));
    // Null means no retained owner. Publish a staged slot only after AddRef.
    for(std::size_t n=0;n<size+1;++n)data[n]=nullptr;
    auto** inserted=data+index;
    try{
        auto* item=*static_cast<void* const*>(value);Retain_Interface8(item);*inserted=item;
        for(std::size_t n=0;n<size;++n){item=v->First[n];Retain_Interface8(item);data[n<static_cast<std::size_t>(index)?n:n+1]=item;}
        // Completed releases are revoked even if a later release throws.
        for(auto** in=v->First;in!=v->Last;++in){Release_Interface8(*in);*in=nullptr;}
    }catch(...){
        for(std::size_t n=0;n<size+1;++n)if(data[n]){Release_Interface8(data[n]);data[n]=nullptr;}
        game_stl::Deallocate_Bytes(data,cap*8);throw;
    }
    if(v->First)game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
    v->First=data;v->Last=data+size+1;v->End=data+cap;
    return inserted;
}
REIMPL_REPLACE(0x140514d70,leaf::Insert_Interface_Reference_SR);
}

#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct IncomeSub { std::uint8_t Pad[0x68]; float Income; std::int32_t Owner; };
static_assert(offsetof(IncomeSub,Income)==0x68);
static_assert(offsetof(IncomeSub,Owner)==0x6c);
struct IncomeObject { std::uint8_t Pad[0xb8]; IncomeSub* Sub; std::uint8_t PadC0[0x1d8]; void* Type; };
static_assert(offsetof(IncomeObject,Sub)==0xb8);
static_assert(offsetof(IncomeObject,Type)==0x298);
struct IncomePlayer { std::uint8_t Pad[0x4c]; std::int32_t ID; };
static_assert(offsetof(IncomePlayer,ID)==0x4c);
struct IncomeNode { IncomeNode* Next; IncomeNode* Previous; float Amount; std::uint32_t Expiry,CRC,Padding; leaf_h::RecordKey Key; };
static_assert(sizeof(IncomeNode)==0x40);
static_assert(offsetof(IncomeNode,Amount)==0x10);
static_assert(offsetof(IncomeNode,Expiry)==0x14);
static_assert(offsetof(IncomeNode,CRC)==0x18);
static_assert(offsetof(IncomeNode,Key)==0x20);
struct IncomeList { IncomeNode* Head; std::uint64_t Count; };
static_assert(offsetof(IncomeList,Head)==0);
static_assert(offsetof(IncomeList,Count)==8);
}
namespace leaf {
float Update_Income_Adjustment_SR(void*,void* object,void* income_list,std::uint8_t use_global) {
    auto* o=static_cast<IncomeObject*>(object); auto* sub=o->Sub;
    const float base=o->Type?static_cast<float>(Int_From_Owner_Or_Object_Sub(o->Type,object)):0.0f;
    auto* current=First_Element_With_Flag_108((&engine::factions::Primary()));
    auto* player=reinterpret_cast<IncomePlayer*>(leaf_c::Find_By_Key68(reinterpret_cast<leaf_c::KeyedArrayOwner*>(::players::Primary_Field<void>()),current));
    if(sub->Owner==player->ID) return 0.0f;
    const float argument=use_global==1?static_cast<float>(static_cast<std::uint64_t>(*engine::config::Game_Constants_Field<std::uint32_t,0xf0>())):sub->Income;
    // signature from call site 1403f551c: rcx global receiver, xmm1 float;
    // xmm0 is consumed as single precision. Slot 2.
    using Fn=float(*)(void*,float);
    auto* receiver=engine::config::Game_Constants_Field<void,0x128>();
    const float multiplier=(*reinterpret_cast<Fn**>(receiver))[2](receiver,argument);
    if(0.0f>=multiplier) return 0.0f;
    const float amount=multiplier*base-base;
    if(!income_list) return amount;
    leaf_h::RecordKey key;
    leaf_h::Key_Init_From_Source(&key,reinterpret_cast<const leaf_h::RecordSource*>(object),2,0);
    if(amount==0.0f) {
        (void)Erase_Matching_Records_JL(income_list,&key);
        Clear_Object_Key_Record(&key); return amount;
    }
    // .rdata 140891814 is -1.0f: the original selects unlimited expiry.
    const std::uint32_t expiry=0xffffffffu;
    auto* list=static_cast<IncomeList*>(income_list);
    auto* node=list->Head->Next;
    for(;node!=list->Head;node=node->Next) {
        if(!leaf_h::Record_Key_Not_Equal(&node->Key,&key)) {
            node->Amount=amount; node->Expiry=expiry;
            node->CRC=crc32_bytes_Entry("TEXT_INCOME_POLITICAL_CONTROL",0x1d,0);
            Clear_Object_Key_Record(&key); return amount;
        }
    }
    leaf_h::RecordKey copy; Copy_Object_Key_Record_Entry(&copy,&key);
    const auto crc=crc32_bytes_Entry("TEXT_INCOME_POLITICAL_CONTROL",0x1d,0);
    auto* head=list->Head;
    if(list->Count==0x3ffffffffffffff) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
    node=static_cast<IncomeNode*>(game_stl::Game_New(0x40));
    node->Amount=amount; node->Expiry=expiry; node->CRC=crc;
    Copy_Object_Key_Record_Entry(&node->Key,&copy);
    ++list->Count; node->Previous=head->Previous; node->Next=head;
    head->Previous=node; node->Previous->Next=node;
    Clear_Object_Key_Record(&copy); Clear_Object_Key_Record(&key); return amount;
}
REIMPL_REPLACE(0x1403f5470,leaf::Update_Income_Adjustment_SR);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
namespace {
// Shape loader records, original names unknown; microchunk IDs name the fields.
struct Shape84 {
    std::uint32_t Initial[11]; std::int32_t IndexA,IndexB; std::uint32_t Unknown34;
    float Half; std::uint32_t Tail[4]; std::uint32_t Duration;
    std::uint8_t Flags[3],Padding;
};
static_assert(sizeof(Shape84)==84);
static_assert(offsetof(Shape84,Initial)==0);
static_assert(offsetof(Shape84,IndexA)==0x2c);
static_assert(offsetof(Shape84,IndexB)==0x30);
static_assert(offsetof(Shape84,Unknown34)==0x34);
static_assert(offsetof(Shape84,Half)==0x38);
static_assert(offsetof(Shape84,Tail)==0x3c);
static_assert(offsetof(Shape84,Duration)==0x4c);
static_assert(offsetof(Shape84,Flags)==0x50);
struct Style20 { std::uint32_t ID,Mode,Value9,Value11,Value12; };
static_assert(sizeof(Style20)==20);
struct Style28 { std::uint32_t ID,Duration; float Value14,Value18,Value19,Value11,Value12; };
static_assert(sizeof(Style28)==28);
struct ShapeCollection {
    DynamicVectorClass<Shape84> First,Second;
    DynamicVectorClass<Style20> StyleA,StyleB;
    DynamicVectorClass<Style28> Styles;
    DynamicVectorClass<Shape84> Third;
    float RotationA[3],RotationB[3],SavedA[3],SavedB[3];
};
static_assert(offsetof(ShapeCollection,First)==0);
static_assert(offsetof(ShapeCollection,Second)==0x18);
static_assert(offsetof(ShapeCollection,StyleA)==0x30);
static_assert(offsetof(ShapeCollection,StyleB)==0x48);
static_assert(offsetof(ShapeCollection,Styles)==0x60);
static_assert(offsetof(ShapeCollection,Third)==0x78);
static_assert(offsetof(ShapeCollection,RotationA)==0x90);
static_assert(offsetof(ShapeCollection,RotationB)==0x9c);
static_assert(offsetof(ShapeCollection,SavedA)==0xa8);
static_assert(offsetof(ShapeCollection,SavedB)==0xb4);
std::int32_t Dynamic_Growth(std::int32_t capacity) {
    auto extra=capacity/10; if(extra<10) extra=10;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(extra));
}
void Load_Shapes(DynamicVectorClass<Shape84>* v,ChunkReaderClass* reader) {
    for(;;) {
        Shape84 shape{}; shape.IndexA=-1; shape.IndexB=-1; shape.Half=0.5f; shape.Duration=300;
        if(!leaf::Load_Shape_MY(&shape,reader)) break;
        if(v->ActiveCount>=v->VectorMax) leaf::Resize_State_Vector_NX(v,Dynamic_Growth(v->VectorMax),0,1);
        auto* out=&v->Vector[v->ActiveCount++];
        // The original copies 0x53 bytes, leaving the final alignment byte intact.
        std::memcpy(out,&shape,0x53);
    }
}
}
namespace leaf {
bool Load_Shape_Collection_SR(void* self,void* input) {
    auto* o=static_cast<ShapeCollection*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    bool recognized=false;
    // Jump tables at 1404a8670 and 1404a8694 implement these switches.
    while(reader->Open_Chunk()) {
        const auto chunk_id=reader->Cur_Chunk_Id();
        switch(chunk_id) {
        case 0: Load_Shapes(&o->First,reader); recognized=true; break;
        case 1: Load_Shapes(&o->Second,reader); recognized=true; break;
        case 8: Load_Shapes(&o->Third,reader); recognized=true; break;
        case 2: case 3: {
            auto* v=chunk_id==2?&o->StyleA:&o->StyleB;
            while(reader->Open_Chunk()) {
                Style20 item{0,1,0,0,0};
                if(reader->Cur_Chunk_Id()!=5) { reader->Close_Chunk(); break; }
                while(reader->Open_Micro_Chunk()) {
                    void* field=nullptr;
                    switch(reader->Cur_Micro_Chunk_Id()) {
                    case 0: field=&item.ID; break;
                    case 3: field=&item.Mode; break;
                    case 9: field=&item.Value9; break;
                    case 11: field=&item.Value11; break;
                    case 12: field=&item.Value12; break;
                    }
                    if(field) reader->Read(field,4,nullptr);
                    reader->Close_Micro_Chunk();
                }
                reader->Close_Chunk();
                if(v->ActiveCount>=v->VectorMax) Resize_Style20_Vector_NP(v,Dynamic_Growth(v->VectorMax),0,1);
                v->Vector[v->ActiveCount]=item; ++v->ActiveCount;
            }
            recognized=true; break;
        }
        case 6:
            while(reader->Open_Chunk()) {
                Style28 item{0,150,1.0f,1.0f,1.0f,0.25f,0.25f};
                if(reader->Cur_Chunk_Id()!=7) { reader->Close_Chunk(); break; }
                while(reader->Open_Micro_Chunk()) {
                    void* field=nullptr;
                    switch(reader->Cur_Micro_Chunk_Id()) {
                    case 0: field=&item.ID; break;
                    case 13: field=&item.Duration; break;
                    case 14: field=&item.Value14; break;
                    case 18: field=&item.Value18; break;
                    case 19: field=&item.Value19; break;
                    case 11: field=&item.Value11; break;
                    case 12: field=&item.Value12; break;
                    }
                    if(field) reader->Read(field,4,nullptr);
                    reader->Close_Micro_Chunk();
                }
                reader->Close_Chunk(); auto* v=&o->Styles;
                if(v->ActiveCount>=v->VectorMax) Resize_Style28_Vector_NP(v,Dynamic_Growth(v->VectorMax),0,1);
                v->Vector[v->ActiveCount]=item; ++v->ActiveCount;
            }
            recognized=true; break;
        }
        reader->Close_Chunk();
    }
    for(auto& f:o->RotationA) f=0.0f;
    if(o->Second.ActiveCount>0 && o->Second.Vector) Resolve_Object_Location_SK(self,o->Second.Vector,o->RotationA,false);
    std::memcpy(o->SavedA,o->RotationA,12);
    for(auto& f:o->RotationB) f=0.0f;
    if(o->First.ActiveCount>0 && o->First.Vector) Resolve_Object_Location_SK(self,o->First.Vector,o->RotationB,true);
    std::memcpy(o->SavedB,o->RotationB,12);
    float rotation[3]; std::memcpy(rotation,o->RotationA,12);
    Reset_Rotation_Segments_KS(self,rotation); Rebuild_Camera_Shake_Sequence_OR(self);
    return recognized;
}
REIMPL_REPLACE(0x1404a7ce0,leaf::Load_Shape_Collection_SR);
}

#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
namespace {
struct TradeRecord { std::int32_t RouteID; std::uint32_t Padding04; void* Route; std::int32_t ObjectID; std::uint32_t Padding14; void* Object; };
static_assert(sizeof(TradeRecord)==32);
static_assert(offsetof(TradeRecord,RouteID)==0);
static_assert(offsetof(TradeRecord,Route)==8);
static_assert(offsetof(TradeRecord,ObjectID)==0x10);
static_assert(offsetof(TradeRecord,Object)==0x18);
struct TradeLink { void* Object; void* Link; };
static_assert(sizeof(TradeLink)==16);
struct TradeSub {
    std::uint8_t Pad[0x38]; DynamicVectorClass<TradeLink> Links;
    DynamicVectorClass<TradeRecord> Routes;
    std::uint8_t Pad68[0x34]; std::int32_t Player;
    std::uint8_t PadA0[0x229]; std::uint8_t Enabled;
};
static_assert(offsetof(TradeSub,Links)==0x38);
static_assert(offsetof(TradeSub,Routes)==0x50);
static_assert(offsetof(TradeSub,Player)==0x9c);
static_assert(offsetof(TradeSub,Enabled)==0x2c9);
struct TradeType { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(TradeType,Name)==0xf8);
struct TradeSceneOwner { std::uint8_t Pad[0x20]; void* Scene; };
static_assert(offsetof(TradeSceneOwner,Scene)==0x20);
struct TradeObject {
    std::uint8_t Pad[0x50]; std::int32_t ID; std::uint32_t Unknown54; std::int32_t Owner;
    std::uint8_t Pad5C[0x1c]; float Position[3]; std::uint8_t Pad84[0x34]; TradeSub* Sub;
    std::uint8_t PadC0[0x1d8]; TradeType* Type; std::uint8_t Pad2A0[0x18]; TradeSceneOwner* Scene_Owner;
};
static_assert(offsetof(TradeObject,ID)==0x50);
static_assert(offsetof(TradeObject,Owner)==0x58);
static_assert(offsetof(TradeObject,Position)==0x78);
static_assert(offsetof(TradeObject,Sub)==0xb8);
static_assert(offsetof(TradeObject,Type)==0x298);
static_assert(offsetof(TradeObject,Scene_Owner)==0x2b8);
struct TradeRoute { std::uint8_t Pad[0x20]; std::int32_t ID; };
static_assert(offsetof(TradeRoute,ID)==0x20);
void* Trade_Player(TradeObject* object) {
    auto* sub=object->Sub; if(!sub) return nullptr;
    std::int32_t id;
    if(leaf::Is_Visible_To_Player_RN(object,-1)) id=object->Owner;
    else { id=sub->Player; if(id==-1) return nullptr; }
    return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id);
}
void Append_Trade_Route(DynamicVectorClass<TradeRecord>* v,const TradeRecord& record) {
    if(v->ActiveCount>=v->VectorMax) leaf::Resize_Record32_Vector_NU(v,Dynamic_Growth(v->VectorMax),0,1);
    v->Vector[v->ActiveCount]=record; ++v->ActiveCount;
}
void Append_Trade_Link(DynamicVectorClass<TradeLink>* v,const TradeLink& record) {
    if(v->ActiveCount>=v->VectorMax) leaf::Resize_Records16_NV(v,Dynamic_Growth(v->VectorMax),0,1);
    v->Vector[v->ActiveCount]=record; ++v->ActiveCount;
}
}
namespace leaf {
void Create_Trade_Route_Link_SR(void*,void* first,void* second,void* route,std::uint8_t force) {
    auto* a=static_cast<TradeObject*>(first); auto* b=static_cast<TradeObject*>(second);
    auto* sa=a->Sub; auto* sb=b->Sub;
    if(!force) {
        const auto count=sa->Routes.ActiveCount;
        for(std::int32_t i=0;i<count;++i) if(sa->Routes.Vector[i].Object==second) return;
    }
    auto* r=static_cast<TradeRoute*>(route);
    TradeRecord forward; forward.RouteID=r->ID; forward.Route=route; forward.ObjectID=b->ID; forward.Object=second;
    TradeRecord reverse; reverse.RouteID=r->ID; reverse.Route=route; reverse.ObjectID=a->ID; reverse.Object=first;
    Append_Trade_Route(&sa->Routes,forward); Append_Trade_Route(&sb->Routes,reverse);
    float from[3]{a->Position[0],a->Position[1],a->Position[2]+2.0f};
    float to[3]{b->Position[0],b->Position[1],b->Position[2]+2.0f};
    auto* receiver=a->Scene_Owner->Scene;
    // signature from call site 1403f5fd0: only rcx scene receiver defined;
    // slot 32 returns full rax, used as the link creation context.
    using Fn=void*(*)(void*);
    auto* scene=(*reinterpret_cast<Fn**>(receiver))[32](receiver);
    void* link=nullptr;
    if(scene) {
        auto* pa=Trade_Player(a); auto* pb=Trade_Player(b);
        link=Create_Trade_Route_Visual_DJ(route,from,to,pa,pb,scene);
    }
    if(!sa->Enabled || !sb->Enabled) Set_Trade_Route_Visible_DJ(route,0);
    if(link) { Append_Trade_Link(&sa->Links,{second,link}); Append_Trade_Link(&sb->Links,{first,link}); }
    Debug_Printf((link?"### Created trade route link between %s and %s\n":"### FAILED to created trade route link between %s and %s\n"),a->Type->Name.c_str(),b->Type->Name.c_str());
}
REIMPL_REPLACE(0x1403f5e10,leaf::Create_Trade_Route_Link_SR);
}

#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
namespace {
struct TransportPacket {
    void** Vtable; std::uint8_t Pad08[8]; std::int32_t Bits;
    std::uint8_t Pad14[0x34]; std::int32_t Capacity_Bits;
    std::uint8_t Pad4C[0x14]; void** Ref_Vtable;
    std::uint8_t Pad68[0x10]; std::uint32_t Status,Unknown7C,Sequence,Unknown84,Sent,Resent;
    std::uint8_t Pad90[8]; std::uint64_t Destination;
    std::uint8_t PadA0[8]; std::uint8_t* Data;
};
static_assert(offsetof(TransportPacket,Vtable)==0);
static_assert(offsetof(TransportPacket,Bits)==0x10);
static_assert(offsetof(TransportPacket,Capacity_Bits)==0x48);
static_assert(offsetof(TransportPacket,Ref_Vtable)==0x60);
static_assert(offsetof(TransportPacket,Status)==0x78);
static_assert(offsetof(TransportPacket,Sequence)==0x80);
static_assert(offsetof(TransportPacket,Sent)==0x88);
static_assert(offsetof(TransportPacket,Resent)==0x8c);
static_assert(offsetof(TransportPacket,Destination)==0x98);
static_assert(offsetof(TransportPacket,Data)==0xa8);
struct PacketNode { PacketNode* Next; PacketNode* Previous; TransportPacket* Packet; };
static_assert(sizeof(PacketNode)==24);
struct ReliableTransport {
    std::uint64_t Destination; void* Socket; PacketNode* Head; std::uint64_t Count;
    std::uint8_t Pad20[0x48]; std::uint32_t Next_Sequence;
    std::uint8_t Pad6C[0x4c]; CRITICAL_SECTION Lock;
};
static_assert(offsetof(ReliableTransport,Destination)==0);
static_assert(offsetof(ReliableTransport,Socket)==8);
static_assert(offsetof(ReliableTransport,Head)==0x10);
static_assert(offsetof(ReliableTransport,Count)==0x18);
static_assert(offsetof(ReliableTransport,Next_Sequence)==0x68);
static_assert(offsetof(ReliableTransport,Lock)==0xb8);
class ReliablePacketLock {
    CRITICAL_SECTION& Value;
public:
    explicit ReliablePacketLock(CRITICAL_SECTION& value):Value(value) { EnterCriticalSection(&Value); }
    ~ReliablePacketLock() { LeaveCriticalSection(&Value); }
};
}
namespace leaf {

}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
namespace {
// RTTI GameModeClass, vtable 1408651c8; fields from 14035a5e0.
// Hashes start at 100 and 238: their flag/pad occupies the first dword,
// followed by load factor and the standard list/vector hash layout.
struct ModeHashFull {
    std::uint8_t Enabled; std::uint8_t Pad01[3]; float Load_Factor;
    void* Head; std::uint64_t Size; game_stl::Vector<void*> Buckets;
    std::uint64_t Mask,Maximum_Index;
};
static_assert(sizeof(ModeHashFull)==0x40);
static_assert(offsetof(ModeHashFull,Enabled)==0);
static_assert(offsetof(ModeHashFull,Load_Factor)==4);
static_assert(offsetof(ModeHashFull,Head)==8);
static_assert(offsetof(ModeHashFull,Size)==0x10);
static_assert(offsetof(ModeHashFull,Buckets)==0x18);
static_assert(offsetof(ModeHashFull,Mask)==0x30);
static_assert(offsetof(ModeHashFull,Maximum_Index)==0x38);
struct ModeVector3 { float X,Y,Z; };
static_assert(sizeof(ModeVector3)==12);
struct GameModeState {
    void* Vtable; std::int64_t ID; std::uint32_t State; float Speed;
    void* Managers[7]; game_stl::String Name,Filename;
    std::uint64_t Flags; std::uint16_t Flags98; std::uint8_t Active,Padding9B;
    std::uint32_t Counter; game_stl::String Map,Campaign;
    void* Resources[4]; ModeHashFull HashA;
    DynamicVectorClass<void*> Delayed_Events;
    DynamicVectorClass<void*> Objectives; std::uint32_t Objective_Mode; std::uint32_t Pad174;
    std::uint64_t Objective_State; std::uint8_t Pad180[8]; std::uint8_t Flag188; std::uint8_t Pad189[7];
    std::uint32_t Count190; std::uint32_t Pad194; void* Pointers198[4];
    DynamicVectorClass<int> Indices; std::int32_t Invalid_Index,Invalid_Index2; // 1d0,1d4
    DynamicVectorClass<void*> Object_Groups; void* Placement; // 1f0: 0x14035e4c0/0x14035f790 read it as a pointer
    std::int32_t Selection_Index; std::uint32_t Pad1FC; void* Pointers200[5];
    float Width,Height,ScaleX,ScaleY; ModeHashFull HashB;
    std::uint8_t Flag278; std::uint8_t Pad279[7]; DynamicVectorClass<ModeVector3> Positions;
    void* Pointers298[3]; std::uint8_t Flag2B0; std::uint8_t Pad2B1[3];
    std::uint32_t Invalid_Fields[4]; std::uint32_t Mask,Invalid2C8,Flags2CC;
    std::uint16_t Flags2D0; std::uint8_t Pad2D2[2]; std::uint32_t Count2D4;
    void* Pointer2D8; game_stl::String TextA,TextB;
};
static_assert(offsetof(GameModeState,Vtable)==0x0);
static_assert(offsetof(GameModeState,ID)==0x8);
static_assert(offsetof(GameModeState,State)==0x10);
static_assert(offsetof(GameModeState,Speed)==0x14);
static_assert(offsetof(GameModeState,Managers)==0x18);
static_assert(offsetof(GameModeState,Name)==0x50);
static_assert(offsetof(GameModeState,Filename)==0x70);
static_assert(offsetof(GameModeState,Flags)==0x90);
static_assert(offsetof(GameModeState,Flags98)==0x98);
static_assert(offsetof(GameModeState,Active)==0x9a);
static_assert(offsetof(GameModeState,Counter)==0x9c);
static_assert(offsetof(GameModeState,Map)==0xa0);
static_assert(offsetof(GameModeState,Campaign)==0xc0);
static_assert(offsetof(GameModeState,Resources)==0xe0);
static_assert(offsetof(GameModeState,HashA)==0x100);
static_assert(offsetof(GameModeState,Delayed_Events)==0x140);
static_assert(offsetof(GameModeState,Objectives)==0x158);
static_assert(offsetof(GameModeState,Objective_Mode)==0x170);
static_assert(offsetof(GameModeState,Objective_State)==0x178);
static_assert(offsetof(GameModeState,Flag188)==0x188);
static_assert(offsetof(GameModeState,Count190)==0x190);
static_assert(offsetof(GameModeState,Pointers198)==0x198);
static_assert(offsetof(GameModeState,Indices)==0x1b8);
static_assert(offsetof(GameModeState,Invalid_Index)==0x1d0);
static_assert(offsetof(GameModeState,Invalid_Index2)==0x1d4);
static_assert(offsetof(GameModeState,Object_Groups)==0x1d8);
static_assert(offsetof(GameModeState,Placement)==0x1f0);
static_assert(offsetof(GameModeState,Selection_Index)==0x1f8);
static_assert(offsetof(GameModeState,Pointers200)==0x200);
static_assert(offsetof(GameModeState,Width)==0x228);
static_assert(offsetof(GameModeState,Height)==0x22c);
static_assert(offsetof(GameModeState,ScaleX)==0x230);
static_assert(offsetof(GameModeState,ScaleY)==0x234);
static_assert(offsetof(GameModeState,HashB)==0x238);
static_assert(offsetof(GameModeState,Flag278)==0x278);
static_assert(offsetof(GameModeState,Positions)==0x280);
static_assert(offsetof(GameModeState,Pointers298)==0x298);
static_assert(offsetof(GameModeState,Flag2B0)==0x2b0);
static_assert(offsetof(GameModeState,Invalid_Fields)==0x2b4);
static_assert(offsetof(GameModeState,Mask)==0x2c4);
static_assert(offsetof(GameModeState,Invalid2C8)==0x2c8);
static_assert(offsetof(GameModeState,Flags2CC)==0x2cc);
static_assert(offsetof(GameModeState,Flags2D0)==0x2d0);
static_assert(offsetof(GameModeState,Count2D4)==0x2d4);
static_assert(offsetof(GameModeState,Pointer2D8)==0x2d8);
static_assert(offsetof(GameModeState,TextA)==0x2e0);
static_assert(offsetof(GameModeState,TextB)==0x300);

struct ModeSentinel { ModeSentinel* Next; ModeSentinel* Previous; };
static_assert(offsetof(ModeSentinel,Next)==0);
static_assert(offsetof(ModeSentinel,Previous)==8);
void Empty_Mode_String(game_stl::String* text) {
    text->Pointer=nullptr; text->Size=0; text->Capacity=15;
}
}
namespace leaf {

}

#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/anim/animation_math.hpp"
namespace {
struct SteeringKey { float Position[3],Direction[3],Speed; std::uint8_t Pad1C[0x14]; float Time; };
static_assert(sizeof(SteeringKey)==52);
static_assert(offsetof(SteeringKey,Position)==0);
static_assert(offsetof(SteeringKey,Direction)==0xc);
static_assert(offsetof(SteeringKey,Speed)==0x18);
static_assert(offsetof(SteeringKey,Time)==0x30);
struct SteeringPath {
    std::uint8_t Pad[0x18]; game_stl::Vector<SteeringKey> Keys;
    std::uint8_t Pad30[0x18]; std::int32_t Kind; std::uint8_t Pad4C[0x14]; std::uint32_t Cursor;
};
static_assert(offsetof(SteeringPath,Keys)==0x18);
static_assert(offsetof(SteeringPath,Kind)==0x48);
static_assert(offsetof(SteeringPath,Cursor)==0x60);
struct SteeringConfiguration { std::uint8_t Pad[0xa8]; void* Active; };
static_assert(offsetof(SteeringConfiguration,Active)==0xa8);
struct SteeringController { std::uint8_t Pad[0x28]; SteeringConfiguration* Configuration; };
static_assert(offsetof(SteeringController,Configuration)==0x28);
struct EulerLocal { float Values[4]; };
static_assert(sizeof(EulerLocal)==16);
struct SteeringBasis { float Rows[4][4]; };
static_assert(sizeof(SteeringBasis)==64);
SteeringKey* Steering_Key(SteeringPath* path,std::uint32_t index) {
    return reinterpret_cast<SteeringKey*>(reinterpret_cast<LocomotorSubObject*>(&path->Keys)->Key_Or_Default(static_cast<std::uint32_t>(index)));
}
bool Steering_Ended(SteeringPath* path) {
    return leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path));
}
}
namespace leaf {
bool Sample_Steering_Curve_SR(void* self,void* records,std::uint32_t time,const float* position,const float* direction,float speed,float* out_position,float* out_direction,float* out_speed) {
    auto* path=static_cast<SteeringPath*>(records);
    if(!path) return false;
    if(path->Kind==5) return Interpolate_Steering_NN(self,records,time,position,direction,static_cast<std::uintptr_t>(std::bit_cast<std::uint32_t>(speed)),out_position,out_direction,reinterpret_cast<std::uint32_t*>(out_speed));
    if(!static_cast<SteeringController*>(self)->Configuration->Active) return false;
    float movement[2]; Degrees_To_Cos_Sin_LB_Entry(direction,movement);
    auto copy_direction=[&] { for(int i=0;i<3;++i) out_direction[i]=direction[i]; };
    auto extrapolate=[&] {
        out_position[2]=position[2]+0.0f;
        out_position[1]=movement[1]*speed+position[1]; out_position[0]=movement[0]*speed+position[0];
        copy_direction(); *out_speed=speed;
    };
    if(Steering_Ended(path)) {
        for(int i=0;i<3;++i) out_position[i]=position[i]; copy_direction(); *out_speed=speed; return true;
    }
    const float sample=static_cast<float>(static_cast<std::uint64_t>(time));
    auto* next=Steering_Key(path,path->Cursor+1);
    while(sample>=next->Time) {
        Advance_Progress_SG(path);
        if(Steering_Ended(path)) { extrapolate(); return true; }
        next=Steering_Key(path,path->Cursor+1);
    }
    auto* a=Steering_Key(path,path->Cursor); auto* b=Steering_Key(path,path->Cursor+1);
    const float span=b->Time-a->Time;
    // COMISS 0,span; JB takes positive or unordered spans into interpolation.
    if(0.0f>=span) { Advance_Progress_SG(path); extrapolate(); return true; }
    const float fraction=(sample-a->Time)/span;
    // MINSS(1,fraction) returns fraction for NaN, otherwise the smaller value.
    const float blend=0.0f>fraction?0.0f:(fraction>1.0f?1.0f:fraction);
    if(a->Position[0]==b->Position[0] && a->Position[1]==b->Position[1] && a->Position[2]==b->Position[2]) {
        for(int i=0;i<3;++i) out_position[i]=position[i]; *out_speed=0;
        EulerLocal zero{{0,0,0,0}},first,second,difference,result;
        Direction_To_Euler_BV(&first,&zero,a->Direction); zero={{0,0,0,0}};
        Direction_To_Euler_BV(&second,&zero,b->Direction);
        auto* delta=Subtract_Euler_Once_CE(second.Values,difference.Values,first.Values);
        const float angle=::Wrap_Degrees_180(delta[2]);
        zero={{0,0,blend*angle,0}};
        Angle_Vec3_Add_Entry(first.Values,result.Values,zero.Values);
        out_direction[0]=result.Values[0]; out_direction[2]=result.Values[2]; out_direction[1]=result.Values[1];
        Update_Steering_KT(self,direction,out_direction); return true;
    }
    const float t2=blend*blend,t3=blend*t2;
    float normalized[3]{a->Direction[0],a->Direction[1],a->Direction[2]};
    normalize_constraint_vector(normalized);
    const float ax=a->Speed*normalized[0]*span,ay=a->Speed*normalized[1]*span;
    normalized[0]=b->Direction[0]; normalized[1]=b->Direction[1]; normalized[2]=b->Direction[2]; normalize_constraint_vector(normalized);
    const float bx=b->Speed*normalized[0]*span,by=b->Speed*normalized[1]*span;
    auto* basis=reinterpret_cast<const SteeringBasis*>(behaviors::Locomotor_Curve_Basis());
    float x[4],y[4];
    for(int row=0;row<4;++row) {
        const auto* c=basis->Rows[row];
        x[row]=((a->Position[0]*c[0]+b->Position[0]*c[1])+ax*c[2])+bx*c[3];
        y[row]=((a->Position[1]*c[0]+b->Position[1]*c[1])+ay*c[2])+by*c[3];
    }
    out_position[0]=((x[1]*blend+x[0])+x[2]*t2)+x[3]*t3;
    out_position[2]=position[2];
    out_position[1]=((y[1]*blend+y[0])+y[2]*t2)+y[3]*t3;
    const float dx=((x[2]*2.0f*blend+x[1])+x[3]*3.0f*t2)/span;
    const float dy=((y[2]*2.0f*blend+y[1])+y[3]*3.0f*t2)/span;
    const float length=foundation::Square_Root(dy*dy+dx*dx);
    if(length>0.00009999999747378752f /* .rdata 140815de4 */) {
        EulerLocal zero{{0,0,0,0}},result; float derivative[3]{dx,dy,0};
        auto* e=static_cast<float*>(Direction_To_Euler_BV(&result,&zero,derivative));
        out_direction[0]=e[0]; out_direction[1]=e[1]; out_direction[2]=e[2];
    } else copy_direction();
    *out_speed=foundation::Square_Root((dy*dy+dx*dx)+0.0f);
    Update_Steering_KT(self,direction,out_direction); return true;
}
REIMPL_REPLACE(0x140625990,leaf::Sample_Steering_Curve_SR);
}
