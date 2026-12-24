#include "game/simulation/owner_filter.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/ui/notifications.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/config/game_constants.hpp"
#include "game/render/cull_tree.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/foundation/memory.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/render/atlas_index.hpp"
#include <stdexcept>
#include "game/render/particle_geometry.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/instance_parameters.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include <cstring>
#include <cmath>
#include <string>
#include "game/lua/script/game_interfaces.hpp"

// The original deliberately moves unwritten stack values on missing-data paths.
// CODEX_READY's 2026-10-29 ruling requires leaving these locals unwritten.
#pragma warning(disable: 4700 4701 4703)
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
struct Name_Node_XS { void* Next; void* Prev; game_stl::String Name; std::int32_t Value; };
static_assert(offsetof(Name_Node_XS,Value)==0x30);
struct Name_Map_XS { std::uint64_t Hasher; Name_Node_XS* Head; std::uint8_t Rest[0x28]; };
static_assert(offsetof(Name_Map_XS,Head)==8);
struct Name_Owner_XS { std::uint8_t Pad[0x48]; Name_Map_XS Names; };
static_assert(offsetof(Name_Owner_XS,Names)==0x48);
struct Find_Result_XS { void* Before; Name_Node_XS* Node; };
Name_Node_XS* Find_Name_XS(Name_Owner_XS* self,const game_stl::String* text) {
    void* trimmed=leaf::Trim_Text_TLS_UT(text->c_str());
    void* key=leaf::Uppercase_Thread_String_UB(trimmed);
    auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&self->Names),static_cast<const std::string*>(key));
    Find_Result_XS result;
    auto* found=static_cast<Find_Result_XS*>(leaf::Find_String_Hash_Position_KO(&self->Names,&result,key,static_cast<std::uint64_t>(hash)));
    return found->Node?found->Node:self->Names.Head;
}
struct Tree_Node_XS { Tree_Node_XS* Left; Tree_Node_XS* Parent; Tree_Node_XS* Right; std::uint8_t Color; std::uint8_t Nil; };
static_assert(offsetof(Tree_Node_XS,Left)==0);
static_assert(offsetof(Tree_Node_XS,Parent)==8);
static_assert(offsetof(Tree_Node_XS,Right)==0x10);
static_assert(offsetof(Tree_Node_XS,Color)==0x18);
static_assert(offsetof(Tree_Node_XS,Nil)==0x19);
struct Tree_XS { Tree_Node_XS* Head; std::uint64_t Size; };
static_assert(offsetof(Tree_XS,Head)==0);
static_assert(offsetof(Tree_XS,Size)==8);
struct Sfx_Type_XS { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Sfx_Type_XS,Name)==0xf8);
struct Sfx_Object_XS { std::uint8_t Pad[0x298]; Sfx_Type_XS* Type; };
static_assert(offsetof(Sfx_Object_XS,Type)==0x298);
struct Sfx_Event_XS { std::uint8_t Pad[0x29]; std::uint8_t TwoD; std::uint8_t ThreeD; std::uint8_t Gap[0xb5]; std::uint8_t RemoveExisting; };
static_assert(offsetof(Sfx_Event_XS,TwoD)==0x29);
static_assert(offsetof(Sfx_Event_XS,ThreeD)==0x2a);
static_assert(offsetof(Sfx_Event_XS,RemoveExisting)==0xe0);
struct Vector3_XS { float X,Y,Z; };
static_assert(offsetof(Vector3_XS,X)==0);
static_assert(offsetof(Vector3_XS,Y)==4);
static_assert(offsetof(Vector3_XS,Z)==8);
struct Effect_Backend_XS { std::uint8_t Pad[0x68]; void* Effect; };
static_assert(offsetof(Effect_Backend_XS,Effect)==0x68);
struct Effect_Owner_XS { std::uint8_t Pad[0x30]; Effect_Backend_XS* Backend; game_stl::Vector<std::uint64_t> Parameters; };
static_assert(offsetof(Effect_Owner_XS,Backend)==0x30);
static_assert(offsetof(Effect_Owner_XS,Parameters)==0x38);
// alD3dEffectParam<int>, RTTI engine::graphics::Instance_Parameter_Table(engine::graphics::Instance_Parameter_Kind::Int); field writes at 0x14018c133-15e.
struct Effect_Int_XS { void* Vtable; void* Handle; std::uint32_t Hash; std::uint8_t Rest[0xc]; };
static_assert(sizeof(Effect_Int_XS)==0x20);
static_assert(offsetof(Effect_Int_XS,Handle)==8);
static_assert(offsetof(Effect_Int_XS,Hash)==0x10);
}
namespace leaf {
std::uint32_t Get_Named_Integer_XS(void* object,const void* name) {
    auto* self=static_cast<Name_Owner_XS*>(object);
    auto* found=Find_Name_XS(self,static_cast<const game_stl::String*>(name));
    if(found!=self->Names.Head) return static_cast<std::uint32_t>(found->Value);
    std::uint32_t missing;
    return missing;
}
REIMPL_REPLACE(0x1401dc1d0,leaf::Get_Named_Integer_XS);
bool Get_Named_Integer_Output_XS(void* object,const void* name,std::int64_t* output) {
    auto* self=static_cast<Name_Owner_XS*>(object);
    auto* found=Find_Name_XS(self,static_cast<const game_stl::String*>(name));
    const bool present=found!=self->Names.Head;
    std::int32_t value;
    if(present)value=found->Value;
    *output=value;
    return present;
}
REIMPL_REPLACE(0x1401dc300,leaf::Get_Named_Integer_Output_XS);
void* Copy_Record24_Tree_XS(void* object,void* source) {
    auto* self=static_cast<Tree_XS*>(object);
    auto* from=static_cast<Tree_XS*>(source);
    self->Head=nullptr;self->Size=0;
    auto* head=static_cast<Tree_Node_XS*>(game_stl::Game_New(0x38));
    head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->Nil=1;
    self->Head=head;
    std::uint8_t tag;
    head->Parent=static_cast<Tree_Node_XS*>(Copy_Record24_Tree_VO(self,from->Head->Parent,head,tag));
    head=self->Head;
    self->Size=from->Size;
    auto* node=head->Parent;
    if(node->Nil){head->Left=head;self->Head->Right=self->Head;return self;}
    auto* next=node->Left;
    while(!next->Nil){node=next;next=next->Left;}
    head->Left=node;
    head=self->Head;node=head->Parent;next=node->Right;
    while(!next->Nil){node=next;next=next->Right;}
    head->Right=node;
    return self;
}
REIMPL_REPLACE(0x14010e050,leaf::Copy_Record24_Tree_XS);
std::int32_t Start_Named_Object_Sfx_XS(void* self,const void* name,void* object,float volume,std::uint8_t force) {
    auto* text=static_cast<const game_stl::String*>(name);
    auto* attached=static_cast<Sfx_Object_XS*>(object);
    auto* event=static_cast<Sfx_Event_XS*>(Find_Name_Value_Sentinel18_Pointer_Entry(self,name));
    if(!event){Debug_Printf("WARNING: Unable to find SFX event data for event name '%s', object = %s\012",text->c_str(),attached->Type->Name.c_str());return 0;}
    if(event->RemoveExisting==1)Remove_Object_Sfx_UA(self,object);
    Vector3_XS position;
    if(event->TwoD==1)return Start_SFX_Event_XA(self,event,3,&position.X,object,nullptr,volume,force);
    if(event->ThreeD==1)return Start_SFX_Event_XA(self,event,1,&position.X,object,nullptr,volume,force);
    Debug_Printf("ERROR: SFXEvent 's' not 2D or 3D specified, object = %s\012",text->c_str(),attached->Type->Name.c_str());
    return -1;
}
REIMPL_REPLACE(0x1402d50e0,leaf::Start_Named_Object_Sfx_XS);
void* Build_Cube_Face_View_XS(void* output,std::uint32_t face) {
    Vector3_XS eye{0,0,0},center,up;
    switch(face){
    case 0:center={1,0,0};up={0,1,0};break;
    case 1:center={-1,0,0};up={0,1,0};break;
    case 2:center={0,1,0};up={0,0,-1};break;
    case 3:center={0,-1,0};up={0,0,1};break;
    case 4:center={0,0,1};up={0,1,0};break;
    case 5:center={0,0,-1};up={0,1,0};break;
    }
    float matrix[16];
    // D3DXMatrixLookAtLH import thunk 0x1407a8827 -> IAT 0x1407fdab8.
    (*reimpl::at<void*(*)(float*,const Vector3_XS*,const Vector3_XS*,const Vector3_XS*)>(reimpl::Import::d3dx9_43_D3DXMatrixLookAtLH))(matrix,&eye,&center,&up);
    std::memcpy(output,matrix,sizeof matrix);
    return output;
}
REIMPL_REPLACE(0x1401aa250,leaf::Build_Cube_Face_View_XS);

}
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
namespace {
// GameObjectTypeWrapper and LuaMemberFunctionWrapper<GameObjectTypeWrapper>,
// RTTI verified at 0x1408ab6d0/0x1408ab770. The 16-byte member pointer has
// four trailing padding bytes, intentionally not initialized.
struct Lua_Type_XS { void* Vtable; std::uint8_t Base[0x20]; void* Type; std::uint64_t Id; };
static_assert(offsetof(Lua_Type_XS,Type)==0x28);
static_assert(offsetof(Lua_Type_XS,Id)==0x30);
struct Member_Pointer_XS { void* Function; std::int32_t Adjustment; std::uint8_t Padding[4]; };
static_assert(sizeof(Member_Pointer_XS)==0x10);
struct Lua_Member_XS { void* Vtable; std::uint8_t Base[0x20]; Member_Pointer_XS Method; void* Owner; std::uint8_t Flag; };
static_assert(offsetof(Lua_Member_XS,Method)==0x28);
static_assert(offsetof(Lua_Member_XS,Owner)==0x38);
static_assert(offsetof(Lua_Member_XS,Flag)==0x40);
struct Position_Node_XS { std::uint8_t Pad[0x28]; float X; float Y; };
static_assert(offsetof(Position_Node_XS,X)==0x28);
static_assert(offsetof(Position_Node_XS,Y)==0x2c);
struct Position_Record_XS { void* Object; float Coordinate; std::uint8_t Padding[4]; };
static_assert(sizeof(Position_Record_XS)==0x10);
static_assert(offsetof(Position_Record_XS,Object)==0);
static_assert(offsetof(Position_Record_XS,Coordinate)==8);
}
namespace leaf {
void* Construct_Game_Object_Type_Wrapper_XS(void* object) {
    return engine::lua::Construct_Type_Wrapper(object);
}
REIMPL_REPLACE(0x140604a10,leaf::Construct_Game_Object_Type_Wrapper_XS);
void Bucket_Sort_Positions_XS(void* /*unused*/,void* pointers,std::int32_t axis,std::uint32_t first,std::uint32_t last) {
    auto* input=static_cast<game_stl::Vector<void*>*>(pointers);
    const std::uint32_t count=last-first;
    if(count<8){
        auto* begin=input->First+first;auto* end=input->First+last;
        const auto predicate=axis?Compare_Descending_Float_SE:Compare_Score_Descending_SF;
        Sort_Pointers_By_Callback_VP(begin,end,end-begin,predicate);
        return;
    }
    game_stl::Vector<void*> buckets[16]{};
    game_stl::Vector<Position_Record_XS> records{};
    float maximum=-3.402823466e+38F,minimum=3.402823466e+38F;
    Position_Record_XS record;
    if(first<last){
        for(std::uint32_t index=first;index!=last;++index){
            record.Object=input->First[index];
            auto* point=static_cast<Position_Node_XS*>(record.Object);
            record.Coordinate=axis?point->X:point->Y;
            if(!(record.Coordinate>minimum))minimum=record.Coordinate;
            if(!(maximum>record.Coordinate))maximum=record.Coordinate;
            if(records.Last==records.End)Insert_Record16_SX(&records,records.Last,&record);
            else {std::memcpy(records.Last,&record,sizeof record);++records.Last;}
        }
    }
    float span=maximum-minimum;
    if(!(span>=0.1f))span=0.1f;
    auto* item=records.First;
    for(std::uint32_t remaining=count;remaining;--remaining,++item){
        std::int32_t bucket=static_cast<std::int32_t>((item->Coordinate-minimum)*(16.0f/span));
        if(bucket<0)bucket=0;else if(bucket>15)bucket=15;
        auto& vector=buckets[bucket];
        const auto value=reinterpret_cast<std::uint64_t>(item->Object);
        if(vector.Last==vector.End)Insert_Qword_Vector_TB(&vector,vector.Last,&value);
        else *vector.Last++=item->Object;
    }
    std::uint32_t output=first;
    for(auto& bucket:buckets){
        const auto size=static_cast<std::uint64_t>(bucket.Last-bucket.First);
        for(std::uint32_t index=0;index<size;++index)input->First[output++]=bucket.First[index];
    }
    for(std::int32_t index=15;index>=0;--index){
        auto& bucket=buckets[index];
        if(bucket.First)game_stl::Free_Storage(&bucket);
    }
    if(records.First)game_stl::Deallocate_Bytes(records.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(records.End)-reinterpret_cast<std::uintptr_t>(records.First))&~std::uint64_t{15});
}
REIMPL_REPLACE(0x1406b5750,leaf::Bucket_Sort_Positions_XS);
}
#include "game/ability/perceptual_evaluator.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
namespace {
// VisiblePerceptualEvaluatorClass<TacticalObjectPerceptualEvaluatorClass>.
struct Visible_Evaluator_XS {
    void* Vtable; std::uint8_t Base08[0x10]; void* SecondaryVtable;
    std::uint8_t Base20[0x68]; Member_Pointer_XS Method;
    std::uint32_t Kind; std::uint32_t Reserved; Tree_XS Values;
};
static_assert(sizeof(Visible_Evaluator_XS)==0xb0);
static_assert(offsetof(Visible_Evaluator_XS,SecondaryVtable)==0x18);
static_assert(offsetof(Visible_Evaluator_XS,Method)==0x88);
static_assert(offsetof(Visible_Evaluator_XS,Kind)==0x98);
static_assert(offsetof(Visible_Evaluator_XS,Reserved)==0x9c);
static_assert(offsetof(Visible_Evaluator_XS,Values)==0xa0);
struct Evaluator_Object_XS { std::uint8_t Pad[0x58]; std::int32_t OwnerIndex; };
static_assert(offsetof(Evaluator_Object_XS,OwnerIndex)==0x58);
struct Tactical_Evaluator_XS { std::uint8_t Pad[0x98]; Evaluator_Object_XS* Object; std::uint8_t Gap[0x10]; void* Root; };
static_assert(offsetof(Tactical_Evaluator_XS,Object)==0x98);
static_assert(offsetof(Tactical_Evaluator_XS,Root)==0xb0);
struct Owner_Settings_XS { std::uint8_t Pad[0x478]; std::uint32_t RootValue; };
static_assert(offsetof(Owner_Settings_XS,RootValue)==0x478);
// ReferenceListClass<GameObjectClass>, vtable 0x14085b948.
struct Reference_List_XS {
    void* Vtable; void* SentinelLink; void* Head; void* Tail; std::uint64_t Count;
    void* Storage; std::uint32_t Index; std::uint32_t Growth; std::int32_t Invalid;
    std::uint8_t Padding[4]; void* Owner;
};
static_assert(sizeof(Reference_List_XS)==0x48);
static_assert(offsetof(Reference_List_XS,SentinelLink)==8);
static_assert(offsetof(Reference_List_XS,Head)==0x10);
static_assert(offsetof(Reference_List_XS,Tail)==0x18);
static_assert(offsetof(Reference_List_XS,Count)==0x20);
static_assert(offsetof(Reference_List_XS,Storage)==0x28);
static_assert(offsetof(Reference_List_XS,Index)==0x30);
static_assert(offsetof(Reference_List_XS,Growth)==0x34);
static_assert(offsetof(Reference_List_XS,Invalid)==0x38);
static_assert(offsetof(Reference_List_XS,Owner)==0x40);
struct Company_Vector_XS { void* Vtable; void* Data; std::uint64_t Counts; };
static_assert(sizeof(Company_Vector_XS)==0x18);
static_assert(offsetof(Company_Vector_XS,Data)==8);
static_assert(offsetof(Company_Vector_XS,Counts)==0x10);
struct Cull_XS { std::uint8_t Storage[0x38]; };
struct Spatial_Manager_XS {
    std::uint8_t Pad[0x18]; std::int32_t Count; std::uint8_t Gap1c[4]; void* Mode;
    std::uint8_t Gap28[0xa0]; Reference_List_XS* ListsC8; Cull_XS* Culls; void* CullD8; void* CullE0;
    std::uint8_t GapE8[0xd8]; Reference_List_XS* Lists1C0;
    std::uint8_t Gap1C8[0x378]; Company_Vector_XS* Companies; Reference_List_XS* Lists548; Reference_List_XS* Lists550; void* Cull558;
    std::uint8_t Gap560[0xde]; std::uint8_t Enabled;
};
static_assert(offsetof(Spatial_Manager_XS,Count)==0x18);
static_assert(offsetof(Spatial_Manager_XS,Mode)==0x20);
static_assert(offsetof(Spatial_Manager_XS,ListsC8)==0xc8);
static_assert(offsetof(Spatial_Manager_XS,Culls)==0xd0);
static_assert(offsetof(Spatial_Manager_XS,CullD8)==0xd8);
static_assert(offsetof(Spatial_Manager_XS,CullE0)==0xe0);
static_assert(offsetof(Spatial_Manager_XS,Lists1C0)==0x1c0);
static_assert(offsetof(Spatial_Manager_XS,Companies)==0x540);
static_assert(offsetof(Spatial_Manager_XS,Lists548)==0x548);
static_assert(offsetof(Spatial_Manager_XS,Lists550)==0x550);
static_assert(offsetof(Spatial_Manager_XS,Cull558)==0x558);
static_assert(offsetof(Spatial_Manager_XS,Enabled)==0x63e);
template<class T> T* Allocate_Counted_Array_XS(std::uint64_t count){
    const auto size=count>(UINT64_MAX-8)/sizeof(T)?UINT64_MAX:count*sizeof(T)+8;
    auto* storage=static_cast<std::uint64_t*>(foundation::Allocate(size));
    if(!storage)return nullptr;
    *storage=count;return reinterpret_cast<T*>(storage+1);
}
// Native allocation failures throw. Reclaim only unpublished culls;previous
// manager publications intentionally remain committed (original XS has no EH).
Cull_XS* Allocate_Culls_XS(std::uint64_t count){
    auto* culls=Allocate_Counted_Array_XS<Cull_XS>(count);std::uint64_t initialized=0;
    try{for(;initialized<count;++initialized)leaf::Construct_Tree_Cull_UB(culls+initialized);}
    catch(...){while(initialized)engine::graphics::Destroy_Cull_Tree(culls+--initialized);foundation::Deallocate(reinterpret_cast<std::uint64_t*>(culls)-1);throw;}
    return culls;
}
void* Allocate_Cull_XS(){
    void* memory=game_stl::Game_New(0x38);
    try{return memory?leaf::Construct_Tree_Cull_UB(memory):nullptr;}catch(...){game_stl::Game_Delete(memory,0x38);throw;}
}
Reference_List_XS* Allocate_Reference_Lists_XS(std::uint64_t count){
    auto* lists=Allocate_Counted_Array_XS<Reference_List_XS>(count);
    if(lists)for(std::uint64_t i=0;i<count;++i){
        auto& list=lists[i];
        list.Storage=nullptr;list.Head=&list.SentinelLink;
        list.Index=0;list.Growth=1;list.Invalid=-999;
        list.Owner=nullptr;list.Count=0;list.Tail=nullptr;
        gameobject::Install_Registry_Reference_List_Table(&list);
        list.SentinelLink=&list.SentinelLink;
    }
    return lists;
}
}
namespace leaf {
bool Initialize_Tactical_Evaluators_XS(void* object){
    auto* self=static_cast<Tactical_Evaluator_XS*>(object);
    engine::ai::Initialize_Game_Object_Evaluator(self);
    constexpr std::uintptr_t callbacks[]={0x140731380,0x140731370,0x140731400,0x140731390,0x140730dc0};
    constexpr std::uintptr_t keys[]={0x140a43c94,0x140a43f48,0x140a43f74,0x140a43fb8,0x140a43fc8};
    constexpr std::uint32_t kinds[]={2,2,UINT32_MAX,0,UINT32_MAX};
    for(std::uint32_t i=0;i<5;++i){
        const auto token = engine::ai::Perception_Token_Slot(keys[i]);
        if (token == -1) continue; // Not defined by this title.
        auto* evaluator=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::TacticalObject,callbacks[i],static_cast<std::int32_t>(kinds[i]));
        engine::ai::Publish_New_Child_Evaluator(self,static_cast<std::uint32_t>(token),evaluator);
    }
    self->Root=engine::ai::New_Root_Lookup_Evaluator();
    if(self->Object&&self->Root){
        auto* owner=static_cast<Owner_Settings_XS*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),self->Object->OwnerIndex));
        engine::ai::Set_Root_Lookup_Id(self->Root,owner->RootValue);
    }
    return Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e0c>(),self->Root);
}
REIMPL_REPLACE(0x140731490,leaf::Initialize_Tactical_Evaluators_XS);
void Initialize_Spatial_Arrays_XS(void* object,std::int32_t count,void* mode,std::uint8_t enabled){
    auto* self=static_cast<Spatial_Manager_XS*>(object);
    self->Count=count;const auto size=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    self->Mode=mode;self->Enabled=enabled;
    self->Lists1C0=Allocate_Reference_Lists_XS(size);
    self->ListsC8=Allocate_Reference_Lists_XS(size);
    auto* companies=Allocate_Counted_Array_XS<Company_Vector_XS>(size);
    if(companies)for(std::uint64_t i=0;i<size;++i){engine::modes::Install_Vector_Table(companies+i,engine::modes::Vector_Kind::Object_Pointers);companies[i].Data=nullptr;companies[i].Counts=0;}
    self->Companies=companies;
    auto* culls=Allocate_Culls_XS(size);
    self->Culls=culls;
    self->CullD8=Allocate_Cull_XS();
    self->CullE0=Allocate_Cull_XS();
    self->Lists550=Allocate_Reference_Lists_XS(size);
    self->Lists548=Allocate_Reference_Lists_XS(size);
    // GameModeClass slot 28, Get_Sub_Mode_Type; implementations 0x14017d070/0x14018ceb0/0x14018cec0 read no extra arguments.
    const auto id=static_cast<std::int32_t>(static_cast<game::GameModeClass*>(self->Mode)->Get_Sub_Mode_Type());
    if(id==2)self->Cull558=Allocate_Cull_XS();
    Update_Spatial_Cell_Sizes_XN(self);
}
REIMPL_REPLACE(0x1402af130,leaf::Initialize_Spatial_Arrays_XS);
}
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
namespace {
struct Particle_XS {
    float Position[3]; std::uint8_t Gap0c[0x30]; float Age;
    std::uint8_t Gap40[8]; float Size; std::uint8_t Gap4c[0x10];
    std::uint16_t First; std::uint16_t Second; std::uint8_t Gap60[0xe]; std::uint8_t Active; std::uint8_t End;
};
static_assert(sizeof(Particle_XS)==0x70);
static_assert(offsetof(Particle_XS,Position)==0);
static_assert(offsetof(Particle_XS,Age)==0x3c);
static_assert(offsetof(Particle_XS,Size)==0x48);
static_assert(offsetof(Particle_XS,First)==0x5c);
static_assert(offsetof(Particle_XS,Second)==0x5e);
static_assert(offsetof(Particle_XS,Active)==0x6e);
struct Particle_Settings_XS { std::uint8_t Pad[0x870]; std::int32_t Corners; std::uint8_t Gap[0x864]; std::int32_t Frames; };
static_assert(offsetof(Particle_Settings_XS,Corners)==0x870);
static_assert(offsetof(Particle_Settings_XS,Frames)==0x10d8);
struct Particle_Record_XS { std::uint16_t Second,First; float Size; float Position[3]; std::uint32_t Frame; float Unwritten; };
static_assert(sizeof(Particle_Record_XS)==0x1c);
static_assert(offsetof(Particle_Record_XS,Second)==0);
static_assert(offsetof(Particle_Record_XS,First)==2);
static_assert(offsetof(Particle_Record_XS,Size)==4);
static_assert(offsetof(Particle_Record_XS,Position)==8);
static_assert(offsetof(Particle_Record_XS,Frame)==0x14);
static_assert(offsetof(Particle_Record_XS,Unwritten)==0x18);
struct Particle_System_XS {
    std::uint8_t Pad[0xc8]; Particle_XS* Particles; std::uint8_t GapD0[0x28]; std::int32_t Capacity;
    std::uint8_t GapFC[0x1c]; Particle_Settings_XS* Settings;
    std::uint8_t Gap120[0xd4]; std::int32_t Count;
    std::uint8_t Gap1F8[0x70]; std::uint8_t Prepared; std::uint8_t Gap269[7];
    game_stl::Vector<Particle_Record_XS> Records; float* UV;
};
static_assert(offsetof(Particle_System_XS,Particles)==0xc8);
static_assert(offsetof(Particle_System_XS,Capacity)==0xf8);
static_assert(offsetof(Particle_System_XS,Settings)==0x118);
static_assert(offsetof(Particle_System_XS,Count)==0x1f4);
static_assert(offsetof(Particle_System_XS,Prepared)==0x268);
static_assert(offsetof(Particle_System_XS,Records)==0x270);
static_assert(offsetof(Particle_System_XS,UV)==0x288);
struct Particle_Frame_XS { std::uint32_t Frame; std::int32_t Column,Row; Vector3_XS Vertices[18]; };
static_assert(sizeof(Particle_Frame_XS)==228);
static_assert(offsetof(Particle_Frame_XS,Frame)==0);
static_assert(offsetof(Particle_Frame_XS,Column)==4);
static_assert(offsetof(Particle_Frame_XS,Row)==8);
static_assert(offsetof(Particle_Frame_XS,Vertices)==12);
struct Light_XS {
    void* Vtable;std::uint8_t Pad08[0x28];std::uint8_t Flags,Flags31;std::uint8_t Gap32[0xb6];
    std::uint8_t Enabled;std::uint8_t GapE9[3];std::int32_t Mode;float Color[3];float Intensity;
    float OuterRadius,InnerRadius;std::uint8_t Gap108[8];float ConeCos,ConeScale,Fade,FadeDuration;
};
static_assert(offsetof(Light_XS,Flags)==0x30);
static_assert(offsetof(Light_XS,Flags31)==0x31);
static_assert(offsetof(Light_XS,Enabled)==0xe8);
static_assert(offsetof(Light_XS,Mode)==0xec);
static_assert(offsetof(Light_XS,Color)==0xf0);
static_assert(offsetof(Light_XS,Intensity)==0xfc);
static_assert(offsetof(Light_XS,OuterRadius)==0x100);
static_assert(offsetof(Light_XS,InnerRadius)==0x104);
static_assert(offsetof(Light_XS,ConeCos)==0x110);
static_assert(offsetof(Light_XS,ConeScale)==0x114);
static_assert(offsetof(Light_XS,Fade)==0x118);
static_assert(offsetof(Light_XS,FadeDuration)==0x11c);
struct Light_Transform_XS { float Rows[3][4]; };
}
namespace leaf {
void Build_Particle_Render_Records_XS(void* object){
    auto* self=static_cast<Particle_System_XS*>(object);
    self->Prepared=1;
    if(self->Records.Last-self->Records.First!=0)self->Records.Last=self->Records.First;
    auto required=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Capacity)*static_cast<std::uint32_t>(self->Settings->Corners))));
    if(static_cast<std::uint64_t>(self->Records.End-self->Records.First)<required){
        if(required>0x924924924924924ULL)throw std::length_error("vector too long");
        Reserve_Records28_QI(&self->Records,required);
    }
    required=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Capacity)*static_cast<std::uint32_t>(self->Settings->Corners))));
    const auto bytes=required>UINT64_MAX/8?UINT64_MAX:required*8;
    auto* uv=static_cast<std::uint64_t*>(foundation::Allocate(bytes));
    if(uv)for(std::uint64_t i=0;i<required;++i)uv[i]=0;
    self->UV=reinterpret_cast<float*>(uv);
    game_stl::Vector<std::uint64_t> active{};
    struct Active_Storage {
        game_stl::Vector<std::uint64_t>& Value;
        ~Active_Storage(){if(Value.First)game_stl::Free_Storage(&Value);}
    } activeStorage{active};
    const auto capacity=static_cast<std::uint64_t>(static_cast<std::int64_t>(self->Capacity));
    if(capacity){if(capacity>0x1fffffffffffffffULL)throw std::length_error("vector too long");Reserve_Copy_Qword_Memcpy_LL_Entry(&active,capacity);}
    for(std::int32_t i=0;i<self->Count;++i){
        auto& particle=self->Particles[i];
        if(!(0.0f>particle.Age)&&particle.Active){
            const auto index=static_cast<std::uint64_t>(static_cast<std::uint32_t>(i));
            if(active.Last==active.End)Insert_Qword_Vector_TB(&active,active.Last,&index);
            else *active.Last++=index;
        }
    }
    const auto columns=static_cast<std::int32_t>(std::sqrt(static_cast<float>(self->Settings->Frames)));
    const float scale=1.0f/static_cast<float>(columns);
    const bool quad=self->Settings->Corners==4;
    const std::uint32_t corners=quad?4u:3u;
    const auto* offsets=quad?engine::graphics::Particle_Quad_UVs():engine::graphics::Particle_Triangle_UVs();
    Particle_Record_XS record;
    std::uint64_t uvIndex=0;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(active.Last-active.First);++i){
        auto& particle=self->Particles[static_cast<std::int32_t>(active.First[i])];
        Particle_Frame_XS frame;
        Prepare_Particle_Render_Data_NR(self,static_cast<std::int32_t>(active.First[i]),nullptr,columns,1,&frame);
        const float x=static_cast<float>(frame.Column)*scale,y=static_cast<float>(frame.Row)*scale;
        for(std::uint32_t corner=0;corner<corners;++corner){
            self->UV[uvIndex+corner*2]=scale*offsets[corner*2]+x;
            self->UV[uvIndex+corner*2+1]=scale*offsets[corner*2+1]+y;
        }
        uvIndex+=corners*2;
        record.Second=particle.Second;record.First=particle.First;record.Size=particle.Size;
        record.Position[0]=particle.Position[0];record.Position[1]=particle.Position[1];record.Position[2]=particle.Position[2];record.Frame=frame.Frame;
        if(self->Records.Last==self->Records.End)Insert_Record28_SY(&self->Records,self->Records.Last,&record);
        else {std::memcpy(self->Records.Last,&record,sizeof record);++self->Records.Last;}
    }
}
REIMPL_REPLACE(0x14016abe0,leaf::Build_Particle_Render_Records_XS);
void Accumulate_Light_Irradiance_XS(void* object,const float* position,float* coefficients){
    auto* self=static_cast<Light_XS*>(object);
    if(engine::graphics::Refresh_Renderable_Parent_Flag(self)||(self->Flags&0xd)||!self->Enabled)return;
    Vector3_XS color{self->Intensity*self->Color[0],self->Intensity*self->Color[1],self->Intensity*self->Color[2]};
    if(self->FadeDuration>0.0f){float fade=self->Fade/self->FadeDuration;if(!(fade>=0.0f))fade=0;else if(!(fade<1.0f))fade=1;color.X*=fade;color.Y*=fade;color.Z*=fade;}
    // Signature from call site 0x14014aff2: rcx light; rax transform pointer.
    auto* transform=static_cast<Light_Transform_XS*>((*static_cast<void*(***)(void*)>(object))[12](object));
    const float x=transform->Rows[0][3]-position[0],y=transform->Rows[1][3]-position[1],z=transform->Rows[2][3]-position[2];
    const float distanceZ=self->Flags31&0x10?0.0f:z;
    const float distance=std::sqrt((x*x+y*y)+distanceZ*distanceZ);
    if(distance>self->OuterRadius)return;
    float attenuation=(self->OuterRadius-distance)/(self->OuterRadius-self->InnerRadius);
    if(!(attenuation<1.0f))attenuation=1.0f; // MINSS selects the second operand for NaN.
    color.X*=attenuation;color.Y*=attenuation;color.Z*=attenuation;
    Vector3_XS direction;
    if(self->Mode==0){const float reciprocal=1.0f/distance;direction={reciprocal*x,reciprocal*y,reciprocal*distanceZ};}
    else if(self->Mode==1)direction={transform->Rows[0][2],transform->Rows[1][2],transform->Rows[2][2]};
    else if(self->Mode==2){
        direction={transform->Rows[0][2],transform->Rows[1][2],transform->Rows[2][2]};
        normalize_constraint_vector(&direction.X);Vector3_XS delta{x,y,z};normalize_constraint_vector(&delta.X);
        float cone=(((delta.Y*direction.Y+delta.X*direction.X)+delta.Z*direction.Z)-self->ConeCos)*self->ConeScale;
        if(!(cone>=0.0f))cone=0;else if(!(cone<1.0f))cone=1;
        color.X*=cone;color.Y*=cone;color.Z*=cone;
    }
    Accumulate_SH_Irradiance_CH(coefficients,&direction.X,&color.X,1.0f);
}
REIMPL_REPLACE(0x14014af00,leaf::Accumulate_Light_Irradiance_XS);
}
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
namespace {
struct Owner_Filter_XS { std::uint32_t Values[4]; Tree_XS Tree; std::uint32_t Tail[2]; std::uint8_t Flags[2]; std::uint8_t Padding[6]; };
static_assert(sizeof(Owner_Filter_XS)==0x30);
static_assert(offsetof(Owner_Filter_XS,Tree)==0x10);
static_assert(offsetof(Owner_Filter_XS,Tail)==0x20);
static_assert(offsetof(Owner_Filter_XS,Flags)==0x28);
struct Filter_Source_XS { std::uint8_t Pad[0x68]; Owner_Filter_XS Filter; };
static_assert(offsetof(Filter_Source_XS,Filter)==0x68);
struct Filter_Object_XS { std::uint8_t Pad[0xb8]; Filter_Source_XS* Source; };
static_assert(offsetof(Filter_Object_XS,Source)==0xb8);
struct Behavior_XS { void* Vtable; std::uint8_t Pad[0x20]; void* Object; };
static_assert(offsetof(Behavior_XS,Object)==0x28);
struct Player_XS { std::uint8_t Pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(Player_XS,Id)==0x4c);
struct Production_List_XS { std::uint8_t Pad[0x20]; std::int32_t* Ids; std::int32_t Count; };
static_assert(offsetof(Production_List_XS,Ids)==0x20);
static_assert(offsetof(Production_List_XS,Count)==0x28);
struct Production_Map_XS { std::uint8_t Pad[0x40]; std::uint8_t Map[0x40]; };
static_assert(offsetof(Production_Map_XS,Map)==0x40);
struct At38_XS { std::uint8_t Pad[0x38]; void* Value; };
struct At50_XS { std::uint8_t Pad[0x50]; At38_XS* Value; };
struct At28_XS { std::uint8_t Pad[0x28]; At50_XS* Value; };
struct At90_XS { std::uint8_t Pad[0x90]; At28_XS* Value; };
static_assert(offsetof(At38_XS,Value)==0x38);
static_assert(offsetof(At50_XS,Value)==0x50);
static_assert(offsetof(At28_XS,Value)==0x28);
static_assert(offsetof(At90_XS,Value)==0x90);
struct Player_Holder_XS { std::uint8_t Pad[0x28]; Player_XS* Player; };
static_assert(offsetof(Player_Holder_XS,Player)==0x28);
struct Production_Context_XS { std::uint8_t Pad[0x20]; At90_XS* Chain; Player_Holder_XS* Owner; std::uint8_t Gap30[0xd4]; std::int32_t Check; };
static_assert(offsetof(Production_Context_XS,Chain)==0x20);
static_assert(offsetof(Production_Context_XS,Owner)==0x28);
static_assert(offsetof(Production_Context_XS,Check)==0x104);
struct Type_Behavior_XS { std::uint8_t Pad[0x67]; std::uint8_t Divide; };
struct Type_Behavior_Holder_XS { std::uint8_t Pad[8]; Type_Behavior_XS* Value; };
struct Production_Type_XS { std::uint8_t Pad[0x958]; Type_Behavior_Holder_XS* Behavior; std::int32_t Count; std::uint8_t Gap[0x14e0]; std::int32_t PerCompany; };
static_assert(offsetof(Type_Behavior_XS,Divide)==0x67);
static_assert(offsetof(Type_Behavior_Holder_XS,Value)==8);
static_assert(offsetof(Production_Type_XS,Behavior)==0x958);
static_assert(offsetof(Production_Type_XS,Count)==0x960);
static_assert(offsetof(Production_Type_XS,PerCompany)==0x1e44);
struct Produced_Object_XS { std::uint8_t Pad[0x58]; std::int32_t Owner; };
static_assert(offsetof(Produced_Object_XS,Owner)==0x58);
struct Production_Record_XS { void* Object; Production_Type_XS* Type; std::int32_t Count; std::uint8_t Padding[4]; };
static_assert(sizeof(Production_Record_XS)==0x18);
static_assert(offsetof(Production_Record_XS,Object)==0);
static_assert(offsetof(Production_Record_XS,Type)==8);
static_assert(offsetof(Production_Record_XS,Count)==0x10);
}
namespace leaf {
bool Object_Passes_Owner_Filter_XS(void* object){
    // Signature from call site 0x1402c0525: rcx object, edx behavior id 3; rax behavior.
    auto* behavior=static_cast<Behavior_XS*>((*static_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,3));
    if(!behavior)return false;
    auto* filter=&engine::simulation::Owner_Filter().Owner;
    if(*filter==-1){
        auto* source=&static_cast<Filter_Object_XS*>(object)->Source->Filter;
        Owner_Filter_XS copy;
        std::memcpy(copy.Values,source->Values,sizeof copy.Values);
        copy.Tree.Size=0;
        auto* head=static_cast<Tree_Node_XS*>(game_stl::Game_New(0x40));
        head->Left=head;head->Parent=head;head->Right=head;head->Color=1;head->Nil=1;
        copy.Tree.Head=head;
        std::uint8_t tag;
        head->Parent=static_cast<Tree_Node_XS*>(Copy_Object_Key_Tree_VN(&copy.Tree,source->Tree.Head->Parent,head,tag));
        head=copy.Tree.Head;copy.Tree.Size=source->Tree.Size;
        auto* node=head->Parent;
        if(node->Nil){head->Left=head;copy.Tree.Head->Right=copy.Tree.Head;}
        else {
            auto* next=node->Left;while(!next->Nil){node=next;next=next->Left;}head->Left=node;
            head=copy.Tree.Head;node=head->Parent;next=node->Right;while(!next->Nil){node=next;next=next->Right;}head->Right=node;
        }
        std::memcpy(copy.Tail,source->Tail,sizeof copy.Tail);copy.Flags[0]=source->Flags[0];copy.Flags[1]=source->Flags[1];
        const bool result=leaf::Entry_Absent_Or_Sub_Flag_Set_W(&copy);
        leaf::Reset_Map_Pair_JL(&copy);
        return result;
    }
    if(*filter==-2)return true;
    if(!engine::simulation::Owner_Filter().Alternate){
        auto* owner=static_cast<Player_XS*>(Planetary_Find_Owner_NF(behavior));
        return owner&&owner->Id==*filter;
    }
    const auto first=reimpl::original<std::uint32_t(*)(const void*,const void*)>(0x1403f8b50)(behavior,behavior->Object);
    if(first==static_cast<std::uint32_t>(*filter))return true;
    return reimpl::original<std::uint32_t(*)(const void*,const void*)>(0x1403f9520)(behavior,behavior->Object)==static_cast<std::uint32_t>(*filter);
}
REIMPL_REPLACE(0x1402c0510,leaf::Object_Passes_Owner_Filter_XS);
void Collect_Production_Records_XS(void* /*unused*/,void* context,void* key){
    auto* self=static_cast<Production_Context_XS*>(context);
    auto* production=static_cast<Production_Map_XS*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),key));
    if(!production)return;
    void* checker=self->Chain->Value->Value->Value->Value;
    std::int32_t owner=self->Owner->Player->Id;
    void* result[2];
    auto* found=static_cast<void**>(Insert_Persistent_Units_QP(&production->Map,result,&owner));
    auto* raw=static_cast<std::uint8_t*>(*found);
    if(reinterpret_cast<std::uintptr_t>(raw)==std::uintptr_t{0}-0x18)return;
    auto* list=reinterpret_cast<Production_List_XS*>(raw);
    auto* records=engine::ai::Selection_Cache_Buffer<game_stl::Vector<Production_Record_XS>>(engine::ai::Selection_Buffer::ProductionRecords);
    Production_Record_XS record;
    for(std::int32_t i=0;i<list->Count;++i){
        record.Object=nullptr;record.Type=nullptr;record.Count=0;
        if(records->Last==records->End)Insert_Record24_TC(records,records->Last,&record);
        else {std::memcpy(records->Last,&record,sizeof record);++records->Last;}
        if(self->Check){
            // Signature from call site 0x140727598: rcx checker, edx index; al predicate.
            if((*static_cast<bool(***)(void*,std::int32_t)>(checker))[29](checker,i))continue;
        }
        const auto id=static_cast<std::uint32_t>(list->Ids[i]);
        if(id==0x3fffff)continue;
        auto* produced=static_cast<Produced_Object_XS*>(reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),key,id));
        if(!produced||produced->Owner!=self->Owner->Player->Id)continue;
        records->Last[-1].Object=produced;
        auto* end=records->Last;
        end[-1].Type=static_cast<Production_Type_XS*>(GameObject_Get_Effective_Type_OV(produced));
        auto* type=records->Last[-1].Type;
        std::int32_t count=1;
        if(type&&type->Count){
            count=type->Count;
            if(type->Behavior->Value->Divide){
                const auto divisor=type->PerCompany;
                if(!divisor)count=1;
                else {count=type->Count/divisor;if(type->Count%divisor)++count;}
            }
        }
        records->Last[-1].Count=count;
    }
}
REIMPL_REPLACE(0x140727490,leaf::Collect_Production_Records_XS);
}
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/collision/collision_common.hpp"
namespace {
struct Path_Movement_XS { std::uint8_t Pad[0x48]; std::uint32_t State; std::uint8_t Gap[0xa0]; float Threshold; std::uint8_t Gap2[0x1b4]; std::uint8_t Oriented; };
static_assert(offsetof(Path_Movement_XS,State)==0x48);
static_assert(offsetof(Path_Movement_XS,Threshold)==0xec);
static_assert(offsetof(Path_Movement_XS,Oriented)==0x2a4);
struct Path_Object_XS { std::uint8_t Pad[0x78]; float Position[3]; float Orientation[3]; std::uint8_t Gap[0x18]; Path_Movement_XS* Movement; std::uint8_t Gap2[0x1e8]; void* Type; };
static_assert(offsetof(Path_Object_XS,Position)==0x78);
static_assert(offsetof(Path_Object_XS,Orientation)==0x84);
static_assert(offsetof(Path_Object_XS,Movement)==0xa8);
static_assert(offsetof(Path_Object_XS,Type)==0x298);
struct Path_Owner_XS { std::uint8_t Pad[0x28]; Path_Object_XS* Object; };
static_assert(offsetof(Path_Owner_XS,Object)==0x28);
struct Path_Ticket_XS { std::uint8_t Pad[0x60]; std::uint32_t Index; std::uint8_t Gap[9]; std::uint8_t Facing; };
static_assert(offsetof(Path_Ticket_XS,Index)==0x60);
static_assert(offsetof(Path_Ticket_XS,Facing)==0x6d);
struct Reference_Node_XS { Reference_Node_XS* Next; Reference_Node_XS* Previous; void* Value; };
static_assert(sizeof(Reference_Node_XS)==0x18);
static_assert(offsetof(Reference_Node_XS,Next)==0);
static_assert(offsetof(Reference_Node_XS,Previous)==8);
static_assert(offsetof(Reference_Node_XS,Value)==0x10);
struct Lua_Reference_List_XS { Reference_Node_XS* Head; std::uint64_t Size; };
static_assert(offsetof(Lua_Reference_List_XS,Head)==0);
static_assert(offsetof(Lua_Reference_List_XS,Size)==8);
struct Reference_Owner_XS { std::uint8_t Pad[0x28]; game_stl::Vector<Lua_Reference_List_XS> First; game_stl::Vector<Lua_Reference_List_XS> Second; };
static_assert(offsetof(Reference_Owner_XS,First)==0x28);
static_assert(offsetof(Reference_Owner_XS,Second)==0x40);
void Resize_Lists_XS(game_stl::Vector<Lua_Reference_List_XS>* vector,std::uint64_t count,const std::uint8_t* tag) {
    const auto size=static_cast<std::uint64_t>(vector->Last-vector->First);
    if(count<size){auto* last=vector->First+count;leaf::Destroy_Reference_List_Range_MC(last,vector->Last);vector->Last=last;}
    else if(count>size){
        if(count>static_cast<std::uint64_t>(vector->End-vector->First)){leaf::Grow_Reference_Lists_TE(vector,count,tag);return;}
        auto* last=vector->Last;
        for(auto n=count-size;n;--n,++last){last->Head=nullptr;last->Size=0;auto* head=static_cast<Reference_Node_XS*>(game_stl::Game_New(0x18));head->Next=head;head->Previous=head;last->Head=head;}
        leaf::Destroy_Reference_List_Range_MC(last,last);vector->Last=last;
    }
}
void Resize_References_XS(Lua_Reference_List_XS* list,std::uint64_t count){
    if(count>list->Size){
        const auto added=count-list->Size;
        auto* first=static_cast<Reference_Node_XS*>(game_stl::Game_New(0x18));first->Value=nullptr;auto* last=first;
        for(auto n=added-1;n;--n){auto* next=static_cast<Reference_Node_XS*>(game_stl::Game_New(0x18));next->Value=nullptr;last->Next=next;next->Previous=last;last=next;}
        auto* head=list->Head;first->Previous=head->Previous;head->Previous->Next=first;last->Next=head;head->Previous=last;list->Size+=added;
    }else while(count<list->Size){
        auto* node=list->Head->Previous;--list->Size;node->Previous->Next=node->Next;node->Next->Previous=node->Previous;
        // Signature from call sites 0x14025a4fd/0x14025a60d: rcx smart pointer, no other defined argument; slot 1 release.
        if(node->Value)(*static_cast<void(***)(void*)>(node->Value))[1](node->Value);
        game_stl::Game_Delete(node,0x18);
    }
}
}
namespace leaf {
std::uint32_t Update_Path_State_XS(void* self,std::uintptr_t pass_rdx,std::uint32_t frame){
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(reinterpret_cast<::GameObjectClass*>(pass_rdx), static_cast<std::int32_t>(frame));
    // Signature from call site 0x1405ad6c1: rcx self; al predicate, slot 66.
    if((*static_cast<bool(***)(void*)>(self))[66](self))return 0x650000;
    auto* owner=static_cast<Path_Owner_XS*>(self);
    auto* cached=owner->Object->Movement;
    if(!cached)return 0x80650001;
    if(cached->State>22||!(0x790001u&(1u<<cached->State)))return 0x80650002;
    if(!owner->Object->Type)return 0x80650001;
    std::uint32_t error=0x650000;
    auto missing=[&](Path_Movement_XS* movement){if(!movement->Oriented){float direction[2];Orient_Formation_XK(self,0,Degrees_To_Cos_Sin_LB_Entry(owner->Object->Orientation,direction));}};
    auto facing=[&](float* out,Path_Ticket_XS* ticket){auto* object=owner->Object;if(!ticket)std::memcpy(out,object->Orientation,12);else Path_Facing_Orientation_CG(self,out,ticket,ticket->Index,object->Position,0);};
    auto state=[](Path_Movement_XS* movement,std::uint32_t value){tiny::Set_Dword_Field<0x48>(movement,value);};
    for(;;){
        switch(cached->State){
        case 0:{
            auto* movement=owner->Object->Movement;if(!movement)return 0x80650001;
            auto* ticket=static_cast<Path_Ticket_XS*>(collision::Collision_Last_Ticket(movement));
            if(!ticket){missing(movement);return 0x650000;}
            if(!ticket->Facing){state(movement,22);return 0x650000;}
            if(!owner->Object->Type)return 0x80650001;
            ticket=static_cast<Path_Ticket_XS*>(collision::Collision_Last_Ticket(owner->Object->Movement));
            float angle[3];facing(angle,ticket);
            float direction[2];
            Degrees_To_Cos_Sin_LB_Entry(angle,direction);
            Orient_Formation_XK(self,0,direction);state(movement,16);break;
        }
        case 16:{
            auto* movement=owner->Object->Movement;if(!movement)return 0x80650001;
            float speed=Scaled_Field_38C_By_Mode(owner->Object->Type);
            if(::collision::Object_Component_State_Is_Seven(owner->Object))speed*=*engine::config::Game_Constants_Field<float,0x150c>();
            auto* ticket=static_cast<Path_Ticket_XS*>(collision::Collision_Last_Ticket(owner->Object->Movement));
            float angle[3];facing(angle,ticket);Turn_Owner_Heading_JM(self,angle,&speed);
            if(!(speed>0))return 0x650000;
            state(movement,19);break;
        }
        case 19:{auto* movement=owner->Object->Movement;if(!movement)return 0x80650001;missing(movement);Advance_Team_Along_Path_XM(self);return error;}
        case 20:{
            auto* movement=owner->Object->Movement;if(!movement)return 0x80650001;
            const float threshold=movement->Threshold;
            // Signature from call site 0x1405ada33: rcx self, xmm0 result, slot 92.
            const float value=(*static_cast<float(***)(void*)>(self))[92](self);
            if(!(value>=threshold)){Advance_Team_Along_Path_XM(self);return 0x650000;}state(movement,21);break;
        }
        case 21:{bool done=Check_Path_Facing_SP(self,&error);if(error!=0x650000)return error;if(done)return 0x650000;break;}
        case 22:{auto* movement=owner->Object->Movement;if(!movement)return 0x80650001;auto* ticket=static_cast<Path_Ticket_XS*>(collision::Collision_Last_Ticket(movement));if(!ticket){missing(movement);return 0x650000;}if(ticket->Facing)state(movement,21);else{ticket->Facing=1;state(movement,0);}break;}
        default:return 0x80650001;
        }
    }
}
REIMPL_REPLACE(0x1405ad690,leaf::Update_Path_State_XS);
std::uint8_t Load_Reference_List_Vectors_XS(void* self,void* script,void* input){
    auto* owner=static_cast<Reference_Owner_XS*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t good=1,tag;std::int32_t count=0,firstCount=0,secondCount=0,index=0;std::uint64_t position=0;
    Reference_Node_XS* first=nullptr;Reference_Node_XS* second=nullptr;
    while(reader->Open_Chunk()){
        const auto id=reader->Cur_Chunk_Id();
        if(id==1){
            while(reader->Open_Micro_Chunk()){
                const auto micro=reader->Cur_Micro_Chunk_Id();
                if(micro==0){reader->Read(&count,4,nullptr);Resize_Lists_XS(&owner->Second,static_cast<std::uint64_t>(static_cast<std::int64_t>(count)),&tag);Resize_Lists_XS(&owner->First,static_cast<std::uint64_t>(static_cast<std::int64_t>(count)),&tag);}
                else if(micro==2){reader->Read(&firstCount,4,nullptr);Resize_References_XS(owner->First.First+position,static_cast<std::uint64_t>(static_cast<std::int64_t>(firstCount)));}
                else if(micro==4){reader->Read(&secondCount,4,nullptr);Resize_References_XS(owner->Second.First+position,static_cast<std::uint64_t>(static_cast<std::int64_t>(secondCount)));}
                reader->Close_Micro_Chunk();
            }
            position=0;index=0;
            if(count>0){first=owner->First.First->Head->Next;second=owner->Second.First->Head->Next;}
        }else{
            if(id==3){good&=Load_Lua_Value_VO(input,&first->Value,script);first=first->Next;}
            else if(id==5){good&=Load_Lua_Value_VO(input,&second->Value,script);second=second->Next;}
        }
        if(index<count&&first==owner->First.First[position].Head){++position;++index;if(index<count){first=owner->First.First[position].Head->Next;second=owner->Second.First[position].Head->Next;}}
        reader->Close_Chunk();
    }
    return good;
}
REIMPL_REPLACE(0x14025a2e0,leaf::Load_Reference_List_Vectors_XS);
}
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_nw/leaf_api_nw.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
namespace {
struct Notification_Record_XS { void* Text; std::uint32_t Expiry; float X,Y; std::uint8_t Pad[4]; void* Image; float ImageX,ImageY,Width,Height; std::uint64_t Callback,Context; };
static_assert(sizeof(Notification_Record_XS)==0x40);
static_assert(offsetof(Notification_Record_XS,Text)==0);
static_assert(offsetof(Notification_Record_XS,Expiry)==8);
static_assert(offsetof(Notification_Record_XS,X)==0xc);
static_assert(offsetof(Notification_Record_XS,Y)==0x10);
static_assert(offsetof(Notification_Record_XS,Image)==0x18);
static_assert(offsetof(Notification_Record_XS,ImageX)==0x20);
static_assert(offsetof(Notification_Record_XS,ImageY)==0x24);
static_assert(offsetof(Notification_Record_XS,Width)==0x28);
static_assert(offsetof(Notification_Record_XS,Height)==0x2c);
static_assert(offsetof(Notification_Record_XS,Callback)==0x30);
static_assert(offsetof(Notification_Record_XS,Context)==0x38);
struct Notification_Array_XS { void* Allocator; Notification_Record_XS* Records; std::int32_t Count,Capacity; };
static_assert(offsetof(Notification_Array_XS,Records)==8);
static_assert(offsetof(Notification_Array_XS,Count)==0x10);
static_assert(offsetof(Notification_Array_XS,Capacity)==0x14);
struct Notification_Owner_XS { std::uint8_t Pad[0x28]; void* Font; Notification_Array_XS Entries; float X,Y,FixedX,FixedY; std::uint8_t Upwards,Fixed; std::uint8_t Gap[0xa]; std::uint32_t Duration; std::int32_t Limit; };
static_assert(offsetof(Notification_Owner_XS,Font)==0x28);
static_assert(offsetof(Notification_Owner_XS,Entries)==0x30);
static_assert(offsetof(Notification_Owner_XS,X)==0x48);
static_assert(offsetof(Notification_Owner_XS,Y)==0x4c);
static_assert(offsetof(Notification_Owner_XS,FixedX)==0x50);
static_assert(offsetof(Notification_Owner_XS,FixedY)==0x54);
static_assert(offsetof(Notification_Owner_XS,Upwards)==0x58);
static_assert(offsetof(Notification_Owner_XS,Fixed)==0x59);
static_assert(offsetof(Notification_Owner_XS,Duration)==0x64);
static_assert(offsetof(Notification_Owner_XS,Limit)==0x68);
}
namespace leaf {
void Append_Notification_XS(void* self,const void* text,const float* color,const char* image,std::uint64_t callback,std::uint64_t context){
    engine::ui::Append_Notification(*static_cast<engine::ui::Notification_Owner*>(self),text,color,image,callback,context);
}
REIMPL_REPLACE(0x140049810,leaf::Append_Notification_XS);
}
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include <intrin.h>
#include <xmmintrin.h>
namespace {
struct Spline_Sample_XS { float Values[7]; };
static_assert(sizeof(Spline_Sample_XS)==0x1c);
struct Mesh_Vertex_XS { Vector3_XS Position,Normal; std::uint32_t Color; float U,V; };
static_assert(sizeof(Mesh_Vertex_XS)==0x24);
static_assert(offsetof(Mesh_Vertex_XS,Position)==0);
static_assert(offsetof(Mesh_Vertex_XS,Normal)==0xc);
static_assert(offsetof(Mesh_Vertex_XS,Color)==0x18);
static_assert(offsetof(Mesh_Vertex_XS,U)==0x1c);
static_assert(offsetof(Mesh_Vertex_XS,V)==0x20);
struct Triangle_XS { std::uint32_t Indices[3]; };
static_assert(sizeof(Triangle_XS)==12);
struct Spline_Mesh_XS {
    std::uint8_t Pad[0x20]; std::uint8_t Spline[0x88]; float Length; std::uint8_t Gap[4];
    game_stl::Vector<Spline_Sample_XS> Samples; std::uint8_t Gap2[0x28]; void* Terrain; std::uint8_t Gap3[8]; float HeightOffset;
    std::uint8_t Gap4[4]; std::uint8_t Bounds[0x60]; Mesh_Vertex_XS* Vertices; std::uint16_t* Indices; std::int32_t VertexCount,IndexCount;
    std::uint8_t Gap5[0x28]; std::int32_t HeightMode; std::uint8_t Gap6[0x1c]; float* Widths;
    std::uint8_t Gap7[0x14]; float TextureLength; std::uint8_t Gap8[0x60]; float Alpha; std::uint8_t Gap9[4]; game_stl::Vector<float> Alphas;
    float FirstAlpha,LastAlpha;
};
static_assert(offsetof(Spline_Mesh_XS,Spline)==0x20);
static_assert(offsetof(Spline_Mesh_XS,Length)==0xa8);
static_assert(offsetof(Spline_Mesh_XS,Samples)==0xb0);
static_assert(offsetof(Spline_Mesh_XS,Terrain)==0xf0);
static_assert(offsetof(Spline_Mesh_XS,HeightOffset)==0x100);
static_assert(offsetof(Spline_Mesh_XS,Bounds)==0x108);
static_assert(offsetof(Spline_Mesh_XS,Vertices)==0x168);
static_assert(offsetof(Spline_Mesh_XS,Indices)==0x170);
static_assert(offsetof(Spline_Mesh_XS,VertexCount)==0x178);
static_assert(offsetof(Spline_Mesh_XS,IndexCount)==0x17c);
static_assert(offsetof(Spline_Mesh_XS,HeightMode)==0x1a8);
static_assert(offsetof(Spline_Mesh_XS,Widths)==0x1c8);
static_assert(offsetof(Spline_Mesh_XS,TextureLength)==0x1e4);
static_assert(offsetof(Spline_Mesh_XS,Alpha)==0x248);
static_assert(offsetof(Spline_Mesh_XS,Alphas)==0x250);
static_assert(offsetof(Spline_Mesh_XS,FirstAlpha)==0x268);
static_assert(offsetof(Spline_Mesh_XS,LastAlpha)==0x26c);
}
namespace leaf {
void Build_Spline_Mesh_XS(void* self){engine::graphics::Build_Terrain_Track_Mesh(*static_cast<engine::graphics::Terrain_Spline*>(self));}
REIMPL_REPLACE(0x140156c20,leaf::Build_Spline_Mesh_XS);
}
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include <bit>
namespace {
struct Formation_Type_XS { std::uint8_t Pad[0x504]; float MinimumRadius; };
static_assert(offsetof(Formation_Type_XS,MinimumRadius)==0x504);
struct Formation_Object_XS { std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Gap[0x244]; Formation_Type_XS* Type; };
static_assert(offsetof(Formation_Object_XS,Id)==0x50);
static_assert(offsetof(Formation_Object_XS,Type)==0x298);
struct Formation_Order_XS { float Displacement[3]; std::uint32_t Words[16]; std::uint32_t Mask; std::uint32_t Tail[5]; };
static_assert(sizeof(Formation_Order_XS)==0x64);
static_assert(offsetof(Formation_Order_XS,Displacement)==0);
static_assert(offsetof(Formation_Order_XS,Words)==0xc);
static_assert(offsetof(Formation_Order_XS,Mask)==0x4c);
struct Formation_Query_XS { float RadiusX,RadiusY,Unit; std::uint32_t Zero; float StartX,StartY,EndX,EndY,TimeStart,TimeEnd; std::uint64_t Sentinel,Ignored; std::int32_t Layer; std::uint8_t Padding[4]; std::uint64_t Tail; };
static_assert(sizeof(Formation_Query_XS)==0x48);
static_assert(offsetof(Formation_Query_XS,RadiusX)==0);
static_assert(offsetof(Formation_Query_XS,RadiusY)==4);
static_assert(offsetof(Formation_Query_XS,Unit)==8);
static_assert(offsetof(Formation_Query_XS,Zero)==0xc);
static_assert(offsetof(Formation_Query_XS,StartX)==0x10);
static_assert(offsetof(Formation_Query_XS,StartY)==0x14);
static_assert(offsetof(Formation_Query_XS,EndX)==0x18);
static_assert(offsetof(Formation_Query_XS,EndY)==0x1c);
static_assert(offsetof(Formation_Query_XS,TimeStart)==0x20);
static_assert(offsetof(Formation_Query_XS,TimeEnd)==0x24);
static_assert(offsetof(Formation_Query_XS,Ignored)==0x30);
static_assert(offsetof(Formation_Query_XS,Layer)==0x38);
struct Formation_Placement_XS { std::uint32_t Id; float Position[3]; };
static_assert(sizeof(Formation_Placement_XS)==16);
static_assert(offsetof(Formation_Placement_XS,Id)==0);
static_assert(offsetof(Formation_Placement_XS,Position)==4);
struct Formation_Sort_XS { Vector3_XS Origin; std::uint8_t Pad[4]; Vector3_XS Direction; };
static_assert(offsetof(Formation_Sort_XS,Origin)==0);
static_assert(offsetof(Formation_Sort_XS,Direction)==0x10);
float Formation_Cos_XS(float value){return (std::bit_cast<std::uint32_t>(value)&0x7f800000)>0x1d000000?foundation::Cosine(value):1.0f;}
float Formation_Sin_XS(float value){return (std::bit_cast<std::uint32_t>(value)&0x7f800000)>0x1d000000?foundation::Sine(value):value;}
float Formation_Sqrt_XS(float value){return foundation::Square_Root(value);}
float Formation_Acos_XS(float value){return reimpl::original<float(*)(float)>(0x1407823c8)(value);}
void Ensure_Formation_Pathfinder_XS(){
    engine::pathfinding::Get_Space_Pathfinder();
}
std::uint32_t Formation_Obstacle_Bits_XS(void* service,Formation_Query_XS* query){
    if(!service)return 0;
    auto first=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(leaf::Find_Element_By_Key_From_Source_38_Entry(service,query)));
    // The frame reserves 0x50 bytes here; the copier writes the complete 0x48-byte query.
    Formation_Query_XS second;leaf::Copy_Ellipse_Query_Record_T(&second,query);
    second.RadiusY+=*engine::config::Game_Constants_Field<float,0x1414>();second.Layer=8;
    return first|static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(leaf::Find_Element_By_Key_From_Source_38_Entry(service,&second)));
}
}
namespace leaf {
std::uint32_t Place_Formation_On_Arc_XS(void* self,void** first,void** last,const void* target,const float* destination,float distance,float* output,std::uintptr_t ignored,void* exclusions){
    game_stl::Vector<void*> units{nullptr,nullptr,nullptr};
    auto cleanup=[&](){if(units.First)game_stl::Deallocate_Bytes(units.First,static_cast<std::uint64_t>(units.End-units.First)*8);};
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x1405d327d: rcx mode; incoming rdx/r8/r9 retain the range and target; RAX service, slot 71.
    if(!(*static_cast<void*(***)(void*,void**,void**,const void*)>(mode))[71](mode,first,last,target)){*output=(-0x1.bc16d6p+59f);cleanup();return 0;}
    float origin[3];Clamp_Target_Position_WP(const_cast<void*>(target),origin,nullptr);
    float nearest=(0x1.bc16d6p+59f),minimum=(-1.0f),largest=0;
    for(auto* it=first;it!=last;++it){
        auto* object=static_cast<Formation_Object_XS*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(*it),0));
        float radius=Object_Target_Radius_WM(object,const_cast<void*>(target));float extent=Radius_Plus_Angle_Term_KT_Entry(object);float lower=object->Type->MinimumRadius;
        if(Has_Mask_Bits_SD(const_cast<void*>(target),2))lower=0;
        nearest=radius<nearest?radius:nearest;minimum=lower>minimum?lower:minimum;largest=extent>largest?extent:largest;
        if(units.Last==units.End)Insert_Qword_SV(&units,units.Last,it);else{*units.Last=*it;++units.Last;}
    }
    nearest*=(0x1.ccccccp-1f);float radius=distance-largest;
    if(largest>std::fabs(radius))radius=-largest;
    if(-nearest>radius){cleanup();return 0;}
    radius=nearest<radius?nearest:radius;
    if(minimum>std::fabs(radius)){const bool positive=radius>0;radius=minimum;if(!positive)radius=-radius;}
    float dy=origin[1]-destination[1],dx=origin[0]-destination[0],dz=0;
    float magnitude=Formation_Sqrt_XS((dy*dy+dx*dx)+dz*dz);
    if(magnitude>0){float inverse=1.0f/magnitude;dx*=inverse;dy*=inverse;dz=inverse*0.0f;}
    auto& sort=engine::modes::Formation_Sort_State();sort.Origin[0]=destination[0];sort.Origin[1]=destination[1];sort.Origin[2]=destination[2];sort.Direction[0]=-dy;sort.Direction[1]=dx;sort.Direction[2]=0;
    Sort_Pointers_By_Callback_VP(units.First,units.Last,units.Last-units.First,engine::modes::Compare_Formation_Turn_Projection);
    const float offsetX=-radius*dx,offsetY=-radius*dy,offsetZ=-radius*dz;
    const float curvature=Find_Formation_Curvature_XL(self,&units,const_cast<void*>(target),destination,radius,ignored,exclusions);
    const auto size=static_cast<std::uint64_t>(units.Last-units.First);const auto middle=static_cast<std::uint32_t>(size)>>1;
    float angularStep=(0x1.921fb6p+1f);angularStep*=2.0f;angularStep/=360.0f;angularStep*=5.0f;
    auto* object=static_cast<Formation_Object_XS*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(units.First[middle]),0));
    const float middleExtent=Radius_Plus_Angle_Term_KT_Entry(object);
    const float before=reimpl::original<float(*)(void*,void**,void**)>(0x1405d0440)(self,units.First,units.First+middle);
    const float after=reimpl::original<float(*)(void*,void**,void**)>(0x1405d0440)(self,units.First+middle+1,units.Last);
    const float absolute=std::fabs(radius);float half=(before-after)*0.5f;
    float angle=Formation_Acos_XS(Formation_Sqrt_XS(absolute*absolute-(half*half)*0.25f)/absolute);if(!(radius>0))angle=-angle;angle+=curvature;
    float limit=std::fabs(reimpl::original<float(*)(float,float)>(0x14078437c)((after+before)+middleExtent,absolute));
    const float halfPi=(0x1.921fb6p+1f)*0.5f;if(!(halfPi>limit))limit=halfPi;
    auto maskFor=[&](void* receiver,void* member){if(!static_cast<const Formation_Order_XS*>(target)->Mask)return std::uint32_t{0};float position[3];return Query_Movement_Mask_TE(receiver,member,Clamp_Position_To_Mode_PT(const_cast<void*>(target),position,nullptr));};
    std::uint32_t mask=maskFor(self,object);
    Formation_Query_XS query;leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    query.RadiusX=middleExtent;query.RadiusY=middleExtent;query.Unit=1;query.Zero=0;
    query.TimeStart=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());query.TimeEnd=(0x1p+32f);
    query.Layer=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)));query.Ignored=ignored;
    // The original reuses rdi/rbx for the service and its bits but reloads self
    // ([rbp+0x1e0], 1405d383f/3e4a/449f) before every query and proximity call.
    float point[3];std::uintptr_t receiver=reinterpret_cast<std::uintptr_t>(self);
    auto makePoint=[&](float a,bool right){const float cosine=Formation_Cos_XS(a),sine=Formation_Sin_XS(a);point[2]=offsetZ+origin[2];if(right){point[0]=origin[0]+(cosine*offsetX-offsetY*sine);point[1]=origin[1]+(offsetY*cosine+sine*offsetX);}else{point[0]=(cosine*offsetX-sine*offsetY)+origin[0];point[1]=(sine*offsetX+cosine*offsetY)+origin[1];}};
    auto setQuery=[&](){query.StartX=point[0];query.StartY=point[1];query.EndX=point[0];query.EndY=point[1];};
    auto allowed=[&](void* member){Ensure_Formation_Pathfinder_XS();return Point_Inside_Mode_Bounds_NF(point,0)&&Is_Clear_Of_Proximity_List_KT(reinterpret_cast<void*>(receiver),member,point,exclusions);};
    auto record=[&](Formation_Object_XS* member,void* outputBuffer){Formation_Placement_XS value{member->Id,{point[0],point[1],point[2]}};Insert_Integer_Quad_NN(exclusions,outputBuffer,&value);};
    auto orderFor=[&](std::uint32_t bits){auto value=*static_cast<const Formation_Order_XS*>(target);value.Displacement[0]=point[0]-origin[0];value.Displacement[1]=point[1]-origin[1];value.Displacement[2]=point[2]-origin[2];value.Mask=bits;return value;};
    bool placed=false;
    while(limit>std::fabs(angle-curvature)){
        makePoint(angle,false);setQuery();mode=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 0x1405d37e0: rcx mode, xmm1 candidate X, xmm2 candidate Y; RAX service, slot 71.
        void* service=(*static_cast<void*(***)(void*,float,float)>(mode))[71](mode,point[0],point[1]);
        auto bits=Formation_Obstacle_Bits_XS(service,&query);
        if(!(mask&bits)&&allowed(object)){
            std::uint8_t result[0x28];record(object,result);auto order=orderFor(mask);Set_Unit_Order_UU(units.First[middle],&order,1);placed=true;break;
        }
        if(angle==0)angle=angularStep;else{const bool positive=angle>0;angle=-angle;if(!positive)angle+=angularStep;}
    }
    auto finish=[&](bool success){radius-=largest;if(largest>std::fabs(radius))radius=-largest;*output=radius;cleanup();return success?1u:0u;};
    if(!placed)return finish(false);
    const float centerAngle=angle;
    const float spacing=(0x1.051eb8p+0f);
    auto separation=[&](float a,float b){float combined=(a+b)*spacing;return Formation_Acos_XS(Formation_Sqrt_XS(absolute*absolute-(combined*combined)*0.25f)/absolute);};
    if(middle){
        std::uint32_t index=middle-1;
        object=static_cast<Formation_Object_XS*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(units.First[index]),0));
        float extent=Radius_Plus_Angle_Term_KT_Entry(object);float delta=separation(extent,middleExtent);mask=maskFor(reinterpret_cast<void*>(receiver),object);if(radius>0)delta=-delta;
        float sideAngle=delta*2.0f+centerAngle;
        if(!(limit>std::fabs(sideAngle-curvature)))return finish(false);
        do{
            makePoint(sideAngle,false);
            object=static_cast<Formation_Object_XS*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(units.First[index]),0));
            auto order=*static_cast<const Formation_Order_XS*>(target);query.RadiusX=extent;query.RadiusY=extent;
            query.Layer=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)));setQuery();mode=*engine::modes::Manager_Field<void*,0x38>();
            // Signature from call site 0x1405d3d1b: rcx mode, xmm1 candidate X; RAX service, slot 71.
            auto* service=(*static_cast<void*(***)(void*,float)>(mode))[71](mode,point[0]);auto bits=Formation_Obstacle_Bits_XS(service,&query);
            order.Displacement[0]=point[0]-origin[0];order.Displacement[1]=point[1]-origin[1];order.Displacement[2]=point[2]-origin[2];order.Mask=mask;
            if(!(mask&bits)&&allowed(object)){
                alignas(16) std::uint8_t result[176];record(object,result);Set_Unit_Order_UU(units.First[index],&order,1);
                if(!index)break;
                --index;auto* next=leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(units.First[index]),0);
                const float nextExtent=Radius_Plus_Angle_Term_KT_Entry(next);delta=separation(nextExtent,extent);
                mask=maskFor(self,object);if(radius>0)delta=-delta;extent=nextExtent;
            }else delta=radius>0?-angularStep:angularStep;
            sideAngle+=delta;
            if(!(limit>std::fabs(sideAngle-curvature)))return finish(false);
        }while(true);
    }
    std::uint32_t index=middle+1;
    if(static_cast<std::uint64_t>(index)>=size)return finish(true);
    object=static_cast<Formation_Object_XS*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(units.First[index]),0));
    float extent=Radius_Plus_Angle_Term_KT_Entry(object);float delta=separation(extent,middleExtent);mask=maskFor(self,object);if(radius>0)delta=-delta;
    float sideAngle=centerAngle-delta*2.0f;
    if(!(limit>std::fabs(sideAngle-curvature)))return finish(false);
    do{
        makePoint(sideAngle,true);object=static_cast<Formation_Object_XS*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(units.First[index]),0));
        auto order=*static_cast<const Formation_Order_XS*>(target);query.RadiusX=extent;query.RadiusY=extent;
        query.Layer=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)));setQuery();mode=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 0x1405d4370: rcx mode, xmm1 candidate X; RAX service, slot 71.
        auto* service=(*static_cast<void*(***)(void*,float)>(mode))[71](mode,point[0]);auto bits=Formation_Obstacle_Bits_XS(service,&query);
        order.Displacement[0]=point[0]-origin[0];order.Displacement[1]=point[1]-origin[1];order.Displacement[2]=point[2]-origin[2];order.Mask=mask;
        if(!(mask&bits)&&allowed(object)){
            alignas(16) std::uint8_t result[176];record(object,result);Set_Unit_Order_UU(units.First[index],&order,1);
            if(index==size-1)return finish(true);
            ++index;auto* next=leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(units.First[index]),0);
            const float nextExtent=Radius_Plus_Angle_Term_KT_Entry(next);delta=separation(nextExtent,extent);mask=maskFor(self,object);if(!(radius>0))delta=-delta;extent=nextExtent;
        }else delta=radius>0?angularStep:-angularStep;
        sideAngle+=delta;
    }while(limit>std::fabs(sideAngle-curvature));
    return finish(false);
}
REIMPL_REPLACE(0x1405d31e0,leaf::Place_Formation_On_Arc_XS);
}