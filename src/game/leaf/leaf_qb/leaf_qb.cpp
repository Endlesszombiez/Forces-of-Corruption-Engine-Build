#include "game/render/blob.hpp"
#include "game/ui/battle_summary.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/net/broadcaster.hpp"
#include "game/modes/hero_clash_types.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/application/startup_settings.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/renderable_mesh.hpp"
// Recovery group qb. Original names unknown except the RTTI-named constructors.
#include "core/hook.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <intrin.h>
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// alBlob (RTTI 140819140); fields established by 14013a2d0 stores.
struct Blob {
    void* VTable; std::uint8_t Gap08[8]; void* Secondary; std::uint8_t Gap18[8]; void* Tertiary;
    std::uint8_t Gap28[0xa4]; std::uint16_t Flags; std::uint8_t Gapce[0x32]; void* Resource;
    std::uint8_t Gap108[0x14]; float Color[4]; std::uint32_t State;
};
FIELD(Blob,VTable,0); FIELD(Blob,Secondary,0x10); FIELD(Blob,Tertiary,0x20); FIELD(Blob,Flags,0xcc);
FIELD(Blob,Resource,0x100); FIELD(Blob,Color,0x11c); FIELD(Blob,State,0x12c);
// alRenderableMesh (RTTI 140819778), including its embedded SubMesh vector.
struct Mesh {
    void* VTable; std::uint8_t Gap08[8]; void* Secondary; std::uint8_t Gap18[8]; void* Tertiary;
    std::uint8_t Gap28[0xa0]; std::uint64_t EmptyC8; std::uint8_t Gapd0[8];
    std::uint64_t EmptyD8,CapacityE0; void* SubMeshVTable; std::uint64_t EmptyF0,EmptyF8,Empty100;
    std::uint32_t Empty108; float Z,X,Y; std::uint32_t State; std::int32_t Index;
};
FIELD(Mesh,VTable,0); FIELD(Mesh,Secondary,0x10); FIELD(Mesh,Tertiary,0x20); FIELD(Mesh,EmptyC8,0xc8);
FIELD(Mesh,EmptyD8,0xd8); FIELD(Mesh,CapacityE0,0xe0); FIELD(Mesh,SubMeshVTable,0xe8);
FIELD(Mesh,EmptyF0,0xf0); FIELD(Mesh,EmptyF8,0xf8); FIELD(Mesh,Empty100,0x100); FIELD(Mesh,Empty108,0x108);
FIELD(Mesh,Z,0x10c); FIELD(Mesh,X,0x110); FIELD(Mesh,Y,0x114); FIELD(Mesh,State,0x118); FIELD(Mesh,Index,0x11c);
struct CostType { std::uint8_t Gap[0x9f8]; std::int32_t Tactical,Default; };
FIELD(CostType,Tactical,0x9f8); FIELD(CostType,Default,0x9fc);
struct CostContext { std::uint8_t Gap[0x68]; void* Modifiers; }; FIELD(CostContext,Modifiers,0x68);
struct FlagValue { char Name[32]; std::int32_t Value; }; FIELD(FlagValue,Name,0); FIELD(FlagValue,Value,0x20);
struct FlagNode { std::uint8_t Header[0x14]; FlagValue Value; }; FIELD(FlagNode,Value,0x14); static_assert(sizeof(FlagNode)==0x38);
struct InsertResult { FlagNode* Node; std::uint8_t Rest[0x10]; }; FIELD(InsertResult,Node,0); static_assert(sizeof(InsertResult)==0x18);
// MSVC tree node with std::string value, total allocation 0x48.
struct TreeNode { TreeNode *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Gap[6]; game_stl::String Text; std::uint8_t Tail[8]; };
FIELD(TreeNode,Left,0); FIELD(TreeNode,Parent,8); FIELD(TreeNode,Right,0x10); FIELD(TreeNode,Nil,0x19); FIELD(TreeNode,Text,0x20); static_assert(sizeof(TreeNode)==0x48);
struct Registry { TreeNode* Head; std::uint64_t Size; void** First; void** Last; };
FIELD(Registry,Head,0); FIELD(Registry,Size,8); FIELD(Registry,First,0x10); FIELD(Registry,Last,0x18);
// Growth variants differ in whether the float load factor lives at +0 or +4.
struct HashGrowth { float FirstLoad,SecondLoad; void* Head; std::uint64_t Size; std::uint8_t Buckets[0x20]; std::uint64_t Count; };
FIELD(HashGrowth,FirstLoad,0); FIELD(HashGrowth,SecondLoad,4); FIELD(HashGrowth,Size,0x10); FIELD(HashGrowth,Count,0x38);
// Natural alignment would round to 24; the source elements have four-byte alignment.
struct Style20 { std::uint32_t Words[5]; }; static_assert(sizeof(Style20)==20); FIELD(Style20,Words,0);
struct StyleVector { void* VTable; Style20* Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(StyleVector,Data,8); FIELD(StyleVector,Count,0x10); FIELD(StyleVector,Capacity,0x14);
struct Selection { void* VTable; std::uint64_t* Data; std::int32_t Count; std::uint32_t Capacity; std::uint8_t OtherVectors[0xa8]; std::uint8_t Changed; };
FIELD(Selection,Data,8); FIELD(Selection,Count,0x10); FIELD(Selection,Capacity,0x14); FIELD(Selection,Changed,0xc0);
// PerceptionParameterBindingsClass, RTTI 1408683e0; list sentinel is 0x20 bytes.
struct BindingNode { BindingNode* Next; BindingNode* Prev; std::uint8_t Value[16]; };
FIELD(BindingNode,Next,0); FIELD(BindingNode,Prev,8); static_assert(sizeof(BindingNode)==0x20);
struct Bindings { void* VTable; std::uint64_t Traits; BindingNode* Head; std::uint64_t Size; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask,Count,Context; std::uint32_t State; };
FIELD(Bindings,VTable,0); FIELD(Bindings,Traits,8); FIELD(Bindings,Head,0x10); FIELD(Bindings,Size,0x18); FIELD(Bindings,Buckets,0x20);
FIELD(Bindings,Mask,0x38); FIELD(Bindings,Count,0x40); FIELD(Bindings,Context,0x48); FIELD(Bindings,State,0x50);
std::uint64_t Growth_Count(HashGrowth* map,float load) {
    const std::uint64_t n=map->Size+1;
    const std::uint64_t old_count=map->Count;
    std::uint64_t count=old_count;
    float value;
    if ((n>>63)==0) value=static_cast<float>(static_cast<std::int64_t>(n));
    else { value=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1))); value=value+value; }
    value=std::ceil(value/load);
    const float threshold=(0x1p+63f); // 2^63
    std::uint64_t bias=0;
    if (value>=threshold) { value=value-threshold; if (!(value>=threshold)) bias=0x8000000000000000ULL; }
    // CVTTSS2SI's indefinite value on NaN/overflow must be retained.
    const auto converted=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(value)))+bias;
    const auto needed=converted>8 ? converted : 8;
    if (count<needed) { if(count<0x200) count=count*8; if(count<needed || old_count>=0x200) count=needed; }
    return count;
}
#undef FIELD
}
namespace leaf {
bool Select_Profile_Key_QB(const char* enabled,std::uint32_t key,std::int32_t state) {
    if (!*enabled) return false;
    const auto ch=static_cast<std::int32_t>(static_cast<std::int8_t>(Translate_Key_PN(key,state)));
    void* cursor=reimpl::at<void>(0x140a61a60);
    if(ch==45) { reimpl::original<void(*)(void*)>(0x1402163a0)(cursor); return true; }
    const auto count=reimpl::original<std::int32_t(*)(const void*)>(0x140216400)(cursor);
    if(!count) return false;
    auto index=ch-48;
    if(static_cast<std::uint32_t>(index)>9) { index=ch-87; if(index<0 || index>=count) index=ch-55; }
    if(index<0 || index>=count) return false;
    reimpl::original<void(*)(void*,std::int32_t)>(0x140216360)(cursor,index); return true;
}
REIMPL_REPLACE(0x1400526e0,leaf::Select_Profile_Key_QB);
void Refresh_Continue_Button_QB() {
    if(!*reimpl::at<std::uint8_t>(0x140a61d24)) return;
    Set_Player_Values_PU(engine::ui::Battle_Result_Votes(),2,0);
    game_stl::String text;
    text.Pointer=static_cast<char*>(reimpl::call<void*>(0x140769c58,std::uint64_t{32})); text.Size=19; text.Capacity=31;
    std::memcpy(text.Pointer,"IDC_CONTINUE_BUTTON",19); text.Pointer[19]=0;
    Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Battle_End().Dialog,reinterpret_cast<const std::string*>(&text),*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Auxiliary));
    if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
REIMPL_REPLACE(0x14008c190,leaf::Refresh_Continue_Button_QB);
void Clear_Preview_Callbacks_QB() {
    if(!*reimpl::at<std::uint8_t>(0x140a61f28)) return;
    auto* registry=engine::net::Broadcaster_Field<void>(0x0);
    statics::Forget_If_Equal<0x1a0>(registry,reimpl::at<void>(0x1400b9400));
    statics::Forget_If_Equal<0x1a8>(registry,reimpl::at<void>(0x1400b9410));
    statics::Forget_If_Equal<0x1b0>(registry,reimpl::at<void>(0x1400b9420));
    statics::Forget_If_Equal<0x1c8>(registry,reimpl::at<void>(0x1400b9950));
    statics::Forget_If_Equal<0x1b8>(registry,reimpl::at<void>(0x1400b9960));
    statics::Forget_If_Equal<0x1c0>(registry,reimpl::at<void>(0x1400b99b0));
    statics::Forget_If_Equal<0x1f8>(registry,reimpl::at<void>(0x140101030));
    statics::Forget_If_Equal<0x1d8>(registry,reimpl::at<void>(0x1400b99c0));
    statics::Forget_If_Equal<0x1e0>(registry,reimpl::at<void>(0x1400b9b30));
    statics::Forget_If_Equal<0x1e8>(registry,reimpl::at<void>(0x1400b9c60));
    statics::Forget_If_Equal<0x1f0>(registry,reimpl::at<void>(0x1400b9ca0));
    Clear_Render_Rectangles_MP(); Clear_Global_Draw_Text_OU(); Clear_Global_Texture_Rectangles_PA(); Release_Preview_Texture_LZ();
    Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11750),1);
    *reimpl::at<std::int32_t>(0x140a11750)=-1; *reimpl::at<std::uint8_t>(0x140a61f28)=0;
}
REIMPL_REPLACE(0x1400b62e0,leaf::Clear_Preview_Callbacks_QB);
void* Construct_Blob_QB(void* self) {
    auto* b=static_cast<Blob*>(self); Construct_Al_Renderable_LK(self);
    engine::graphics::Install_Blob_Tables(b); b->Resource=nullptr;

    ::Float4_Set_One(b->Color); b->State=0;
    float color[4]; auto* result=engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
    std::memcpy(b->Color,result,16);
    b->Flags=0x101; const float scale[2]={1.0f,1.0f}; const float position[3]={0,0,0};
    alBlob_Set_Transform_PK(self,position,0,scale,::engine::constants::Scalar_One); return self;
}
REIMPL_REPLACE(0x14013a2d0,leaf::Construct_Blob_QB);
void* Construct_Renderable_Mesh_QB(void* self){return engine::graphics::Construct_Renderable_Mesh(self);}
std::uintptr_t Set_Story_Flag_QB(const char* name,std::int32_t value) {
    char upper[256]; char* target=upper; do { *target++=*name; } while(*name++);
    foundation::Uppercase(upper);
    FlagValue record; std::strncpy(record.Name,upper,31); record.Name[31]=0; record.Value=value;
    const auto crc=crc32_bytes_Entry(record.Name,static_cast<std::uint32_t>(std::strlen(record.Name)),0);
    InsertResult out; auto* result=static_cast<InsertResult*>(Insert_Unsigned_Zero_Record_LS(story::Field<void>(),&out,&crc));
    std::memcpy(&result->Node->Value,&record,sizeof(record));
    return Story_Log_Printf_NL("Flag %s set to value %d, CRC %u\015\012",upper,value,crc);
}
REIMPL_REPLACE(0x14032b960,leaf::Set_Story_Flag_QB);
std::int32_t Scaled_Tactical_Cost_QB(void* self,void* context) {
    auto* type=static_cast<CostType*>(self);
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) return type->Default;
    const auto cost=type->Tactical>0 ? type->Tactical : type->Default;
    void* mode=Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()); if(!mode) return cost;
    float scale=(1.0f);
    if(Target_Field_2f4_Not_Minus_One(mode)) { auto* modifiers=static_cast<CostContext*>(context)->Modifiers; if(modifiers) scale=statics::Float_Element_Or_Default<0x3058,0x1407ffaf8>(static_cast<const std::uint8_t*>(modifiers),1); }
    return _mm_cvttss_si32(_mm_set_ss(static_cast<float>(cost)*scale));
}
REIMPL_REPLACE(0x1403744e0,leaf::Scaled_Tactical_Cost_QB);
void Clear_Hero_Clash_Registry_QB() {
engine::modes::Clear_Hero_Clash_Types();
}
REIMPL_REPLACE(0x1404817f0,leaf::Clear_Hero_Clash_Registry_QB);
void Grow_Qword_Hash_QB(void* self) { auto* h=static_cast<HashGrowth*>(self); Rehash_Qword_MD(self,Growth_Count(h,h->FirstLoad)); }
REIMPL_REPLACE(0x140498ba0,leaf::Grow_Qword_Hash_QB);
bool Insert_Style_QB(void* self,const void* source,std::int32_t index) {
    auto* v=static_cast<StyleVector*>(self); const auto cap=static_cast<std::int32_t>(v->Capacity<<1)>>1;
    if(v->Count>=cap) Resize_Style20_Vector_NP(self,static_cast<std::uint32_t>(cap+(cap/10<10 ? 10 : cap/10)),0,1);
    if(index<v->Count) reimpl::original<void(*)(void*,std::int32_t,std::int32_t,std::uint32_t)>(0x1404a95e0)(self,index+1,index,static_cast<std::uint32_t>(v->Count-index));
    // The source may alias the destination: preserve the original 16-byte then 4-byte copy.
    auto* dst=v->Data+index; std::memmove(dst,source,16); dst->Words[4]=static_cast<const Style20*>(source)->Words[4]; ++v->Count; return true;
}
REIMPL_REPLACE(0x1404a79f0,leaf::Insert_Style_QB);
void Grow_Object_Id_Hash_QB(void* self) { auto* h=static_cast<HashGrowth*>(self); Rehash_Object_Id_MD(self,Growth_Count(h,h->FirstLoad)); }
REIMPL_REPLACE(0x1404d6810,leaf::Grow_Object_Id_Hash_QB);
void Grow_Composite_Hash_QB(void* self) { auto* h=static_cast<HashGrowth*>(self); Rehash_Composite_Key_MV(self,Growth_Count(h,h->SecondLoad)); }
REIMPL_REPLACE(0x1404e0690,leaf::Grow_Composite_Hash_QB);
void Grow_Name_Hash_QB(void* self) { auto* h=static_cast<HashGrowth*>(self); Rehash_Name_Map_KZ(self,Growth_Count(h,h->SecondLoad)); }
REIMPL_REPLACE(0x1404e4fc0,leaf::Grow_Name_Hash_QB);
void Assign_Selection_QB(void* self,void* source) {
    auto* d=static_cast<Selection*>(self); auto* s=static_cast<Selection*>(source);
    Clear_Eight_Dynamic_Vectors_PT(self);
    if(d!=s) {
        foundation::free_dynamic_vector_storage(self);
        d->Capacity^=(s->Capacity^d->Capacity)&0x7fffffff;
        d->Capacity=((d->Capacity^s->Capacity)&0x7fffffff)^s->Capacity;
        const auto capacity=static_cast<std::int32_t>(d->Capacity<<1)>>1;
        if(capacity) {
            Resize_Pointer_Vector_BV(self,static_cast<std::uint32_t>(capacity),0,1);
            std::int32_t count=s->Count;
            for(std::int32_t i=0;i<count;++i) { d->Data[i]=s->Data[i]; count=s->Count; }
            d->Count=count;
        }
    }
    if(d->Count) d->Changed=1;
}
REIMPL_REPLACE(0x1404fc640,leaf::Assign_Selection_QB);
void* Copy_Parameter_Bindings_QB(void* self,void* source) {
    auto* d=static_cast<Bindings*>(self); auto* s=static_cast<Bindings*>(source);
    engine::ai::Install_Parameter_Bindings_Table(d); d->Traits=s->Traits; d->Head=nullptr; d->Size=0;
    auto* head=static_cast<BindingNode*>(game_stl::Game_New(0x20)); head->Next=head; head->Prev=head; d->Head=head;
    d->Buckets.First=nullptr; d->Buckets.Last=nullptr; d->Buckets.End=nullptr; d->Mask=s->Mask; d->Count=s->Count;
    const auto count=static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(s->Buckets.Last)-reinterpret_cast<std::intptr_t>(s->Buckets.First))>>3);
    Assign_Qword_Storage_KO(&d->Buckets,count,reinterpret_cast<std::uint64_t>(head));
    Copy_Parameter_Bindings_MZ(&d->Traits,s->Head->Next,s->Head); d->Context=s->Context; d->State=s->State; return self;
}
REIMPL_REPLACE(0x14064c840,leaf::Copy_Parameter_Bindings_QB);
}
