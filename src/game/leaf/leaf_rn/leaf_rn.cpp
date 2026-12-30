#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/ray_packets.hpp"
#include "game/simulation/work_profile.hpp"
#include <optional>
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/render/query_segment.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/setup_phase.hpp"
#include "game/video/playback.hpp"
#include "game/maps/catalog.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/foundation/type_directory_lifetime.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_sync.hpp"
#include <mutex>
#include "game/platform/steam_lifecycle.hpp"
#include "game/platform/steam_context.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/sfx_reference_array.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include <windows.h>
#include <cmath>
#include <cstring>
#include <cstddef>
#include <cstdint>

namespace {
template<class F> F Slot(void* object, std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
void** Table(void* object) { return *static_cast<void***>(object); }
// Original names unknown. Layout evidence is the field accesses in the assigned routines.
struct EvaluationScope { std::uint8_t pad[0x40]; void* Targets; void* Owner; };
static_assert(offsetof(EvaluationScope, Targets)==0x40);
static_assert(offsetof(EvaluationScope, Owner)==0x48);
struct Context { std::uint8_t pad[0x58]; EvaluationScope* Scope; };
static_assert(offsetof(Context, Scope)==0x58);
struct Evaluator { std::uint8_t pad[0x98]; void* Owner; };
static_assert(offsetof(Evaluator, Owner)==0x98);
struct Target { void** Vtable; std::uint8_t pad[0xc8]; void* Groups; };
static_assert(offsetof(Target, Groups)==0xd0);
struct ScopeOwner { std::uint8_t pad[0x50]; void* Owner; };
static_assert(offsetof(ScopeOwner, Owner)==0x50);
struct ReleaseIds { std::uint8_t pad[0x18]; void* Registry; std::uint8_t gap[0x1b0]; std::int32_t FirstId; std::int32_t SecondId; };
static_assert(offsetof(ReleaseIds, Registry)==0x18);
static_assert(offsetof(ReleaseIds, FirstId)==0x1d0);
static_assert(offsetof(ReleaseIds, SecondId)==0x1d4);
struct SpeedObject { void** Vtable; std::uint8_t pad[0x54]; float Speed; std::uint8_t gap[0x238]; void* Type; std::uint8_t gap2[0xa8]; std::uint8_t Aggregate; };
static_assert(offsetof(SpeedObject, Speed)==0x5c);
static_assert(offsetof(SpeedObject, Type)==0x298);
static_assert(offsetof(SpeedObject, Aggregate)==0x348);
struct TextureBucket { void** Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; std::uint8_t pad[0x38]; };
static_assert(offsetof(TextureBucket, Data)==8);
static_assert(offsetof(TextureBucket, Count)==0x10);
static_assert(offsetof(TextureBucket, Capacity)==0x14);
static_assert(sizeof(TextureBucket)==0x50);
struct TextureManager { std::uint8_t Active; std::uint8_t pad[0x3f]; TextureBucket Buckets[0x35]; };
static_assert(offsetof(TextureManager, Buckets)==0x40);
// Buckets overlap the worker fields in the original: the last iteration ends at +0x10d0.
struct TextureWorkerState { std::uint8_t pad[0x10b0]; void* Worker; std::uint8_t flags[3]; std::uint8_t Pending; };
static_assert(offsetof(TextureWorkerState, Worker)==0x10b0);
static_assert(offsetof(TextureWorkerState, Pending)==0x10bb);
using Filter = bool (*)(void*, std::uint32_t, std::uint32_t);
struct GraphicsFilter { std::uint8_t pad[0x10]; Filter Callback; std::uint8_t gap[0x19]; std::uint8_t IncludeFirst; };
static_assert(offsetof(GraphicsFilter, Callback)==0x10);
static_assert(offsetof(GraphicsFilter, IncludeFirst)==0x31);
struct FilterRecord { std::uint8_t pad[8]; std::uint8_t Key[0x1c]; std::uint32_t Flags; };
static_assert(offsetof(FilterRecord, Key)==8);
static_assert(offsetof(FilterRecord, Flags)==0x24);
struct FilterOutput { std::uint8_t pad[0xc]; std::uint32_t Id; std::uint8_t gap[0x28]; void* Values; };
static_assert(offsetof(FilterOutput, Id)==0xc);
static_assert(offsetof(FilterOutput, Values)==0x38);
struct AttachmentNode { AttachmentNode* Prev; AttachmentNode* Next; void* unused; void* Member; };
static_assert(offsetof(AttachmentNode, Next)==8);
static_assert(offsetof(AttachmentNode, Member)==0x18);
struct AttachmentIterator { void* List; AttachmentNode* Node; };
static_assert(sizeof(AttachmentIterator)==0x10);
struct AttachmentList { void* unused; AttachmentNode Sentinel; };
static_assert(offsetof(AttachmentList, Sentinel)==8);
struct IntrusiveAttachment { std::uint8_t prefix[0x10]; std::uint8_t Member[1]; };
static_assert(offsetof(IntrusiveAttachment, Member)==0x10);
struct OwnerRoot { std::uint8_t pad[0x90]; void* Next; };
static_assert(offsetof(OwnerRoot, Next)==0x90);
struct OwnerLevel1 { std::uint8_t pad[0x28]; void* Next; };
static_assert(offsetof(OwnerLevel1, Next)==0x28);
struct OwnerLevel2 { std::uint8_t pad[0x50]; void* Next; };
static_assert(offsetof(OwnerLevel2, Next)==0x50);
struct OwnerLevel3 { std::uint8_t pad[0x38]; void* Registry; };
static_assert(offsetof(OwnerLevel3, Registry)==0x38);
struct TaskOwner { std::uint8_t pad[0x20]; OwnerRoot* Root; std::uint8_t gap[0x110]; game_stl::Vector<void*> Objects; game_stl::Vector<void*> Tasks; std::uint8_t gap2[0x3c]; float Budget; };
static_assert(offsetof(TaskOwner, Root)==0x20);
static_assert(offsetof(TaskOwner, Objects)==0x138);
static_assert(offsetof(TaskOwner, Tasks)==0x150);
static_assert(offsetof(TaskOwner, Budget)==0x1a4);
}
namespace leaf {
bool Average_Valid_Targets_RN(void* self, void* context, double* output) {
    const bool result=Count_Valid_Targets_RG(self,context,output);
    void* receiver=static_cast<Context*>(context)->Scope->Targets;
    if (!receiver) return false;
    // signature from call site 0x14066e25f: rcx receiver only; rax is a vector pointer. Slot 8.
    auto* targets=Slot<game_stl::Vector<void*>* (*)(void*)>(receiver,8)(receiver);
    const auto count=static_cast<std::uint64_t>(targets->Last-targets->First);
    double divisor;
    if (count < (std::uint64_t{1}<<63)) divisor=static_cast<double>(static_cast<std::int64_t>(count));
    else { divisor=static_cast<double>(static_cast<std::int64_t>((count>>1)|(count&1))); divisor+=divisor; }
    *output/=divisor;
    return result;
}
REIMPL_REPLACE(0x14066e220, Average_Valid_Targets_RN);
void Release_Two_Object_Ids_RN(void* self) {
    auto* object=static_cast<ReleaseIds*>(self);
    if (object->FirstId>-1) {
        void* target=::collision::Find_Object_By_Id(object->Registry,static_cast<std::uint32_t>(object->FirstId));
        Detach_Object_Collections_RI(object->Registry,target); object->FirstId=-1;
    }
    if (object->SecondId>-1) {
        void* target=::collision::Find_Object_By_Id(object->Registry,static_cast<std::uint32_t>(object->SecondId));
        Detach_Object_Collections_RI(object->Registry,target); object->SecondId=-1;
    }
}
REIMPL_REPLACE(0x1403bac00, Release_Two_Object_Ids_RN);
float Get_Speed_Fraction_RN(void* self) {
    auto* object=static_cast<SpeedObject*>(self);
    if (object->Aggregate!=0xff) {
        // signature from call site 0x140396e0a: rcx self, edx 0x16; rax pointer. Slot 2.
        void* aggregate=Slot<void* (*)(void*,std::uint32_t)>(self,2)(self,0x16);
        return aggregate ? Mean_Aggregate_Value_CA(aggregate) : 0.0f;
    }
    const float maximum=Get_Modified_Speed_RJ(object->Type,self);
    object->Speed=object->Speed<maximum ? object->Speed : maximum; // MINSS selects source on unordered/equal.
    return object->Speed/maximum;
}
REIMPL_REPLACE(0x140396df0, Get_Speed_Fraction_RN);

std::uintptr_t Append_Filtered_Modes_RN(void* self,void* record,void* output) {
    auto* filter=static_cast<GraphicsFilter*>(self);
    auto* item=static_cast<FilterRecord*>(record);
    auto* result=static_cast<FilterOutput*>(output);
    auto append=[&](std::uint32_t mode) -> std::uintptr_t {
        // signature from call sites 0x1401a9666/698/6d0/709: rcx key, edx mode, r8d id; AL tested.
        if (!filter->Callback || filter->Callback(item->Key,mode,result->Id)) {
            std::uint32_t value=mode;
            return Append_Raw_Array_Element_BY(result->Values,reinterpret_cast<std::uintptr_t>(&value));
        }
        return 0; // Callback rejection has AL false; upper residual bits have no contract.
    };
    if (item->Flags&0x10000) { if (item->Flags&0x100000) append(3); append(2); if (filter->IncludeFirst) append(1); }
    return append(0); // 0x1401a9720 final call result passes through (rule 5).
}
REIMPL_REPLACE(0x1401a9620, Append_Filtered_Modes_RN);
std::uintptr_t Refresh_Occlusion_Attachments_RN(void* self,std::uint8_t add,const float* color) {
    if (!self) return 0;
    void* model=game::Get_Hierarchy_Model(self);
    if (!model) return 0;
    AttachmentIterator it;
    Get_Attachment_List_Iterator(model,&it);
    auto end=[&] { return &static_cast<AttachmentList*>(it.List)->Sentinel; };
    while (it.Node!=end()) {
        auto* member=static_cast<std::uint8_t*>(it.Node->Member);
        void* attachment=member ? member-0x10 : nullptr;
        if (::tiny::Dword_Field_Equals<0x30, 1>(attachment)) {
            member=static_cast<std::uint8_t*>(it.Node->Member);
            attachment=member ? member-0x10 : nullptr;
            if (attachment) {
                it.Node=it.Node->Next;
                if (Detach_Intrusive_Membership_BP(it.List,&static_cast<IntrusiveAttachment*>(attachment)->Member)) {
                    // signature from call site 0x140393aa3: rcx attachment only; slot 1 release.
                    Slot<void (*)(void*)>(attachment,1)(attachment);
                }
            }
        } else it.Node=it.Node->Next;
    }
    if (add) {
        Attach_Occlusion_Pass_MM(model,Get_Occlusion_Render_Pass_PW(color,1));
        return Attach_Occlusion_Pass_MM(model,Get_Occlusion_Render_Pass_PW(color,2)); // 0x140393b03, rule 5.
    }
    return 0;
}
REIMPL_REPLACE(0x1403939f0, Refresh_Occlusion_Attachments_RN);
bool Remove_Task_And_Charge_Budget_RN(void* self,void* object,void* task) {
    if (!object) return false;
    auto* owner=static_cast<TaskOwner*>(self);
    if (task) {
        std::uint32_t i=0;
        const auto count=owner->Objects.size();
        while (i<count && owner->Objects.First[i]!=object) ++i;
        if (i>=count) return false;
        owner->Objects.First[i]=nullptr;
        i=0;
        const auto tasks=owner->Tasks.size();
        while (i<tasks && owner->Tasks.First[i]!=task) ++i;
        if (i>=tasks) return false;
        void** position=owner->Tasks.First+i;
        std::memmove(position,position+1,static_cast<std::size_t>(owner->Tasks.Last-position-1)*8);
        --owner->Tasks.Last;
        auto* one=static_cast<OwnerLevel1*>(owner->Root->Next);
        auto* two=static_cast<OwnerLevel2*>(one->Next);
        auto* three=static_cast<OwnerLevel3*>(two->Next);
        Reset_Tracked_Object_RH(three->Registry,task,object);
    }
    float budget=owner->Budget-static_cast<float>(Int32_9F8_Or_9FC_Entry(object));
    owner->Budget=budget>0.0f ? budget : 0.0f;
    return true;
}
REIMPL_REPLACE(0x1406c1e80, Remove_Task_And_Charge_Budget_RN);
bool Maximum_Target_Group_Count_RN(void* self,void* context,double* output) {
    auto* evaluator=static_cast<Evaluator*>(self);
    auto* ctx=static_cast<Context*>(context);
    void* owner=reinterpret_cast<ScopeOwner*>(ctx->Scope)->Owner;
    if (evaluator->Owner!=owner) return false;
    std::uint32_t key=0xffffffff;
    Lookup_Lua_Dword_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43ed0>(),&key);
    if (key==0xffffffff) return false;
    void* receiver=ctx->Scope->Targets;
    // signature from call site 0x140669a1d: rcx target collection; slot 8 returns vector.
    auto* targets=Slot<game_stl::Vector<void*>* (*)(void*)>(receiver,8)(receiver);
    *output=0.0;
    for (std::uint32_t i=0;i<targets->size();++i) {
        void* target=targets->First[i];
        // signature from call site 0x140669a4d: rcx target, rdx vector data (loaded after prior call); slot 6.
        void* object=Slot<void* (*)(void*,void**)>(target,6)(target,targets->First);
        // signature from call site 0x140669a5b: rcx object, edx 3, r8 vtable; slot 2.
        void* behavior=Slot<void* (*)(void*,std::uint32_t,void**)>(object,2)(object,3,Table(object));
        // signature from call site 0x140669a65: rcx behavior, rdx its vtable; slot 19.
        void* faction=Slot<void* (*)(void*,void**)>(behavior,19)(behavior,Table(behavior));
        if (leaf::Flag_Clear_And_Value_Positive_Entry(faction,evaluator->Owner)) {
            target=targets->First[i];
            // signature from call site 0x140669a88: rcx target only; slot 6.
            object=Slot<void* (*)(void*)>(target,6)(target);
            void* group=Pointer_Pair_At_38(static_cast<Target*>(object)->Groups,static_cast<std::int32_t>(key));
            const double count=static_cast<double>(static_cast<std::int32_t>(Count_Object_Groups_ML(group)));
            *output=*output>count ? *output : count;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1406699c0, Maximum_Target_Group_Count_RN);
}

namespace {
struct SteamNode { SteamNode* Left; SteamNode* Parent; SteamNode* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t pad[6]; std::uint64_t Handle; std::uint64_t Value; };
static_assert(offsetof(SteamNode, Left)==0);
static_assert(offsetof(SteamNode, Parent)==8);
static_assert(offsetof(SteamNode, Right)==0x10);
static_assert(offsetof(SteamNode, Nil)==0x19);
static_assert(offsetof(SteamNode, Handle)==0x20);
static_assert(sizeof(SteamNode)==0x30);
struct SteamSocket { void** Vtable; std::uint8_t pad[8]; SteamNode* Head; std::uint64_t Count; std::uint8_t gap[0x18]; void* Callbacks; };
static_assert(offsetof(SteamSocket, Head)==0x10);
static_assert(offsetof(SteamSocket, Callbacks)==0x38);
struct SteamContext { std::uint8_t pad[0x40]; void* Networking; };
static_assert(offsetof(SteamContext, Networking)==0x40);
SteamNode* Next_Steam_Node(SteamNode* node) {
    if (!node->Right->Nil) { node=node->Right; while (!node->Left->Nil) node=node->Left; return node; }
    auto* parent=node->Parent;
    while (!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; }
    return parent;
}
struct GeometryRecord { std::uint8_t Data[0x54]; };
static_assert(sizeof(GeometryRecord)==0x54);
struct TextureResources {
    game_stl::Vector<GeometryRecord> Geometry[4]; std::uint8_t gap[0x58];
    void* TextureA; void* TextureB; void* TextureC; void* TextureD; void* Surface; void* Resource;
    std::uint8_t gap2[0x28]; void* Current; void* TextureE; void* TextureF;
    std::uint8_t gap3[0x10]; std::uint8_t ColorA[0x10]; std::uint8_t ColorB[0x10]; std::uint8_t Bounds[0x18];
    std::uint8_t gap4[0x2f0]; void* Begin; void* End; void* Capacity; std::uint8_t gap5[0x40]; void* Buffer;
};
static_assert(offsetof(TextureResources, Geometry)==0);
static_assert(offsetof(TextureResources, TextureA)==0xb8);
static_assert(offsetof(TextureResources, TextureB)==0xc0);
static_assert(offsetof(TextureResources, TextureC)==0xc8);
static_assert(offsetof(TextureResources, TextureD)==0xd0);
static_assert(offsetof(TextureResources, Surface)==0xd8);
static_assert(offsetof(TextureResources, Resource)==0xe0);
static_assert(offsetof(TextureResources, Current)==0x110);
static_assert(offsetof(TextureResources, TextureE)==0x118);
static_assert(offsetof(TextureResources, TextureF)==0x120);
static_assert(offsetof(TextureResources, ColorA)==0x138);
static_assert(offsetof(TextureResources, ColorB)==0x148);
static_assert(offsetof(TextureResources, Bounds)==0x158);
static_assert(offsetof(TextureResources, Begin)==0x460);
static_assert(offsetof(TextureResources, End)==0x468);
static_assert(offsetof(TextureResources, Capacity)==0x470);
static_assert(offsetof(TextureResources, Buffer)==0x4b8);
// The vector actually begins +0xc8, points +0xd0, count +0xd8, capacity +0xdc.
struct TextArrayRecord { game_stl::String Name; game_stl::String Strings[4]; std::uint8_t pad[0x28]; void** VectorVtable; void* Points; std::int32_t Count; std::uint32_t Capacity; void* Buffer; std::uint8_t tail[8]; };
static_assert(offsetof(TextArrayRecord, Name)==0);
static_assert(offsetof(TextArrayRecord, Strings)==0x20);
static_assert(offsetof(TextArrayRecord, VectorVtable)==0xc8);
static_assert(offsetof(TextArrayRecord, Points)==0xd0);
static_assert(offsetof(TextArrayRecord, Count)==0xd8);
static_assert(offsetof(TextArrayRecord, Capacity)==0xdc);
static_assert(offsetof(TextArrayRecord, Buffer)==0xe0);
static_assert(sizeof(TextArrayRecord)==0xf0);
struct SavedPath { std::uint8_t pad[0x38]; std::uint32_t Id; std::uint8_t gap[4]; game_stl::Vector<void*> Entries; std::uint32_t Coordinates[3]; std::uint32_t Mode; std::uint32_t Flags; std::uint32_t Value; std::uint32_t Count; };
static_assert(offsetof(SavedPath, Id)==0x38);
static_assert(offsetof(SavedPath, Entries)==0x40);
static_assert(offsetof(SavedPath, Coordinates)==0x58);
static_assert(offsetof(SavedPath, Mode)==0x64);
static_assert(offsetof(SavedPath, Flags)==0x68);
static_assert(offsetof(SavedPath, Value)==0x6c);
static_assert(offsetof(SavedPath, Count)==0x70);
}
namespace leaf {
void* Destroy_Steam_Async_Socket_RN(void* self) {
    return engine::steam::Destroy_Steam_Socket(self);
}
REIMPL_REPLACE(0x14006b3e0, Destroy_Steam_Async_Socket_RN);
void* Delete_Steam_Async_Socket_RN(void* self,std::uint32_t flags) {
    return engine::steam::Delete_Steam_Socket(self,flags);
}
REIMPL_REPLACE(0x14006c340, Delete_Steam_Async_Socket_RN);
void Destroy_Texture_Resources_RN(void* self) {
    auto* resource=static_cast<TextureResources*>(self);
    auto release=[](void* pointer) {
        // signature from call sites 0x140268768 through 0x140268914: rcx resource only; slot 1 release.
        if (pointer) Slot<void (*)(void*)>(pointer,1)(pointer);
    };
    auto reset=[&](void*& pointer) { if (pointer) { release(pointer); pointer=nullptr; } };
    reset(resource->TextureA); reset(resource->TextureB); reset(resource->Surface); reset(resource->TextureC);
    reset(resource->TextureD); reset(resource->Resource);
    resource->Capacity=nullptr; resource->Begin=nullptr; resource->End=nullptr;
    reset(resource->TextureE); reset(resource->TextureF); resource->Current=nullptr;
    if (resource->Buffer) { game_stl::Game_Delete(resource->Buffer,0); resource->Buffer=nullptr; }
    // Camera is a value object; recovered140140500 is a bare return.


    release(resource->TextureF); release(resource->TextureE); release(resource->Resource); release(resource->Surface);
    release(resource->TextureD); release(resource->TextureC); release(resource->TextureB); release(resource->TextureA);
    for (int i=3;i>=0;--i) if (resource->Geometry[i].First) game_stl::Free_Storage(&resource->Geometry[i]);
}
REIMPL_REPLACE(0x140268740, Destroy_Texture_Resources_RN);
void* Delete_Text_Record_Array_RN(void* self,std::uint32_t flags) {
    return engine::maps::Delete(self,flags);
}
REIMPL_REPLACE(0x14047ae70, Delete_Text_Record_Array_RN);
}

namespace leaf {
std::uint8_t Save_Path_Record_RN(void* self,void* writer) {
    auto* record=static_cast<SavedPath*>(self);
    auto* stream=static_cast<ChunkWriterClass*>(writer);
    bool result=true;
    result&=stream->Begin_Chunk(0); result&=stream->Begin_Micro_Chunk(0);
    result&=stream->Write(&record->Id,4,nullptr); result&=stream->End_Micro_Chunk();
    std::uint64_t identity=reinterpret_cast<std::uint64_t>(self);
    result&=stream->Begin_Micro_Chunk(1); result&=stream->Write(&identity,8,nullptr);
    result&=stream->End_Micro_Chunk(); foundation::note_saved_identity(identity);
    result&=stream->Begin_Micro_Chunk(2);
    for (auto& coordinate:record->Coordinates) result&=stream->Write(&coordinate,4,nullptr);
    result&=stream->End_Micro_Chunk();
    const void* fields[]={&record->Mode,&record->Flags,&record->Value,&record->Count};
    for (std::uint8_t i=0;i<4;++i) {
        result&=stream->Begin_Micro_Chunk(static_cast<std::uint8_t>(i+3));
        result&=stream->Write(fields[i],4,nullptr); result&=stream->End_Micro_Chunk();
    }
    result&=stream->End_Chunk();
    const auto count=static_cast<std::uint32_t>(record->Entries.size());
    bool entries=true; entries&=stream->Begin_Chunk(1);
    for (std::uint32_t i=0;i<count;++i) {
        entries&=stream->Begin_Micro_Chunk(3); entries&=stream->Write(record->Entries.First+i,8,nullptr);
        entries&=stream->End_Micro_Chunk();
    }
    const auto ended=stream->End_Chunk();
    return static_cast<std::uint8_t>(ended && entries && result);
}
REIMPL_REPLACE(0x1405c7d90, Save_Path_Record_RN);
}

namespace {
struct SteamInterfaces {
    void* Client;
    void* User;
    void* Friends;
    void* Utils;
    void* Matchmaking;
    void* UserStats;
    void* Apps;
    void* MatchmakingServers;
    void* Networking;
    void* RemoteStorage;
    void* Screenshots;
    void* Http;
    void* UnifiedMessages;
    void* Controller;
    void* Ugc;
    void* AppList;
    void* Music;
    void* MusicRemote;
    void* HtmlSurface;
    void* Inventory;
    void* Video;
};
static_assert(offsetof(SteamInterfaces,Client)==0x0);
static_assert(offsetof(SteamInterfaces,User)==0x8);
static_assert(offsetof(SteamInterfaces,Friends)==0x10);
static_assert(offsetof(SteamInterfaces,Utils)==0x18);
static_assert(offsetof(SteamInterfaces,Matchmaking)==0x20);
static_assert(offsetof(SteamInterfaces,UserStats)==0x28);
static_assert(offsetof(SteamInterfaces,Apps)==0x30);
static_assert(offsetof(SteamInterfaces,MatchmakingServers)==0x38);
static_assert(offsetof(SteamInterfaces,Networking)==0x40);
static_assert(offsetof(SteamInterfaces,RemoteStorage)==0x48);
static_assert(offsetof(SteamInterfaces,Screenshots)==0x50);
static_assert(offsetof(SteamInterfaces,Http)==0x58);
static_assert(offsetof(SteamInterfaces,UnifiedMessages)==0x60);
static_assert(offsetof(SteamInterfaces,Controller)==0x68);
static_assert(offsetof(SteamInterfaces,Ugc)==0x70);
static_assert(offsetof(SteamInterfaces,AppList)==0x78);
static_assert(offsetof(SteamInterfaces,Music)==0x80);
static_assert(offsetof(SteamInterfaces,MusicRemote)==0x88);
static_assert(offsetof(SteamInterfaces,HtmlSurface)==0x90);
static_assert(offsetof(SteamInterfaces,Inventory)==0x98);
static_assert(offsetof(SteamInterfaces,Video)==0xa0);
}
namespace leaf {
bool Initialize_Steam_Interfaces_RN(void* self) {
    return engine::steam::Initialize_Interfaces(*static_cast<engine::steam::Interfaces*>(self),engine::steam::Shared_Context_Library_Api());
}
REIMPL_REPLACE(0x14006afa0, Initialize_Steam_Interfaces_RN);
}

namespace {
// GameObjectClass: fields evidenced by 0x14037ade0, 0x140444310 and 0x140410170.
struct ObjectRN {
    void** Vtable;
    std::uint8_t padding8[0x20];
    void** BoundsVtable;
    std::uint8_t padding30[0x8];
    std::uint8_t SignalSource[0x20];
    std::int32_t PlayerId;
    std::uint8_t padding5c[0x1c];
    float Position[3];
    float Angles[3];
    std::uint8_t padding90[0x18];
    void* Command;
    std::uint8_t paddingb0[0x8];
    void* Visibility;
    std::uint8_t paddingc0[0x1d8];
    void* Type;
    void* Render;
    std::uint8_t padding2a8[0x8b];
    std::uint8_t HasLocomotor;
    std::uint8_t padding334[0x7];
    std::uint8_t HasGround;
    std::uint8_t HasSpace;
    std::uint8_t HasSpecial;
    std::uint8_t padding33e[0xa];
    std::uint8_t HasAggregate;
    std::uint8_t padding349[0x38];
    std::uint8_t HasBehavior79;
    std::uint8_t HasBehavior80;
    std::uint8_t padding383[0x5];
    std::uint8_t HasBehavior86;
    std::uint8_t padding389[0x17];
    std::uint8_t Flags;
    std::uint8_t padding3a1[0x6];
    std::uint8_t Detached;
};
static_assert(offsetof(ObjectRN,Vtable)==0x0);
static_assert(offsetof(ObjectRN,BoundsVtable)==0x28);
static_assert(offsetof(ObjectRN,SignalSource)==0x38);
static_assert(offsetof(ObjectRN,PlayerId)==0x58);
static_assert(offsetof(ObjectRN,Position)==0x78);
static_assert(offsetof(ObjectRN,Angles)==0x84);
static_assert(offsetof(ObjectRN,Command)==0xa8);
static_assert(offsetof(ObjectRN,Visibility)==0xb8);
static_assert(offsetof(ObjectRN,Type)==0x298);
static_assert(offsetof(ObjectRN,Render)==0x2a0);
static_assert(offsetof(ObjectRN,HasLocomotor)==0x333);
static_assert(offsetof(ObjectRN,HasGround)==0x33b);
static_assert(offsetof(ObjectRN,HasSpace)==0x33c);
static_assert(offsetof(ObjectRN,HasSpecial)==0x33d);
static_assert(offsetof(ObjectRN,HasAggregate)==0x348);
static_assert(offsetof(ObjectRN,HasBehavior79)==0x381);
static_assert(offsetof(ObjectRN,HasBehavior80)==0x382);
static_assert(offsetof(ObjectRN,HasBehavior86)==0x388);
static_assert(offsetof(ObjectRN,Flags)==0x3a0);
static_assert(offsetof(ObjectRN,Detached)==0x3a7);
struct GameManagerRN { void** Vtable; std::uint8_t pad[0x10]; void* Registry; };
static_assert(offsetof(GameManagerRN, Registry)==0x18);
struct CaptureStateRN { std::uint8_t pad[8]; std::uint32_t Active; std::int32_t Player; };
static_assert(offsetof(CaptureStateRN, Active)==8);
static_assert(offsetof(CaptureStateRN, Player)==0xc);
struct ListenerRN { std::uint8_t pad[0x18]; std::uint8_t Listener[1]; };
static_assert(offsetof(ListenerRN, Listener)==0x18);
struct OffsetListenerRN { std::uint8_t pad[8]; std::uint8_t Listener[1]; };
static_assert(offsetof(OffsetListenerRN, Listener)==8);
struct PathPointRN { float Values[3]; };
static_assert(offsetof(PathPointRN, Values)==0);
struct CommandRN { std::uint8_t pad[0x48]; std::int32_t Kind; };
static_assert(offsetof(CommandRN, Kind)==0x48);
GameManagerRN* ManagerRN() { return *engine::modes::Manager_Field<GameManagerRN*,0x38>(); }
void* PlayerRN(std::int32_t id) { return ::players::Native_Index_Lookup<void* (*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id); }
}
namespace leaf {
void Notify_Capture_Behavior_RN(void* self,void* object,std::int32_t player) {
    if (!object) return;
    auto* state=reimpl::original<CaptureStateRN* (*)(void*)>(0x140390830)(object);
    if (!state || state->Active) return;
    void* listener=self ? static_cast<ListenerRN*>(self)->Listener : nullptr;
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<ObjectRN*>(object)->SignalSource,listener,10);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<ObjectRN*>(object)->SignalSource,listener,0x10);
    state->Active=1; state->Player=player;
    auto* target=static_cast<ObjectRN*>(::collision::Find_Object_By_Id(ManagerRN()->Registry,static_cast<std::uint32_t>(player)));
    if (!target) return;
    void* behavior;
    if (target->HasBehavior80!=0xff) {
        // signature from call site 0x1404443ed: rcx target, edx 0x50, r8 vtable; slot 2.
        behavior=Slot<void* (*)(void*,std::uint32_t,void**)>(target,2)(target,0x50,target->Vtable);
    } else {
        std::uint32_t kind;
        if (target->HasBehavior79!=0xff) kind=0x4f;
        else if (target->HasBehavior86!=0xff) kind=0x56;
        else return;
        // signature from call site 0x140444411: rcx target, edx kind; slot 2.
        behavior=Slot<void* (*)(void*,std::uint32_t)>(target,2)(target,kind);
    }
    // signature from call site 0x140444422: rcx behavior only; slot 28.
    if (behavior) Slot<void (*)(void*)>(behavior,28)(behavior);
}
REIMPL_REPLACE(0x140444310, Notify_Capture_Behavior_RN);
bool Can_Use_Path_Facing_RN(void* self) {
    if (!self) return false;
    auto* object=static_cast<ObjectRN*>(self);
    if (!object->Command) return false;
    void* path=collision::Collision_Last_Ticket(object->Command);
    if (!path) return false;
    auto* point=static_cast<PathPointRN*>(Gated_Pointer_Element_QF(path,0));
    // COMISD/JAE rejects ordered <=0, but allows unordered.
    if (point->Values[1]<=0.0f) return false;
    if (object->HasAggregate!=0xff) return true;
    const auto kind=static_cast<CommandRN*>(object->Command)->Kind;
    if (kind==0x24) return true;
    switch (kind) {
    case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 33: case 34: case 35: break;
    default: return false;
    }
    float delta[4]={}; // +0x40..+0x50 in the original frame.
    if (!Get_Path_Segment_Delta(path,0,delta)) return false;
    // signature from call site 0x14041023a: rcx object, edx 1; slot 2 returns locomotor.
    void* locomotor=Slot<void* (*)(void*,std::uint32_t)>(self,2)(self,1);
    float desired[4]; // original +0x60..+0x70, out parameter to slot 62.
    // signature from call site 0x14041027a: rcx locomotor, rdx output, r8 path, r9d zero;
    // stack: position, angles, byte 0, byte 1. Slot 62.
    Slot<void (*)(void*,float*,void*,std::uint32_t,const float*,const float*,std::uint8_t,std::uint8_t)>(locomotor,62)(locomotor,desired,path,0,object->Position,object->Angles,0,1);
    float current[4]={object->Angles[0],object->Angles[1],object->Angles[2],0};
    float difference[4]; // original +0x70..+0x80.
    Subtract_Euler_Once_CE(desired,difference,current);
    float angle=::Wrap_Degrees_180(difference[2]);
    angle=std::fabs(angle);
    void* type=GameObject_Get_Effective_Type_OV(self);
    if (Scaled_Field_38C_By_Mode(type)>=angle) return true;
    const float tolerance=reimpl::original<float (*)(void*)>(0x140371310)(object->Type);
    // The last COMISS/JB returns true for ordered >= only; unordered takes JB.
    return tolerance>=angle;
}
REIMPL_REPLACE(0x140410170, Can_Use_Path_Facing_RN);
}

namespace {
// SetupPhaseManagerClass, vtables verified by RTTI at 0x1408676b0/6d0.
struct SetupManagerRN {
    void** Vtable; void* Link; void** ListenerVtable; std::uint32_t ListenerState; std::uint8_t pad[4];
    std::uint64_t RegistryValue; void* Owner; std::uint32_t State; std::uint16_t Enabled; std::uint8_t Flag; std::uint8_t pad2;
    game_stl::WString Name; game_stl::Vector<void*> Pending;
    std::uint8_t MapTag; std::uint8_t pad3[3]; float LoadFactor; game_stl::ListNode* Head; std::uint64_t Count;
    game_stl::Vector<void*> Buckets; std::uint64_t Mask; std::uint64_t BucketCount;
    game_stl::Vector<void*> Units; game_stl::Vector<void*> Players; void* Extra; void* Extra2;
    std::uint8_t gap[0x24]; std::uint32_t Times[5]; std::uint64_t Deadline; void* Last; void* Last2; std::uint32_t FinalState;
};
static_assert(offsetof(SetupManagerRN,Vtable)==0x0);
static_assert(offsetof(SetupManagerRN,Link)==0x8);
static_assert(offsetof(SetupManagerRN,ListenerVtable)==0x10);
static_assert(offsetof(SetupManagerRN,ListenerState)==0x18);
static_assert(offsetof(SetupManagerRN,RegistryValue)==0x20);
static_assert(offsetof(SetupManagerRN,Owner)==0x28);
static_assert(offsetof(SetupManagerRN,State)==0x30);
static_assert(offsetof(SetupManagerRN,Enabled)==0x34);
static_assert(offsetof(SetupManagerRN,Flag)==0x36);
static_assert(offsetof(SetupManagerRN,Name)==0x38);
static_assert(offsetof(SetupManagerRN,Pending)==0x58);
static_assert(offsetof(SetupManagerRN,MapTag)==0x70);
static_assert(offsetof(SetupManagerRN,LoadFactor)==0x74);
static_assert(offsetof(SetupManagerRN,Head)==0x78);
static_assert(offsetof(SetupManagerRN,Count)==0x80);
static_assert(offsetof(SetupManagerRN,Buckets)==0x88);
static_assert(offsetof(SetupManagerRN,Mask)==0xa0);
static_assert(offsetof(SetupManagerRN,BucketCount)==0xa8);
static_assert(offsetof(SetupManagerRN,Units)==0xb0);
static_assert(offsetof(SetupManagerRN,Players)==0xc8);
static_assert(offsetof(SetupManagerRN,Extra)==0xe0);
static_assert(offsetof(SetupManagerRN,Extra2)==0xe8);
static_assert(offsetof(SetupManagerRN,Times)==0x114);
static_assert(offsetof(SetupManagerRN,Deadline)==0x128);
static_assert(offsetof(SetupManagerRN,Last)==0x130);
static_assert(offsetof(SetupManagerRN,Last2)==0x138);
static_assert(offsetof(SetupManagerRN,FinalState)==0x140);
}
namespace leaf {
std::uintptr_t Detach_Object_And_Children_RN(void* self,void* object,std::uint8_t preserveMovement) {
    auto* manager=ManagerRN();
    // signature from call site 0x14037ae04: rcx manager, rdx object, r8b flag (entry values); slot 71.
    void* coordinator=Slot<void* (*)(void*,void*,std::uint8_t)>(manager,71)(manager,object,preserveMovement);
    auto process=[&](ObjectRN* target,bool child) {
        if (target->Render) {
            Set_Flag_Pair(target->Render,1);
            leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(target->Render)),0);
        }
        auto notify=[&](std::uint32_t kind,std::uint8_t present,std::size_t slot) {
            if (present==0xff) return;
            // signature from call sites 0x14037aea4/aecc/aefc/af24 and 0x14037afee/b017/b048/b071:
            // rcx target, edx kind; slot 2 returns a behavior.
            void* behavior=Slot<void* (*)(void*,std::uint32_t)>(target,2)(target,kind);
            if (!behavior) return;
            if (child || slot==64) {
                // signature from call sites 0x14037aeb2/aeda/af0a/af32/b07f:
                // rcx behavior, rdx its vtable; slots 24/64.
                Slot<void (*)(void*,void**)>(behavior,slot)(behavior,Table(behavior));
            } else {
                // signature from call sites 0x14037affc/b025/b056:
                // rcx behavior, r8 its vtable; rdx is volatile after slot 2. Slot 24.
                Slot<void (*)(void*,std::uintptr_t,void**)>(behavior,slot)(behavior,0,Table(behavior));
            }
        };
        if (!preserveMovement) {
            notify(9,target->HasGround,24); notify(10,target->HasSpace,24);
            Clear_Byte_6c_For_Kinds_5_To_10_Entry(target);
        }
        notify(11,target->HasSpecial,24); notify(1,target->HasLocomotor,64);
        if (PlayerRN(target->PlayerId)) Detach_Player_Membership_RH(ManagerRN()->Registry,target,target->PlayerId,0);
        target->Detached=1;
        manager=ManagerRN();
        // signature from call sites 0x14037af77/b0c4: rcx manager only; slot 69 returns coordinator collection.
        void* collection=Slot<void* (*)(void*)>(manager,69)(manager);
        Remove_Object_From_Coordinators_NM(collection,target);
        if (coordinator) reimpl::original<void (*)(void*,void*)>(0x140539470)(coordinator,target);
    };
    auto* parent=static_cast<ObjectRN*>(object);
    if (parent->HasAggregate!=0xff) {
        // signature from call site 0x14037ae2a: rcx parent, edx 0x16, r8 parent vtable; slot 2.
        void* aggregate=Slot<void* (*)(void*,std::uint32_t,void**)>(parent,2)(parent,0x16,parent->Vtable);
        if (aggregate) {
            const auto count=collision::Interface_Member_Count(aggregate);
            for (std::int32_t i=0;i<count;++i) {
                auto* child=static_cast<ObjectRN*>(collision::Interface_Member_At(aggregate,i));
                if (child) process(child,true);
            }
        }
    }
    process(parent,false);
    void* listener=self ? static_cast<OffsetListenerRN*>(self)->Listener : nullptr;
    return Attach_Signal_If_Present_QP(statics::Signal_Generator(),parent->SignalSource,listener,0x28);
}
REIMPL_REPLACE(0x14037ade0, Detach_Object_And_Children_RN);
void* Construct_Setup_Phase_Manager_RN(void* self,void* owner) {
    return engine::modes::Construct_Setup_Phase(self,owner);
}
REIMPL_REPLACE(0x1403bd080, Construct_Setup_Phase_Manager_RN);
}

namespace {
struct QueryRayRN { float Start[3]; float Finish[3]; float Delta[3]; float Direction[3]; float LengthSquared; float Length; };
static_assert(sizeof(QueryRayRN)==0x38);
static_assert(offsetof(QueryRayRN, Direction)==0x24);
struct CollisionQueryRN { void* Result; void* Hit; std::uint8_t Flag; std::uint8_t pad[3]; std::uint32_t Mask; QueryRayRN Ray; };
static_assert(offsetof(CollisionQueryRN, Result)==0);
static_assert(offsetof(CollisionQueryRN, Hit)==8);
static_assert(offsetof(CollisionQueryRN, Flag)==0x10);
static_assert(offsetof(CollisionQueryRN, Mask)==0x14);
static_assert(offsetof(CollisionQueryRN, Ray)==0x18);
static_assert(sizeof(CollisionQueryRN)==0x50);
struct CollisionResultRN { std::uint8_t pad[0xc]; std::uint32_t Normal[3]; float Position[3]; };
static_assert(offsetof(CollisionResultRN, Normal)==0xc);
static_assert(offsetof(CollisionResultRN, Position)==0x18);
struct CollisionNodeRN { std::uint8_t pad[8]; void* ObjectMember; std::uint8_t gap[8]; CollisionNodeRN* Next; };
static_assert(offsetof(CollisionNodeRN, ObjectMember)==8);
static_assert(offsetof(CollisionNodeRN, Next)==0x18);
struct CollisionListRN { void* unused; CollisionNodeRN* Head; std::uint8_t pad[0x28]; };
static_assert(offsetof(CollisionListRN, Head)==8);
static_assert(sizeof(CollisionListRN)==0x38);
struct CollisionRegistryRN { std::uint8_t pad[0xd0]; CollisionListRN* Lists; };
static_assert(offsetof(CollisionRegistryRN, Lists)==0xd0);
struct PlayerRecordRN { std::uint8_t pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(PlayerRecordRN, Id)==0x4c);
struct PlayerTableRN { void** First; void** Last; std::uint8_t pad[0x10]; PlayerRecordRN** Records; };
static_assert(offsetof(PlayerTableRN, First)==0);
static_assert(offsetof(PlayerTableRN, Last)==8);
static_assert(offsetof(PlayerTableRN, Records)==0x20);
struct CollisionTypeRN { std::uint8_t pad[0x41]; std::uint8_t Collidable; std::uint8_t AlternateCollidable; std::uint8_t gap[0x4a1]; float RadiusScale; };
static_assert(offsetof(CollisionTypeRN, Collidable)==0x41);
static_assert(offsetof(CollisionTypeRN, AlternateCollidable)==0x42);
static_assert(offsetof(CollisionTypeRN, RadiusScale)==0x4e4);
struct BoundsRN { std::uint8_t pad[0xc]; float Extent[3]; };
static_assert(offsetof(BoundsRN, Extent)==0xc);
struct VisibilityRN { std::uint8_t pad[0x6c]; std::int32_t Player; std::uint8_t gap[0xb4]; std::int32_t SpaceKey; std::uint8_t gap2[8]; std::int32_t SpaceLevel; std::uint8_t gap3[8]; std::int32_t GroundKey; std::uint8_t gap4[8]; std::int32_t GroundLevel; std::uint8_t gap5[0x1a8]; std::int32_t SpecialKey; };
static_assert(offsetof(VisibilityRN,Player)==0x6c);
static_assert(offsetof(VisibilityRN,SpaceKey)==0x124);
static_assert(offsetof(VisibilityRN,SpaceLevel)==0x130);
static_assert(offsetof(VisibilityRN,GroundKey)==0x13c);
static_assert(offsetof(VisibilityRN,GroundLevel)==0x148);
static_assert(offsetof(VisibilityRN,SpecialKey)==0x2f4);
struct VisibilityTypeRN { std::uint8_t pad[0xbb]; std::uint8_t Ground; std::uint8_t Space; };
static_assert(offsetof(VisibilityTypeRN, Ground)==0xbb);
static_assert(offsetof(VisibilityTypeRN, Space)==0xbc);
struct PlayerInfoRN { std::uint8_t pad[0x68]; void* Type; };
static_assert(offsetof(PlayerInfoRN, Type)==0x68);
struct PlayerTypeRN { std::uint8_t pad[0x10b]; std::uint8_t Reveal; std::uint8_t gap[0x1fa0]; std::int32_t Level; };
static_assert(offsetof(PlayerTypeRN, Reveal)==0x10b);
static_assert(offsetof(PlayerTypeRN, Level)==0x20ac);
struct ObjectVectorRN { void** Vtable; ObjectRN** Data; std::int32_t Count; };
static_assert(offsetof(ObjectVectorRN, Data)==8);
static_assert(offsetof(ObjectVectorRN, Count)==0x10);
bool RevealedRN(ObjectRN* object,std::int32_t player) {
    if (object && object->Visibility && static_cast<VisibilityRN*>(object->Visibility)->SpecialKey!=-1) {
        auto* info=static_cast<PlayerInfoRN*>(PlayerRN(player));
        return info && info->Type && static_cast<PlayerTypeRN*>(info->Type)->Reveal==1;
    }
    return false;
}
}
namespace leaf {
void* Find_First_Collidable_RN(void* self,std::int32_t player,const float* start,const float* finish,void* result,void** hit,void* excluded,std::uint32_t mask) {
    if (hit) *hit=nullptr;
    using Profile=engine::simulation::Work_Profile;
    Profile::Span timer(Profile::Projectile);
    auto* packets=engine::graphics::rays::active;
    if (packets) ++packets->stats.queries;
    struct Prepared {
        QueryRayRN ray;
        engine::graphics::Segment_Box_Test test;
        engine::graphics::rays::Ray lanes;
        engine::simulation::Projectile_Field::Query occupancy;
        explicit Prepared(const QueryRayRN& value)
            : ray(value), test(reinterpret_cast<const float*>(&ray)), lanes(reinterpret_cast<const float*>(&ray)) {}
    };
    std::optional<Prepared> ready;
    void* flags=PlayerRN(player);
    auto* table=::players::Primary_Field<PlayerTableRN>();
    const auto count=static_cast<std::int32_t>(table->Last-table->First);
    for (std::int64_t i=0;i<count;++i) {
        auto* entry=table->Records[i];
        if (!entry || !leaf_f::Get_Flag_Is_One(static_cast<leaf_f::FlagTableOwner*>(flags),entry->Id)) continue;
        if (hit) *hit=nullptr;
        CollisionQueryRN query;
        query.Result=result; query.Hit=nullptr; query.Flag=0; query.Mask=mask;
        auto* lists=static_cast<CollisionRegistryRN*>(self)->Lists;
        auto* list=&lists[entry->Id];
        QueryRayRN ray;
        if (packets) {
            // Recheck both endpoints after a callback. The intersection
            // routine may also overwrite its own copy of the query.
            if (!ready || std::memcmp(ready->ray.Start,start,12) || std::memcmp(ready->ray.Finish,finish,12)) {
                engine::graphics::Set_Query_Segment(&ray,start,finish);
                ready.emplace(ray);
            }
            query.Ray=ray=ready->ray;
            // Preserve opponent order and shared result heads. Earlier hit
            // callbacks may have moved another team or replaced the registry.
            static_assert(sizeof(*list)==engine::simulation::Projectile_Field::stride);
            bool empty=false;
            if (packets->field.enabled) {
                const auto* tree=reinterpret_cast<const engine::graphics::Cull_Query_Owner*>(list);
                if (tree->Table==engine::graphics::Cull_Tree_Table())
                    empty=packets->field.Empty(ready->occupancy,reinterpret_cast<const float*>(&ray),
                                               lists,unsigned(entry->Id),*tree->Root);
                else ++packets->field.stats.bypass;
            }
            if (empty && !packets->verify) {
                list->Head=nullptr;
                ++packets->stats.trees;
                ++engine::graphics::Cull_Statistics().Ray_Queries;
                continue;
            }
            engine::graphics::Build_Projectile_Chain(list,ready->test,ready->lanes);
            if (empty) {
                if (list->Head) throw std::logic_error("Projectile field missed a collision candidate");
                ++packets->field.stats.checked;
            }
        } else {
            engine::graphics::Set_Query_Segment(&query.Ray,start,finish);
            engine::graphics::Set_Query_Segment(&ray,start,finish);
            engine::graphics::Build_Cull_Ray_Chain(list,&ray);
        }
        for (auto* node=list->Head;node;node=node->Next) {
            auto* object=node->ObjectMember ? reinterpret_cast<ObjectRN*>(static_cast<std::uint8_t*>(node->ObjectMember)-offsetof(ObjectRN,BoundsVtable)) : nullptr;
            if (!object || object==excluded) continue;
            auto* type=static_cast<CollisionTypeRN*>(object->Type);
            if (((object->Flags&0x40) ? type->AlternateCollidable : type->Collidable)!=1) continue;
            auto saveHit=[&](bool tableArgument) {
                if (hit && query.Hit) {
                    // signature from call site 0x1402ac0dd: rcx hit only; slot 6 returns pointer.
                    // signature from call site 0x1402ac150: rcx hit, rdx freshly loaded vtable.
                    *hit=tableArgument ? Slot<void* (*)(void*,void**)>(query.Hit,6)(query.Hit,Table(query.Hit)) : Slot<void* (*)(void*)>(query.Hit,6)(query.Hit);
                }
            };
            if (Intersect_Model_RI(object,&query)) { saveHit(false); return object; }
            const float scale=type->RadiusScale;
            if (!(scale>1.0f)) continue;
            void* member=&object->BoundsVtable;
            // signature from call site 0x1402abef2: rcx bounds member only; slot 1 returns extents.
            auto* bounds=Slot<BoundsRN* (*)(void*)>(member,1)(member);
            const float xy=bounds->Extent[0]>bounds->Extent[1] ? bounds->Extent[0] : bounds->Extent[1];
            const float radius=(xy>bounds->Extent[2] ? xy : bounds->Extent[2])*scale;
            const float x=object->Position[0],y=object->Position[1],z=object->Position[2];
            auto distance=[](float a,float b,float c) {
                const float square=(a*a+b*b)+c*c;
                const float length=foundation::Square_Root(square);
                return static_cast<float>(foundation::Absolute(static_cast<double>(length)));
            };
            bool inside=distance(start[0]-x,start[1]-y,start[2]-z)<radius;
            if (!inside) inside=distance(finish[1]-y,finish[0]-x,finish[2]-z)<radius;
            if (!inside) inside=distance((finish[1]+start[1])*0.5f-y,(start[0]+finish[0])*0.5f-x,(finish[2]+start[2])*0.5f-z)<radius;
            if (inside) {
                saveHit(true);
                auto* out=static_cast<CollisionResultRN*>(result);
                std::memcpy(out->Position,start,12);
                std::uint32_t direction[3]; std::memcpy(direction,ray.Direction,12);
                for (int j=0;j<3;++j) out->Normal[j]=direction[j]^0x80000000;
                return object;
            }
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1402abcf0, Find_First_Collidable_RN);
bool Is_Visible_To_Player_RN(void* self,std::int32_t player) {
    auto* object=static_cast<ObjectRN*>(self);
    std::int32_t adjusted=player;
    auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&adjusted));
    const std::int32_t originalPlayer=adjusted;
    if (RevealedRN(object,adjusted)) return true;
    if (static_cast<VisibilityRN*>(object->Visibility)->Player==Current_Pointer_Field_4C(::players::Primary_Field<void>())) return true;
    auto* type=static_cast<VisibilityTypeRN*>(object->Type);
    if (!type->Space) {
        if (!type->Ground && (flags&1)) return true;
        auto* vector=static_cast<ObjectVectorRN*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(self));
        if (vector && vector->Count>0) {
            // The original fixes this end count once before the loop.
            const auto count=vector->Count;
            for (int i=0;i<count;++i) if (vector->Data[i] && vector->Data[i]->PlayerId==originalPlayer) return true;
        }
    }
    // signature from call site 0x14050c014: rcx object, edx 3; slot 2 returns visibility behavior.
    void* behavior=Slot<void* (*)(void*,std::uint32_t)>(self,2)(self,3);
    if (!behavior) return false;
    auto eligible=[&](bool space,std::uint32_t levelFlags,std::int32_t id) {
        if (RevealedRN(object,id)) return true;
        auto* objectType=static_cast<VisibilityTypeRN*>(object->Type);
        if (space ? objectType->Space : objectType->Ground) {
            void* info=PlayerRN(id);
            if (!info || !object->Visibility) return false;
            auto* visibility=static_cast<VisibilityRN*>(object->Visibility);
            const auto key=space ? visibility->SpaceKey : visibility->GroundKey;
            if (key!=-1 && !Flag_Table_Is_Clear(info,key)) return false;
        }
        if (levelFlags & (space ? 4u : 2u)) return true;
        auto* info=static_cast<PlayerInfoRN*>(PlayerRN(id));
        if (!info || !object->Visibility) return false;
        auto* visibility=static_cast<VisibilityRN*>(object->Visibility);
        const auto key=space ? visibility->SpaceKey : visibility->GroundKey;
        if (key!=-1 && Flag_Table_Is_Clear(info,key)) return true;
        return info->Type && (space ? visibility->SpaceLevel : visibility->GroundLevel)>=static_cast<PlayerTypeRN*>(info->Type)->Level;
    };
    adjusted=originalPlayer; flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&adjusted));
    if (eligible(false,flags,adjusted) && tiny::Get_Dword_Through_Second<0xb8,0x148>(behavior,self)) return true;
    adjusted=originalPlayer; flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&adjusted));
    if (eligible(true,flags,adjusted) && reimpl::original<std::int32_t (*)(void*,void*)>(0x1403f8aa0)(behavior,self)) return true;
    if (Has_Ground_Visibility_QL(self,originalPlayer)!=true) return false;
    return Count_Entries_Without_Flag2_Entry(behavior,self)>0;
}
REIMPL_REPLACE(0x14050bf10, Is_Visible_To_Player_RN);
}

namespace {
struct MovieNodeRN { MovieNodeRN* Next; MovieNodeRN* Prev; void* Object; };
static_assert(offsetof(MovieNodeRN, Next)==0);
static_assert(offsetof(MovieNodeRN, Prev)==8);
static_assert(offsetof(MovieNodeRN, Object)==0x10);
struct MovieOwnerRN { std::uint8_t pad[0x40]; void** MemberVtable; };
static_assert(offsetof(MovieOwnerRN, MemberVtable)==0x40);
struct MovieDescriptorRN { std::uint8_t pad[0xd3]; std::uint8_t RestoreMode; };
static_assert(offsetof(MovieDescriptorRN, RestoreMode)==0xd3);
}
namespace leaf {
std::uintptr_t Stop_Movie_Rendering_RN() {return engine::video::Stop();}
REIMPL_REPLACE(0x14044f130, Stop_Movie_Rendering_RN);
}

namespace {
// Original type record name unknown. Types follow destructor calls and container strides.
struct RawVectorRN { void** Vtable; void* Data; std::uint32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(RawVectorRN,Vtable)==0);
static_assert(offsetof(RawVectorRN,Data)==8);
static_assert(offsetof(RawVectorRN,Count)==0x10);
static_assert(offsetof(RawVectorRN,Capacity)==0x14);
static_assert(sizeof(RawVectorRN)==0x18);
struct ColorRecordRN { float Values[4]; };
static_assert(sizeof(ColorRecordRN)==0x10);
struct InterpolatorRN { void** Vtable; std::uint64_t State; game_stl::Vector<void*> Values; };
static_assert(sizeof(InterpolatorRN)==0x28);
void Destroy_Music_Pointer_Array_RN(RawVectorRN* vector) {engine::factions::Destroy_Vector(vector,engine::factions::Vector_Kind::Music_Pointers);}
struct TypeCleanupRN {
    game_stl::String Strings1;
    std::uint8_t padding20[0x8];
    game_stl::String Strings2[2];
    game_stl::WString WideStrings1[2];
    ColorRecordRN Colors1[6];
    std::uint8_t padding108[0x10];
    game_stl::String Strings3[15];
    void* Resources1[12];
    game_stl::String Strings4[2];
    std::uint8_t padding398[0x20];
    game_stl::String Strings5;
    std::uint64_t Identity1;
    RawVectorRN DynamicArrays1[2];
    game_stl::String Strings6;
    std::uint8_t padding430[0x8];
    game_stl::String Strings7;
    std::uint8_t padding458[0x8];
    game_stl::String Strings8;
    std::uint8_t padding480[0x8];
    game_stl::String Strings9;
    std::uint8_t padding4a8[0x8];
    game_stl::String Strings10;
    std::uint8_t padding4d0[0x8];
    game_stl::String Strings11;
    std::uint8_t padding4f8[0x8];
    game_stl::String Strings12;
    std::uint8_t padding520[0x8];
    game_stl::String Strings13;
    std::uint8_t padding548[0x8];
    game_stl::String Strings14;
    std::uint8_t padding570[0x8];
    game_stl::String Strings15;
    std::uint8_t padding598[0x8];
    RawVectorRN DynamicArrays2[4];
    SFXEventReferenceClass Sounds1[344];
    game_stl::String Strings16;
    std::uint8_t padding1ba0[0x8];
    game_stl::String Strings17;
    std::uint8_t padding1bc8[0x8];
    game_stl::String Strings18;
    std::uint8_t padding1bf0[0x8];
    game_stl::String Strings19;
    std::uint8_t padding1c18[0x8];
    game_stl::String Strings20;
    std::uint8_t padding1c40[0x8];
    game_stl::String Strings21;
    std::uint8_t padding1c68[0x8];
    game_stl::String Strings22;
    std::uint8_t padding1c90[0x8];
    game_stl::String Strings23;
    std::uint8_t padding1cb8[0x8];
    game_stl::String Strings24;
    std::uint8_t padding1ce0[0x8];
    game_stl::String Strings25;
    std::uint8_t padding1d08[0x8];
    game_stl::String Strings26;
    std::uint8_t padding1d30[0x8];
    game_stl::String Strings27;
    std::uint8_t padding1d58[0x8];
    game_stl::String Strings28;
    std::uint8_t padding1d80[0x8];
    game_stl::String Strings29;
    std::uint8_t padding1da8[0x8];
    game_stl::String Strings30;
    std::uint8_t padding1dd0[0x8];
    game_stl::String Strings31;
    std::uint8_t padding1df8[0x8];
    game_stl::String Strings32;
    std::uint8_t padding1e20[0x8];
    game_stl::String Strings33;
    std::uint8_t padding1e48[0x8];
    game_stl::String Strings34;
    std::uint8_t padding1e70[0x8];
    game_stl::String Strings35;
    std::uint8_t padding1e98[0x8];
    RawVectorRN DynamicArrays3[8];
    SFXEventReferenceClass Sounds2[2];
    game_stl::String Strings36;
    std::uint8_t padding1fa0[0x8];
    game_stl::String Strings37;
    std::uint8_t padding1fc8[0x8];
    SFXEventReferenceClass Sounds3[12];
    RawVectorRN DynamicArrays4;
    std::uint8_t padding20a8[0x4];
    std::uint32_t Counter1;
    std::uint8_t padding20b0[0x20];
    ColorRecordRN Colors2;
    game_stl::String Strings38;
    SFXEventReferenceClass Sounds4[9];
    std::uint8_t padding2190[0xc];
    ColorRecordRN Colors3;
    std::uint8_t padding21ac[0x4];
    game_stl::String Strings39;
    SFXEventReferenceClass Sounds5[14];
    game_stl::Vector<void*> RecordArrays1[4];
    SFXEventReferenceClass Sounds6;
    game_stl::Vector<void*> RecordArrays2;
    SFXEventReferenceClass Sounds7[26];
    RawVectorRN DynamicArrays5[6];
    SFXEventReferenceClass Sounds8[17];
    game_stl::String Strings40[4];
    std::uint8_t padding26f8[0x8];
    game_stl::String Strings41;
    std::uint8_t padding2720[0x8];
    RawVectorRN DynamicArrays6[6];
    std::uint8_t padding27b8[0x18];
    RawVectorRN DynamicArrays7[3];
    game_stl::String Strings42;
    std::uint8_t padding2838[0x8];
    game_stl::String Strings43;
    std::uint8_t padding2860[0x8];
    game_stl::String Strings44;
    std::uint8_t padding2888[0x8];
    game_stl::String Strings45;
    std::uint8_t padding28b0[0x4];
    ColorRecordRN Colors4;
    std::uint8_t padding28c4[0xc];
    RawVectorRN DynamicArrays8[4];
    game_stl::String Strings46[11];
    RawVectorRN DynamicArrays9;
    std::uint8_t padding2aa8[0x8];
    void* OwnedPointers1;
    std::uint8_t padding2ab8[0x8];
    void* OwnedPointers2;
    std::uint8_t padding2ac8[0x8];
    void* OwnedPointers3;
    std::uint8_t padding2ad8[0x8];
    void* OwnedPointers4;
    std::uint8_t padding2ae8[0x8];
    void* OwnedPointers5;
    std::uint8_t padding2af8[0x8];
    void* OwnedPointers6;
    std::uint8_t padding2b08[0x8];
    void* OwnedPointers7;
    std::uint8_t padding2b18[0x8];
    game_stl::Vector<void*> RecordArrays3[2];
    RawVectorRN MusicArrays1[16];
    std::uint8_t padding2cd0[0x8];
    InterpolatorRN Interpolators1;
    game_stl::String Strings47;
    ColorRecordRN Colors5;
    std::uint8_t padding2d30[0x8];
    game_stl::String Strings48;
    ColorRecordRN Colors6;
    std::uint8_t padding2d68[0x8];
    game_stl::String Strings49[11];
    void* OwnedPointers8;
    std::uint8_t padding2ed8[0x18];
    game_stl::Vector<game_stl::String> StringVectors1[3];
    game_stl::String Strings50;
    SFXEventReferenceClass Sounds9[3];
    std::uint8_t padding2f88[0x8];
    game_stl::String Strings51;
    std::uint8_t padding2fb0[0x8];
    RawVectorRN DynamicArrays10;
    std::uint8_t padding2fd0[0x8];
    RawVectorRN DynamicArrays11[7];
    std::uint8_t padding3080[0x8];
    ColorRecordRN Colors7;
    game_stl::String Strings52;
};
static_assert(offsetof(TypeCleanupRN,Strings1)==0x0);
static_assert(offsetof(TypeCleanupRN,Strings2)==0x28);
static_assert(offsetof(TypeCleanupRN,WideStrings1)==0x68);
static_assert(offsetof(TypeCleanupRN,Colors1)==0xa8);
static_assert(offsetof(TypeCleanupRN,Strings3)==0x118);
static_assert(offsetof(TypeCleanupRN,Resources1)==0x2f8);
static_assert(offsetof(TypeCleanupRN,Strings4)==0x358);
static_assert(offsetof(TypeCleanupRN,Strings5)==0x3b8);
static_assert(offsetof(TypeCleanupRN,Identity1)==0x3d8);
static_assert(offsetof(TypeCleanupRN,DynamicArrays1)==0x3e0);
static_assert(offsetof(TypeCleanupRN,Strings6)==0x410);
static_assert(offsetof(TypeCleanupRN,Strings7)==0x438);
static_assert(offsetof(TypeCleanupRN,Strings8)==0x460);
static_assert(offsetof(TypeCleanupRN,Strings9)==0x488);
static_assert(offsetof(TypeCleanupRN,Strings10)==0x4b0);
static_assert(offsetof(TypeCleanupRN,Strings11)==0x4d8);
static_assert(offsetof(TypeCleanupRN,Strings12)==0x500);
static_assert(offsetof(TypeCleanupRN,Strings13)==0x528);
static_assert(offsetof(TypeCleanupRN,Strings14)==0x550);
static_assert(offsetof(TypeCleanupRN,Strings15)==0x578);
static_assert(offsetof(TypeCleanupRN,DynamicArrays2)==0x5a0);
static_assert(offsetof(TypeCleanupRN,Sounds1)==0x600);
static_assert(offsetof(TypeCleanupRN,Strings16)==0x1b80);
static_assert(offsetof(TypeCleanupRN,Strings17)==0x1ba8);
static_assert(offsetof(TypeCleanupRN,Strings18)==0x1bd0);
static_assert(offsetof(TypeCleanupRN,Strings19)==0x1bf8);
static_assert(offsetof(TypeCleanupRN,Strings20)==0x1c20);
static_assert(offsetof(TypeCleanupRN,Strings21)==0x1c48);
static_assert(offsetof(TypeCleanupRN,Strings22)==0x1c70);
static_assert(offsetof(TypeCleanupRN,Strings23)==0x1c98);
static_assert(offsetof(TypeCleanupRN,Strings24)==0x1cc0);
static_assert(offsetof(TypeCleanupRN,Strings25)==0x1ce8);
static_assert(offsetof(TypeCleanupRN,Strings26)==0x1d10);
static_assert(offsetof(TypeCleanupRN,Strings27)==0x1d38);
static_assert(offsetof(TypeCleanupRN,Strings28)==0x1d60);
static_assert(offsetof(TypeCleanupRN,Strings29)==0x1d88);
static_assert(offsetof(TypeCleanupRN,Strings30)==0x1db0);
static_assert(offsetof(TypeCleanupRN,Strings31)==0x1dd8);
static_assert(offsetof(TypeCleanupRN,Strings32)==0x1e00);
static_assert(offsetof(TypeCleanupRN,Strings33)==0x1e28);
static_assert(offsetof(TypeCleanupRN,Strings34)==0x1e50);
static_assert(offsetof(TypeCleanupRN,Strings35)==0x1e78);
static_assert(offsetof(TypeCleanupRN,DynamicArrays3)==0x1ea0);
static_assert(offsetof(TypeCleanupRN,Sounds2)==0x1f60);
static_assert(offsetof(TypeCleanupRN,Strings36)==0x1f80);
static_assert(offsetof(TypeCleanupRN,Strings37)==0x1fa8);
static_assert(offsetof(TypeCleanupRN,Sounds3)==0x1fd0);
static_assert(offsetof(TypeCleanupRN,DynamicArrays4)==0x2090);
static_assert(offsetof(TypeCleanupRN,Counter1)==0x20ac);
static_assert(offsetof(TypeCleanupRN,Colors2)==0x20d0);
static_assert(offsetof(TypeCleanupRN,Strings38)==0x20e0);
static_assert(offsetof(TypeCleanupRN,Sounds4)==0x2100);
static_assert(offsetof(TypeCleanupRN,Colors3)==0x219c);
static_assert(offsetof(TypeCleanupRN,Strings39)==0x21b0);
static_assert(offsetof(TypeCleanupRN,Sounds5)==0x21d0);
static_assert(offsetof(TypeCleanupRN,RecordArrays1)==0x22b0);
static_assert(offsetof(TypeCleanupRN,Sounds6)==0x2310);
static_assert(offsetof(TypeCleanupRN,RecordArrays2)==0x2320);
static_assert(offsetof(TypeCleanupRN,Sounds7)==0x2338);
static_assert(offsetof(TypeCleanupRN,DynamicArrays5)==0x24d8);
static_assert(offsetof(TypeCleanupRN,Sounds8)==0x2568);
static_assert(offsetof(TypeCleanupRN,Strings40)==0x2678);
static_assert(offsetof(TypeCleanupRN,Strings41)==0x2700);
static_assert(offsetof(TypeCleanupRN,DynamicArrays6)==0x2728);
static_assert(offsetof(TypeCleanupRN,DynamicArrays7)==0x27d0);
static_assert(offsetof(TypeCleanupRN,Strings42)==0x2818);
static_assert(offsetof(TypeCleanupRN,Strings43)==0x2840);
static_assert(offsetof(TypeCleanupRN,Strings44)==0x2868);
static_assert(offsetof(TypeCleanupRN,Strings45)==0x2890);
static_assert(offsetof(TypeCleanupRN,Colors4)==0x28b4);
static_assert(offsetof(TypeCleanupRN,DynamicArrays8)==0x28d0);
static_assert(offsetof(TypeCleanupRN,Strings46)==0x2930);
static_assert(offsetof(TypeCleanupRN,DynamicArrays9)==0x2a90);
static_assert(offsetof(TypeCleanupRN,OwnedPointers1)==0x2ab0);
static_assert(offsetof(TypeCleanupRN,OwnedPointers2)==0x2ac0);
static_assert(offsetof(TypeCleanupRN,OwnedPointers3)==0x2ad0);
static_assert(offsetof(TypeCleanupRN,OwnedPointers4)==0x2ae0);
static_assert(offsetof(TypeCleanupRN,OwnedPointers5)==0x2af0);
static_assert(offsetof(TypeCleanupRN,OwnedPointers6)==0x2b00);
static_assert(offsetof(TypeCleanupRN,OwnedPointers7)==0x2b10);
static_assert(offsetof(TypeCleanupRN,RecordArrays3)==0x2b20);
static_assert(offsetof(TypeCleanupRN,MusicArrays1)==0x2b50);
static_assert(offsetof(TypeCleanupRN,Interpolators1)==0x2cd8);
static_assert(offsetof(TypeCleanupRN,Strings47)==0x2d00);
static_assert(offsetof(TypeCleanupRN,Colors5)==0x2d20);
static_assert(offsetof(TypeCleanupRN,Strings48)==0x2d38);
static_assert(offsetof(TypeCleanupRN,Colors6)==0x2d58);
static_assert(offsetof(TypeCleanupRN,Strings49)==0x2d70);
static_assert(offsetof(TypeCleanupRN,OwnedPointers8)==0x2ed0);
static_assert(offsetof(TypeCleanupRN,StringVectors1)==0x2ef0);
static_assert(offsetof(TypeCleanupRN,Strings50)==0x2f38);
static_assert(offsetof(TypeCleanupRN,Sounds9)==0x2f58);
static_assert(offsetof(TypeCleanupRN,Strings51)==0x2f90);
static_assert(offsetof(TypeCleanupRN,DynamicArrays10)==0x2fb8);
static_assert(offsetof(TypeCleanupRN,DynamicArrays11)==0x2fd8);
static_assert(offsetof(TypeCleanupRN,Colors7)==0x3088);
static_assert(offsetof(TypeCleanupRN,Strings52)==0x3098);
}
namespace leaf {
void Destroy_Type_Record_RN(void* self) {
    auto* record=static_cast<TypeCleanupRN*>(self);
    record->Strings1.Size=0;
    (record->Strings1.Capacity>=16 ? record->Strings1.Pointer : record->Strings1.Buffer)[0]=0;
    record->WideStrings1[0].Size=0;
    (record->WideStrings1[0].Capacity>=8 ? record->WideStrings1[0].Pointer : record->WideStrings1[0].Buffer)[0]=0;
    record->Strings2[0].Size=0;
    (record->Strings2[0].Capacity>=16 ? record->Strings2[0].Pointer : record->Strings2[0].Buffer)[0]=0;
    record->WideStrings1[1].Size=0;
    (record->WideStrings1[1].Capacity>=8 ? record->WideStrings1[1].Pointer : record->WideStrings1[1].Buffer)[0]=0;
    record->Strings2[1].Size=0;
    (record->Strings2[1].Capacity>=16 ? record->Strings2[1].Pointer : record->Strings2[1].Buffer)[0]=0;
    record->Strings5.Size=0;
    (record->Strings5.Capacity>=16 ? record->Strings5.Pointer : record->Strings5.Buffer)[0]=0;
    record->Identity1=0;
    // signature from call site 0x14033c225: rcx resource only; slot 1 release.
    if (record->Resources1[0]) { Slot<void (*)(void*)>(record->Resources1[0],1)(record->Resources1[0]); record->Resources1[0]=nullptr; }
    // signature from call site 0x14033c23e: rcx resource only; slot 1 release.
    if (record->Resources1[1]) { Slot<void (*)(void*)>(record->Resources1[1],1)(record->Resources1[1]); record->Resources1[1]=nullptr; }
    // signature from call site 0x14033c257: rcx resource only; slot 1 release.
    if (record->Resources1[2]) { Slot<void (*)(void*)>(record->Resources1[2],1)(record->Resources1[2]); record->Resources1[2]=nullptr; }
    // signature from call site 0x14033c270: rcx resource only; slot 1 release.
    if (record->Resources1[3]) { Slot<void (*)(void*)>(record->Resources1[3],1)(record->Resources1[3]); record->Resources1[3]=nullptr; }
    // signature from call site 0x14033c289: rcx resource only; slot 1 release.
    if (record->Resources1[4]) { Slot<void (*)(void*)>(record->Resources1[4],1)(record->Resources1[4]); record->Resources1[4]=nullptr; }
    // signature from call site 0x14033c2a2: rcx resource only; slot 1 release.
    if (record->Resources1[5]) { Slot<void (*)(void*)>(record->Resources1[5],1)(record->Resources1[5]); record->Resources1[5]=nullptr; }
    // signature from call site 0x14033c2bb: rcx resource only; slot 1 release.
    if (record->Resources1[6]) { Slot<void (*)(void*)>(record->Resources1[6],1)(record->Resources1[6]); record->Resources1[6]=nullptr; }
    // signature from call site 0x14033c2d4: rcx resource only; slot 1 release.
    if (record->Resources1[7]) { Slot<void (*)(void*)>(record->Resources1[7],1)(record->Resources1[7]); record->Resources1[7]=nullptr; }
    // signature from call site 0x14033c2ed: rcx resource only; slot 1 release.
    if (record->Resources1[8]) { Slot<void (*)(void*)>(record->Resources1[8],1)(record->Resources1[8]); record->Resources1[8]=nullptr; }
    // signature from call site 0x14033c306: rcx resource only; slot 1 release.
    if (record->Resources1[9]) { Slot<void (*)(void*)>(record->Resources1[9],1)(record->Resources1[9]); record->Resources1[9]=nullptr; }
    // signature from call site 0x14033c31f: rcx resource only; slot 1 release.
    if (record->Resources1[10]) { Slot<void (*)(void*)>(record->Resources1[10],1)(record->Resources1[10]); record->Resources1[10]=nullptr; }
    // signature from call site 0x14033c338: rcx resource only; slot 1 release.
    if (record->Resources1[11]) { Slot<void (*)(void*)>(record->Resources1[11],1)(record->Resources1[11]); record->Resources1[11]=nullptr; }
    record->Counter1=0;
    game_stl::Tidy(&record->Strings52);

    Remove_From_Global_Vector_Then_Destroy(&record->DynamicArrays11[6]);
    gameobject::Destroy_Type_Vector(&record->DynamicArrays11[5],gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(&record->DynamicArrays11[4],gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(&record->DynamicArrays11[3],gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(&record->DynamicArrays11[2],gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(&record->DynamicArrays11[1],gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(&record->DynamicArrays11[0],gameobject::Type_Vector_Kind::Floats);
    Remove_From_Global_Vector_Then_Destroy(&record->DynamicArrays10);
    game_stl::Tidy(&record->Strings51);
    record->Sounds9[2].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds9[1].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds9[0].SFXEventReferenceClass::~SFXEventReferenceClass();
    game_stl::Tidy(&record->Strings50);
    if (record->StringVectors1[2].First) {
        for (auto* text=record->StringVectors1[2].First;text!=record->StringVectors1[2].Last;++text) game_stl::Tidy(text);
        game_stl::Free_Storage(&record->StringVectors1[2]);
    }
    if (record->StringVectors1[1].First) {
        for (auto* text=record->StringVectors1[1].First;text!=record->StringVectors1[1].Last;++text) game_stl::Tidy(text);
        game_stl::Free_Storage(&record->StringVectors1[1]);
    }
    if (record->StringVectors1[0].First) {
        for (auto* text=record->StringVectors1[0].First;text!=record->StringVectors1[0].Last;++text) game_stl::Tidy(text);
        game_stl::Free_Storage(&record->StringVectors1[0]);
    }
    Release_Owned_Pointer_Base(&record->OwnedPointers8);
    game_stl::Tidy(&record->Strings49[10]);
    game_stl::Tidy(&record->Strings49[9]);
    game_stl::Tidy(&record->Strings49[8]);
    game_stl::Tidy(&record->Strings49[7]);
    game_stl::Tidy(&record->Strings49[6]);
    game_stl::Tidy(&record->Strings49[5]);
    game_stl::Tidy(&record->Strings49[4]);
    game_stl::Tidy(&record->Strings49[3]);
    game_stl::Tidy(&record->Strings49[2]);
    game_stl::Tidy(&record->Strings49[1]);
    game_stl::Tidy(&record->Strings49[0]);

    game_stl::Tidy(&record->Strings48);

    game_stl::Tidy(&record->Strings47);
    Linear_Interpolator_Destroy_JL(&record->Interpolators1);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[15]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[14]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[13]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[12]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[11]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[10]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[9]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[8]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[7]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[6]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[5]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[4]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[3]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[2]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[1]);
    Destroy_Music_Pointer_Array_RN(&record->MusicArrays1[0]);
    gameobject::Destroy_Type_String_Records(&record->RecordArrays3[1],0x28,8);
    gameobject::Destroy_Type_String_Records(&record->RecordArrays3[0],0x28,8);
    Release_Owned_Pointer_Base(&record->OwnedPointers7);
    Release_Owned_Pointer_Base(&record->OwnedPointers6);
    Release_Owned_Pointer_Base(&record->OwnedPointers5);
    Release_Owned_Pointer_Base(&record->OwnedPointers4);
    Release_Owned_Pointer_Base(&record->OwnedPointers3);
    Release_Owned_Pointer_Base(&record->OwnedPointers2);
    Release_Owned_Pointer_Base(&record->OwnedPointers1);
    Remove_From_Global_Vector_Then_Destroy(&record->DynamicArrays9);
    game_stl::Tidy(&record->Strings46[10]);
    game_stl::Tidy(&record->Strings46[9]);
    game_stl::Tidy(&record->Strings46[8]);
    game_stl::Tidy(&record->Strings46[7]);
    game_stl::Tidy(&record->Strings46[6]);
    game_stl::Tidy(&record->Strings46[5]);
    game_stl::Tidy(&record->Strings46[4]);
    game_stl::Tidy(&record->Strings46[3]);
    game_stl::Tidy(&record->Strings46[2]);
    game_stl::Tidy(&record->Strings46[1]);
    game_stl::Tidy(&record->Strings46[0]);
    foundation::Destroy_Type_Pointer_Vector(&record->DynamicArrays8[3]);
    foundation::Destroy_Type_Pointer_Vector(&record->DynamicArrays8[2]);
    String_DynamicVector_Destroy_Body(&record->DynamicArrays8[1]);
    String_DynamicVector_Destroy_Body(&record->DynamicArrays8[0]);

    game_stl::Tidy(&record->Strings45);
    game_stl::Tidy(&record->Strings44);
    game_stl::Tidy(&record->Strings43);
    game_stl::Tidy(&record->Strings42);
    gameobject::Destroy_Type_Vector(&record->DynamicArrays7[2],gameobject::Type_Vector_Kind::Floats);
    gameobject::Destroy_Type_Vector(&record->DynamicArrays7[1],gameobject::Type_Vector_Kind::Floats);
    engine::modes::Destroy_Positions(&record->DynamicArrays7[0]);
    foundation::Destroy_Type_Pointer_Vector(&record->DynamicArrays6[5]);
    foundation::Destroy_Type_Pointer_Vector(&record->DynamicArrays6[4]);
    foundation::Destroy_Type_Pointer_Vector(&record->DynamicArrays6[3]);
    String_DynamicVector_Destroy_Body(&record->DynamicArrays6[2]);
    String_DynamicVector_Destroy_Body(&record->DynamicArrays6[1]);
    String_DynamicVector_Destroy_Body(&record->DynamicArrays6[0]);
    game_stl::Tidy(&record->Strings41);
    game_stl::Tidy(&record->Strings40[3]);
    game_stl::Tidy(&record->Strings40[2]);
    game_stl::Tidy(&record->Strings40[1]);
    game_stl::Tidy(&record->Strings40[0]);
    record->Sounds8[16].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[15].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[14].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[13].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[12].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[11].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[10].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[9].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[8].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[7].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[6].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[5].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[4].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[3].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[2].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[1].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds8[0].SFXEventReferenceClass::~SFXEventReferenceClass();
    audio::Bind_SFX_Reference_Array_VTable(&record->DynamicArrays5[5]);
    Clear_SFX_Reference_Array_OE(&record->DynamicArrays5[5]);
    audio::Bind_SFX_Reference_Array_VTable(&record->DynamicArrays5[4]);
    Clear_SFX_Reference_Array_OE(&record->DynamicArrays5[4]);
    audio::Bind_SFX_Reference_Array_VTable(&record->DynamicArrays5[3]);
    Clear_SFX_Reference_Array_OE(&record->DynamicArrays5[3]);
    audio::Bind_SFX_Reference_Array_VTable(&record->DynamicArrays5[2]);
    Clear_SFX_Reference_Array_OE(&record->DynamicArrays5[2]);
    audio::Bind_SFX_Reference_Array_VTable(&record->DynamicArrays5[1]);
    Clear_SFX_Reference_Array_OE(&record->DynamicArrays5[1]);
    audio::Bind_SFX_Reference_Array_VTable(&record->DynamicArrays5[0]);
    Clear_SFX_Reference_Array_OE(&record->DynamicArrays5[0]);
    record->Sounds7[25].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[24].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[23].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[22].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[21].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[20].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[19].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[18].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[17].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[16].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[15].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[14].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[13].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[12].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[11].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[10].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[9].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[8].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[7].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[6].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[5].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[4].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[3].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[2].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[1].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds7[0].SFXEventReferenceClass::~SFXEventReferenceClass();
    gameobject::Destroy_Type_Two_String_Records(&record->RecordArrays2);
    record->Sounds6.SFXEventReferenceClass::~SFXEventReferenceClass();
    gameobject::Destroy_Type_Two_String_Records(&record->RecordArrays1[3]);
    gameobject::Destroy_Type_Two_String_Records(&record->RecordArrays1[2]);
    gameobject::Destroy_Type_Two_String_Records(&record->RecordArrays1[1]);
    gameobject::Destroy_Type_Two_String_Records(&record->RecordArrays1[0]);
    record->Sounds5[13].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[12].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[11].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[10].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[9].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[8].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[7].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[6].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[5].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[4].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[3].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[2].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[1].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds5[0].SFXEventReferenceClass::~SFXEventReferenceClass();
    Tidy_String_Member_Entry(&record->Strings39);

    record->Sounds4[8].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds4[7].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds4[6].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds4[5].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds4[4].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds4[3].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds4[2].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds4[1].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds4[0].SFXEventReferenceClass::~SFXEventReferenceClass();
    Tidy_String_Member_Entry(&record->Strings38);

    audio::Bind_SFX_Reference_Array_VTable(&record->DynamicArrays4);
    Clear_SFX_Reference_Array_OE(&record->DynamicArrays4);
    record->Sounds3[11].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[10].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[9].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[8].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[7].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[6].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[5].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[4].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[3].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[2].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[1].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds3[0].SFXEventReferenceClass::~SFXEventReferenceClass();
    audio::Destroy_Music_Reference(&record->Strings37);
    audio::Destroy_Music_Reference(&record->Strings36);
    record->Sounds2[1].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds2[0].SFXEventReferenceClass::~SFXEventReferenceClass();
    engine::factions::Destroy_Vector(&record->DynamicArrays3[7],engine::factions::Vector_Kind::Object_Speech);
    engine::factions::Destroy_Vector(&record->DynamicArrays3[6],engine::factions::Vector_Kind::Object_Speech);
    engine::factions::Destroy_Vector(&record->DynamicArrays3[5],engine::factions::Vector_Kind::Object_Speech);
    engine::factions::Destroy_Vector(&record->DynamicArrays3[4],engine::factions::Vector_Kind::Object_Speech);
    engine::factions::Destroy_Vector(&record->DynamicArrays3[3],engine::factions::Vector_Kind::Object_Speech);
    engine::factions::Destroy_Vector(&record->DynamicArrays3[2],engine::factions::Vector_Kind::Object_Speech);
    engine::factions::Destroy_Vector(&record->DynamicArrays3[1],engine::factions::Vector_Kind::Object_Speech);
    engine::factions::Destroy_Vector(&record->DynamicArrays3[0],engine::factions::Vector_Kind::Object_Speech);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings35);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings34);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings33);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings32);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings31);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings30);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings29);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings28);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings27);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings26);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings25);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings24);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings23);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings22);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings21);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings20);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings19);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings18);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings17);
    Unregister_From_Registry_C_And_Clear_String(&record->Strings16);
    record->Sounds1[343].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[342].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[341].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[340].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[339].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[338].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[337].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[336].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[335].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[334].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[333].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[332].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[331].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[330].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[329].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[328].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[327].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[326].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[325].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[324].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[323].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[322].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[321].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[320].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[319].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[318].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[317].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[316].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[315].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[314].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[313].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[312].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[311].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[310].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[309].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[308].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[307].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[306].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[305].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[304].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[303].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[302].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[301].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[300].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[299].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[298].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[297].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[296].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[295].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[294].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[293].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[292].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[291].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[290].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[289].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[288].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[287].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[286].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[285].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[284].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[283].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[282].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[281].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[280].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[279].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[278].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[277].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[276].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[275].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[274].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[273].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[272].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[271].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[270].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[269].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[268].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[267].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[266].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[265].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[264].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[263].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[262].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[261].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[260].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[259].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[258].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[257].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[256].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[255].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[254].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[253].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[252].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[251].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[250].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[249].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[248].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[247].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[246].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[245].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[244].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[243].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[242].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[241].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[240].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[239].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[238].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[237].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[236].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[235].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[234].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[233].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[232].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[231].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[230].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[229].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[228].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[227].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[226].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[225].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[224].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[223].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[222].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[221].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[220].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[219].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[218].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[217].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[216].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[215].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[214].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[213].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[212].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[211].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[210].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[209].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[208].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[207].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[206].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[205].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[204].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[203].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[202].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[201].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[200].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[199].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[198].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[197].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[196].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[195].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[194].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[193].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[192].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[191].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[190].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[189].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[188].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[187].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[186].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[185].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[184].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[183].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[182].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[181].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[180].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[179].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[178].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[177].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[176].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[175].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[174].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[173].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[172].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[171].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[170].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[169].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[168].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[167].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[166].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[165].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[164].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[163].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[162].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[161].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[160].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[159].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[158].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[157].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[156].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[155].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[154].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[153].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[152].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[151].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[150].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[149].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[148].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[147].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[146].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[145].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[144].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[143].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[142].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[141].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[140].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[139].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[138].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[137].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[136].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[135].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[134].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[133].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[132].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[131].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[130].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[129].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[128].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[127].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[126].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[125].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[124].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[123].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[122].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[121].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[120].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[119].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[118].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[117].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[116].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[115].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[114].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[113].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[112].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[111].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[110].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[109].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[108].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[107].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[106].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[105].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[104].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[103].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[102].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[101].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[100].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[99].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[98].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[97].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[96].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[95].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[94].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[93].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[92].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[91].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[90].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[89].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[88].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[87].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[86].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[85].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[84].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[83].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[82].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[81].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[80].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[79].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[78].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[77].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[76].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[75].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[74].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[73].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[72].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[71].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[70].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[69].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[68].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[67].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[66].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[65].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[64].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[63].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[62].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[61].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[60].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[59].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[58].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[57].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[56].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[55].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[54].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[53].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[52].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[51].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[50].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[49].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[48].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[47].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[46].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[45].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[44].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[43].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[42].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[41].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[40].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[39].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[38].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[37].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[36].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[35].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[34].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[33].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[32].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[31].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[30].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[29].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[28].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[27].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[26].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[25].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[24].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[23].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[22].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[21].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[20].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[19].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[18].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[17].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[16].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[15].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[14].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[13].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[12].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[11].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[10].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[9].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[8].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[7].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[6].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[5].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[4].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[3].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[2].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[1].SFXEventReferenceClass::~SFXEventReferenceClass();
    record->Sounds1[0].SFXEventReferenceClass::~SFXEventReferenceClass();
    engine::factions::Destroy_Vector(&record->DynamicArrays2[3],engine::factions::Vector_Kind::Faction_Music);
    engine::factions::Destroy_Vector(&record->DynamicArrays2[2],engine::factions::Vector_Kind::Faction_Music);
    engine::factions::Destroy_Vector(&record->DynamicArrays2[1],engine::factions::Vector_Kind::Faction_Music);
    engine::factions::Destroy_Vector(&record->DynamicArrays2[0],engine::factions::Vector_Kind::Faction_Music);
    audio::Destroy_Music_Reference(&record->Strings15);
    audio::Destroy_Music_Reference(&record->Strings14);
    audio::Destroy_Music_Reference(&record->Strings13);
    audio::Destroy_Music_Reference(&record->Strings12);
    audio::Destroy_Music_Reference(&record->Strings11);
    audio::Destroy_Music_Reference(&record->Strings10);
    audio::Destroy_Music_Reference(&record->Strings9);
    audio::Destroy_Music_Reference(&record->Strings8);
    audio::Destroy_Music_Reference(&record->Strings7);
    audio::Destroy_Music_Reference(&record->Strings6);
    String_DynamicVector_Destroy_Body(&record->DynamicArrays1[1]);
    String_DynamicVector_Destroy_Body(&record->DynamicArrays1[0]);
    Tidy_String_Member_Entry(&record->Strings5);
    Tidy_String_Member_Entry(&record->Strings4[1]);
    Tidy_String_Member_Entry(&record->Strings4[0]);
    // signature from call site 0x14033dca0: rcx resource only; slot 1 release.
    if (record->Resources1[11]) { Slot<void (*)(void*)>(record->Resources1[11],1)(record->Resources1[11]); }
    // signature from call site 0x14033dcb2: rcx resource only; slot 1 release.
    if (record->Resources1[10]) { Slot<void (*)(void*)>(record->Resources1[10],1)(record->Resources1[10]); }
    // signature from call site 0x14033dcc4: rcx resource only; slot 1 release.
    if (record->Resources1[9]) { Slot<void (*)(void*)>(record->Resources1[9],1)(record->Resources1[9]); }
    // signature from call site 0x14033dcd6: rcx resource only; slot 1 release.
    if (record->Resources1[8]) { Slot<void (*)(void*)>(record->Resources1[8],1)(record->Resources1[8]); }
    // signature from call site 0x14033dce8: rcx resource only; slot 1 release.
    if (record->Resources1[7]) { Slot<void (*)(void*)>(record->Resources1[7],1)(record->Resources1[7]); }
    // signature from call site 0x14033dcfa: rcx resource only; slot 1 release.
    if (record->Resources1[6]) { Slot<void (*)(void*)>(record->Resources1[6],1)(record->Resources1[6]); }
    // signature from call site 0x14033dd0c: rcx resource only; slot 1 release.
    if (record->Resources1[5]) { Slot<void (*)(void*)>(record->Resources1[5],1)(record->Resources1[5]); }
    // signature from call site 0x14033dd1e: rcx resource only; slot 1 release.
    if (record->Resources1[4]) { Slot<void (*)(void*)>(record->Resources1[4],1)(record->Resources1[4]); }
    // signature from call site 0x14033dd30: rcx resource only; slot 1 release.
    if (record->Resources1[3]) { Slot<void (*)(void*)>(record->Resources1[3],1)(record->Resources1[3]); }
    // signature from call site 0x14033dd42: rcx resource only; slot 1 release.
    if (record->Resources1[2]) { Slot<void (*)(void*)>(record->Resources1[2],1)(record->Resources1[2]); }
    // signature from call site 0x14033dd54: rcx resource only; slot 1 release.
    if (record->Resources1[1]) { Slot<void (*)(void*)>(record->Resources1[1],1)(record->Resources1[1]); }
    // signature from call site 0x14033dd66: rcx resource only; slot 1 release.
    if (record->Resources1[0]) { Slot<void (*)(void*)>(record->Resources1[0],1)(record->Resources1[0]); }
    Tidy_String_Member_Entry(&record->Strings3[14]);
    Tidy_String_Member_Entry(&record->Strings3[13]);
    Tidy_String_Member_Entry(&record->Strings3[12]);
    Tidy_String_Member_Entry(&record->Strings3[11]);
    Tidy_String_Member_Entry(&record->Strings3[10]);
    Tidy_String_Member_Entry(&record->Strings3[9]);
    Tidy_String_Member_Entry(&record->Strings3[8]);
    Tidy_String_Member_Entry(&record->Strings3[7]);
    Tidy_String_Member_Entry(&record->Strings3[6]);
    Tidy_String_Member_Entry(&record->Strings3[5]);
    Tidy_String_Member_Entry(&record->Strings3[4]);
    Tidy_String_Member_Entry(&record->Strings3[3]);
    Tidy_String_Member_Entry(&record->Strings3[2]);
    Tidy_String_Member_Entry(&record->Strings3[1]);
    Tidy_String_Member_Entry(&record->Strings3[0]);






    Tidy_WString_Member_Entry(&record->WideStrings1[1]);
    Tidy_WString_Member_Entry(&record->WideStrings1[0]);
    Tidy_String_Member_Entry(&record->Strings2[1]);
    Tidy_String_Member_Entry(&record->Strings2[0]);
    Tidy_String_Member_Entry(&record->Strings1);
}
REIMPL_REPLACE(0x14033c160, Destroy_Type_Record_RN);
}

namespace engine::ai {
bool Galactic_Player_Callback_6699c0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Maximum_Target_Group_Count_RN(p,in,const_cast<double*>(out)))!=0;}
}
