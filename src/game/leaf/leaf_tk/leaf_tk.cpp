#include "game/render/blob.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_a/slot_flags.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"

#include "game/ai/property_lists.hpp"
#include <cmath>
#include "game/foundation/identity_affine.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/atlas_index.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/render/renderable.hpp"
#include "game/foundation/random_state.hpp"
#include "game/render/color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_tasks.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/overlay_snapshot.hpp"
#include "game/render/transparent_pass.hpp"
#include "game/render/draw_scope.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/render_features.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <windows.h>
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_am/leaf_api_am.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"

namespace {
// Original names unknown. Index-buffer pool, from 0x1401801e0.
struct FlagOwner { std::uint8_t Pad[0x40]; bool Flag; };
static_assert(offsetof(FlagOwner,Flag)==0x40);
// Serialized 40-byte record: two qwords, name pointer, unused qword, final qword.
struct NamedRecord {
    std::uint64_t First, Second;
    const char* Name;
    std::uint64_t Unused, Last;
};
static_assert(sizeof(NamedRecord)==0x28);
static_assert(offsetof(NamedRecord,First)==0);
static_assert(offsetof(NamedRecord,Second)==8);
static_assert(offsetof(NamedRecord,Name)==0x10);
static_assert(offsetof(NamedRecord,Last)==0x20);
struct NamedRecordsOwner { std::uint8_t Pad[0x28]; game_stl::Vector<NamedRecord> Records; };
static_assert(offsetof(NamedRecordsOwner,Records)==0x28);

}
namespace leaf {
std::uint32_t Lock_Pooled_Indices_TK(std::int32_t count,std::int32_t* index) {
    return engine::graphics::Lock_Primitive_Indices(count,index);
}

void* Return_Owner_Flag_TK(void* self) {
    auto* value=luascript::New_Bool(static_cast<FlagOwner*>(self)->Flag);
    if(!value) return nullptr;
    auto* result=luascript::Alloc_Lua_Table();
    luascript::Push(result,value);
    return result;
}
REIMPL_REPLACE(0x140511ce0,leaf::Return_Owner_Flag_TK);

void Initialize_Property_Lists_TK() { engine::ai::Initialize_Property_Lists(); }
REIMPL_REPLACE(0x1406c0e60,leaf::Initialize_Property_Lists_TK);

std::uint32_t Save_Named_Records_TK(void* self,void*,void* output) {
    auto* owner=static_cast<NamedRecordsOwner*>(self);
    auto* writer=static_cast<ChunkWriterClass*>(output);
    bool success=true;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->Records.size());++i) {
        success &= writer->ChunkWriterClass::Begin_Chunk(0);
        auto* record=owner->Records.First+i;
        game_stl::String text;
        game_stl::Construct_Empty(&text);
        if(record->Name) Assign_String_TA(&text,record->Name,std::strlen(record->Name));
        bool part=writer->ChunkWriterClass::Begin_Micro_Chunk(1);
        part &= writer->ChunkWriterClass::Write(&record->First,8,nullptr);
        part &= writer->ChunkWriterClass::End_Micro_Chunk();
        part &= writer->ChunkWriterClass::Begin_Micro_Chunk(2);
        part &= writer->ChunkWriterClass::Write(&record->Second,8,nullptr);
        part &= writer->ChunkWriterClass::End_Micro_Chunk();
        part &= writer->ChunkWriterClass::Begin_Micro_Chunk(3);
        part &= writer->ChunkWriterClass::Write_String(text.c_str(),nullptr);
        part &= writer->ChunkWriterClass::End_Micro_Chunk();
        part &= writer->ChunkWriterClass::Begin_Micro_Chunk(4);
        part &= writer->ChunkWriterClass::Write(&record->Last,8,nullptr);
        part &= writer->ChunkWriterClass::End_Micro_Chunk();
        game_stl::Tidy(&text);
        part &= writer->ChunkWriterClass::End_Chunk();
        success &= part;
    }
    return success;
}
REIMPL_REPLACE(0x14068e4c0,leaf::Save_Named_Records_TK);
}

namespace {
// alBlobFlushTask, RTTI vtable 0x140819218. Fields written by both queue routines.
struct BlobTask {
    std::uint8_t Base[0x58];
    std::uint32_t Count, Bytes, Extra;
    std::uint32_t Pad64;
    std::uint64_t Argument;
    std::uint32_t ArgumentCount;
    float Color[3];
    std::int32_t Index;
    std::uint32_t Pad84;
};
static_assert(sizeof(BlobTask)==0x88);
static_assert(offsetof(BlobTask,Count)==0x58);
static_assert(offsetof(BlobTask,Bytes)==0x5c);
static_assert(offsetof(BlobTask,Extra)==0x60);
static_assert(offsetof(BlobTask,Argument)==0x68);
static_assert(offsetof(BlobTask,ArgumentCount)==0x70);
static_assert(offsetof(BlobTask,Color)==0x74);
static_assert(offsetof(BlobTask,Index)==0x80);
struct BlobObject { std::uint8_t Pad[0x30]; std::uint8_t Flags; std::uint8_t Pad31[0x9b]; std::uint8_t Enabled; };
static_assert(offsetof(BlobObject,Flags)==0x30);
static_assert(offsetof(BlobObject,Enabled)==0xcc);
struct BlobState { std::uint8_t Pad[0x14]; std::uint32_t Flags; };
static_assert(offsetof(BlobState,Flags)==0x14);
void Enqueue_Blob_TK(void* self,void* state) {
    auto* queue=engine::graphics::Blob_Queue<game_stl::Vector<std::uint64_t>>();
    if(queue->First==queue->Last) {
        auto* task=static_cast<BlobTask*>(game_stl::Game_New(0x88));
        if(task) {
            leaf::Construct_Render_Task_LL(task,state,nullptr,nullptr,&task->Argument);
            task->Index=-1;
            engine::graphics::Install_Blob_Flush_Task_Table(task);
            task->Argument=0; task->ArgumentCount=0;
            task->Color[0]=0.5f; task->Color[1]=0.5f; task->Color[2]=0.5f;
        }
        leaf::Add_Indexed_Membership_BV(state,task,8);
        reinterpret_cast<BlobTask*&>(engine::graphics::Blob_State().Task)=task;
        task->Count=0;
        (reinterpret_cast<BlobTask*&>(engine::graphics::Blob_State().Task))->Bytes=0;
        (reinterpret_cast<BlobTask*&>(engine::graphics::Blob_State().Task))->Extra=0;
    }
    auto* task=reinterpret_cast<BlobTask*&>(engine::graphics::Blob_State().Task);
    if(task) task->Bytes+=4;
    const auto value=reinterpret_cast<std::uint64_t>(self);
    if(queue->Last==queue->End) leaf::Insert_Qword_Vector_TB(queue,queue->Last,&value);
    else { *queue->Last=value; ++queue->Last; }
}
struct OrbitKey {
    std::uint8_t Pad[0x24]; std::int32_t Frame,Mode;
    std::uint8_t Pad2c[0x18]; float Rise,Fall;
    std::uint8_t Pad4c[8];
};
static_assert(sizeof(OrbitKey)==0x54);
static_assert(offsetof(OrbitKey,Frame)==0x24);
static_assert(offsetof(OrbitKey,Mode)==0x28);
static_assert(offsetof(OrbitKey,Rise)==0x44);
static_assert(offsetof(OrbitKey,Fall)==0x48);
struct OrbitOwner {
    std::uint64_t Vtable; OrbitKey* Keys; std::int32_t Count;
    std::uint8_t Pad14[0xa0]; float Default[3];
};
static_assert(offsetof(OrbitOwner,Keys)==8);
static_assert(offsetof(OrbitOwner,Count)==0x10);
static_assert(offsetof(OrbitOwner,Default)==0xb4);
struct RenderFlags { std::uint8_t Pad[0xb9]; std::uint8_t First,Second; };
static_assert(offsetof(RenderFlags,First)==0xb9);
static_assert(offsetof(RenderFlags,Second)==0xba);
struct RenderOwner { std::uint64_t Vtable; RenderFlags* Flags; };
static_assert(offsetof(RenderOwner,Flags)==8);
struct RenderInstance { std::uint8_t Pad[0x68]; RenderOwner* Renderer; };
static_assert(offsetof(RenderInstance,Renderer)==0x68);
struct SignalOwner { std::uint8_t Pad[0x28]; std::uint8_t Listener[8]; };
static_assert(offsetof(SignalOwner,Listener)==0x28);
struct SignalObject { std::uint8_t Pad[0x38]; std::uint8_t Generator[8]; };
static_assert(offsetof(SignalObject,Generator)==0x38);
}
namespace leaf {
void Queue_Blob_TK(void* self,void* state) {
    if(static_cast<BlobObject*>(self)->Enabled) Enqueue_Blob_TK(self,state);
}
REIMPL_REPLACE(0x14013a960,leaf::Queue_Blob_TK);
void Queue_Visible_Blob_TK(void* self,void* state) {
    if(engine::graphics::Refresh_Renderable_Parent_Flag(self)) return;
    auto* object=static_cast<BlobObject*>(self);
    if(!(object->Flags&0xd) && object->Enabled && (static_cast<BlobState*>(state)->Flags&0x100)) Enqueue_Blob_TK(self,state);
}
REIMPL_REPLACE(0x14013b070,leaf::Queue_Visible_Blob_TK);
float* Sample_Orbit_Position_TK(void* self,float* out,std::int32_t frame) {
    auto* owner=static_cast<OrbitOwner*>(self);
    float result[3]={};
    auto endpoint=[&](std::int32_t index) {
        if(Sample_Orbit_Endpoint_SW(self,index,frame,result)) return;
        std::memset(result,0,sizeof result);
        if(index<0 || index>=owner->Count || !owner->Keys || !Resolve_Object_Location_SK(self,owner->Keys+index,result,true)) std::memcpy(result,owner->Default,sizeof result);
    };
    if(owner->Count==0) { std::memset(out,0,sizeof result); return out; }
    if(owner->Count==1) endpoint(0);
    else {
        std::int32_t index=0;
        while(owner->Keys[index].Frame<=frame) {
            if(++index==owner->Count) { endpoint(owner->Count-1); std::memcpy(out,result,sizeof result); return out; }
        }
        auto* first=owner->Keys+index-1;
        auto* second=owner->Keys+index;
        float fraction=Integrated_Ramp_CA(reinterpret_cast<std::uintptr_t>(self),static_cast<float>(frame-first->Frame)/static_cast<float>(second->Frame-first->Frame),first->Rise,second->Fall);
        switch(first->Mode) {
        case 0: Interpolate_Hermite_Anchors_KS(self,first,second,fraction,result,1); break;
        case 1: Interpolate_Effect_Anchors_CM(self,first,second,fraction,result,1); break;
        case 2: if(!Resolve_Object_Location_SK(self,first,result,true)) std::memcpy(result,owner->Default,sizeof result); break;
        case 3: Interpolate_Orbital_Position_SX(self,first,second,frame,fraction,result,true); break;
        }
    }
    out[0]=result[0]; out[2]=result[2]; out[1]=result[1];
    return out;
}
REIMPL_REPLACE(0x14049c540,leaf::Sample_Orbit_Position_TK);
std::uintptr_t Draw_Instance_Terrain_TK(void* self,void* input) {
    return engine::graphics::Draw_Terrain_Render_Task(self,input);
}
bool Remove_Object_Signals_TK(void* self,void* object) {
    if(!Remove_Group_Object_TA(self,object)) return false;
    auto* listener=self?static_cast<SignalOwner*>(self)->Listener:nullptr;
    auto* generator=object?static_cast<SignalObject*>(object)->Generator:nullptr;
    // 0x140220eb0 has an unused first argument. No private declaration needed.
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,listener,0x18);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,listener,0x2a);
    // Signature from call site 0x1406e8b3c: rcx object, edx=0x12; rax pointer.
    auto* target=(*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,0x12);
    if(target) statics::Set_Nested_Byte<0x108,0x38>(static_cast<std::uint8_t*>(target),0);
    return true;
}
REIMPL_REPLACE(0x1406e8aa0,leaf::Remove_Object_Signals_TK);
}

namespace {
void Append_Text_TK(game_stl::String* text,const char* source,std::uint64_t count) {
    if(text->Capacity-text->Size<count) leaf::Grow_String_Append_SW(text,count,0,source,count);
    else {
        auto* destination=const_cast<char*>(text->c_str())+text->Size;
        text->Size+=count; std::memmove(destination,source,count); destination[count]=0;
    }
}
struct StoryDialog {
    std::uint8_t Pad[0x18]; game_stl::String Name;
    std::uint8_t Pad38[0x1f8]; game_stl::String Dialog;
    std::uint32_t Chapter; std::uint8_t Pad254[0x24]; game_stl::String Tag;
};
static_assert(offsetof(StoryDialog,Name)==0x18);
static_assert(offsetof(StoryDialog,Dialog)==0x230);
static_assert(offsetof(StoryDialog,Chapter)==0x250);
static_assert(offsetof(StoryDialog,Tag)==0x278);
struct TextureOwner { std::uint8_t Pad[0x48]; game_stl::String Name; std::uint8_t Managed; };
static_assert(offsetof(TextureOwner,Name)==0x48);
static_assert(offsetof(TextureOwner,Managed)==0x68);
struct TrackedObject {
    std::uint8_t Pad[0x30]; void* ReferenceVtable;
    std::uint8_t Pad38[0x70]; std::uint8_t Removed;
};
static_assert(offsetof(TrackedObject,ReferenceVtable)==0x30);
static_assert(offsetof(TrackedObject,Removed)==0xa8);
struct TrackedOwner { std::uint8_t Pad[0x40]; game_stl::Vector<TrackedObject*> Objects; };
static_assert(offsetof(TrackedOwner,Objects)==0x40);
struct DependencyType { std::uint8_t Pad[0x1108]; void* First; void* Second; };
static_assert(offsetof(DependencyType,First)==0x1108);
static_assert(offsetof(DependencyType,Second)==0x1110);
struct DependencyObject { void* Vtable; std::uint8_t Pad8[0x110]; DependencyType* Type; };
static_assert(offsetof(DependencyObject,Type)==0x118);
}
namespace leaf {
void Set_Story_Dialog_TK(void*,void* object,std::uint32_t chapter,const char* name) {
    auto* dialog=static_cast<StoryDialog*>(object);
    game_stl::String temporary; game_stl::Construct_Empty(&temporary);
    Assign_String_TA(&temporary,name,std::strlen(name));
    if(&dialog->Dialog!=&temporary) Assign_String_TA(&dialog->Dialog,temporary.c_str(),temporary.Size);
    dialog->Chapter=chapter;
    Debug_Printf("\011\011\011Story dialog %s, Chapter %d, ",name,chapter);
    Append_Text_TK(&temporary,dialog->Name.c_str(),dialog->Name.Size);
    if(&dialog->Tag!=&temporary) Assign_String_TA(&dialog->Tag,temporary.c_str(),temporary.Size);
    Debug_Printf("Tag %s\012\012",temporary.c_str());
    game_stl::Tidy(&temporary);
}
REIMPL_REPLACE(0x1404beb00,leaf::Set_Story_Dialog_TK);
void* Remove_Finished_Objects_TK(void* self) {
    // Allocation precedes all mutation, including the null-allocation early exit.
    auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if(!value) return nullptr;
    auto* owner=static_cast<TrackedOwner*>(self);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->Objects.size());++i) {
        if(!owner->Objects.First[i]->Removed) continue;
        auto* end=owner->Objects.Last;
        for(auto* source=owner->Objects.First+i+1;source!=end;++source) {
            auto* old=source[-1];
            auto* next=*source;
            if(old==next) continue;
            // Signatures from 0x1406c67c9/7e0: embedded ref receiver only;
            // slot 1 releases, slot 0 retains, no return consumed.
            if(old) { auto* ref=&old->ReferenceVtable; (*reinterpret_cast<void(***)(void*)>(ref))[1](ref); next=*source; }
            source[-1]=next;
            if(next) { auto* ref=&next->ReferenceVtable; (*reinterpret_cast<void(***)(void*)>(ref))[0](ref); }
        }
        auto* last=owner->Objects.Last[-1];
        if(last) { auto* ref=&last->ReferenceVtable; (*reinterpret_cast<void(***)(void*)>(ref))[1](ref); }
        --owner->Objects.Last;
        --i;
    }
    value->RefCount=0;
    engine::lua::Initialize_Bool_Header(value);
    value->Value=owner->Objects.Last==owner->Objects.First;
    auto* result=luascript::Alloc_Lua_Table(); luascript::Push(result,value); return result;
}
REIMPL_REPLACE(0x1406c6720,leaf::Remove_Finished_Objects_TK);
std::uint32_t Remove_Dependency_Closure_TK(void*,void* source,std::uint32_t initial,void* destination) {
    auto* objects=static_cast<game_stl::Vector<DependencyObject*>*>(source);
    auto* output=static_cast<game_stl::Vector<DependencyObject*>*>(destination);
    game_stl::Vector<std::uint32_t> pending{};
    Insert_Dword_Reallocate_TA(&pending,nullptr,&initial);
    bool success=true;
    while(pending.Last!=pending.First) {
        const auto index=static_cast<std::int32_t>(*--pending.Last);
        auto* object=objects->First[index];
        if(!object) { success=false; break; }
        auto* type=object->Type;
        if(output) {
            auto** position=output->Last;
            if(position==output->End) Insert_Reference_SV(output,position,&objects->First[index]);
            else {
                *position=object;
                // Signature from 0x1401744a3: rcx object, rdx output slot,
                // r8 source slot (defined at 0x140174468).
                (*reinterpret_cast<void(***)(void*,void*,void*)>(object))[0](object,position,&objects->First[index]);
                ++output->Last;
            }
        }
        auto** slot=&objects->First[index];
        if(*slot) {
            // Signature from 0x1401744c2: rcx object; other args volatile
            // after the retain/insert and unused return.
            (*reinterpret_cast<void(***)(void*)>(*slot))[1](*slot);
            *slot=nullptr;
        }
        auto enqueue=[&](void* dependency) {
            if(!dependency) return true;
            std::uint32_t found=0;
            while(found<objects->size()) {
                if(objects->First[found] && objects->First[found]->Type==dependency) break;
                ++found;
            }
            if(found>=objects->size()) return false;
            if(pending.Last==pending.End) Insert_Dword_Reallocate_TA(&pending,pending.Last,&found);
            else *pending.Last++=found;
            return true;
        };
        if(!enqueue(type->First) || !enqueue(type->Second)) { success=false; break; }
    }
    if(pending.First) game_stl::Deallocate_Bytes(pending.First,pending.capacity()*4);
    return success?1u:0u;
}
REIMPL_REPLACE(0x1401743f0,leaf::Remove_Dependency_Closure_TK);
}

namespace {
struct PairRecord { std::uint64_t Value; std::uint32_t First,Second; };
static_assert(sizeof(PairRecord)==0x10);
}
namespace leaf {
void* Insert_Pair_Record_TK(void* self,void* where,const void* value) {
    auto* vector=static_cast<game_stl::Vector<PairRecord>*>(self);
    auto* position=static_cast<PairRecord*>(where);
    const auto count=vector->size();
    constexpr std::uint64_t maximum=0xfffffffffffffff;
    if(count==maximum) leaf::Throw_Container_Length_RX();
    const auto capacity=vector->capacity();
    const auto nextCount=count+1;
    std::uint64_t nextCapacity=maximum;
    if(capacity<=maximum-capacity/2) {
        nextCapacity=capacity+capacity/2;
        if(nextCapacity<nextCount) nextCapacity=nextCount;
    }
    auto* storage=static_cast<PairRecord*>(Allocate_Count_Records_16_IY(self,nextCapacity));
    auto* inserted=storage+(position-vector->First);
    PairRecord* cleanupFirst=inserted+1;
    PairRecord* cleanupEnd=inserted+1;
    // 0x1407e4b90 cleans the constructed range and storage, then rethrows.
    // The nested copy guards (0x1407e4bd0) only free raw storage because
    // PairRecord has no nontrivial destructor.
    try {
        reimpl::original<void*(*)(void*,const void*)>(0x1404bdf00)(inserted,value);
        cleanupFirst=inserted;
        if(position==vector->Last) {
            for(auto* source=vector->First,*out=storage;source!=vector->Last;++source,++out)
                reimpl::original<void*(*)(void*,const void*)>(0x1404bdf00)(out,source);
        } else {
            auto* out=storage;
            for(auto* source=vector->First;source!=position;++source,++out)
                reimpl::original<void*(*)(void*,const void*)>(0x1404bdf00)(out,source);
            cleanupFirst=storage;
            out=inserted+1;
            for(auto* source=position;source!=vector->Last;++source,++out)
                reimpl::original<void*(*)(void*,const void*)>(0x1404bdf00)(out,source);
        }
    } catch(...) {
        for(auto* record=cleanupFirst;record!=cleanupEnd;++record) Clear_Qword_Pair_RV(record);
        game_stl::Deallocate_Bytes(storage,nextCapacity*0x10);
        throw;
    }
    Reset_Pair64_Storage_ST(vector,storage,nextCount,nextCapacity);
    return inserted;
}
REIMPL_REPLACE(0x140618210,leaf::Insert_Pair_Record_TK);
}

namespace {
// ID3DXEffect descriptor/result stack extents: +0x20..+0x58 and +0x58..+0x70.
struct EffectParameterDesc {
    const char* Name; const char* Semantic;
    std::uint32_t Class,Type,Rows,Columns,Elements,Annotations,StructMembers,Flags,Bytes;
    std::uint32_t Pad;
};
static_assert(sizeof(EffectParameterDesc)==0x38);
static_assert(offsetof(EffectParameterDesc,Semantic)==8);
static_assert(offsetof(EffectParameterDesc,Class)==0x10);
static_assert(offsetof(EffectParameterDesc,Elements)==0x20);
struct EffectDesc { const char* Creator; std::uint32_t Parameters,Techniques,Functions; std::uint32_t Pad; };
static_assert(sizeof(EffectDesc)==0x18);
static_assert(offsetof(EffectDesc,Parameters)==8);
struct EffectOwner {
    std::uint8_t Pad[0x68]; void* Effect; void* Technique;
    std::uint8_t Pad78[0x2c]; std::uint32_t SkinCount;
    void* Skin; std::uint64_t PadB0; void* Ambient;
    void* Diffuse[3]; void* Specular[3]; void* Direction[3]; void* View[3]; void* Object[3];
    game_stl::Vector<std::uint64_t> Parameters;
};
static_assert(offsetof(EffectOwner,Effect)==0x68);
static_assert(offsetof(EffectOwner,Technique)==0x70);
static_assert(offsetof(EffectOwner,SkinCount)==0xa4);
static_assert(offsetof(EffectOwner,Skin)==0xa8);
static_assert(offsetof(EffectOwner,Ambient)==0xb8);
static_assert(offsetof(EffectOwner,Diffuse)==0xc0);
static_assert(offsetof(EffectOwner,Specular)==0xd8);
static_assert(offsetof(EffectOwner,Direction)==0xf0);
static_assert(offsetof(EffectOwner,View)==0x108);
static_assert(offsetof(EffectOwner,Object)==0x120);
static_assert(offsetof(EffectOwner,Parameters)==0x138);
struct SemanticFactory { const char* Name; std::uint64_t(*Factory)(void*); };
static_assert(sizeof(SemanticFactory)==0x10);
struct Named56 {
    std::uint32_t Kind; float Weight; std::int32_t Index; std::uint32_t Pad;
    game_stl::String Name; std::uint32_t Type; std::uint32_t Unused;
};
static_assert(sizeof(Named56)==0x38);
static_assert(offsetof(Named56,Kind)==0);
static_assert(offsetof(Named56,Weight)==4);
static_assert(offsetof(Named56,Index)==8);
static_assert(offsetof(Named56,Name)==0x10);
static_assert(offsetof(Named56,Type)==0x30);
struct Named56Owner { std::uint8_t Pad[0x30]; std::uint8_t Map[0x40]; };
static_assert(offsetof(Named56Owner,Map)==0x30);
}
namespace leaf {
void Discover_Effect_Parameters_TK(void* self) {
    (void)engine::graphics::Discover_Effect_Bindings(self);
}
// Registered by render/effect_bindings.cpp.
void Add_Weighted_Name_TK(void* self,char* key,char* percent,char* type,const char* name) {
    foundation::Uppercase(key);
    foundation::Uppercase(type);
    const auto crc=crc32_bytes_Entry(key,static_cast<std::uint32_t>(std::strlen(key)),0);
    Named56 record{};
    game_stl::Construct_Empty(&record.Name);
    struct Tidy {game_stl::String* Value;~Tidy(){game_stl::Tidy(Value);}} recordCleanup{&record.Name};
    record.Kind=1;
    record.Weight=static_cast<float>(foundation::Parse_Integer(percent))/100.0f;
    game_stl::String text; game_stl::Construct_Empty(&text);Tidy textCleanup{&text};
    Assign_String_TA(&text,type,std::strlen(type));
    auto* manager=static_cast<void*>(foundation::Surface_Enum_Slot());
    // Signature from 0x140476ee3: rcx manager, rdx game string; eax used.
    record.Type=(*static_cast<std::uint32_t(***)(void*,const void*)>(manager))[3](manager,&text);
    Assign_String_TA(&record.Name,name,std::strlen(name));
    record.Index=-1;
    if(record.Weight<0.0f) record.Weight=0.0f;
    auto* vector=static_cast<game_stl::Vector<Named56>*>(Tree_Vector_Value_TB(static_cast<Named56Owner*>(self)->Map,&crc));
    if(vector->Last==vector->End) Insert_Named56_Vector_SO(vector,vector->Last,&record);
    else {
        auto* out=vector->Last;
        out->Kind=record.Kind; out->Weight=record.Weight; out->Index=-1;
        Copy_String_Construct(&out->Name,&record.Name);
        out->Type=record.Type;
        ++vector->Last;
    }
}
REIMPL_REPLACE(0x140476e10,leaf::Add_Weighted_Name_TK);
}

namespace {
struct LuaThreadSlot { lua50::lua_State* State; std::uint8_t Pad8[0x38]; };
static_assert(sizeof(LuaThreadSlot)==0x40);
static_assert(offsetof(LuaThreadSlot,State)==0);
struct LuaDebugOwner {
    std::uint8_t Pad[0x40]; LuaThreadSlot* Threads;
    std::uint8_t Pad48[0x10]; lua50::lua_State* State;
};
static_assert(offsetof(LuaDebugOwner,Threads)==0x40);
static_assert(offsetof(LuaDebugOwner,State)==0x58);
struct DebugLocalNode { std::uint8_t Pad[0x30]; std::int32_t Index; };
static_assert(offsetof(DebugLocalNode,Index)==0x30);
struct AudioEngine { std::uint8_t Pad[0xff0]; void* Driver; };
static_assert(offsetof(AudioEngine,Driver)==0xff0);
struct SpeechPlayer {
    AudioEngine* Engine; std::uint8_t Enabled; std::uint8_t Pad9[0x27];
    std::int32_t Index; std::uint32_t Pad34; void* Stream;
    float Volume,Target; std::uint32_t Fade; float Pan;
    std::uint32_t Started,State; std::uint16_t Flags;
};
static_assert(offsetof(SpeechPlayer,Engine)==0);
static_assert(offsetof(SpeechPlayer,Enabled)==8);
static_assert(offsetof(SpeechPlayer,Index)==0x30);
static_assert(offsetof(SpeechPlayer,Stream)==0x38);
static_assert(offsetof(SpeechPlayer,Volume)==0x40);
static_assert(offsetof(SpeechPlayer,Target)==0x44);
static_assert(offsetof(SpeechPlayer,Fade)==0x48);
static_assert(offsetof(SpeechPlayer,Pan)==0x4c);
static_assert(offsetof(SpeechPlayer,Started)==0x50);
static_assert(offsetof(SpeechPlayer,State)==0x54);
static_assert(offsetof(SpeechPlayer,Flags)==0x58);
struct NamedPair {
    game_stl::String First,Second; std::uint8_t Pad40[0x20]; void* FirstObject; void* SecondObject;
};
static_assert(sizeof(NamedPair)==0x70);
static_assert(offsetof(NamedPair,First)==0);
static_assert(offsetof(NamedPair,Second)==0x20);
static_assert(offsetof(NamedPair,FirstObject)==0x60);
static_assert(offsetof(NamedPair,SecondObject)==0x68);
struct NamedRefRecord { std::uint8_t Pad[0x20]; std::uint8_t Reference[0x10]; };
static_assert(sizeof(NamedRefRecord)==0x30);
static_assert(offsetof(NamedRefRecord,Reference)==0x20);
struct ResolveOwner {
    std::uint8_t Pad[0x120]; std::uint8_t Keys[0x20];
    game_stl::Vector<game_stl::String> Names;
    std::uint8_t Pad158[0x18]; DynamicVectorClass<void*> Resolved;
    DynamicVectorClass<NamedPair> FirstPairs,SecondPairs;
    DynamicVectorClass<NamedRefRecord> References;
};
static_assert(offsetof(ResolveOwner,Keys)==0x120);
static_assert(offsetof(ResolveOwner,Names)==0x140);
static_assert(offsetof(ResolveOwner,Resolved)==0x170);
static_assert(offsetof(ResolveOwner,FirstPairs)==0x188);
static_assert(offsetof(ResolveOwner,SecondPairs)==0x1a0);
static_assert(offsetof(ResolveOwner,References)==0x1b8);
struct ResolveNode { ResolveNode* Left; ResolveNode* Parent; ResolveNode* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[0xe]; ResolveOwner* Value; };
static_assert(offsetof(ResolveNode,Left)==0);
static_assert(offsetof(ResolveNode,Parent)==8);
static_assert(offsetof(ResolveNode,Right)==0x10);
static_assert(offsetof(ResolveNode,Nil)==0x19);
static_assert(offsetof(ResolveNode,Value)==0x28);
struct ResolveMap { std::uint64_t Pad; ResolveNode* Head; };
static_assert(offsetof(ResolveMap,Head)==8);
}
namespace leaf {
void Select_Lua_Debug_Frame_TK(void* self,std::int32_t frame) {
    auto* frames=engine::lua::Debugger_Field<game_stl::Vector<void*>,0x140b09ea8>();
    if(!*engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>() || frame<0 || frame>=static_cast<std::int32_t>(frames->size())) return;
    auto* owner=static_cast<LuaDebugOwner*>(self);
    const auto thread=*engine::lua::Debugger_Field<std::int32_t,0x140a15834>();
    auto* state=thread==-1?owner->State:owner->Threads[thread].State;
    *engine::lua::Debugger_Field<std::int32_t,0x140b09e80>()=frame;
    reimpl::original<void(*)(void*)>(0x140145610)(reimpl::at<void>(0x140b09ec0));
    std::uint8_t debug[128];
    if(!Lua_Get_Stack_CU(state,(static_cast<std::int32_t>(frames->size())-*engine::lua::Debugger_Field<std::int32_t,0x140b09e80>())-1,debug)) return;
    std::int32_t index=1;
    for(const char* name=lua_getlocal(state,debug,index);name;name=lua_getlocal(state,debug,++index)) {
        game_stl::String text; game_stl::Construct_Empty(&text);
        Assign_String_TA(&text,name,std::strlen(name));
        std::uintptr_t result[2];
        auto** slot=static_cast<DebugLocalNode**>(Insert_Name_Dword_LR(reimpl::at<void>(0x140b09ec0),result,&text));
        (*slot)->Index=index;
        game_stl::Tidy(&text);
        lua_settop(state,-2);
    }
}
REIMPL_REPLACE(0x140252ff0,leaf::Select_Lua_Debug_Frame_TK);


void Resolve_Object_Definitions_TK(void* self) {
    auto* map=static_cast<ResolveMap*>(self);
    for(auto* node=map->Head->Left;node!=map->Head;) {
        auto* owner=node->Value;
        Refresh_Key_Values(owner->Keys);
        for(std::int32_t i=0;i<owner->References.ActiveCount;++i) Resolve_Name_Unless_None(owner->References.Vector[i].Reference);
        for(std::uint32_t i=0;i<owner->Names.size();++i) {
            game_stl::String name; game_stl::Construct_Empty(&name);
            auto* source=owner->Names.First[i].c_str();
            Assign_String_TA(&name,source,std::strlen(source));
            auto* resolved=Lookup_Type_Name_KL(engine::resources::Trade_Routes(),&name);
            game_stl::Tidy(&name);
            if(resolved) {
                auto& vector=owner->Resolved;
                if(vector.ActiveCount>=vector.VectorMax) {
                    auto grow=vector.VectorMax/10;
                    if(grow<10) grow=10;
                    Resize_Pointer_Vector_BV(&vector,static_cast<std::uint32_t>(vector.VectorMax+grow),0,1);
                }
                vector.Vector[vector.ActiveCount]=resolved;
                ++vector.ActiveCount;
            }
        }
        auto resolvePairs=[](DynamicVectorClass<NamedPair>& pairs) {
            for(std::int32_t i=0;i<pairs.ActiveCount;++i) {
                auto* a=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),pairs.Vector[i].First.c_str());
                auto* b=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),pairs.Vector[i].Second.c_str());
                pairs.Vector[i].FirstObject=a; pairs.Vector[i].SecondObject=b;
            }
        };
        resolvePairs(owner->FirstPairs); resolvePairs(owner->SecondPairs);
        if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; }
        else { auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    }
}
REIMPL_REPLACE(0x140479400,leaf::Resolve_Object_Definitions_TK);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/identity_map.hpp"

namespace {
struct FormationPoint { float X,Y,Z; };
static_assert(sizeof(FormationPoint)==12);
struct KeyTripleTK { std::uint32_t Position[3],Padding; std::uint8_t Key[32]; };
static_assert(sizeof(KeyTripleTK)==0x30);
static_assert(offsetof(KeyTripleTK,Key)==0x10);
struct KeyNodeTK {
 KeyNodeTK *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Padding[6];
 std::int32_t Key; std::uint32_t Padding24; game_stl::Vector<KeyTripleTK> Records;
};
static_assert(offsetof(KeyNodeTK,Left)==0);
static_assert(offsetof(KeyNodeTK,Parent)==8);
static_assert(offsetof(KeyNodeTK,Right)==0x10);
static_assert(offsetof(KeyNodeTK,Color)==0x18);
static_assert(offsetof(KeyNodeTK,Nil)==0x19);
static_assert(offsetof(KeyNodeTK,Key)==0x20);
static_assert(offsetof(KeyNodeTK,Records)==0x28);
static_assert(sizeof(KeyNodeTK)==0x40);
struct KeyMapTK { KeyNodeTK* Head; std::uint64_t Size; };
static_assert(offsetof(KeyMapTK,Head)==0);
static_assert(offsetof(KeyMapTK,Size)==8);
KeyNodeTK* Find_Or_Insert_Key_TK(KeyMapTK* map,std::int32_t key) {
 auto* head=map->Head; auto* parent=head->Parent; auto* candidate=head;
 struct Location { KeyNodeTK* Parent; std::uint32_t Left,Padding; } location{parent,0,0};
 while(!parent->Nil) {
  location.Parent=parent; location.Left=key<=parent->Key;
  if(location.Left) { candidate=parent; parent=parent->Left; } else parent=parent->Right;
 }
 if(candidate->Nil || key<candidate->Key) {
  if(map->Size==0x3ffffffffffffffULL) leaf::Throw_Vector_Too_Long_RZ();
  auto* node=static_cast<KeyNodeTK*>(game_stl::Game_New(0x40));
  node->Key=key; node->Records={nullptr,nullptr,nullptr};
  node->Left=head; node->Parent=head; node->Right=head; node->Color=0; node->Nil=0;
  candidate=static_cast<KeyNodeTK*>(leaf::Insert_Tree_Node_QI(map,&location,node));
 }
 return candidate;
}
struct UiFieldsTK {
 std::uint8_t Pad0[0x3c]; std::uint32_t Flags; std::uint8_t Pad40[12];
 std::uint8_t Enabled,Visible,Pad4e,Extra; game_stl::String Labels[15];
 game_stl::String Text; std::uint8_t Pad250[0x70]; game_stl::Vector<game_stl::WString> Lines;
 std::uint8_t Pad2d8[0x2c]; std::uint32_t Value; std::uint8_t Pad308[0x58]; std::uint32_t State;
};
static_assert(offsetof(UiFieldsTK,Flags)==0x3c);
static_assert(offsetof(UiFieldsTK,Enabled)==0x4c);
static_assert(offsetof(UiFieldsTK,Visible)==0x4d);
static_assert(offsetof(UiFieldsTK,Extra)==0x4f);
static_assert(offsetof(UiFieldsTK,Labels)==0x50);
static_assert(offsetof(UiFieldsTK,Text)==0x230);
static_assert(offsetof(UiFieldsTK,Lines)==0x2c0);
static_assert(offsetof(UiFieldsTK,Value)==0x304);
static_assert(offsetof(UiFieldsTK,State)==0x360);
struct ButtonDefinitionTK { std::uint8_t Pad[0xf0]; std::int32_t Id; std::uint8_t Padf4[0x172c]; game_stl::String Icon; };
static_assert(offsetof(ButtonDefinitionTK,Id)==0xf0);
static_assert(offsetof(ButtonDefinitionTK,Icon)==0x1820);
struct ButtonItemTK { std::uint64_t Pad; ButtonDefinitionTK* Definition; };
static_assert(offsetof(ButtonItemTK,Definition)==8);
struct ButtonItemsTK { std::uint64_t Pad; ButtonItemTK** Items; };
static_assert(offsetof(ButtonItemsTK,Items)==8);
struct ButtonAlphaTK { std::uint8_t Pad[0x38]; std::uint8_t Alpha; };
static_assert(offsetof(ButtonAlphaTK,Alpha)==0x38);
}
namespace leaf {
void Build_Formation_Grid_TK(const float* radii,float spacing,std::uint32_t count,void* points,float* bounds) {
 auto* vector=static_cast<game_stl::Vector<FormationPoint>*>(points);
 const auto root=static_cast<std::uint32_t>(static_cast<std::int64_t>(foundation::Square_Root(static_cast<float>(static_cast<std::uint64_t>(count)))));
 const auto columns=root*root==count?root:root+1;
 if(!columns) return;
 const float rx=radii[0],ry=radii[1],half=spacing*0.5f;
 float x=0,initialX=0,fullWidth=0; bool first=true;
 while(count) {
  const auto n=count<columns?count:columns; count-=n;
  float width=0;
  for(std::uint32_t j=0;j<n;++j) {
   if(n==1) width=ry*2.0f;
   else width+=(ry*2.0f+((j==0 || j+1==n)?half:spacing));
  }
  if(first) initialX=rx; else x-=half+rx;
  if(!count) fullWidth=initialX-(x-rx);
  float y=-width*0.5f;
  for(std::uint32_t j=0;j<n;++j) {
   if(n==1) y=0; else if(!j) y+=ry; else y+=half+ry;
   FormationPoint point{x,y,0};
   if(vector->Last==vector->End) Insert_Triple_Vector_TB(vector,vector->Last,&point);
   else *vector->Last++=point;
   y+=half+ry;
  }
  x-=half+rx; first=false;
 }
 const float offset=fullWidth*0.5f-initialX;
 for(std::uint64_t i=0;i<vector->size();++i) vector->First[i].X=offset+vector->First[i].X;
 float minY=0,maxY=0,maxX=0,minX=0;
 const auto size=vector->size();
 for(std::uint64_t i=0;i<size;++i) {
  const auto& point=vector->First[i];
  const float lowY=point.Y-ry,highY=point.Y+ry,highX=point.X+rx,lowX=point.X-rx;
  if(!(lowY>minY)) minY=lowY;
  if(!(maxY>highY)) maxY=highY;
  if(!(maxX>highX)) maxX=highX;
  if(!(lowX>minX)) minX=lowX;
 }
 bounds[0]=0; bounds[1]=0; bounds[2]=0; bounds[5]=0;
 const float scale=1.0f/20.0f;
 bounds[3]=scale*((maxX-minX)*0.5f); bounds[4]=scale*((maxY-minY)*0.5f); bounds[5]=0.0f*scale;
}
REIMPL_REPLACE(0x1405abc00,leaf::Build_Formation_Grid_TK);
std::uint8_t Load_Keyed_Records_TK(void* self,void* input) {
 auto* map=static_cast<KeyMapTK*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
 if(!reader) return 0;
 std::uint8_t success=1;
 while(reader->Open_Chunk()) {
  if(reader->Cur_Chunk_Id()==0) {
   while(reader->Open_Chunk()) {
    if(reader->Cur_Chunk_Id()==1) {
     std::int32_t key=0; bool haveKey=false;
     while(reader->Open_Chunk()) {
      const auto id=reader->Cur_Chunk_Id();
      if(id==2) {
       while(reader->Open_Micro_Chunk()) {
        if(reader->Cur_Micro_Chunk_Id()==0) { reader->Read(&key,4,nullptr); haveKey=true; }
        success&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
       }
       if(haveKey) { auto* node=Find_Or_Insert_Key_TK(map,key); if(static_cast<std::uint64_t>(node->Records.End-node->Records.First)<16) Rebuild_Key_Vector_KQ(&node->Records,16); }
      } else if(id==3 && haveKey) {
       KeyTripleTK value; value.Position[0]=0; value.Position[1]=0; value.Position[2]=0;
       Init_Key_Record_Mask_3fffff_Entry(value.Key);
       auto* node=Find_Or_Insert_Key_TK(map,key);
       if(node->Records.Last==node->Records.End) Insert_Key_Triple_TE(&node->Records,node->Records.Last,&value);
       else { auto* out=node->Records.Last; std::memcpy(out->Position,value.Position,12); Copy_Object_Key_Record_Entry(out->Key,value.Key); ++node->Records.Last; }
       Clear_Object_Key_Record(value.Key);
       node=Find_Or_Insert_Key_TK(map,key);
       success&=reimpl::original<std::uint8_t(*)(void*,void*)>(0x140282da0)(node->Records.Last-1,reader);
      }
      success&=static_cast<std::uint8_t>(reader->Close_Chunk());
     }
    }
    success&=static_cast<std::uint8_t>(reader->Close_Chunk());
   }
  }
  success&=static_cast<std::uint8_t>(reader->Close_Chunk());
 }
 return success;
}
REIMPL_REPLACE(0x140282950,leaf::Load_Keyed_Records_TK);
std::uint8_t Load_UI_Fields_TK(void* self,void* input) {
 auto* owner=static_cast<UiFieldsTK*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
 std::uint8_t success=1;
 while(reader->Open_Chunk()) {
  if(reader->Cur_Chunk_Id()==0x19) {
   for(auto* p=owner->Lines.First;p!=owner->Lines.Last;++p) game_stl::Tidy(p);
   owner->Lines.Last=owner->Lines.First;
   game_stl::WString text{}; text.Capacity=7;
   std::uint64_t vectorIdentity=0; std::int32_t index=0; std::uint8_t localSuccess=1;
   while(reader->Open_Micro_Chunk()) {
    switch(reader->Cur_Micro_Chunk_Id()) {
    case 0x13: reader->Read(&owner->Enabled,1,nullptr); break;
    case 0x14: reader->Read(&owner->Visible,1,nullptr); break;
    case 0x38: reader->Read(&owner->Extra,1,nullptr); break;
    case 0x1b: { std::uint64_t identity=0; localSuccess&=static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr)); foundation::register_saved_identity(identity,reinterpret_cast<std::uint64_t>(self)); break; }
    case 0x20: {
     localSuccess&=static_cast<std::uint8_t>(reader->Read_WString(reinterpret_cast<std::wstring*>(&text),nullptr));
     if(owner->Lines.Last==owner->Lines.End) Insert_Wide_String_TC(&owner->Lines,owner->Lines.Last,&text);
     else {
      auto* out=owner->Lines.Last; out->Pointer=nullptr; out->Size=0; out->Capacity=0;
      auto* source=text.c_str();
      if(text.Size<8) { std::memcpy(out->Buffer,source,16); out->Capacity=7; }
      else { auto capacity=text.Size|7ULL; if(capacity>0x7ffffffffffffffeULL) capacity=0x7ffffffffffffffeULL; out->Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(out,capacity+1)); std::memcpy(out->Pointer,source,(text.Size+1)*2); out->Capacity=capacity; }
      out->Size=text.Size; ++owner->Lines.Last;
     }
     break;
    }
    case 0x21: reader->Read(&vectorIdentity,8,nullptr); break;
    case 0x22: localSuccess&=static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&owner->Labels[index++]),nullptr)); break;
    case 0x23: reader->Read(&owner->Flags,4,nullptr); break;
    case 0x24: reader->Read_String(reinterpret_cast<std::string*>(&owner->Text),nullptr); break;
    case 0x2d: reader->Read(&owner->Value,4,nullptr); break;
    default: break;
    }
    reader->Close_Micro_Chunk();
   }
   if(vectorIdentity) foundation::register_saved_identity(vectorIdentity,reinterpret_cast<std::uint64_t>(&owner->Lines));
   game_stl::Tidy(&text); success&=localSuccess;
  } else if(reader->Cur_Chunk_Id()==0x1a) {
   while(reader->Open_Micro_Chunk()) { if(reader->Cur_Micro_Chunk_Id()==0x16) reader->Read(&owner->State,4,nullptr); reader->Close_Micro_Chunk(); }
  }
  reader->Close_Chunk();
 }
 return success;
}
REIMPL_REPLACE(0x14045afc0,leaf::Load_UI_Fields_TK);
void Populate_Buttons_TK(void*,void* input,std::int32_t count,std::int32_t maximum,std::int32_t first) {
 auto* items=static_cast<ButtonItemsTK*>(input);
 for(std::int32_t i=0;i<count;++i) {
  auto* item=items->Items[i]; auto* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(first+i));
  if(!item || !button) continue;
  game_stl::String icon; Copy_String_Construct(&icon,&item->Definition->Icon);
  // Signatures from call sites 0x1403e62f5/631a/6325: rcx receiver, rdx texture/color/flag, r8d zero for texture.
  (*reinterpret_cast<void(***)(void*,const char*,std::uint32_t)>(button))[20](button,icon.Size?icon.c_str():reimpl::at<const char>(0x140800888),0);
  auto* color=engine::config::Game_Constants_Offset<float>(first>0x54?0x13d4:0x13c4);
  (*reinterpret_cast<void(***)(void*,const float*)>(button))[2](button,color);
  (*reinterpret_cast<void(***)(void*,std::uint32_t)>(button))[15](button,0);
  Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>(item->Definition->Id)),0);
  // Signature from 0x1403e635e/6424: xmm1 float, r8d zero.
  if(i==0) {
   const float ratio=Remaining_Ratio_Clamped(item);
   (*reinterpret_cast<void(***)(void*,float,std::uint32_t)>(button))[30](button,ratio,0);
   wchar_t buffer[48]; Format_Wide_Counted_IY(buffer,16,L"%d%%",static_cast<int>(ratio*100.0f));
   game_stl::WString label{}; label.Capacity=7; Assign_Wide_Text_TC(&label,buffer,std::wcslen(buffer));
   // Signature from 0x1403e63ce: rdx wide string, r8b one, r9d zero.
   (*reinterpret_cast<void(***)(void*,const void*,std::uint8_t,std::uint32_t)>(button))[41](button,&label,1,0);
   game_stl::Tidy(&label);
  } else (*reinterpret_cast<void(***)(void*,float,std::uint32_t)>(button))[30](button,1.0f,0);
  // Signature from 0x1403e6430: only rcx defined; returned rax is a pointer.
  auto* alpha=static_cast<ButtonAlphaTK*>((*reinterpret_cast<void*(***)(void*)>(button))[77](button));
  if(alpha) {
   auto value=static_cast<std::int32_t>(color[3]*255.0f)&255;
   if(foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),1,100)<=5) value=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),value-25,value-15);
   alpha->Alpha=static_cast<std::uint8_t>(value);
  }
  game_stl::Tidy(&icon);
 }
 for(auto i=count;i<maximum;++i) {
  auto* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(first+i));
  // Signature from 0x1403e64f4: rcx receiver, dl one; r8 holds the vtable (scratch).
  (*reinterpret_cast<void(***)(void*,std::uint8_t)>(button))[15](button,1);
  Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(~std::uintptr_t(0)),0);
 }
}
REIMPL_REPLACE(0x1403e6220,leaf::Populate_Buttons_TK);
}

#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include <intrin.h>
namespace {
struct GridLinkTK { std::uint64_t Pad; GridLinkTK* Next; std::uint64_t Pad10; void* ObjectMember; };
static_assert(offsetof(GridLinkTK,Next)==8);
static_assert(offsetof(GridLinkTK,ObjectMember)==0x18);
struct GridCellTK { std::uint64_t Pad; GridLinkTK Sentinel; std::uint8_t Pad28[0x20]; };
static_assert(sizeof(GridCellTK)==0x48);
static_assert(offsetof(GridCellTK,Sentinel)==8);
struct PlacementGridTK {
 GridCellTK* Cells; std::int32_t Width,Height; float OriginX,OriginY,Unused18,OffsetX,OffsetY,Unused24,Spacing;
 std::int32_t Limit; std::uint32_t Unused30; std::uint8_t Alternate;
};
static_assert(offsetof(PlacementGridTK,Cells)==0);
static_assert(offsetof(PlacementGridTK,Width)==8);
static_assert(offsetof(PlacementGridTK,Height)==0xc);
static_assert(offsetof(PlacementGridTK,OriginX)==0x10);
static_assert(offsetof(PlacementGridTK,OriginY)==0x14);
static_assert(offsetof(PlacementGridTK,OffsetX)==0x1c);
static_assert(offsetof(PlacementGridTK,OffsetY)==0x20);
static_assert(offsetof(PlacementGridTK,Spacing)==0x28);
static_assert(offsetof(PlacementGridTK,Limit)==0x2c);
static_assert(offsetof(PlacementGridTK,Alternate)==0x34);
struct GridRecordTK { std::uint64_t Pad; float Position[3]; std::uint8_t Pad14[0x1b0]; std::int32_t Alternate[2],Normal[2]; };
static_assert(offsetof(GridRecordTK,Position)==8);
static_assert(offsetof(GridRecordTK,Alternate)==0x1c4);
static_assert(offsetof(GridRecordTK,Normal)==0x1cc);
struct GridObjectTK {
 std::uint8_t Pad[0x58]; std::uint32_t Faction; std::uint8_t Pad5c[0x1c]; float Position[3];
 std::uint8_t Pad84[0x24]; GridRecordTK* Record; std::uint8_t Padb0[0x200]; GridObjectTK* Alternate;
};
static_assert(offsetof(GridObjectTK,Faction)==0x58);
static_assert(offsetof(GridObjectTK,Position)==0x78);
static_assert(offsetof(GridObjectTK,Record)==0xa8);
static_assert(offsetof(GridObjectTK,Alternate)==0x2b0);
using GridCandidateTK=engine::modes::fighter_cells::Placement_Candidate;
}
namespace leaf {
void Select_Grid_Position_TK(void* self,void* input,std::int32_t* output,std::uint8_t add) {
 auto* grid=static_cast<PlacementGridTK*>(self); auto* object=static_cast<GridObjectTK*>(input);
 if(!grid->Cells || !object) return;
 auto* record=object->Record;
 auto* alternate=(object->Alternate?object->Alternate:object)->Record;
 if(!alternate || !record) return;
 const float px=grid->Alternate?object->Position[0]:record->Position[0];
 const float py=grid->Alternate?object->Position[1]:record->Position[1];
 const float pz=grid->Alternate?object->Position[2]:record->Position[2];
 auto y=static_cast<std::int32_t>((py-(grid->OriginY-grid->OffsetY))/grid->Spacing);
 engine::modes::fighter_cells::Requested_Cell()[1]=y;
 float adjustedX=px;
 if(y&1) adjustedX-=grid->Spacing/2.0f;
 if(!(adjustedX>grid->OriginX-grid->OffsetX)) adjustedX=grid->OriginX-grid->OffsetX;
 auto x=static_cast<std::int32_t>((adjustedX-(grid->OriginX-grid->OffsetX))/grid->Spacing);
 *engine::modes::fighter_cells::Requested_Cell()=x;
 if(x<0) x=0; else if(x>grid->Width-1) x=grid->Width-1;
 if(y<0) y=0; else if(y>grid->Height-1) y=grid->Height-1;
 auto* stored=grid->Alternate?alternate->Alternate:alternate->Normal;
 auto position=[&](std::int32_t a,std::int32_t b) { return engine::modes::fighter_cells::Cell_Center_Point(grid,object,a,b); };
 auto update=[&](const float* point) { const float a=point[0],b=point[1],c=point[2]; alternate->Position[0]=a; alternate->Position[1]=b; alternate->Position[2]=c; record->Position[0]=a; record->Position[1]=b; record->Position[2]=c; };
 if(stored[0]>=0 && stored[1]>=0) {
  const auto a=stored[0],b=stored[1]; output[0]=a; output[1]=b;
  if(!grid->Alternate) update(position(a,b));
  return;
 }
 if(!grid->Alternate && Add_Object_To_Grid_LA(grid,object,x,y)) {
  output[0]=x; output[1]=y; update(position(x,y)); return;
 }
 std::int32_t left=x-1,top=y-1,currentX=left<0?0:left,currentY=top<0?0:top;
 auto* candidates=&engine::modes::fighter_cells::Placement_Candidates();
 if(candidates->size()) candidates->Last=candidates->First;
 std::int32_t bottom=y+1; const auto difference=x-y; std::int32_t examined=0;
 while(examined<64) {
  const auto minX=left<0?0:left,minY=top<0?0:top;
  const auto maxX=difference+bottom<=grid->Width-1?difference+bottom:grid->Width-1;
  const auto maxY=bottom<=grid->Height-1?bottom:grid->Height-1;
  if(currentX>maxX) {
   ++currentY;
   if(currentY>maxY) {
    std::int32_t best=-1; float distance=1.0e18f;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(candidates->size());++i) {
     // COMISS/JBE retains the old minimum for equal or unordered values.
     if(distance>candidates->First[i].Distance) { distance=candidates->First[i].Distance; best=i; }
    }
    if(best!=-1) {
     const auto packed=candidates->First[best].Packed;
     const auto a=static_cast<std::int32_t>(packed>>16),b=static_cast<std::int32_t>(packed&0xffff);
     if(add && !Add_Object_To_Grid_LA(grid,object,a,b)) return;
     auto* point=position(a,b); if(!grid->Alternate) update(point);
     output[0]=a; output[1]=b; return;
    }
    if(candidates->size()) candidates->Last=candidates->First;
    --top; left=difference+top; ++bottom;
    currentX=left<0?0:left; currentY=top<0?0:top;
    continue;
   }
   currentX=minX;
  }
  if((currentX!=x || currentY!=y) && currentX!=minX && currentY!=minY && currentY!=maxY) currentX=maxX;
  std::int32_t friendly=0,hostile=0;
  const auto cellIndex=static_cast<std::int32_t>(static_cast<std::uint32_t>(currentY)*static_cast<std::uint32_t>(grid->Width)+static_cast<std::uint32_t>(currentX));
  if(currentX>=0 && currentY>=0 && cellIndex<grid->Height*grid->Width) {
   auto* sentinel=&grid->Cells[cellIndex].Sentinel;
   for(auto* link=sentinel->Next;link!=sentinel;link=link->Next) {
    auto* member=link->ObjectMember;
    auto* occupant=member?static_cast<void*>(static_cast<std::uint8_t*>(member)-0x18):nullptr;
    if(Relate_Flag_Owner_Pair_Entry(occupant,object->Faction,0)) ++friendly; else ++hostile;
   }
  }
  if(grid->Alternate || (friendly<grid->Limit && hostile==0)) {
   const auto* point=position(currentX,currentY);
   const float dx=point[0]-px,dy=point[1]-py,dz=point[2]-pz;
   float distance=dy*dy+dx*dx+dz*dz;
   if(grid->Alternate && (friendly || hostile)) distance=0;
   GridCandidateTK candidate{static_cast<std::uint32_t>(currentX)*0x10000+static_cast<std::uint32_t>(currentY),distance};
   if(candidates->Last==candidates->End) Insert_Qword_And_Reset_TE(candidates,candidates->Last,&candidate);
   else *candidates->Last++=candidate;
  }
  ++currentX; ++examined;
 }
}
REIMPL_REPLACE(0x1404fb160,leaf::Select_Grid_Position_TK);
}

#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
namespace {
struct DrawArrayTK { void** Data; std::int32_t Count; std::uint32_t Capacity; std::uint64_t Padding; };
static_assert(sizeof(DrawArrayTK)==0x18);
static_assert(offsetof(DrawArrayTK,Data)==0);
static_assert(offsetof(DrawArrayTK,Count)==8);
static_assert(offsetof(DrawArrayTK,Capacity)==0xc);
struct DrawLayerTK { DrawArrayTK Normal,Radial,Modulated,Overlay,Textures,Sprites; };
static_assert(sizeof(DrawLayerTK)==0x90);
static_assert(offsetof(DrawLayerTK,Radial)==0x18);
static_assert(offsetof(DrawLayerTK,Modulated)==0x30);
static_assert(offsetof(DrawLayerTK,Overlay)==0x48);
static_assert(offsetof(DrawLayerTK,Textures)==0x60);
static_assert(offsetof(DrawLayerTK,Sprites)==0x78);
struct DrawCameraTK { std::uint8_t Pad[0x40]; void* Camera; };
static_assert(offsetof(DrawCameraTK,Camera)==0x40);
struct DrawOwnerTK {
 std::uint8_t Pad[0x688]; DrawLayerTK Layers[16]; std::uint8_t Padf88[0x38]; DrawCameraTK* Camera;
 std::uint8_t Padfc8[0x30]; float Width,Height,ScaleX,ScaleY,CachedWidth,CachedHeight;
};
static_assert(offsetof(DrawOwnerTK,Layers)==0x688);
static_assert(offsetof(DrawOwnerTK,Camera)==0xfc0);
static_assert(offsetof(DrawOwnerTK,Width)==0xff8);
static_assert(offsetof(DrawOwnerTK,Height)==0xffc);
static_assert(offsetof(DrawOwnerTK,ScaleX)==0x1000);
static_assert(offsetof(DrawOwnerTK,ScaleY)==0x1004);
static_assert(offsetof(DrawOwnerTK,CachedWidth)==0x1008);
static_assert(offsetof(DrawOwnerTK,CachedHeight)==0x100c);
struct DrawQuadTK {
 std::uint8_t Pad[8];
 float X,Y,Z,Width,Height,U0,V0,U1,V1;
 std::int32_t Percent;
 float Scale;
 std::uint32_t Alpha;
 std::uint8_t A,R,G,B,Reserved[12],PixelSnap;
};
static_assert(offsetof(DrawQuadTK,Alpha)==0x34 && offsetof(DrawQuadTK,PixelSnap)==0x48);
static_assert(offsetof(DrawQuadTK,Percent)==0x2c);
struct DrawSpriteTK {
 std::uint64_t Pad; float Position[3],Width,Height,Left,Top,Right,Bottom,Unused,Scale;
 std::uint32_t Unused34; std::uint8_t Alpha,Red,Green,Blue; std::uint32_t Unused3c; void* Texture;
};
static_assert(offsetof(DrawSpriteTK,Position)==8);
static_assert(offsetof(DrawSpriteTK,Width)==0x14);
static_assert(offsetof(DrawSpriteTK,Height)==0x18);
static_assert(offsetof(DrawSpriteTK,Left)==0x1c);
static_assert(offsetof(DrawSpriteTK,Top)==0x20);
static_assert(offsetof(DrawSpriteTK,Right)==0x24);
static_assert(offsetof(DrawSpriteTK,Bottom)==0x28);
static_assert(offsetof(DrawSpriteTK,Scale)==0x30);
static_assert(offsetof(DrawSpriteTK,Alpha)==0x38);
static_assert(offsetof(DrawSpriteTK,Red)==0x39);
static_assert(offsetof(DrawSpriteTK,Green)==0x3a);
static_assert(offsetof(DrawSpriteTK,Blue)==0x3b);
static_assert(offsetof(DrawSpriteTK,Texture)==0x40);
struct TexturePairTK { void* Base; void* Overlay; std::int32_t Width,Height; };
static_assert(offsetof(TexturePairTK,Base)==0);
static_assert(offsetof(TexturePairTK,Overlay)==8);
static_assert(offsetof(TexturePairTK,Width)==0x10);
static_assert(offsetof(TexturePairTK,Height)==0x14);
struct DrawTextureTK {
 std::uint64_t Pad; TexturePairTK* Texture; float Position[3],Color[4]; std::uint32_t Alpha;
 float UV0[2],UV1[2],Scale; std::uint32_t Mode,Unused; std::uint8_t Snap;
};
static_assert(offsetof(DrawTextureTK,Texture)==8);
static_assert(offsetof(DrawTextureTK,Position)==0x10);
static_assert(offsetof(DrawTextureTK,Color)==0x1c);
static_assert(offsetof(DrawTextureTK,Alpha)==0x2c);
static_assert(offsetof(DrawTextureTK,UV0)==0x30);
static_assert(offsetof(DrawTextureTK,UV1)==0x38);
static_assert(offsetof(DrawTextureTK,Scale)==0x40);
static_assert(offsetof(DrawTextureTK,Mode)==0x44);
static_assert(offsetof(DrawTextureTK,Snap)==0x4c);
struct DrawResourceTK { void** VTable; std::uint64_t Pad; void* Texture; };
static_assert(offsetof(DrawResourceTK,Texture)==0x10);
void Clear_Draw_Array_TK(DrawArrayTK& array) {
 if(!array.Data) return;
 if(array.Capacity&0x80000000) HeapFree(GetProcessHeap(),0,array.Data);
 else game_stl::Game_Delete(array.Data,0);
 array.Capacity&=0x80000000; array.Data=nullptr; array.Count=0;
}
void Draw_Quad_Array_TK(void* self,DrawResourceTK* resource,DrawArrayTK& array,std::uint32_t mode,bool radial,std::uint8_t modulate) {
 if(!array.Count) return;
 auto verticesCount=array.Count*4,indicesCount=array.Count*6;
 if(radial) {
  for(std::int32_t i=0;i<array.Count;++i) {
   auto* quad=static_cast<DrawQuadTK*>(array.Data[i]); auto percent=quad->Percent;
   if(percent!=100) {
    if(percent<0) { percent=0; quad->Percent=percent; }
    else if(percent>100) { percent=100; quad->Percent=percent; }
    // Values clamped up to a full quad use Build_Quad_KY below.
    if(percent==100) continue;
    const auto extra=6-static_cast<std::int32_t>(static_cast<float>(percent)/(100.0f/8.0f));
    verticesCount+=extra; indicesCount+=extra*3;
   }
  }
 }
 void* vertices; void* indices;
 if(!engine::graphics::overlay::Map_Stream(*engine::graphics::Primitive_Vertex_24(),
       *engine::graphics::Primitive_Indices(),verticesCount,indicesCount,vertices,indices)) {
  Clear_Draw_Array_TK(array);
  return;
 }
 std::uint16_t base=0;
 for(std::int32_t i=0;i<array.Count;++i) {
  auto* quad=static_cast<DrawQuadTK*>(array.Data[i]);
  if(radial && quad->Percent!=100) leaf::Build_Radial_Fan_LR(self,quad,&vertices,&indices,&base);
  else {
   leaf::Build_Quad_KY(self,quad,vertices,static_cast<std::uint16_t*>(indices),base,modulate);
   vertices=static_cast<std::uint8_t*>(vertices)+0x60; indices=static_cast<std::uint8_t*>(indices)+0xc; base=static_cast<std::uint16_t>(base+4);
  }
 }
 ::Set_Slot_Object_Flags(0,resource->Texture,0,0);
 leaf::Bump_Slot_B_Then_Tail_14017fc70(0,mode,1,0);
 Clear_Draw_Array_TK(array);
}
// ACT keeps wrappers and array ownership. Only the Tile array is copied
// into a device packet. Slice the two direct streams per draw instead of
// exposing the combined Pending range to a native mode callback.
class Bar_Batch_TK {
 using Tile=engine::graphics::overlay::Tile;
 struct Group {
  DrawResourceTK* resource;
  unsigned mode,count;
  DrawArrayTK* clear;
 };
 static constexpr unsigned limit=512;
 struct Scratch { Tile tiles[limit]; Group groups[limit]; };
 // Reuse the numeric storage between layers. A nested owner callback
 // cannot alias a live batch. No wrapper is retained between uses.
 static inline thread_local std::unique_ptr<Scratch> spare;
 std::unique_ptr<Scratch> scratch;
 void Reset() noexcept {
  while(groups) scratch->groups[--groups]={};
  used=0;
 }
 unsigned used=0,groups=0;

 void Add(DrawResourceTK* resource,unsigned mode,unsigned count,DrawArrayTK* clear) {
  if(count>limit-used) Flush();
  scratch->groups[groups++]={resource,mode,count,clear};
 }
public:
 Bar_Batch_TK() {
  if(engine::graphics::frames::Transparent_Pass::Can_Publish_Overlay()) {
   scratch=std::move(spare);
   if(!scratch) scratch.reset(new(std::nothrow) Scratch);
  }
 }
 ~Bar_Batch_TK() {
  Reset();
  if(!spare) spare=std::move(scratch);
 }
 void Flush() {
  using namespace engine::graphics;
  if(!used) return;
  auto& vb=*Primitive_Vertex_24();
  auto& ib=*Primitive_Indices();
  auto vertices=vb;
  auto indices=ib;
  if(vertices.Discard) vertices.Position=0;
  if(indices.Discard) indices.Position=0;
  const bool published=frames::Transparent_Pass::Can_Publish_Overlay() &&
      overlay::Publish_Stream(vb,ib,scratch->tiles,used);
  frames::Transparent_Pass scope(frames::Transparent_Pass::Overlay{published});
  unsigned first=0;
  for(unsigned j=0;j<groups;++j) {
   const auto& group=scratch->groups[j];
   int nv=0,ni=0;
   for(unsigned k=0;k<group.count;++k) {
    const auto& tile=scratch->tiles[first+k];
    nv+=tile.Vertex_Count();
    ni+=tile.Index_Count();
   }
   if(!published) {
    // An unsupported range, ring wrap or arena miss uses the existing
    // lock and consumption contract with exactly the same frozen inputs.
    void* v=nullptr;void* i=nullptr;
    if(!overlay::Map_Stream(vb,ib,nv,ni,v,i)) {
     for(unsigned k=j;k<groups;++k)
      if(auto* clear=scratch->groups[k].clear) Clear_Draw_Array_TK(*clear);
     Reset();
     return;
    }
    unsigned base=0,index=0;
    for(unsigned k=0;k<group.count;++k) {
     const auto& tile=scratch->tiles[first+k];
     tile.Vertices(static_cast<std::byte*>(v)+24*base);
     tile.Indices(static_cast<std::byte*>(i)+2*index,base);
     base+=tile.Vertex_Count();
     index+=tile.Index_Count();
    }
   }
   ::Set_Slot_Object_Flags(0,group.resource->Texture,0,0);
   if(published) {
    auto& statistics=Statistics();
    statistics.Samples[statistics.Index].Values[1]+=1.f;
    const auto quality=group.mode==8 && Render_Features().Stencil ? Shader_Quality() : 0;
    detail::Primitive_Draw_Scope effect(group.mode,1,0,quality);
    vertices.Pending=nv;
    indices.Pending=ni;
    Draw_Indexed_Stream_Range(vertices,0,indices,1);
    effect.Finish(effect.Status);
   } else leaf::Bump_Slot_B_Then_Tail_14017fc70(0,group.mode,1,0);
   first+=group.count;
   if(group.clear) Clear_Draw_Array_TK(*group.clear);
  }
  Reset();
 }
 void Array(void* self,DrawResourceTK* resource,DrawArrayTK& array,unsigned mode,bool radial,std::uint8_t modulate) {
  if(!array.Count) return;
  if(!scratch || unsigned(array.Count)>limit) {
   Flush();
   if(scratch && engine::graphics::frames::capturing) {
    auto& stats=engine::graphics::frames::capturing->result.overlay;
    ++stats.offered;
    ++stats.capacity;
   }
   Draw_Quad_Array_TK(self,resource,array,mode,radial,modulate);
   return;
  }
  Add(resource,mode,unsigned(array.Count),&array);
  for(int i=0;i<array.Count;++i) {
   auto& q=*static_cast<DrawQuadTK*>(array.Data[i]);
   if(radial) q.Percent=q.Percent<0 ? 0 : q.Percent>100 ? 100 : q.Percent;
   const auto progress=radial ? unsigned(q.Percent) : 100u;
   // Partial fans may only expose fields through the packed color.
   const bool fan=progress!=100;
   scratch->tiles[used++]={q.X,q.Y,fan ? 0.f : q.Z,q.Width,q.Height,q.U0,q.V0,q.U1,q.V1,q.Scale,
                           fan ? ~0u : q.Alpha,q.A,q.R,q.G,q.B,fan ? std::uint8_t(0) : q.PixelSnap,
                           modulate,std::uint16_t(i),progress};
  }
 }
 void Icon(void* self,const float* pos,const float* size,void* resource,const float* uv0,
           const float* uv1,unsigned mode,const float* color) {
  if(!scratch) {
   leaf::Draw_Centered_Quad_KY(self,pos,size,resource,uv0,uv1,mode,color);
   return;
  }
  Add(static_cast<DrawResourceTK*>(resource),mode,1,nullptr);
  auto byte=[](float value){return std::uint8_t(_mm_cvtt_ss2si(_mm_set_ss(value*255.f)));};
  scratch->tiles[used++]={pos[0],pos[1],pos[2],size[0],size[1],uv0[0],uv0[1],uv1[0],uv1[1],1,~0u,
                          byte(color[3]),byte(color[0]),byte(color[1]),byte(color[2]),0,0,0};
 }
 void Finish_Icons(DrawArrayTK& array) {
  if(groups && !scratch->groups[groups-1].clear) scratch->groups[groups-1].clear=&array;
  else Clear_Draw_Array_TK(array);
 }
};
float Texture_Width_TK(DrawOwnerTK* owner,DrawTextureTK* sprite) {
 if(static_cast<float>(leaf::Read_First_Of_Zeroed_Pair())!=owner->CachedWidth) {
  const float width=owner->Width; owner->ScaleX=width/static_cast<float>(leaf::Read_First_Of_Zeroed_Pair());
 }
 return (static_cast<float>(sprite->Texture->Width)*owner->ScaleX)*sprite->Scale;
}
float Texture_Height_TK(DrawOwnerTK* owner,DrawTextureTK* sprite) {
 if(static_cast<float>(leaf::Read_Second_Of_Zeroed_Pair())!=owner->CachedHeight) {
  const float height=owner->Height; owner->ScaleY=height/static_cast<float>(leaf::Read_Second_Of_Zeroed_Pair());
 }
 return (static_cast<float>(sprite->Texture->Height)*owner->ScaleY)*sprite->Scale;
}
}
namespace leaf {
void Render_Queued_Layers_TK(void* self,std::int32_t first,std::int32_t last) {
 auto* owner=static_cast<DrawOwnerTK*>(self); auto* resource=atlas::Command_Bar_Texture_As<DrawResourceTK>();
 // Signatures from call sites 0x1402ffcef and 0x140300969: only rcx defined, slots 0 retain / 1 release.
 if(resource) reinterpret_cast<void(*)(void*)>(resource->VTable[0])(resource);
 Apply_Camera_Range_TD(owner->Camera->Camera);
 std::uint32_t matrix[12]; std::memcpy(matrix,engine::math::Identity_Affine_Data<0>(),sizeof(matrix)); Set_Matrix_And_Enable_SQ(matrix);
 Bar_Batch_TK batch;
 for(std::int64_t layerIndex=first;layerIndex<=static_cast<std::int64_t>(last);++layerIndex) {
  auto& layer=owner->Layers[layerIndex];
  batch.Array(self,resource,layer.Normal,0,false,0);
  batch.Array(self,resource,layer.Radial,2,true,0);
  batch.Array(self,resource,layer.Modulated,1,true,1);
  batch.Array(self,resource,layer.Overlay,3,false,0);
  if(layer.Sprites.Count) {
   for(std::int32_t i=0;i<layer.Sprites.Count;++i) {
    auto* sprite=static_cast<DrawSpriteTK*>(layer.Sprites.Data[i]);
    if(sprite->Texture) {
     float color[4]; Color_From_Bytes(color,sprite->Red,sprite->Green,sprite->Blue,sprite->Alpha);
     const float uv0[2]={sprite->Left,sprite->Top},uv1[2]={sprite->Right,sprite->Bottom};
     const float size[2]={sprite->Width*sprite->Scale,sprite->Height*sprite->Scale};
     batch.Icon(self,sprite->Position,size,sprite->Texture,uv0,uv1,0,color);

    }
   }
   batch.Finish_Icons(layer.Sprites);
  }
  if(layer.Textures.Count) {
   for(std::int32_t i=0;i<layer.Textures.Count;++i) {
    auto* sprite=static_cast<DrawTextureTK*>(layer.Textures.Data[i]);
    if(!sprite->Texture || !sprite->Texture->Base) continue;
    float size[2]; size[0]=Texture_Width_TK(owner,sprite);
    auto* texture=sprite->Texture;
    if(texture) { size[1]=Texture_Height_TK(owner,sprite); texture=sprite->Texture; }
    else size[1]=0;
    if(sprite->Snap) {
     float height=0,width=0;
     if(texture) {
      height=Texture_Height_TK(owner,sprite);
      if(sprite->Texture) width=Texture_Width_TK(owner,sprite);
     }
     sprite->Position[2]=0;
     const float roundedX=std::floor((sprite->Position[0]-width/2.0f)/owner->ScaleX+0.5f);
     sprite->Position[0]=(roundedX-0.5f)*owner->ScaleX+width/2.0f;
     const float roundedY=std::floor((height/2.0f+sprite->Position[1])/owner->ScaleY+0.5f);
     sprite->Position[1]=(roundedY-0.5f)*owner->ScaleY-height/2.0f;
    }
    float color[4]; Copy_Float4(color,sprite->Color);
    if(sprite->Alpha<256) engine::graphics::Set_Color_Alpha(color,static_cast<std::uint8_t>(sprite->Alpha));
    batch.Icon(self,sprite->Position,size,sprite->Texture->Base,sprite->UV0,sprite->UV1,sprite->Mode,color);
    if(sprite->Texture->Overlay) {
     float white[4]; engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(white,255,255,255,255);
     batch.Icon(self,sprite->Position,size,sprite->Texture->Overlay,sprite->UV0,sprite->UV1,1,white);

    }

   }
   batch.Finish_Icons(layer.Textures);
  }
 }
 batch.Flush();
 if(resource) reinterpret_cast<void(*)(void*)>(resource->VTable[1])(resource);
}
REIMPL_REPLACE(0x1402ffcb0,leaf::Render_Queued_Layers_TK);
}

namespace {
struct ArchiveSourceTK { std::uint8_t Pad[0x28]; std::uint8_t Archive[0x118]; std::uint32_t Disabled; };
static_assert(offsetof(ArchiveSourceTK,Archive)==0x28);
static_assert(offsetof(ArchiveSourceTK,Disabled)==0x140);
struct ArchiveSourceLinkTK { ArchiveSourceLinkTK* Next; ArchiveSourceLinkTK* Previous; ArchiveSourceTK* Source; };
static_assert(offsetof(ArchiveSourceLinkTK,Next)==0);
static_assert(offsetof(ArchiveSourceLinkTK,Source)==0x10);
struct ArchiveOpenLinkTK {
 ArchiveOpenLinkTK* Next; ArchiveOpenLinkTK* Previous; game_stl::String Name;
 std::int64_t Handle; ArchiveSourceTK* Source; std::int32_t Index; std::uint32_t Padding;
};
static_assert(sizeof(ArchiveOpenLinkTK)==0x48);
static_assert(offsetof(ArchiveOpenLinkTK,Next)==0);
static_assert(offsetof(ArchiveOpenLinkTK,Previous)==8);
static_assert(offsetof(ArchiveOpenLinkTK,Name)==0x10);
static_assert(offsetof(ArchiveOpenLinkTK,Handle)==0x30);
static_assert(offsetof(ArchiveOpenLinkTK,Source)==0x38);
static_assert(offsetof(ArchiveOpenLinkTK,Index)==0x40);
struct ArchiveManagerTK {
 ArchiveSourceLinkTK* Sources; std::uint64_t SourceCount; ArchiveOpenLinkTK* Open; std::uint64_t OpenCount,Pad20;
 HANDLE Mutex; const char* MutexOwner;
};
static_assert(offsetof(ArchiveManagerTK,Sources)==0);
static_assert(offsetof(ArchiveManagerTK,SourceCount)==8);
static_assert(offsetof(ArchiveManagerTK,Open)==0x10);
static_assert(offsetof(ArchiveManagerTK,OpenCount)==0x18);
static_assert(offsetof(ArchiveManagerTK,Mutex)==0x28);
static_assert(offsetof(ArchiveManagerTK,MutexOwner)==0x30);
}
namespace leaf {
std::int64_t Open_Archive_File_TK(void* self,const char* filename) {
 if(!filename) return -1;
 auto* owner=static_cast<ArchiveManagerTK*>(self);
 std::int64_t result=-1;
 game_stl::String name; game_stl::Construct_Empty(&name); Assign_String_TA(&name,filename,std::strlen(filename));
 if(name.Size && owner->SourceCount) {
  if(WaitForSingleObject(owner->Mutex,10000)==WAIT_OBJECT_0) owner->MutexOwner=nullptr;
  else Debug_Printf_RZ("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012",owner->MutexOwner?owner->MutexOwner:"Unknown");
  for(auto* link=owner->Sources->Next;link!=owner->Sources;link=link->Next) {
   auto* source=link->Source;
   if(!source || source->Disabled) continue;
   const auto index=reimpl::original<std::int32_t(*)(void*,const void*)>(0x14023f880)(source->Archive,&name);
   if(index==-1) continue;
   result=reimpl::original<std::int64_t(*)(void*,std::int32_t)>(0x14023f7d0)(source->Archive,index);
   game_stl::String copied; Copy_String_Construct(&copied,&name);
   if(owner->OpenCount==0x38e38e38e38e38eULL) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
   auto* sentinel=owner->Open;
   auto* entry=static_cast<ArchiveOpenLinkTK*>(game_stl::Game_New(0x48));
   Copy_String_Construct(&entry->Name,&copied);
   entry->Source=source; entry->Index=index; entry->Handle=result;
   ++owner->OpenCount;
   auto* previous=sentinel->Previous;
   entry->Next=sentinel; entry->Previous=previous; sentinel->Previous=entry; previous->Next=entry;
   game_stl::Tidy(&copied);
   break;
  }
  const auto* mutexOwner=owner->MutexOwner; owner->MutexOwner=nullptr;
  if(!ReleaseMutex(owner->Mutex)) Debug_Printf_RZ("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",GetLastError(),"RunDebugBuild",mutexOwner);
 }
 game_stl::Tidy(&name); return result;
}
REIMPL_REPLACE(0x14021a260,leaf::Open_Archive_File_TK);
}
