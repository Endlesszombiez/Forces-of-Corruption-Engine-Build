#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/statics/static_templates.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/integer_parsing.hpp"
// Original names unknown except where RTTI identifies the class.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <new>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
// DynamicVectorClass storage, as accessed by all five resize routines.
template<class T> struct VectorNP {
    void* Vtable; T* Data; std::int32_t Count; std::uint32_t CapacityWord;
    std::int32_t Capacity() const { return static_cast<std::int32_t>(CapacityWord << 1) >> 1; }
};
FIELD(VectorNP<int>, Vtable, 0); FIELD(VectorNP<int>, Data, 8);
FIELD(VectorNP<int>, Count, 0x10); FIELD(VectorNP<int>, CapacityWord, 0x14);
// Constructors at 1404aa600/1404aa840 establish these dword/float records.
struct Style28 { std::uint32_t Id, Duration; float Red, Green, Blue, ScaleX, ScaleY; };
FIELD(Style28, Id, 0); FIELD(Style28, Duration, 4); FIELD(Style28, Red, 8);
FIELD(Style28, Green, 12); FIELD(Style28, Blue, 16); FIELD(Style28, ScaleX, 20); FIELD(Style28, ScaleY, 24);
static_assert(sizeof(Style28)==28);
struct Style20 { std::uint32_t Id, Enabled, Value, Low, High; };
FIELD(Style20, Id, 0); FIELD(Style20, Enabled, 4); FIELD(Style20, Value, 8); FIELD(Style20, Low, 12); FIELD(Style20, High, 16);
static_assert(sizeof(Style20)==20);
struct PointerId { void* Object; std::uint32_t Id; std::uint32_t Padding; };
FIELD(PointerId, Object, 0); FIELD(PointerId, Id, 8); static_assert(sizeof(PointerId)==16);
struct StoryText { game_stl::String Narrow; game_stl::WString Wide; std::uint8_t Other[16]; };
FIELD(StoryText, Narrow, 0); FIELD(StoryText, Wide, 0x20); static_assert(sizeof(StoryText)==0x50);
struct StoryArray { std::uint64_t Count; StoryText Records[1]; };
FIELD(StoryArray, Count, 0); FIELD(StoryArray, Records, 8);

HANDLE ProcessHeap() { return GetProcessHeap(); }
void* HeapAllocate(std::uint64_t bytes) { return HeapAlloc(ProcessHeap(), 0, bytes); }
void* HeapResize(void* block, std::uint64_t bytes) { return HeapReAlloc(ProcessHeap(), 0, block, bytes); }
void HeapRelease(void* block) { HeapFree(ProcessHeap(), 0, block); }
void DeleteBlock(void* p) { foundation::Deallocate(p); }
std::uint64_t AllocationSize(std::uint64_t count, std::uint64_t stride, std::uint64_t prefix=0) {
    const auto max=std::numeric_limits<std::uint64_t>::max();
    if (count>max/stride) return max;
    const auto bytes=count*stride;
    return bytes>max-prefix ? max : bytes+prefix;
}
void Initialize(std::uint32_t& value) { value=0xff000000; }
void Initialize(Style28& value) { value={0,150,1.0f,1.0f,1.0f,0.25f,0.25f}; }
void Initialize(Style20& value) { value={0,1,0,0,0}; }
void Initialize(PointerId&) {} // Default construction leaves all bytes untouched.
void Initialize(StoryText& value) {
    // Qword stores, not just the first character of each SSO buffer.
    value.Narrow.Pointer=nullptr; value.Narrow.Size=0; value.Narrow.Capacity=15;
    value.Wide.Pointer=nullptr; value.Wide.Size=0; value.Wide.Capacity=7;
}
void Copy(PointerId& to, const PointerId& from) { to.Object=from.Object; to.Id=from.Id; }
void Copy(StoryText& to, const StoryText& from) { leaf::Assign_Story_Text_Record(&to,&from); }
template<class T> void Copy(T& to, const T& from) { to=from; }
template<class T> void Release(T* p) { foundation::Deallocate(p); }
void Release(StoryText* p) { if(p) leaf::Delete_Text_Pairs_KO(p,3); }
template<class T> T* Allocate(std::uint64_t count) {
    auto* result=static_cast<T*>(foundation::Allocate(AllocationSize(count,sizeof(T))));
    if(result) for(std::uint64_t i=0;i<count;++i) Initialize(result[i]);
    return result;
}
template<> StoryText* Allocate<StoryText>(std::uint64_t count) {
    auto* block=static_cast<StoryArray*>(foundation::Allocate(AllocationSize(count,0x50,8)));
    if(!block) return nullptr;
    block->Count=count;
    for(std::uint64_t i=0;i<count;++i) Initialize(block->Records[i]);
    return block->Records;
}
template<class T> void Clear(VectorNP<T>* v) { foundation::free_dynamic_vector_storage(v); }
template<> void Clear(VectorNP<StoryText>* v) {
    if(!v->Data) return;
    if(v->CapacityWord & 0x80000000u) HeapRelease(v->Data);
    else Release(v->Data);
    v->Data=nullptr; v->Count=0; v->CapacityWord &= 0x80000000u;
}
template<class T> void Resize(void* self, std::uint32_t requested, std::uint8_t set_count, std::uint8_t copy_old) {
    auto* v=static_cast<VectorNP<T>*>(self);
    const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(requested)));
    if(requested==0) Clear(v);
    else {
        T* result;
        const bool had_storage=v->Data!=nullptr;
        if(v->CapacityWord & 0x80000000u) {
            result=static_cast<T*>(had_storage ? HeapResize(v->Data,count*sizeof(T)) : HeapAllocate(count*sizeof(T)));
            if(!result) throw std::bad_alloc();
        } else {
            result=Allocate<T>(count);
            if(had_storage) {
                if(copy_old) {
                    const auto limit=std::min(static_cast<std::int32_t>(requested),v->Capacity());
                    try {
                        for(std::int32_t i=0;i<limit;++i) Copy(result[i],v->Data[i]);
                    } catch(...) { Release(result); throw; }
                }
                Release(v->Data);
            }
        }
        v->Data=result;
        v->CapacityWord=(v->CapacityWord & 0x80000000u)|(requested & 0x7fffffffu);
        v->Count=had_storage ? std::min(v->Count,static_cast<std::int32_t>(requested)) : 0;
    }
    if(set_count) v->Count=v->Capacity();
}
}
namespace leaf {
void Resize_Color_Vector_NP(void* s,std::uint32_t n,std::uint8_t a,std::uint8_t b) { Resize<std::uint32_t>(s,n,a,b); }
REIMPL_REPLACE(0x140139b40, leaf::Resize_Color_Vector_NP);
void Resize_Story_Text_Vector_NP(void* s,std::uint32_t n,std::uint8_t a,std::uint8_t b) { Resize<StoryText>(s,n,a,b); }
REIMPL_REPLACE(0x14032aeb0, leaf::Resize_Story_Text_Vector_NP);
void Resize_Style28_Vector_NP(void* s,std::uint32_t n,std::uint8_t a,std::uint8_t b) { Resize<Style28>(s,n,a,b); }
REIMPL_REPLACE(0x1404aa560, leaf::Resize_Style28_Vector_NP);
void Resize_Style20_Vector_NP(void* s,std::uint32_t n,std::uint8_t a,std::uint8_t b) { Resize<Style20>(s,n,a,b); }
REIMPL_REPLACE(0x1404aa7a0, leaf::Resize_Style20_Vector_NP);
void Resize_Pointer_Id_Vector_NP(void* s,std::uint32_t n,std::uint8_t a,std::uint8_t b) { Resize<PointerId>(s,n,a,b); }
REIMPL_REPLACE(0x1404fc8a0, leaf::Resize_Pointer_Id_Vector_NP);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/foundation/random_hash.hpp"
#include <xmmintrin.h>

namespace {
// Object type and instance fields read by 140449f10 and 140638c80.
struct ObjectTypeNP { std::uint8_t Pad0[0x650]; std::uint32_t Id; std::uint8_t Pad654[0xff4]; std::uint64_t Categories; };
FIELD(ObjectTypeNP, Id, 0x650); FIELD(ObjectTypeNP, Categories, 0x1648);
struct ObjectNP { std::uint8_t Pad0[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x23c]; ObjectTypeNP* Type; std::uint8_t Pad2a0[0x96]; std::int8_t Attached; };
FIELD(ObjectNP, Owner, 0x58); FIELD(ObjectNP, Type, 0x298); FIELD(ObjectNP, Attached, 0x336);
struct IdOwnerNP { std::uint8_t Pad0[0x90]; VectorNP<std::uint32_t> Friendly, Other; };
FIELD(IdOwnerNP, Friendly, 0x90); FIELD(IdOwnerNP, Other, 0xa8);
void AppendIds(VectorNP<std::uint32_t>* output, VectorNP<ObjectNP*>* source) {
    for(std::int32_t i=0;i<source->Count;++i) {
        auto* object=source->Data[i];
        if(object->Attached!=-1) continue;
        const auto id=object->Type->Id;
        const auto capacity=output->Capacity();
        if(output->Count>=capacity) foundation::set_dword_vector_capacity(output,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1);
        output->Data[output->Count]=id;
        ++output->Count;
    }
}
// Hash list node and bucket table: 1404f2ff0, node allocation is 0x30.
struct PersistentNodeNP {
    PersistentNodeNP* Next; PersistentNodeNP* Previous; std::uint32_t Key; std::uint32_t Padding;
    VectorNP<void*> Units;
};
FIELD(PersistentNodeNP, Next, 0); FIELD(PersistentNodeNP, Previous, 8); FIELD(PersistentNodeNP, Key, 0x10); FIELD(PersistentNodeNP, Units, 0x18);
static_assert(sizeof(PersistentNodeNP)==0x30);
struct BucketNP { PersistentNodeNP* First; PersistentNodeNP* Last; };
FIELD(BucketNP, First, 0); FIELD(BucketNP, Last, 8); static_assert(sizeof(BucketNP)==16);
struct PersistentMapNP {
    void* Unused; PersistentNodeNP* Head; std::uint64_t Size; BucketNP* Buckets;
    std::uint8_t Pad20[0x10]; std::uint64_t Mask;
};
FIELD(PersistentMapNP, Head, 8); FIELD(PersistentMapNP, Size, 0x10); FIELD(PersistentMapNP, Buckets, 0x18); FIELD(PersistentMapNP, Mask, 0x30);
std::uint64_t HashKey(std::uint32_t key) {
    const auto value=(key^0xdeadbeefu)&0x7fffffffu;
    const auto hash=static_cast<std::int32_t>((value%0x1f31d)*0x41a7-(value/0x1f31d)*0xb14);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(hash<0 ? hash+0x7fffffff : hash));
}
void DeleteNode(PersistentMapNP* map, PersistentNodeNP* node) {
    leaf::Install_Persistent_Units_Vector_QP(&node->Units);
    if(node->Units.Data) {
        if(node->Units.CapacityWord&0x80000000u) HeapRelease(node->Units.Data); else DeleteBlock(node->Units.Data);
        node->Units.CapacityWord&=0x80000000u; node->Units.Data=nullptr; node->Units.Count=0;
    }
    reimpl::call<void>(0x140769c94,node,std::uint64_t{0x30});
    --map->Size;
}
template<class Fn> Fn Virtual(void* object,std::size_t slot) { return (*reinterpret_cast<Fn* const*>(object))[slot]; }
struct CombatantListNP { void** First; void** Last; };
FIELD(CombatantListNP, First, 0); FIELD(CombatantListNP, Last, 8);
}
namespace leaf {
void Collect_Unattached_Type_Ids_NP(void* self,void* object) {
    if(!object) return;
    auto* owner=static_cast<IdOwnerNP*>(self);
    foundation::free_dynamic_vector_storage(&owner->Friendly);
    foundation::free_dynamic_vector_storage(&owner->Other);
    VectorNP<ObjectNP*> friendly{}, other{};
    engine::modes::Install_Vector_Table(&friendly,engine::modes::Vector_Kind::Object_Pointers);
    engine::modes::Install_Vector_Table(&other,engine::modes::Vector_Kind::Object_Pointers);
    auto* objects=static_cast<VectorNP<ObjectNP*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object));
    const auto current=leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    for(std::int32_t i=0;i<objects->Count;++i) {
        auto* entry=objects->Data[i];
        leaf::Append_Contained_Objects_CF(entry,entry->Owner==current ? &friendly : &other,1);
    }
    AppendIds(&owner->Friendly,&friendly);
    AppendIds(&owner->Other,&other);
    engine::modes::Install_Vector_Table(&other,engine::modes::Vector_Kind::Object_Pointers);
    foundation::free_dynamic_vector_storage(&other);
    engine::modes::Install_Vector_Table(&friendly,engine::modes::Vector_Kind::Object_Pointers);
    foundation::free_dynamic_vector_storage(&friendly);
}
REIMPL_REPLACE(0x140449f10, leaf::Collect_Unattached_Type_Ids_NP);
void* Erase_Persistent_Unit_Range_NP(void* self,void* first,void* last) {
    auto* map=static_cast<PersistentMapNP*>(self);
    auto* node=static_cast<PersistentNodeNP*>(first);
    auto* stop=static_cast<PersistentNodeNP*>(last);
    if(node==stop) return stop;
    auto* head=map->Head;
    auto* buckets=map->Buckets;
    auto* previous=node->Previous;
    auto* bucket=&buckets[HashKey(node->Key)&map->Mask];
    auto* bucket_first=bucket->First;
    auto* bucket_last=bucket->Last;
    for(;;) {
        auto* erased=node; node=node->Next; DeleteNode(map,erased);
        if(erased==bucket_last) break;
        if(node==stop) {
            if(bucket_first==first) bucket->First=node;
            previous->Next=node; node->Previous=previous; return stop;
        }
    }
    if(bucket_first==first) { bucket->First=head; bucket->Last=head; }
    else bucket->Last=previous;
    while(node!=stop) {
        bucket=&buckets[HashKey(node->Key)&map->Mask];
        bucket_last=bucket->Last;
        bool whole=false;
        for(;;) {
            auto* erased=node; node=node->Next; DeleteNode(map,erased);
            if(erased==bucket_last) { whole=true; break; }
            if(node==stop) break;
        }
        if(whole) bucket->First=bucket->Last=head;
        else bucket->First=node;
    }
    previous->Next=node; node->Previous=previous;
    return stop;
}
REIMPL_REPLACE(0x1404f2ff0, leaf::Erase_Persistent_Unit_Range_NP);
std::uint32_t CombatantBehaviorClass_Select_Candidate_NP(void* self,void* input,void** output) {
    if(!input || !output) return 0x80004003u;
    auto* list=static_cast<CombatantListNP*>(input);
    *output=nullptr;
    void* selected=nullptr;
    for(auto** entry=list->First;entry!=list->Last;++entry) {
        void* candidate=*entry;
        // CombatantBehaviorClass family, slots 26/29/30: 140638b00,
        // 140638930, 140638790; also checked Base/Squadron/CompanyCombatant.
        if(!Virtual<bool (*)(void*)>(candidate,26)(candidate)) continue;
        auto* target_type=static_cast<ObjectTypeNP*>(Virtual<void* (*)(void*)>(candidate,29)(candidate));
        void* own_type=Virtual<void* (*)(void*)>(self,29)(self);
        float weight=1.0f;
        if(own_type && target_type) {
            const auto mask=target_type->Categories;
            weight=0.0f;
            for(std::uint32_t bit=0;bit<64;++bit) {
                const auto key=std::uint64_t{1}<<bit;
                if(mask&key) {
                    const auto value=static_cast<float>(leaf::Maximum_Matching_Weight_KT(own_type,nullptr,key));
                    if(!(weight>value)) weight=value; // COMISS ja: unordered replaces too.
                }
            }
            weight=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(weight),_mm_set_ss(1.0f)));
        }
        const auto penalty=_mm_cvtt_ss2si(_mm_set_ss((weight-1.0f)*-75.0f));
        auto score=static_cast<std::uint32_t>(1)-static_cast<std::uint32_t>(penalty);
        score+=static_cast<std::uint32_t>(foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,25));
        const auto health=Virtual<float (*)(void*)>(self,30)(self);
        if(health<1.0f) score+=100u-static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(health*100.0f)));
        if(static_cast<std::int32_t>(score)>-75) selected=candidate;
    }
    *output=selected;
    return selected==nullptr ? 1u : 0u;
}
REIMPL_REPLACE(0x140638c80, leaf::CombatantBehaviorClass_Select_Candidate_NP);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
namespace {
struct StoryRewardNP { std::uint8_t Pad0[0x50]; game_stl::String Planet, Restricted, Track, Notify; };
FIELD(StoryRewardNP, Planet, 0x50); FIELD(StoryRewardNP, Restricted, 0x70); FIELD(StoryRewardNP, Track, 0x90); FIELD(StoryRewardNP, Notify, 0xb0);
struct ActiveModeNP { std::uint8_t Pad0[0x18]; void* Mode; };
FIELD(ActiveModeNP, Mode, 0x18);
int ParseInteger(const char* text) { return foundation::Parse_Integer(text); }
// AIBuildTaskClass, constructor 140647d10; RTTI subobject table 1408b3ba8.
struct BuildTaskNP { std::uint8_t Pad0[0x30]; std::uint8_t Reference[0x10]; std::uint8_t Pad40[0x68]; std::uint8_t Finished; };
FIELD(BuildTaskNP, Reference, 0x30); FIELD(BuildTaskNP, Finished, 0xa8);
struct ProduceStatusNP { std::uint8_t Pad0[0x30]; std::uint8_t Listener[0x10]; game_stl::Vector<BuildTaskNP*> Tasks; };
FIELD(ProduceStatusNP, Listener, 0x30); FIELD(ProduceStatusNP, Tasks, 0x40);
void TaskReference(BuildTaskNP* task,std::size_t slot) {
    // AIBuildTaskClass RefCountClass slots 0/1 = 1401f92b0/1401f92c0,
    // both take only the subobject and return uint32_t.
    auto* ref=&task->Reference;
    Virtual<std::uint32_t (*)(void*)>(ref,slot)(ref);
}
}
namespace leaf {
std::uintptr_t Set_Planet_Restricted_NP(void* self) {
    auto* reward=static_cast<StoryRewardNP*>(self);
    if(!reward->Planet.Size || !reward->Restricted.Size) return Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_PLANET_RESTRICTED failed due to incomplete parameters.\015\012");
    auto* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reward->Planet.c_str());
    if(!type) return Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_PLANET_RESTRICTED failed due to invalid planet %s.\015\012",reward->Planet.c_str());
    auto* active=*engine::modes::Manager_Field<ActiveModeNP*,0x38>();
    auto* objects=static_cast<VectorNP<void*>*>(Collect_Objects_Of_Type_BQ(active->Mode,type,nullptr));
    if(!objects->Count) return Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_PLANET_RESTRICTED failed due to non-existant planet %s.\015\012",reward->Planet.c_str());
    const bool restricted=ParseInteger(reward->Restricted.c_str())!=0;
    const std::uint8_t notify=reward->Notify.Size ? static_cast<std::uint8_t>(ParseInteger(reward->Notify.c_str())!=0) : 1;
    void* object=objects->Data[0];
    // GameObjectClass slot 2 (140395ac0): behavior lookup by int32 id.
    void* planet=Virtual<void* (*)(void*,std::int32_t)>(object,2)(object,3);
    if(!planet) return Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_PLANET_RESTRICTED failed because %s is not a planet.\015\012",reward->Planet.c_str());
    reimpl::original<void (*)(void*,void*,std::uint8_t,std::uint8_t)>(0x1403fe730)(planet,objects->Data[0],static_cast<std::uint8_t>(restricted),notify);
    Story_Log_Printf_NL("STORY REWARD - Restriction of planet %s %s.\015\012",reward->Planet.c_str(),(restricted ? "ON" : "OFF"));
    const auto track=reward->Track.Size ? static_cast<std::uint8_t>(ParseInteger(reward->Track.c_str())!=0) : std::uint8_t{0};
    // CODEX_INDIRECT rule 5: preserve the final call's residual RAX.
    // The existing public declaration says void; this call needs the integer
    // pass-through ABI instead (14044aae0 has mixed/residual integer returns).
    return reimpl::original<std::uintptr_t (*)(void*,void*,std::uint8_t)>(0x14044aae0)(engine::tutorial::Field<void>(0x0),objects->Data[0],track);
}
REIMPL_REPLACE(0x140461850, leaf::Set_Planet_Restricted_NP);
std::uint8_t ProduceForceBlockStatus_Save_NP(void* self,void* context,void* output) {
    auto* status=static_cast<ProduceStatusNP*>(self);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(status->Tasks.Last-status->Tasks.First);++i) {
        if(!status->Tasks.First[i]->Finished) continue;
        auto** end=status->Tasks.Last;
        for(auto** src=status->Tasks.First+i+1;src!=end;++src) {
            if(src[-1]==*src) continue;
            if(src[-1]) TaskReference(src[-1],1);
            src[-1]=*src; // Reload after Release, as in 1406c6b6c.
            if(*src) TaskReference(*src,0);
        }
        end=status->Tasks.Last;
        if(end[-1]) { TaskReference(end[-1],1); end=status->Tasks.Last; }
        status->Tasks.Last=end-1;
        --i;
    }
    auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t result=static_cast<std::uint8_t>(writer->Begin_Chunk(0))&1;
    result&=Write_Chunk_With_Callback(self,context,output);
    result&=static_cast<std::uint8_t>(writer->End_Chunk());
    const auto count=static_cast<std::uint32_t>(status->Tasks.Last-status->Tasks.First);
    std::uint8_t list=static_cast<std::uint8_t>(writer->Begin_Chunk(2))&1;
    for(std::uint32_t i=0;i<count;++i) {
        list&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));
        list&=static_cast<std::uint8_t>(writer->Write(status->Tasks.First+i,8,nullptr));
        list&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    list&=static_cast<std::uint8_t>(writer->End_Chunk());
    list&=static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    result&=list;
    void* identity=self ? &status->Listener : nullptr;
    result&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));
    result&=static_cast<std::uint8_t>(writer->Write(&identity,8,nullptr));
    result&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    result&=static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x1406c6ae0, leaf::ProduceForceBlockStatus_Save_NP);
}

#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include <bit>
#include <cmath>
namespace {
// GalacticCameraClass state; matrix portion matches 1403c3590 instruction-for-instruction.
struct GalacticCameraNP { std::uint8_t Pad0[8]; float Current; float X,Y,Z; void* Camera; std::uint8_t Pad20[0x24]; std::uint32_t State; };
FIELD(GalacticCameraNP, Current, 8); FIELD(GalacticCameraNP, X, 0xc); FIELD(GalacticCameraNP, Y, 0x10); FIELD(GalacticCameraNP, Z, 0x14); FIELD(GalacticCameraNP, Camera, 0x18); FIELD(GalacticCameraNP, State, 0x44);
struct CameraModeNP { std::uint8_t Pad0[0x90]; void* Camera; };
FIELD(CameraModeNP, Camera, 0x90);
}
namespace leaf {
std::uintptr_t GalacticCameraClass_Reset_NP(void* self) {
    auto* state=static_cast<GalacticCameraNP*>(self);
    if(!Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0)) {
        if(!state->Camera) return 0;
        return engine::graphics::Replace_Galactic_Camera_Reference(state->Camera,nullptr);
    }
    auto* mode=static_cast<CameraModeNP*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    engine::graphics::Replace_Galactic_Camera_Reference(state->Camera,mode->Camera);
    if(!state->Camera) return 0;
    // The already recovered sibling contains exactly the matrix/fov update
    // at 1403c2c83..1403c31b8, with the same branches and call order.
    Update_Camera_Transform_LS(self);
    state->Current=*engine::config::Game_Constants_Field<float,0x1c8>();
    std::uintptr_t result=0;
    if(state->Camera) { result=std::bit_cast<std::uint32_t>(state->Current); state->Z=state->Current; }
    state->State=0;
    return result;
}
REIMPL_REPLACE(0x1403c2c00, leaf::GalacticCameraClass_Reset_NP);
}
namespace {
// IconComponentClass vtable 140863850. Constructor/type data and update
// 140350360 identify animation timing, RGBA bytes, and texture-name vector.
struct IconTypeNP {
    std::uint8_t Pad0[0x90]; game_stl::String* Frames; game_stl::String* FramesEnd;
    std::uint8_t PadA0[0x2f8]; float Scale; std::uint8_t Pad39c[0xc]; float FadeDuration;
    std::uint8_t Pad3ac[0x35]; std::uint8_t Flags1,Flags2;
};
FIELD(IconTypeNP, Frames, 0x90); FIELD(IconTypeNP, FramesEnd, 0x98); FIELD(IconTypeNP, Scale, 0x398); FIELD(IconTypeNP, FadeDuration, 0x3a8); FIELD(IconTypeNP, Flags1, 0x3e1); FIELD(IconTypeNP, Flags2, 0x3e2);
struct IconNP {
    void* Vtable; std::uint8_t Pad8[0x68]; float Red,Green,Blue,Alpha; IconTypeNP* Type;
    std::uint8_t Pad88[0x24]; float PulseTime,PulseIntensity; std::int32_t PulseCount;
    std::uint8_t PadB8[8]; std::uint8_t FlagsC0; std::uint8_t PadC1[0xb7]; float Scale;
    std::uint8_t Pad17c[4]; std::uint8_t Color[4]; std::uint8_t Pad184[0x4c]; std::uint8_t OldColor[4];
    std::uint8_t Pad1d4[0x4d]; std::uint8_t PulseColor[3]; std::uint8_t Pad224[0x14];
    float BlendTime,DisableTime,FadeRatio,FadeTime; std::uint32_t Frame; float AnimationTime,Rate;
    std::uint8_t Pad254[4]; void (*Complete)(void*); std::uint8_t Pad260[0x10]; std::uint8_t Flags;
};
FIELD(IconNP,Vtable,0); FIELD(IconNP,Red,0x70); FIELD(IconNP,Green,0x74); FIELD(IconNP,Blue,0x78); FIELD(IconNP,Alpha,0x7c); FIELD(IconNP,Type,0x80);
FIELD(IconNP,PulseTime,0xac); FIELD(IconNP,PulseIntensity,0xb0); FIELD(IconNP,PulseCount,0xb4); FIELD(IconNP,FlagsC0,0xc0);
FIELD(IconNP,Scale,0x178); FIELD(IconNP,Color,0x180); FIELD(IconNP,OldColor,0x1d0); FIELD(IconNP,PulseColor,0x221);
FIELD(IconNP,BlendTime,0x238); FIELD(IconNP,DisableTime,0x23c); FIELD(IconNP,FadeRatio,0x240); FIELD(IconNP,FadeTime,0x244); FIELD(IconNP,Frame,0x248);
FIELD(IconNP,AnimationTime,0x24c); FIELD(IconNP,Rate,0x250); FIELD(IconNP,Complete,0x258); FIELD(IconNP,Flags,0x270);
std::int32_t Truncate(float value) { return _mm_cvtt_ss2si(_mm_set_ss(value)); }
std::uint8_t Byte(float value) { return static_cast<std::uint8_t>(Truncate(value)); }
}
namespace leaf {
void IconComponentClass_Update_NP(void* self,float delta) {
    auto* icon=static_cast<IconNP*>(self);
    auto flags=icon->Flags;
    if(flags&4) {
        icon->DisableTime-=delta;
        // COMISS 0,time; JB skips for positive or unordered.
        if(!std::isnan(icon->DisableTime) && icon->DisableTime<=0.0f) {
            flags&=0xfb; icon->Flags=flags;
            if(flags&8) {
                // IconComponentClass slot 15 = 14034cda0, shared by Button/TextButton.
                Virtual<void (*)(void*,std::uint8_t)>(self,15)(self,1);
                flags=icon->Flags;
            }
        }
    }
    if(flags&0x10) {
        auto* type=icon->Type;
        icon->FadeTime-=delta;
        float scale;
        if(icon->FadeTime>0.0f || std::isnan(icon->FadeTime)) {
            icon->FadeRatio=_mm_cvtss_f32(_mm_div_ss(_mm_set_ss(icon->FadeTime),_mm_set_ss(type ? type->FadeDuration : 0.0f)));
            scale=icon->FadeRatio*(type ? type->Scale : 1.0f);
        } else {
            flags&=0xef; icon->Flags=flags; scale=type ? type->Scale : 1.0f;
        }
        icon->Scale=scale;
    }
    icon->PulseTime-=delta;
    if(!std::isnan(icon->PulseTime) && icon->PulseTime<=0.0f) {
        icon->PulseCount=static_cast<std::int32_t>(static_cast<std::uint32_t>(icon->PulseCount)-1u);
        if(icon->PulseCount<=0 && !(icon->FlagsC0&0x10)) { icon->PulseCount=0; icon->PulseTime=0.0f; }
        else icon->PulseTime+=0.5f; // .rdata 1408007c0.
    }
    if(icon->PulseTime>0.0f) {
        icon->PulseIntensity=(icon->PulseTime*255.0f)/0.5f; // 1408054e8 = 255.
        const auto color=Byte(icon->PulseIntensity);
        icon->PulseColor[0]=icon->PulseColor[1]=icon->PulseColor[2]=color;
    }
    if(flags&0x40) {
        auto* type=icon->Type;
        icon->AnimationTime=delta+icon->AnimationTime;
        const float frame=icon->AnimationTime*icon->Rate;
        const auto count=static_cast<std::int32_t>(type->FramesEnd-type->Frames);
        if(flags&0x80) icon->Frame=static_cast<std::uint32_t>(Truncate(frame)%count);
        else if(frame<static_cast<float>(count) || std::isnan(frame)) icon->Frame=static_cast<std::uint32_t>(Truncate(frame));
        else {
            icon->Frame=static_cast<std::uint32_t>(count)-1u;
            icon->Flags=flags&0xbf;
            if(icon->Complete) {
                // Setter slot 93 = 14034d900. Stored non-null target 1402f4f30
                // (slot-93 caller in chunk_00073) ignores all incoming registers.
                icon->Complete(self);
                type=icon->Type;
            }
        }
        const char* name=nullptr;
        if(type && icon->Frame<static_cast<std::uint64_t>(type->FramesEnd-type->Frames)) {
            const auto* text=type->Frames+icon->Frame;
            if(text->Size) name=text->c_str();
        }
        // IconComponentClass slot 20 = 140352d80; uint8 result ignored,
        // parameters are texture name and optional float RGBA pointer.
        Virtual<std::uint8_t (*)(void*,const char*,const float*)>(self,20)(self,name,nullptr);
    }
    auto* type=icon->Type;
    if(!type || !(type->Flags2&0x10)) return;
    if(!(icon->BlendTime>0.0f) && !std::isnan(icon->BlendTime)) { icon->BlendTime=0.0f; return; }
    icon->BlendTime-=delta;
    const bool rgb=(type->Flags1&2) || (icon->Flags&0x20);
    if(!(icon->BlendTime>0.0f)) {
        if(!rgb) icon->Color[0]=Byte(icon->Alpha*255.0f);
        else { icon->Color[1]=Byte(icon->Red*255.0f); icon->Color[2]=Byte(icon->Green*255.0f); icon->Color[3]=Byte(icon->Blue*255.0f); }
    } else {
        const auto ratio=icon->BlendTime/0.1f; // .rdata 1408007b4.
        if(!rgb) {
            const auto alpha=Byte(icon->Alpha*255.0f);
            const auto old=Byte(static_cast<float>(alpha)*ratio);
            icon->OldColor[0]=old; icon->Color[0]=static_cast<std::uint8_t>(alpha-old);
        } else {
            const std::uint8_t color[3]={Byte(icon->Red*255.0f),Byte(icon->Green*255.0f),Byte(icon->Blue*255.0f)};
            for(std::size_t i=0;i<3;++i) {
                const auto old=Byte(static_cast<float>(color[i])*ratio);
                icon->OldColor[i+1]=old; icon->Color[i+1]=static_cast<std::uint8_t>(color[i]-old);
            }
        }
    }
}
REIMPL_REPLACE(0x140350360, leaf::IconComponentClass_Update_NP);
}
