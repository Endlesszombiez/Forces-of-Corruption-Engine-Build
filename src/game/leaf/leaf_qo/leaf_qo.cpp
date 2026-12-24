#include "game/modes/terrain_grid.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/ai/learning_system.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/ai/data_manager.hpp"
#include "game/foundation/converter_registry.hpp"
#include "game/ui/gui_manager.hpp"
#include "game/text/font_manager.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/render/terrain_shadow_resources.hpp"
// Recovery group qo. Original names unknown unless RTTI is identified below.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <bit>

std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
using game_stl::String;
template<class T> using Vector=game_stl::Vector<T>;
#define QO_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Intrusive membership cache, evidenced by 1921b0..19221e.
struct Member { std::uint8_t Prefix[0x10]; std::uint8_t Membership; };
QO_FIELD(Member,Membership,0x10);
struct Link { Link* Previous; Link* Next; void* List; void* Object; };
QO_FIELD(Link,Previous,0); QO_FIELD(Link,Next,8); QO_FIELD(Link,Object,0x18);
struct CachedList { std::uint8_t Prefix[0x10]; Link* First; std::uint8_t Pad18[0x18]; std::uint32_t Count; std::uint32_t Pad34; std::int32_t Index; std::uint32_t Pad3c; Link* Cache; };
QO_FIELD(CachedList,First,0x10); QO_FIELD(CachedList,Count,0x30); QO_FIELD(CachedList,Index,0x38); QO_FIELD(CachedList,Cache,0x40);
void* Cached_Member(CachedList* list,std::int32_t index) {
    if (index==static_cast<std::int32_t>(static_cast<std::uint32_t>(list->Index)+1)) {
        list->Index=index; list->Cache=list->Cache->Next;
    } else if (index!=list->Index) {
        auto* node=list->First; list->Cache=node; list->Index=0;
        for (std::int32_t i=0;i<index;) { node=node->Next; ++i; list->Cache=node; list->Index=i; }
    }
    auto* member=static_cast<std::uint8_t*>(list->Cache->Object);
    return member ? member - offsetof(Member,Membership) : nullptr;
}
struct RenderLists { std::uint8_t Prefix[0x1b8]; CachedList Splines; };
QO_FIELD(RenderLists,Splines,0x1b8);
struct RenderOwner { std::uint8_t Prefix[8]; RenderLists* Lists; };
QO_FIELD(RenderOwner,Lists,8);
struct HashPosition { void* First; void* Found; };
QO_FIELD(HashPosition,Found,8);
struct StringValue { String Key; std::uint64_t Value; };
QO_FIELD(StringValue,Key,0); QO_FIELD(StringValue,Value,0x20);
struct TaskVector { Vector<void*> Items; std::uint64_t Extra; };
QO_FIELD(TaskVector,Items,0); QO_FIELD(TaskVector,Extra,0x18);
static_assert(sizeof(TaskVector)==0x20);
struct TaskPair { void* Object; TaskVector Tasks; std::uint8_t StackTail[8]; };
QO_FIELD(TaskPair,Tasks,8);
struct TaskOwner { std::uint8_t Prefix[0x40]; void* Table; std::uint8_t Pad48[8]; Vector<void*> Objects; Vector<TaskVector> Tasks; };
QO_FIELD(TaskOwner,Table,0x40); QO_FIELD(TaskOwner,Objects,0x50); QO_FIELD(TaskOwner,Tasks,0x68);
// AILearningSystemClass, RTTI at 1408a2448. Hash fields follow 585d29..585fda.
struct Hash { union { std::uint16_t Flags; std::uint8_t Flag; }; std::uint8_t Pad02[2]; float Load; Link* Head; std::uint64_t Size; Vector<std::uint64_t> Buckets; std::uint64_t Mask; std::uint64_t Count; };
static_assert(sizeof(Hash)==0x40);
QO_FIELD(Hash,Flags,0); QO_FIELD(Hash,Load,4); QO_FIELD(Hash,Head,8); QO_FIELD(Hash,Size,0x10); QO_FIELD(Hash,Buckets,0x18); QO_FIELD(Hash,Mask,0x30); QO_FIELD(Hash,Count,0x38);
struct LearningSystem { std::uint8_t Base[0x38]; void* SecondaryVtable; void* Context; Hash A,B,C,D,E,F,G,H; Vector<void*> Tail[5]; };
QO_FIELD(LearningSystem,SecondaryVtable,0x38); QO_FIELD(LearningSystem,Context,0x40); QO_FIELD(LearningSystem,A,0x48); QO_FIELD(LearningSystem,B,0x88); QO_FIELD(LearningSystem,C,0xc8); QO_FIELD(LearningSystem,D,0x108); QO_FIELD(LearningSystem,E,0x148); QO_FIELD(LearningSystem,F,0x188); QO_FIELD(LearningSystem,G,0x1c8); QO_FIELD(LearningSystem,H,0x208); QO_FIELD(LearningSystem,Tail,0x248);
static_assert(sizeof(LearningSystem)==0x2c0);
void Construct_Hash(Hash* h,std::uint64_t bytes,bool word) {
    h->Load=0;
    if(word) h->Flags=0; else h->Flag=0;
    h->Head=nullptr; h->Size=0;
    auto* head=static_cast<Link*>(game_stl::Game_New(bytes));
    head->Previous=head; head->Next=head; h->Head=head;
    h->Buckets={nullptr,nullptr,nullptr}; h->Mask=7; h->Count=8; h->Load=1.0f;
    try{leaf::Assign_Qword_Storage_KO(&h->Buckets,0x10,reinterpret_cast<std::uint64_t>(h->Head));}
    catch(...){game_stl::Free_Storage(&h->Buckets);game_stl::Game_Delete(head,bytes);h->Head=nullptr;throw;}
}
}
namespace leaf {
void Advance_All_Spline_Lifetimes_QO(void* self,float elapsed) {
    auto* owner=static_cast<RenderOwner*>(self);
    const auto count=owner->Lists->Splines.Count;
    for(std::uint32_t i=0;i<count;++i) Advance_Spline_Lifetime_QI(Cached_Member(&owner->Lists->Splines,static_cast<std::int32_t>(i)),elapsed);
}
REIMPL_REPLACE(0x140192170,leaf::Advance_All_Spline_Lifetimes_QO);
bool Insert_Global_Name_Value_QO(const void* key,std::uint64_t value) {
    auto* table=static_cast<void*>(foundation::Conversion_Names());
    const auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(table),reinterpret_cast<const std::string*>(key));
    HashPosition result;
    auto* found=static_cast<HashPosition*>(Find_String_Hash_Position_KO(table,&result,key,static_cast<std::uint64_t>(hash)));
    auto* head=static_cast<void*>(foundation::Conversion_Names()->Head);
    if((found->Found ? found->Found : head)!=head) return false;
    StringValue local;
    leaf::Copy_String_Construct(&local.Key,key);
    local.Value=value;
    Insert_String_Pointer_QJ(table,&result,&local);
    if(local.Key.Capacity>=16) game_stl::Deallocate_Bytes(local.Key.Pointer,local.Key.Capacity+1);
    return true;
}
REIMPL_REPLACE(0x14023b090,leaf::Insert_Global_Name_Value_QO);
void Flush_Pending_Task_Vectors_QO(void* self) {
    auto* owner=static_cast<TaskOwner*>(self);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->Objects.Last-owner->Objects.First);++i) {
        // Original local at rsp+30 continues into the 0x28-byte task copy.
        TaskPair pair; pair.Object=owner->Objects.First[i];
        Copy_Build_Task_Vector_MP(&pair.Tasks,owner->Tasks.First+i);
        HashPosition result;
        Insert_Object_Tasks_Move_QC(owner->Table,&result,&pair);
        reimpl::original<void(*)(void*)>(0x1404d68c0)(&pair.Tasks);
    }
    owner->Objects.Last=owner->Objects.First;
    auto* last=owner->Tasks.Last;
    for(auto* task=owner->Tasks.First;task!=last;++task) reimpl::original<void(*)(void*)>(0x1404d68c0)(task);
    owner->Tasks.Last=owner->Tasks.First;
}
REIMPL_REPLACE(0x1404d0c90,leaf::Flush_Pending_Task_Vectors_QO);
void* Construct_AI_Learning_System_QO(void* self,void* context) {
    // Resolve both native tables before any allocation is owned.
    engine::ai::Install_Learning_Tables(self);Construct_ServicedAI_Object(self,context);
    auto* object=static_cast<LearningSystem*>(self);engine::ai::Install_Learning_Tables(self);object->Context=nullptr;
    Hash* maps[]{&object->A,&object->B,&object->C,&object->D,&object->E,&object->F,&object->G,&object->H};
    constexpr std::uint64_t bytes[]{0x28,0x20,0x28,0x20,0x38,0x38,0x38,0x20};
    unsigned completed=0;
    try{for(;completed<8;++completed){if(completed==5||completed==6)Construct_Hash38_QE(maps[completed]);else Construct_Hash(maps[completed],bytes[completed],completed==0||completed==2||completed==4);}}
    catch(...){while(completed){--completed;auto* h=maps[completed];game_stl::Free_Storage(&h->Buckets);game_stl::Game_Delete(h->Head,bytes[completed]);h->Head=nullptr;}throw;}
    for(auto& vector:object->Tail) vector={nullptr,nullptr,nullptr};
    return self;
}
REIMPL_REPLACE(0x140585d00,leaf::Construct_AI_Learning_System_QO);
}

namespace {
// The 0x80-byte render buckets have an intrusive list and a pointer vector.
struct RenderBucket { std::int32_t Key; std::uint8_t Pad04[0x1c]; CachedList Members; Vector<void*> Items; };
static_assert(sizeof(RenderBucket)==0x80); QO_FIELD(RenderBucket,Members,0x20); QO_FIELD(RenderBucket,Items,0x68);
struct VisibleModel { std::uint8_t Prefix[0xe0]; std::int32_t Bucket; };
QO_FIELD(VisibleModel,Bucket,0xe0);
struct ModelArray { std::uint8_t Prefix[0x148]; VisibleModel** Models; std::int32_t Count; };
QO_FIELD(ModelArray,Models,0x148); QO_FIELD(ModelArray,Count,0x150);
struct ModelOwner { std::uint8_t Prefix[8]; ModelArray* Models; };
QO_FIELD(ModelOwner,Models,8);
RenderBucket* Bucket_At(std::int32_t index) {
    if(index>=*engine::graphics::Shadow_Batch_Count_Field()) index=0;
    return *engine::graphics::Shadow_Batch_Data<RenderBucket*>()+index;
}
struct GeometryState { void* Vertices; std::uint32_t Mode; std::uint32_t Pad0c; void* Alternate; };
QO_FIELD(GeometryState,Vertices,0); QO_FIELD(GeometryState,Mode,8); QO_FIELD(GeometryState,Alternate,0x10);
// 18 text/raster entries; colors are initialized by 1f92f0.
struct RasterRecord { game_stl::WString Name; void* Raster; std::uint32_t Value; float ColorA[4]; float ColorB[4]; std::uint8_t FlagA,FlagB; std::uint8_t Pad4e[2]; float Scale; std::uint32_t State; };
static_assert(sizeof(RasterRecord)==0x58);
QO_FIELD(RasterRecord,Name,0); QO_FIELD(RasterRecord,Raster,0x20); QO_FIELD(RasterRecord,Value,0x28); QO_FIELD(RasterRecord,ColorA,0x2c); QO_FIELD(RasterRecord,ColorB,0x3c); QO_FIELD(RasterRecord,FlagA,0x4c); QO_FIELD(RasterRecord,FlagB,0x4d); QO_FIELD(RasterRecord,Scale,0x50); QO_FIELD(RasterRecord,State,0x54);
struct RasterListNode { RasterListNode* Next; std::uint8_t Prefix[0x48]; void* Raster; };
QO_FIELD(RasterListNode,Next,0); QO_FIELD(RasterListNode,Raster,0x50);
struct RasterSetNode { RasterSetNode* Next; std::uint8_t Prefix[0x10]; RasterRecord Records[18]; };
QO_FIELD(RasterSetNode,Next,0); QO_FIELD(RasterSetNode,Records,0x18);
struct RasterOwner { std::uint8_t Prefix[0xbf8]; RasterRecord Records[18]; std::uint8_t TableA[8]; RasterSetNode* HeadA; std::uint8_t Pad1238[0x30]; std::uint8_t TableB[8]; RasterListNode* HeadB; };
QO_FIELD(RasterOwner,Records,0xbf8); QO_FIELD(RasterOwner,TableA,0x1228); QO_FIELD(RasterOwner,HeadA,0x1230); QO_FIELD(RasterOwner,TableB,0x1268); QO_FIELD(RasterOwner,HeadB,0x1270);
}
namespace leaf {
void Render_Visible_Model_Buckets_QO(void* self,const void* view) {
    auto* owner=static_cast<ModelOwner*>(self);
    const std::int32_t models=owner->Models->Count;
    const auto buckets=static_cast<std::int64_t>(*engine::graphics::Shadow_Batch_Count_Field());
    for(std::int64_t i=0;i<buckets;++i) {
        auto* b=Bucket_At(static_cast<std::int32_t>(i));
        while(reimpl::original<void*(*)(void*)>(0x14012ef50)(&b->Members)) { void* out; Take_First_Membership(&b->Members,&out); }
        b->Items.Last=b->Items.First;
    }
    for(std::int64_t i=0;i<models;++i) {
        auto* model=owner->Models->Models[i];
        if(Check_Model_Visibility_QI(model,view)) {
            auto* membership=&reinterpret_cast<Member*>(model)->Membership;
            ::leaf::Attach_Intrusive_Membership_BP(&Bucket_At(model->Bucket)->Members,membership,1);
        }
    }
    for(std::int64_t bindex=0;bindex<buckets;++bindex) {
        auto* bucket=Bucket_At(static_cast<std::int32_t>(bindex));
        const auto count=static_cast<std::int32_t>(bucket->Members.Count);
        std::int32_t vertices=0,indices=0,first=0;
        for(std::int32_t i=0;i<count;++i) {
            Add_Offsets_If_Active(Cached_Member(&bucket->Members,i),&vertices,&indices);
            if(i==count-1 || vertices>10000) {
                if(vertices>0 && indices>0) {
                    void* vertexBuffer; std::uint16_t* indexBuffer;
                    reimpl::original<bool(*)(std::int32_t,void*,std::int32_t,void*)>(0x14013d4a0)(vertices,&vertexBuffer,indices,&indexBuffer);
                    void* v=vertexBuffer; auto* idx=indexBuffer; std::uint32_t base=0;
                    for(;first<=i;++first) Append_Geometry_KO(Cached_Member(&bucket->Members,first),&v,&idx,&base);
                    auto* state=static_cast<GeometryState*>(reinterpret_cast<void*(*)(void*,std::int32_t)>(&engine::graphics::Shadow_Resource_At)(engine::graphics::Shadow_Resources(),bucket->Key));
                    if(state->Alternate) reimpl::original<std::uint8_t(*)(std::int32_t,void*)>(0x14013d520)(0,state->Alternate);
                    else {
                        reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,state->Vertices,1,1);
                        reimpl::original<std::uint8_t(*)(std::uint64_t,std::uint64_t,std::uint64_t,std::uint64_t)>(0x14013d4e0)(0,state->Mode,0,0);
                    }
                }
                vertices=0; indices=0;
            }
        }
    }
}
REIMPL_REPLACE(0x140192690,leaf::Render_Visible_Model_Buckets_QO);
void Clear_Raster_Caches_QO(void* self) {
    engine::ui::Clear_GUI_Style_Caches(self);
}
REIMPL_REPLACE(0x1401c78a0,leaf::Clear_Raster_Caches_QO);
}

#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/io/file_class.hpp"
#include <intrin.h>
#include <immintrin.h>
namespace {
struct CategoryNode { CategoryNode* Next; void* Previous; std::int32_t Key; float Value; std::uint64_t Object; };
QO_FIELD(CategoryNode,Previous,8); QO_FIELD(CategoryNode,Next,0); QO_FIELD(CategoryNode,Key,0x10); QO_FIELD(CategoryNode,Value,0x14); QO_FIELD(CategoryNode,Object,0x18);
struct PriorityPlan { std::uint8_t Prefix[0x20]; std::int32_t Priority; std::uint8_t Pad24[4]; Hash Applied; std::uint8_t Pad68[0x18]; CategoryNode* Objects; std::uint8_t Pad88[0x38]; CategoryNode* Values; std::uint8_t Padc8[0x30]; Vector<std::int32_t> NegativeIds; Vector<std::uint64_t> NegativeKeys; Vector<void*> NegativeObjects; Vector<void*> NegativeGoals; Vector<std::int32_t> NegativeCategories; Vector<std::int32_t> PositiveIds; Vector<std::uint64_t> PositiveKeys; Vector<void*> PositiveObjects; Vector<void*> PositiveGoals; Vector<std::int32_t> PositiveCategories; };
QO_FIELD(PriorityPlan,Priority,0x20); QO_FIELD(PriorityPlan,Applied,0x28); QO_FIELD(PriorityPlan,Objects,0x80); QO_FIELD(PriorityPlan,Values,0xc0);
QO_FIELD(PriorityPlan,NegativeIds,0xf8); QO_FIELD(PriorityPlan,NegativeKeys,0x110); QO_FIELD(PriorityPlan,NegativeObjects,0x128); QO_FIELD(PriorityPlan,NegativeGoals,0x140); QO_FIELD(PriorityPlan,NegativeCategories,0x158); QO_FIELD(PriorityPlan,PositiveIds,0x170); QO_FIELD(PriorityPlan,PositiveKeys,0x188); QO_FIELD(PriorityPlan,PositiveObjects,0x1a0); QO_FIELD(PriorityPlan,PositiveGoals,0x1b8); QO_FIELD(PriorityPlan,PositiveCategories,0x1d0);
struct PriorityTarget { std::uint8_t Prefix[0x40]; void* IdOwner; void* GoalOwner; };
QO_FIELD(PriorityTarget,IdOwner,0x40); QO_FIELD(PriorityTarget,GoalOwner,0x48);
struct PriorityIdOwner { std::uint8_t Prefix[0x190]; std::uint8_t Categories; };
QO_FIELD(PriorityIdOwner,Categories,0x190);
struct AppliedNode { std::uint8_t Prefix[0x18]; std::uint8_t Flag; };
QO_FIELD(AppliedNode,Flag,0x18);
template<class T,class F> void Apply_Vector(Vector<T>& vector,F call) {
    // Original counter is 32-bit, zero-extended for each unsigned count test.
    if(vector.Last!=vector.First) { std::uint32_t i=0; do { call(vector.First[i]); ++i; } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(vector.Last-vector.First)); }
}
void* Apply_Priorities(PriorityPlan* p,PriorityTarget* target,bool apply) {
    auto* ids=target->IdOwner;
    Apply_Vector(p->NegativeIds,[&](std::int32_t key){leaf::Update_Entries_By_Id(ids,key,0,apply?p->Priority:-1);});
    Apply_Vector(p->PositiveIds,[&](std::int32_t key){leaf::Update_Entries_By_Id(ids,key,apply?1:0,apply?p->Priority:-1);});
    Apply_Vector(p->NegativeKeys,[&](std::uint64_t key){leaf::Set_Qword_Priority_QM(ids,key,0,apply?p->Priority:-1);});
    Apply_Vector(p->PositiveKeys,[&](std::uint64_t key){leaf::Set_Qword_Priority_QM(ids,key,apply?1:0,apply?p->Priority:-1);});
    auto* goals=target->GoalOwner;
    Apply_Vector(p->NegativeCategories,[&](std::int32_t key){leaf::Set_Category_Goal_Priorities_CP(goals,key,0,apply?p->Priority:-1);});
    Apply_Vector(p->PositiveCategories,[&](std::int32_t key){leaf::Set_Category_Goal_Priorities_CP(goals,key,apply?1:0,apply?p->Priority:-1);});
    Apply_Vector(p->NegativeGoals,[&](void* key){leaf::Set_Pointer_Goal_Priorities_CP(goals,key,0,apply?p->Priority:-1);});
    Apply_Vector(p->PositiveGoals,[&](void* key){leaf::Set_Pointer_Goal_Priorities_CP(goals,key,apply?1:0,apply?p->Priority:-1);});
    Apply_Vector(p->NegativeObjects,[&](void* key){leaf::Set_Object_Priority_QM(goals,key,0,apply?p->Priority:-1);});
    Apply_Vector(p->PositiveObjects,[&](void* key){leaf::Set_Object_Priority_QM(goals,key,apply?1:0,apply?p->Priority:-1);});
    HashPosition out;
    void* key=target;
    void* result=leaf::Insert_Identity_Byte_NN(&p->Applied,&out,&key);
    static_cast<AppliedNode*>(static_cast<HashPosition*>(result)->First)->Flag=apply?1:0;
    return result;
}
struct IntegerValue { std::uint32_t Key; std::uint32_t Value; };
struct VectorValue { std::int32_t Key; std::uint32_t Pad; Vector<std::uint32_t> Items; };
QO_FIELD(IntegerValue,Key,0); QO_FIELD(IntegerValue,Value,4);
QO_FIELD(VectorValue,Key,0); QO_FIELD(VectorValue,Items,8);
template<class V> struct IntegerNode { IntegerNode* Next; IntegerNode* Previous; V Data; };
template<class V> struct IntegerBucket { IntegerNode<V>* First; IntegerNode<V>* Last; };
template<class V> struct IntegerMap { std::uint32_t State; float Load; IntegerNode<V>* Head; std::uint64_t Size; IntegerBucket<V>* Buckets; void* End; void* Capacity; std::uint64_t Mask; std::uint64_t Count; };
QO_FIELD(IntegerMap<IntegerValue>,Load,4); QO_FIELD(IntegerMap<IntegerValue>,Head,8); QO_FIELD(IntegerMap<IntegerValue>,Size,0x10); QO_FIELD(IntegerMap<IntegerValue>,Buckets,0x18); QO_FIELD(IntegerMap<IntegerValue>,Mask,0x30); QO_FIELD(IntegerMap<IntegerValue>,Count,0x38);
QO_FIELD(IntegerNode<IntegerValue>,Next,0); QO_FIELD(IntegerNode<IntegerValue>,Previous,8); QO_FIELD(IntegerNode<IntegerValue>,Data,0x10);
QO_FIELD(IntegerNode<VectorValue>,Next,0); QO_FIELD(IntegerNode<VectorValue>,Previous,8); QO_FIELD(IntegerNode<VectorValue>,Data,0x10);
QO_FIELD(IntegerBucket<IntegerValue>,First,0); QO_FIELD(IntegerBucket<IntegerValue>,Last,8);
QO_FIELD(IntegerBucket<VectorValue>,First,0); QO_FIELD(IntegerBucket<VectorValue>,Last,8);
static_assert(sizeof(IntegerNode<IntegerValue>)==0x18); static_assert(sizeof(IntegerNode<VectorValue>)==0x30);
struct InsertResult { void* Node; std::uint8_t Inserted; };
QO_FIELD(InsertResult,Node,0); QO_FIELD(InsertResult,Inserted,8);
float Unsigned_To_Float(std::uint64_t value) {
    if(static_cast<std::int64_t>(value)>=0) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
std::uint64_t Float_To_Unsigned(float value) {
    std::uint64_t high=0;
    if(value>=0x1p63f) { value=value-0x1p63f; if(value<0x1p63f) high=0x8000000000000000ULL; }
    return static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(value)))+high;
}
template<class V> bool Key_Less(const V& a,const V& b) { return a.Key<b.Key; }
template<class V> IntegerNode<V>* Find_Insert_Position(IntegerMap<V>* m,std::uint64_t hash,const V* value,IntegerNode<V>** found) {
    auto& bucket=m->Buckets[hash&m->Mask]; auto* node=bucket.Last; *found=nullptr;
    if(node==m->Head) return m->Head;
    while(Key_Less(*value,node->Data)) { if(node==bucket.First) return node; node=node->Previous; }
    if(!Key_Less(node->Data,*value)) *found=node;
    return node->Next;
}
template<class V> void* Insert_Integer(IntegerMap<V>* m,InsertResult* out,const V* value) {
    const auto bits=(static_cast<std::uint32_t>(value->Key)^0xdeadbeefU)&0x7fffffffU;
    auto h=static_cast<std::int32_t>((bits%0x1f31d)*0x41a7-(bits/0x1f31d)*0xb14);
    if(h<0) h=static_cast<std::int32_t>(static_cast<std::uint32_t>(h)+0x7fffffffU);
    const auto hash=static_cast<std::uint64_t>(static_cast<std::int64_t>(h));
    IntegerNode<V>* found; auto* position=Find_Insert_Position(m,hash,value,&found);
    if(found) { out->Node=found; out->Inserted=0; return out; }
    constexpr bool vector=std::is_same_v<V,VectorValue>;
    constexpr auto limit=vector?0x555555555555555ULL:0xaaaaaaaaaaaaaaaULL;
    if(m->Size==limit) reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768));
    auto* node=static_cast<IntegerNode<V>*>(game_stl::Game_New(sizeof(IntegerNode<V>)));
    node->Data.Key=value->Key;
    if constexpr(vector) leaf::Copy_Dword_Vector_QE(&node->Data.Items,&value->Items); else node->Data.Value=0;
    auto size=m->Size; auto count=m->Count;
    if(Unsigned_To_Float(size+1)/Unsigned_To_Float(count)>m->Load) {
        const float needed=std::ceil(Unsigned_To_Float(size+1)/m->Load);
        auto minimum=Float_To_Unsigned(needed); if(minimum<8) minimum=8;
        auto target=count;
        if(count<minimum) { if(count<0x200) target=count*8; if(count>=0x200 || target<minimum) target=minimum; }
        if constexpr(vector) leaf::Rehash_Integer_Table_KU(m,target); else leaf::Rehash_Unsigned_Dword_Nodes_QK(m,target);
        position=Find_Insert_Position(m,hash,&node->Data,&found); size=m->Size;
    }
    auto* previous=position->Previous;
    m->Size=size+1; node->Next=position; node->Previous=previous; previous->Next=node; position->Previous=node;
    auto& bucket=m->Buckets[hash&m->Mask];
    if(bucket.First==m->Head) { bucket.First=node; bucket.Last=node; }
    else if(bucket.First==position) bucket.First=node;
    else if(bucket.Last==previous) bucket.Last=node;
    out->Node=node; out->Inserted=1; return out;
}
struct Grid { std::uint8_t Prefix[0x68]; std::uint32_t Width,Height; };
QO_FIELD(Grid,Width,0x68); QO_FIELD(Grid,Height,0x6c);
struct Rectangle { std::uint32_t X,Y,Width,Height,Value,Unused; std::uint8_t Flag; std::uint8_t Pad19[3]; };
static_assert(sizeof(Rectangle)==0x1c); QO_FIELD(Rectangle,X,0); QO_FIELD(Rectangle,Y,4); QO_FIELD(Rectangle,Width,8); QO_FIELD(Rectangle,Height,0xc); QO_FIELD(Rectangle,Value,0x10); QO_FIELD(Rectangle,Flag,0x18);
template<class T> struct Arena { T* Data; std::uint32_t Capacity,Used; std::uint8_t Busy; };
QO_FIELD(Arena<Rectangle>,Data,0); QO_FIELD(Arena<Rectangle>,Capacity,8); QO_FIELD(Arena<Rectangle>,Used,0xc); QO_FIELD(Arena<Rectangle>,Busy,0x10);
struct Regions { Arena<void*>* NeighbourArena; Arena<Rectangle>* RectangleArena; Rectangle* Rectangles; std::uint32_t Count,Pad; void** Neighbours; };
QO_FIELD(Regions,NeighbourArena,0); QO_FIELD(Regions,RectangleArena,8); QO_FIELD(Regions,Rectangles,0x10); QO_FIELD(Regions,Count,0x18); QO_FIELD(Regions,Neighbours,0x20);
}
namespace leaf {
void* Apply_Plan_Priorities_QO(void* self,void* target) {
    auto* p=static_cast<PriorityPlan*>(self); auto* t=static_cast<PriorityTarget*>(target);
    auto* categories=&static_cast<PriorityIdOwner*>(t->IdOwner)->Categories;
    for(auto* n=p->Objects->Next;n!=p->Objects;n=n->Next) Set_Category_Object_QM(categories,n->Key,n->Object,p->Priority);
    for(auto* n=p->Values->Next;n!=p->Values;n=n->Next) Set_Category_Value_QM(categories,n->Key,n->Value,p->Priority);
    return Apply_Priorities(p,t,true);
}
REIMPL_REPLACE(0x140670ed0,leaf::Apply_Plan_Priorities_QO);
void* Remove_Plan_Priorities_QO(void* self,void* target) { return Apply_Priorities(static_cast<PriorityPlan*>(self),static_cast<PriorityTarget*>(target),false); }
REIMPL_REPLACE(0x1406712e0,leaf::Remove_Plan_Priorities_QO);
void* Insert_Unsigned_Dword_QO(void* self,void* result,const void* value) { return Insert_Integer(static_cast<IntegerMap<IntegerValue>*>(self),static_cast<InsertResult*>(result),static_cast<const IntegerValue*>(value)); }
REIMPL_REPLACE(0x1404b0f80,leaf::Insert_Unsigned_Dword_QO);
void* Insert_Integer_Vector_QO(void* self,void* result,const void* value) { return Insert_Integer(static_cast<IntegerMap<VectorValue>*>(self),static_cast<InsertResult*>(result),static_cast<const VectorValue*>(value)); }
REIMPL_REPLACE(0x140504250,leaf::Insert_Integer_Vector_QO);
void Build_Grid_Regions_QO(void* self,const std::int32_t* values,std::int32_t* cells,void* output) {
    auto* grid=static_cast<Grid*>(self); auto* result=static_cast<Regions*>(output); auto* arena=result->RectangleArena;
    std::uint32_t count=0; result->Count=0;
    struct Rectangle* rectangles=nullptr;
    if(!arena->Busy) { arena->Busy=1; rectangles=arena->Data+arena->Used; }
    result->Rectangles=rectangles;
    if(grid->Height>1) {
        std::uint32_t y=0;
        do {
            std::uint32_t width=grid->Width,x=0;
            auto* cell=cells+static_cast<std::uint64_t>(width*y);
            auto* value=values+static_cast<std::uint64_t>(width*y);
            if(width>1) do {
                std::uint32_t step;
                if(*cell==-1) {
                    struct Rectangle r; r.X=x; r.Y=y; r.Width=1; r.Height=1;
                    Grow_Grid_Rectangle_OF(grid,value,cell,width-x-1,grid->Height-y-1,&r,x!=0,y!=0);
                    const auto stride=grid->Width;
                    auto* fill=cells+static_cast<std::uint64_t>(r.Y*stride)+r.X;
                    const auto right=r.X+r.Width,bottom=r.Y+r.Height;
                    if(r.Y<bottom) for(std::uint64_t row=bottom-r.Y;row;--row) {
                        if(r.X<right) { for(std::uint64_t n=right-r.X;n;--n) *fill++=static_cast<std::int32_t>(count); }
                        fill+=static_cast<std::uint64_t>(stride-r.Width);
                    }
                    auto& destination=rectangles[count++];
                    destination.X=r.X; destination.Y=r.Y; destination.Width=r.Width; destination.Height=r.Height;
                    destination.Value=static_cast<std::uint32_t>(*value); destination.Flag=0; step=r.Width;
                } else step=rectangles[static_cast<std::uint32_t>(*cell)].Width;
                width=grid->Width; x+=step; value+=step; cell+=step;
            } while(x+1<width);
            ++y; if(y+1>=grid->Height) break;
        } while(true);
    }
    auto* neighbours=result->NeighbourArena; const auto used=neighbours->Used; const auto next=used+count;
    if(neighbours->Capacity<next || neighbours->Busy) result->Neighbours=nullptr;
    else {
        neighbours->Used=next; result->Neighbours=neighbours->Data+used;
        if(result->Neighbours && result->RectangleArena->Busy) {
            auto* r=result->RectangleArena;
            if(r->Capacity-r->Used<count) r->Used=r->Capacity;
            else { r->Busy=0; r->Used+=count; result->Count=count; }
        }
    }
    Build_Region_Neighbours_QL(grid,cells,result);
}
REIMPL_REPLACE(0x14050d2b0,leaf::Build_Grid_Regions_QO);
void Cache_File_Modification_Time_QO(const void* name) {leaf::Cache_File_Timestamp_QQ(engine::ai::Get_Data_Manager(),name);}
REIMPL_REPLACE(0x140474990,leaf::Cache_File_Modification_Time_QO);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_b/go_b.hpp"
namespace {
struct VisibilityType { std::uint8_t Prefix[0x13]; std::uint8_t Ground,Space; std::uint8_t Pad15[0xa6]; std::uint8_t RequireA,RequireB; };
QO_FIELD(VisibilityType,Ground,0x13); QO_FIELD(VisibilityType,Space,0x14); QO_FIELD(VisibilityType,RequireA,0xbb); QO_FIELD(VisibilityType,RequireB,0xbc);
struct VisibilityData { std::uint8_t Prefix[0x124]; std::int32_t OwnerB; std::uint8_t Pad128[0x14]; std::int32_t OwnerA; std::uint8_t Pad140[0x1b4]; std::int32_t Override; };
QO_FIELD(VisibilityData,OwnerB,0x124); QO_FIELD(VisibilityData,OwnerA,0x13c); QO_FIELD(VisibilityData,Override,0x2f4);
struct VisibilityObject { std::uint8_t Prefix[0xb8]; VisibilityData* Data; std::uint8_t Padc0[0x1d8]; VisibilityType* Type; std::uint8_t Pad2a0[0x10]; VisibilityObject* Parent; std::uint8_t Pad2b8[0xd9]; std::int8_t FlagA,FlagB; };
QO_FIELD(VisibilityObject,Data,0xb8); QO_FIELD(VisibilityObject,Type,0x298); QO_FIELD(VisibilityObject,Parent,0x2b0); QO_FIELD(VisibilityObject,FlagA,0x391); QO_FIELD(VisibilityObject,FlagB,0x392);
struct VisibilityPlayer { std::uint8_t Prefix[0x68]; void* State; };
QO_FIELD(VisibilityPlayer,State,0x68);
struct VisibilityPlayerState { std::uint8_t Prefix[0x10b]; std::uint8_t Override; };
QO_FIELD(VisibilityPlayerState,Override,0x10b);
struct PointerArray { std::uint8_t Prefix[8]; void** Data; std::int32_t Count; };
QO_FIELD(PointerArray,Data,8); QO_FIELD(PointerArray,Count,0x10);
VisibilityPlayer* Visibility_Player(std::int32_t id) { return static_cast<VisibilityPlayer*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id)); }
bool Visibility_Override(VisibilityObject* object,std::int32_t id) {
    if(!object->Data || object->Data->Override==-1) return false;
    auto* player=Visibility_Player(id);
    return player && player->State && static_cast<VisibilityPlayerState*>(player->State)->Override==1;
}
// 52-byte path records and 104-byte orientation records, 4119ae..411a33.
struct PathPoint { float Position[3]; std::uint8_t Remaining[0x28]; };
static_assert(sizeof(PathPoint)==0x34);
struct OrientationRecord { std::uint8_t Prefix[0x44]; float Angle; std::uint8_t Pad48[0x14]; std::uint8_t Enabled; std::uint8_t Tail[0xb]; };
static_assert(sizeof(OrientationRecord)==0x68); QO_FIELD(OrientationRecord,Angle,0x44); QO_FIELD(OrientationRecord,Enabled,0x5c);
struct Formation { Vector<void*> Objects; std::uint8_t Pad18[0x40]; Vector<PathPoint> Path; std::uint8_t Pad70[0x78]; Vector<OrientationRecord> Orientations; std::uint8_t Pad100[0x138]; float Residual,Angle,Rate; };
QO_FIELD(Formation,Objects,0); QO_FIELD(PathPoint,Position,0); QO_FIELD(Formation,Path,0x58); QO_FIELD(Formation,Orientations,0xe8); QO_FIELD(Formation,Residual,0x238); QO_FIELD(Formation,Angle,0x23c); QO_FIELD(Formation,Rate,0x240);
struct SteeringType { std::uint8_t Prefix[0x39c]; float SideSpeed; std::uint8_t Pad3a0[8]; float Range; std::uint8_t Pad3ac[0xa50]; float Height; };
QO_FIELD(SteeringType,SideSpeed,0x39c); QO_FIELD(SteeringType,Range,0x3a8); QO_FIELD(SteeringType,Height,0xdfc);
struct SteeringObject { std::uint8_t Prefix[0x78]; float Position[3]; float Euler[3]; std::uint8_t Pad90[0x208]; SteeringType* Type; };
QO_FIELD(SteeringObject,Position,0x78); QO_FIELD(SteeringObject,Euler,0x84); QO_FIELD(SteeringObject,Type,0x298);
struct SteeringOwner { std::uint8_t Prefix[0x28]; SteeringObject* Object; };
QO_FIELD(SteeringOwner,Object,0x28);
struct SteeringOutput { std::uint8_t Prefix[0x38]; float Euler[3]; std::uint8_t Pad44[0x10]; float Strength,Time; };
QO_FIELD(SteeringOutput,Euler,0x38); QO_FIELD(SteeringOutput,Strength,0x54); QO_FIELD(SteeringOutput,Time,0x58);
float Magnitude(float x,float y,float z) { return foundation::Square_Root((x*x+y*y)+z*z); }
}
namespace leaf {
bool Object_Visibility_Through_Parent_QO(void* self,std::int32_t id) {
    auto* object=static_cast<VisibilityObject*>(self);
    if(!object) return false;
    if(id<0) id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if(Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uint32_t>(id),0)==1) return true;
    auto* parent=reinterpret_cast<VisibilityObject*>(gameobject::Find_Chain_Object_With_Marker(reinterpret_cast<GameObjectClass*>(object)));
    if(!parent) return false;
    if(object->FlagA!=-1 || object->FlagB!=-1) {
        std::int32_t playerId=id; const auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(parent,&playerId));
        if(Visibility_Override(parent,playerId)) return true;
        if(parent->Type->RequireA) {
            auto* player=Visibility_Player(playerId); if(!player || !parent->Data) return false;
            if(parent->Data->OwnerA!=-1 && !Flag_Table_Is_Clear(player,parent->Data->OwnerA)) return false;
        }
        if(parent->Type->RequireB) {
            auto* player=Visibility_Player(playerId); if(!player || !parent->Data) return false;
            if(parent->Data->OwnerB!=-1 && !Flag_Table_Is_Clear(player,parent->Data->OwnerB)) return false;
        }
        return ((flags>>9)&1)!=0;
    }
    if(::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(object))==true) {
        bool visible;
        if(object->Type->Space==1) {
            std::int32_t playerId=id; const auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(parent,&playerId));
            visible=Visibility_Override(parent,playerId) || ((flags>>13)&1)!=0;
        } else {
            if(object->Type->Ground!=1) return true;
            std::int32_t playerId=id; const auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(parent,&playerId));
            visible=Visibility_Override(parent,playerId) || ((flags>>14)&1)!=0;
        }
        if(Get_Object_Gate(object)==1) return visible;
        if(visible) return true;
    }
    while(object->Parent!=parent) { object=object->Parent; if(!object) return false; }
    auto* first=static_cast<PointerArray*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(parent)); if(!first) return false;
    auto* second=static_cast<PointerArray*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(parent)); if(!second) return false;
    if(first->Data) for(std::int64_t i=0;i<first->Count;++i) if(first->Data[i]==object) {
        if(static_cast<std::int32_t>(i)>=0) return Object_Is_Visible_To_Owner_BU(parent,id); break;
    }
    if(second->Data) for(std::int64_t i=0;i<second->Count;++i) if(second->Data[i]==object) {
        if(static_cast<std::int32_t>(i)<0) return false;
        return Has_Ground_Visibility_QL(parent,id);
    }
    return false;
}
REIMPL_REPLACE(0x14050bba0,leaf::Object_Visibility_Through_Parent_QO);
void Compute_Formation_Angular_Rate_QO(void* self) {
    auto* f=static_cast<Formation*>(self); f->Residual=0; f->Angle=0; f->Rate=0;
    const auto n=static_cast<std::uint32_t>(f->Path.Last-f->Path.First); if(n<2) return;
    const auto orientations=f->Orientations.Last-f->Orientations.First;
    if(static_cast<std::uint32_t>(orientations)<1) return;
    auto* last=orientations ? f->Orientations.First+orientations-1 : static_cast<OrientationRecord*>(foundation::Last_Formation_Order_Fallback());
    if(!last->Enabled) return;
    auto* end=Get_Entry_Clamped(&f->Path,n-1); auto* before=Get_Entry_Clamped(&f->Path,n-2);
    float direction[4],rotation[4]; Direction_To_Euler_BV(direction,before,end);
    float angle[4]={0,0,::Wrap_Degrees_180(last->Angle)};
    Subtract_Euler_Once_CE(angle,rotation,direction);
    const float degrees=::Wrap_Degrees_180(rotation[2]);
    const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(degrees)));
    if(*engine::config::Game_Constants_Field<float,0x14fc>()>absolute) return;
    // (float(pi) * 2.0f) / 360.0f: constants at 8007dc, 8007d4, 8007f4.
    const float radians=degrees*0.01745329238474369f;
    f->Angle=radians;
    float radius=Formation_Radius_QK(f); radius=radius*0.5f; radius=radius*20.0f;
    const float absRadians=static_cast<float>(foundation::Absolute(static_cast<double>(radians)));
    const float denominator=foundation::Square_Root((radius*2.0f)*radius);
    const float length=Compute_Path_Length_BU(&f->Path);
    if(length!=0.0f) {
        const float speed=Minimum_Selected_Speed_PC(f);
        // COMISS zero,speed / JAE also rejects unordered speed.
        if(speed>0.0f) {
            const float ratio=((*engine::config::Game_Constants_Field<float,0x1500>()*speed)/denominator)*(length/speed);
            if(absRadians>ratio) f->Residual=radians>0.0f ? absRadians-ratio : ratio-absRadians;
            f->Rate=((f->Angle-f->Residual)/length)*1.2f;
        }
    }
}
REIMPL_REPLACE(0x140411980,leaf::Compute_Formation_Angular_Rate_QO);
void Update_Steering_Toward_Target_QO(void* self,void* object,void* output) {
    auto* o=static_cast<SteeringObject*>(object); auto* type=o->Type; if(!type) return;
    auto* result=static_cast<SteeringOutput*>(output);
    float position[4]={o->Position[0],o->Position[1],o->Position[2]};
    auto* target=static_cast<float*>(Get_Render_Value_NF(self));
    const float dx=target[0]-position[0],dy=target[1]-position[1],dz=target[2]-position[2];
    if(Facing_Side_Angle_QF(self,object) && type->SideSpeed!=0.0f && Scale_By_Mode_Table_KT_Entry(type)!=0.0f) {
        result->Strength=0.4f;
        float direction[4]={0,0,0};
        auto* linked=static_cast<SteeringOwner*>(self)->Object;
        const float limit=Scaled_Field_38C_By_Mode(linked->Type)/3.0f;
        reimpl::original<void(*)(void*,const void*,float,bool,bool)>(0x1403abf80)(linked,direction,limit,false,true);
        const float distance=Magnitude(dx,dy,dz);
        if(distance>type->Range) Initialize_Random_Turn_CS(self,object,output);
    } else {
        auto* point=static_cast<float*>(Get_Render_Value_NF(self));
        float destination[4]={point[0],point[1],point[2]};
        if(type->Height>destination[2]) {
            float difference=static_cast<float>(foundation::Absolute(static_cast<double>(destination[2]-position[2])));
            if(type->Range>difference) destination[2]=type->Height;
            difference=static_cast<float>(foundation::Absolute(static_cast<double>(destination[2]-position[2])));
            if(difference>type->Range*2.0f) destination[2]=type->Height;
        }
        float direction[4]; Direction_To_Euler_BV(direction,position,destination);
        const float limit=Scaled_Field_38C_By_Mode(type)/2.0f;
        if(!Euler_Angles_Within_CU(direction,o->Euler,limit)) {
            const float distance=Magnitude(dx,dy,dz);
            const float speed=collision::Collision_Type_Speed(type,object);
            if(distance>speed*10.0f) {
                result->Euler[0]=direction[0]; result->Euler[2]=direction[2]; result->Euler[1]=direction[1]; result->Strength=0.8f;
                const float turn=Scaled_Field_38C_By_Mode(o->Type)/3.0f;
                Clamp_Heading_Toward_Source_Entry(object,result->Euler,turn,true,true);
            }
            result->Time=0.01f;
        } else { result->Strength=1.0f; result->Time=0.005f; }
    }
}
REIMPL_REPLACE(0x140622b80,leaf::Update_Steering_Toward_Target_QO);
}

#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
namespace {
struct FormupObject { std::uint8_t Prefix[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x24]; float Position[3]; float Euler[3]; };
QO_FIELD(FormupObject,Id,0x50); QO_FIELD(FormupObject,Position,0x78); QO_FIELD(FormupObject,Euler,0x84);
struct Formup { Vector<FormupObject*> Objects; std::uint8_t Pad18[0x40]; LocomotorSubObject Path; std::uint8_t Pada0[0x178]; std::int32_t Mode; };
QO_FIELD(Formup,Objects,0); QO_FIELD(Formup,Path,0x58); QO_FIELD(Formup,Mode,0x218);
// Byte at +9c is Path.Value_44; no second overlapping layout is needed.
struct ThreadEpoch { std::uint8_t Prefix[0xd4]; std::int32_t Epoch; };
QO_FIELD(ThreadEpoch,Epoch,0xd4);
float Minimum_Second(float first,float second) { return first<second ? first:second; }
void Normalize_Pair(float& x,float& y) {
    float square=y*y+x*x;
    if(square>0.0f) {
        auto bits=std::bit_cast<std::int32_t>(square);
        float reciprocal=std::bit_cast<float>(static_cast<std::uint32_t>(0x5f375a86-(bits>>1)));
        square=square*0.5f;
        reciprocal=reciprocal*(1.5f-(square*reciprocal)*reciprocal);
        reciprocal=reciprocal*(1.5f-(square*reciprocal)*reciprocal);
        x=x*reciprocal; y=y*reciprocal;
    }
}
std::uint32_t Float_Bits(float value) { return std::bit_cast<std::uint32_t>(value); }
void Log_Formup(const char* format,std::uint32_t id,const float* position,const float* extent,const float* first,const float* second) {
    leaf_f::Log_Masked_Formatted(0x10,format,id,Float_Bits(position[0]),Float_Bits(position[1]),Float_Bits(extent[0]),Float_Bits(extent[1]),Float_Bits(first[0]),Float_Bits(first[1]),Float_Bits(second[0]),Float_Bits(second[1]));
}
}
namespace leaf {
bool Compute_Oriented_Formup_Box_QO(void* self,float* output) {
    auto* f=static_cast<Formup*>(self);
    static float maximum_scan_distance=8.0f*20.0f;
    const auto count=static_cast<std::int32_t>(f->Path.Keys.size());
    if(count==0) return false;
    if(!f->Path.Value_44 && count==2) {
        auto* last=static_cast<float*>(Get_Entry_Clamped(&f->Path,1));
        const float x=last[0],y=last[1];
        auto* first=static_cast<float*>(Get_Entry_Clamped(&f->Path,0));
        if(first[0]==x && first[1]==y) {
            float position[4]={0,0,0};
            auto* nearest=static_cast<FormupObject*>(Nearest_Eligible_To_Centroid_PZ(f,position));
            if(!nearest) return false;
            float direction[2]; Degrees_To_Cos_Sin_LB_Entry(nearest->Euler,direction);
            output[4]=nearest->Position[0]; output[5]=nearest->Position[1];
            output[1]=direction[1]; output[0]=direction[0]; output[2]=-direction[1]; output[3]=direction[0];
            reimpl::original<void(*)(void*,float*,float*)>(0x140396850)(nearest,output+6,output+7);
            Log_Formup("Compute_Oriented_Formup_Box, Dummy, OID: %d, O:%8.8X/%8.8X, E:%8.8X/%8.8X, B1:%8.8X/%8.8X, B2:%8.8X/%8.8X\n",nearest->Id,output+4,output+6,output,output+2);
            return true;
        }
    }
    const float footprint=Sum_Object_Footprints_PA(f)*1.8f;
    const float minimum=1.0f>footprint ? 1.0f:footprint;
    std::uint32_t selected=0,index=0; float longest=0.0f,distance=0.0f;
    if(maximum_scan_distance>0.0f) do {
        if(index>=static_cast<std::uint32_t>(f->Path.Keys.size())-1) break;
        float a[4],b[4];
        auto* first=static_cast<float*>(Copy_Record52_Head_MD_Entry(&f->Path,a,index));
        auto* second=static_cast<float*>(Copy_Record52_Head_MD_Entry(&f->Path,b,index+1));
        const float dy=second[1]-first[1],dx=second[0]-first[0];
        const float length=foundation::Square_Root(dy*dy+dx*dx);
        if(distance+length>maximum_scan_distance) {
            const float root=foundation::Square_Root(minimum);
            if(static_cast<double>(longest)>static_cast<double>(root)*2.0) break;
        }
        if(length>longest) { longest=length; selected=index; }
        distance=distance+length; ++index;
    } while(maximum_scan_distance>distance);
    float start[2],next[4];
    Copy_Record52_Head_MD_Entry(&f->Path,start,selected);
    auto* nextPoint=static_cast<float*>(Copy_Record52_Head_MD_Entry(&f->Path,next,selected+1));
    float dx=nextPoint[0]-start[0],dy=nextPoint[1]-start[1]; Normalize_Pair(dx,dy);
    float projection=0.0f; std::uint32_t id=0xffffffff;
    const auto fullCount=static_cast<std::uint64_t>(f->Objects.Last-f->Objects.First);
    const auto objectCount=static_cast<std::uint32_t>(fullCount);
    for(std::uint32_t i=0;i<objectCount;++i) {
        auto* object=static_cast<std::uint64_t>(i)<fullCount?f->Objects.First[i]:nullptr;
        const float value=(object->Position[0]-start[0])*dx+dy*(object->Position[1]-start[1]);
        if(i==0 || value>projection) projection=value;
        id=object->Id;
    }
    float fraction=1.0f;
    // COMISS/JA permits unordered values; MINSS returns its second operand on NaN.
    if(objectCount && !(0.0001f>projection) && !(0.0001f>longest)) fraction=Minimum_Second(1.0f,projection/longest);
    const float prefix=Path_Length_Before_CD(&f->Path,selected);
    const float sampleDistance=Minimum_Second(maximum_scan_distance,fraction*longest+prefix);
    const float radius=Formation_Radius_QK(f)*0.5f;
    float extent[2]={radius,radius}; float position[4]={0,0,0},direction[4]={0,0,0};
    if(!f->Path.Sample_Position_And_Direction(sampleDistance,position,direction)) return false;
    float forward[2]={direction[0],direction[1]};
    if(f->Path.Value_44 && forward[0]==0.0f && forward[1]==0.0f) { forward[0]=1.0f; forward[1]=0.0f; }
    Normalize_Pair(forward[0],forward[1]);
    const float magnitude=foundation::Square_Root(forward[1]*forward[1]+forward[0]*forward[0]);
    if(magnitude==0.0f) return false;
    float center[2]={position[0]-(forward[0]*extent[0])*20.0f,position[1]-(forward[1]*extent[0])*20.0f};
    float side[2]={-forward[1],forward[0]};
    if(f->Mode==1) {
        center[0]=(center[0]+engine::modes::Terrain_Grid().Offset_X) / engine::modes::Terrain_Grid().Cell_Width;
        center[1]=(center[1]+engine::modes::Terrain_Grid().Offset_Y) / engine::modes::Terrain_Grid().Cell_Height;
    }
    // The original reserves rsp+88..+138 for this output, not merely its eight used floats.
    float box[44];
    auto* constructed=static_cast<float*>(::leaf::Construct_Four_Pairs_BS(box,center,extent,forward,side));
    if(output!=constructed) { output[0]=constructed[0]; output[1]=constructed[1]; output[2]=constructed[2]; output[3]=constructed[3]; }
    output[4]=constructed[4]; output[5]=constructed[5]; output[6]=constructed[6]; output[7]=constructed[7];
    Log_Formup("Compute_Oriented_Formup_Box, OID: %d, O:%8.8X/%8.8X, E:%8.8X/%8.8X, B1:%8.8X/%8.8X, B2:%8.8X/%8.8X\n",id,center,extent,forward,side);
    return true;
}
REIMPL_REPLACE(0x140414d90,leaf::Compute_Oriented_Formup_Box_QO);
}
